#include "NewsStorage.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlDriver>
#include <QStandardPaths>
#include <QDir>
#include <QUuid>
#include <QDebug>

NewsStorage::NewsStorage()
    : m_initialized(false)
{
    // 生成唯一连接名称
    m_connectionName = QUuid::createUuid().toString(QUuid::WithoutBraces);
}

NewsStorage::~NewsStorage()
{
    close();
}

QString NewsStorage::getDefaultDbPath()
{
    // 获取应用数据目录
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    
    // 确保目录存在
    QDir dir(dataPath);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    
    return dataPath + "/news_data.db";
}

bool NewsStorage::initialize(const QString &dbPath)
{
    if (m_initialized) {
        return true;
    }

    // 检查 SQLite 驱动是否可用
    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        qWarning() << "SQLite driver not available! Available drivers:" << QSqlDatabase::drivers();
        return false;
    }

    QString path = dbPath.isEmpty() ? getDefaultDbPath() : dbPath;
    qDebug() << "Database path:" << path;
    
    // 创建数据库连接
    m_database = QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
    m_database.setDatabaseName(path);

    if (!m_database.open()) {
        qWarning() << "Failed to open database:" << m_database.lastError().text();
        return false;
    }

    if (!createTables()) {
        qWarning() << "Failed to create tables";
        return false;
    }

    m_initialized = true;
    qDebug() << "Database initialized successfully at:" << path;
    
    // 启动时自动清理旧数据
    int cleaned = cleanOldNews(180);
    if (cleaned > 0) {
        qDebug() << "Cleaned" << cleaned << "old news records";
    }
    
    return true;
}

bool NewsStorage::createTables()
{
    QSqlQuery query(m_database);
    
    // 创建新闻表
    QString createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS news (
            id TEXT PRIMARY KEY,
            title TEXT NOT NULL,
            content TEXT,
            source TEXT,
            publish_time INTEGER NOT NULL,
            created_at INTEGER DEFAULT (strftime('%s', 'now'))
        )
    )";
    
    if (!query.exec(createTableSQL)) {
        qWarning() << "Failed to create table:" << query.lastError().text();
        return false;
    }
    
    // 创建发布时间索引，加速查询
    QString createIndexSQL = R"(
        CREATE INDEX IF NOT EXISTS idx_publish_time ON news(publish_time DESC)
    )";
    
    if (!query.exec(createIndexSQL)) {
        qWarning() << "Failed to create index:" << query.lastError().text();
        return false;
    }
    
    return true;
}

bool NewsStorage::saveNews(const NewsItem &news)
{
    if (!m_initialized) {
        return false;
    }

    // 检查是否已存在
    if (newsExists(news.id())) {
        return true; // 已存在视为成功
    }

    QSqlQuery query(m_database);
    query.prepare("INSERT INTO news (id, title, content, source, publish_time) VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(news.id());
    query.addBindValue(news.title());
    query.addBindValue(news.content());
    query.addBindValue(news.source());
    query.addBindValue(news.publishTime().toSecsSinceEpoch());

    if (!query.exec()) {
        qWarning() << "Failed to save news:" << query.lastError().text();
        return false;
    }

    return true;
}

int NewsStorage::saveNewsBatch(const QList<NewsItem*> &newsList)
{
    if (!m_initialized) {
        return 0;
    }

    int savedCount = 0;
    m_database.transaction();
    
    for (NewsItem *news : newsList) {
        if (saveNews(*news)) {
            savedCount++;
        }
    }
    
    m_database.commit();
    return savedCount;
}

QList<NewsItem*> NewsStorage::getAllNews()
{
    return getLatestNews(-1); // -1 表示无限制
}

QList<NewsItem*> NewsStorage::getLatestNews(int limit)
{
    QList<NewsItem*> newsList;
    
    if (!m_initialized) {
        return newsList;
    }

    QString sql = "SELECT id, title, content, source, publish_time FROM news ORDER BY publish_time DESC";
    if (limit > 0) {
        sql += QString(" LIMIT %1").arg(limit);
    }

    QSqlQuery query(m_database);
    if (!query.exec(sql)) {
        qWarning() << "Failed to query news:" << query.lastError().text();
        return newsList;
    }

    while (query.next()) {
        NewsItem *news = new NewsItem(
            query.value(0).toString(),
            query.value(1).toString(),
            query.value(2).toString(),
            query.value(3).toString(),
            QDateTime::fromSecsSinceEpoch(query.value(4).toLongLong())
        );
        newsList.append(news);
    }

    return newsList;
}

bool NewsStorage::newsExists(const QString &id)
{
    if (!m_initialized) {
        return false;
    }

    QSqlQuery query(m_database);
    query.prepare("SELECT COUNT(*) FROM news WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    
    return false;
}

int NewsStorage::cleanOldNews(int days)
{
    if (!m_initialized) {
        return 0;
    }

    // 计算截止时间戳
    qint64 cutoffTime = QDateTime::currentDateTime().addDays(-days).toSecsSinceEpoch();

    QSqlQuery query(m_database);
    query.prepare("DELETE FROM news WHERE publish_time < ?");
    query.addBindValue(cutoffTime);

    if (!query.exec()) {
        qWarning() << "Failed to clean old news:" << query.lastError().text();
        return 0;
    }

    return query.numRowsAffected();
}

int NewsStorage::getNewsCount()
{
    if (!m_initialized) {
        return 0;
    }

    QSqlQuery query(m_database);
    if (query.exec("SELECT COUNT(*) FROM news") && query.next()) {
        return query.value(0).toInt();
    }
    
    return 0;
}

void NewsStorage::close()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
    m_initialized = false;
}
