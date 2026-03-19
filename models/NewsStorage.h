#ifndef NEWSSTORAGE_H
#define NEWSSTORAGE_H

#include "NewsItem.h"
#include <QSqlDatabase>
#include <QList>
#include <QString>
#include <QDateTime>

/**
 * @brief 新闻数据持久化存储类 (Model层)
 * 负责新闻数据的本地存储、读取、清理
 * 使用 SQLite 数据库实现轻量高效存储
 */
class NewsStorage {
public:
    NewsStorage();
    ~NewsStorage();

    /**
     * @brief 初始化数据库
     * @param dbPath 数据库文件路径，默认存储在应用数据目录
     * @return 成功返回true
     */
    bool initialize(const QString &dbPath = QString());

    /**
     * @brief 保存新闻到数据库
     * @param news 新闻条目
     * @return 成功返回true
     */
    bool saveNews(const NewsItem &news);

    /**
     * @brief 批量保存新闻
     * @param newsList 新闻列表
     * @return 成功保存的数量
     */
    int saveNewsBatch(const QList<NewsItem*> &newsList);

    /**
     * @brief 获取所有新闻，按发布时间倒序排列
     * @return 新闻列表
     */
    QList<NewsItem*> getAllNews();

    /**
     * @brief 获取指定数量的最新新闻
     * @param limit 数量限制
     * @return 新闻列表
     */
    QList<NewsItem*> getLatestNews(int limit);

    /**
     * @brief 检查新闻ID是否已存在
     * @param id 新闻ID
     * @return 存在返回true
     */
    bool newsExists(const QString &id);

    /**
     * @brief 清理超过指定天数的旧新闻
     * @param days 天数阈值，默认180天（半年）
     * @return 删除的记录数
     */
    int cleanOldNews(int days = 180);

    /**
     * @brief 获取新闻总数
     * @return 新闻总数
     */
    int getNewsCount();

    /**
     * @brief 关闭数据库连接
     */
    void close();

private:
    /**
     * @brief 创建数据库表结构
     * @return 成功返回true
     */
    bool createTables();

    /**
     * @brief 获取默认数据库路径
     * @return 数据库文件路径
     */
    QString getDefaultDbPath();

    QSqlDatabase m_database;    // 数据库连接
    QString m_connectionName;   // 连接名称
    bool m_initialized;         // 初始化标志
};

#endif // NEWSSTORAGE_H
