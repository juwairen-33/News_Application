#include "NewsViewModel.h"
#include <QDateTime>
#include <QDebug>
#include <QSqlDatabase>

// ==================== NewsListModel 实现 ====================

NewsListModel::NewsListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

NewsListModel::~NewsListModel()
{
    qDeleteAll(m_newsList);
    m_newsList.clear();
}

int NewsListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_newsList.size();
}

QVariant NewsListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_newsList.size()) {
        return QVariant();
    }

    NewsItem *news = m_newsList[index.row()];
    switch (role) {
    case IdRole:
        return news->id();
    case TitleRole:
        return news->title();
    case ContentRole:
        return news->content();
    case SourceRole:
        return news->source();
    case PublishTimeRole:
        return news->publishTime();
    case PublishTimeDisplayRole:
        return formatDateTime(news->publishTime());
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> NewsListModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "newsId";
    roles[TitleRole] = "title";
    roles[ContentRole] = "content";
    roles[SourceRole] = "source";
    roles[PublishTimeRole] = "publishTime";
    roles[PublishTimeDisplayRole] = "publishTimeDisplay";
    return roles;
}

void NewsListModel::setNewsList(const QList<NewsItem*> &news)
{
    beginResetModel();
    qDeleteAll(m_newsList);
    m_newsList.clear();
    m_newsList = news;
    endResetModel();
}

void NewsListModel::prependNews(NewsItem *news)
{
    beginInsertRows(QModelIndex(), 0, 0);
    m_newsList.prepend(news);
    endInsertRows();
}

void NewsListModel::clear()
{
    beginResetModel();
    qDeleteAll(m_newsList);
    m_newsList.clear();
    endResetModel();
}

QString NewsListModel::formatDateTime(const QDateTime &dateTime) const
{
    QDateTime now = QDateTime::currentDateTime();
    qint64 secondsDiff = dateTime.secsTo(now);
    
    if (secondsDiff < 60) {
        return QObject::tr("刚刚");
    } else if (secondsDiff < 3600) {
        int minutes = secondsDiff / 60;
        return QObject::tr("%1分钟前").arg(minutes);
    } else if (secondsDiff < 86400) {
        int hours = secondsDiff / 3600;
        return QObject::tr("%1小时前").arg(hours);
    } else if (secondsDiff < 604800) {
        int days = secondsDiff / 86400;
        return QObject::tr("%1天前").arg(days);
    } else {
        return dateTime.toString("yyyy-MM-dd hh:mm");
    }
}

// ==================== NewsViewModel 实现 ====================

NewsViewModel::NewsViewModel(QObject *parent)
    : QObject(parent)
    , m_newsModel(new NewsListModel(this))
    , m_service(new NewsService(this))
    , m_refreshTimer(new QTimer(this))
    , m_isLoading(false)
    , m_autoRefreshSeconds(30)  // 默认30秒刷新一次
{
    // 连接服务信号
    connect(m_service, &NewsService::newsFetched, this, &NewsViewModel::onNewsFetched);
    
    // 连接定时器
    connect(m_refreshTimer, &QTimer::timeout, this, &NewsViewModel::refreshNews);
}

NewsViewModel::~NewsViewModel()
{
    m_refreshTimer->stop();
}

NewsListModel* NewsViewModel::newsModel()
{
    return m_newsModel;
}

int NewsViewModel::newsCount() const
{
    return m_newsModel->rowCount();
}

bool NewsViewModel::isLoading() const
{
    return m_isLoading;
}

QString NewsViewModel::lastUpdateTime() const
{
    if (m_lastUpdateTime.isValid()) {
        return m_lastUpdateTime.toString("yyyy-MM-dd hh:mm:ss");
    }
    return tr("尚未更新");
}

void NewsViewModel::initialize()
{
    // 检查 SQLite 驱动是否可用
    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        QString drivers = QSqlDatabase::drivers().join(", ");
        emit errorOccurred(tr("SQLite 驱动未加载。可用驱动: %1\n请确保 plugins/sqldrivers/qsqlite.dll 存在").arg(drivers));
        return;
    }
    
    // 初始化数据库
    if (!m_storage.initialize()) {
        emit errorOccurred(tr("数据库初始化失败，请检查文件权限"));
        return;
    }
    
    // 加载本地存储的新闻
    loadLocalNews();
    
    // 立即获取最新新闻
    refreshNews();
    
    // 启动定时刷新
    if (m_autoRefreshSeconds > 0) {
        m_refreshTimer->start(m_autoRefreshSeconds * 1000);
    }
}

void NewsViewModel::refreshNews()
{
    if (m_isLoading) {
        return;
    }
    
    m_isLoading = true;
    emit isLoadingChanged();
    
    m_service->fetchLatestNews();
}

void NewsViewModel::setAutoRefreshInterval(int seconds)
{
    m_autoRefreshSeconds = seconds;
    
    if (m_refreshTimer->isActive()) {
        if (seconds > 0) {
            m_refreshTimer->setInterval(seconds * 1000);
        } else {
            m_refreshTimer->stop();
        }
    } else if (seconds > 0) {
        m_refreshTimer->start(seconds * 1000);
    }
}

void NewsViewModel::onNewsFetched(QList<NewsItem*> newsList, bool success)
{
    m_isLoading = false;
    emit isLoadingChanged();
    
    if (!success) {
        emit errorOccurred(tr("获取新闻失败"));
        return;
    }
    
    if (newsList.isEmpty()) {
        updateLastUpdateTime();
        return;
    }
    
    // 保存新闻到本地存储
    saveNews(newsList);
    
    // 将新新闻添加到模型顶部
    for (int i = newsList.size() - 1; i >= 0; --i) {
        m_newsModel->prependNews(newsList[i]);
    }
    
    emit newsCountChanged();
    updateLastUpdateTime();
}

void NewsViewModel::loadLocalNews()
{
    QList<NewsItem*> localNews = m_storage.getAllNews();
    m_newsModel->setNewsList(localNews);
    emit newsCountChanged();
    
    qDebug() << "Loaded" << localNews.size() << "local news";
}

void NewsViewModel::saveNews(const QList<NewsItem*> &newsList)
{
    for (NewsItem *news : newsList) {
        m_storage.saveNews(*news);
    }
    
    qDebug() << "Saved" << newsList.size() << "news to storage";
}

void NewsViewModel::updateLastUpdateTime()
{
    m_lastUpdateTime = QDateTime::currentDateTime();
    emit lastUpdateTimeChanged();
}
