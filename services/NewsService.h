#ifndef NEWSSERVICE_H
#define NEWSSERVICE_H

#include "NewsItem.h"
#include <QObject>
#include <QList>
#include <QString>

/**
 * @brief 新闻获取服务类 (Service层)
 * 负责从数据源获取新闻数据
 * 当前实现为模拟数据源，可扩展为真实API调用
 */
class NewsService : public QObject {
    Q_OBJECT

public:
    explicit NewsService(QObject *parent = nullptr);
    ~NewsService() override = default;

    /**
     * @brief 获取最新新闻
     * 异步获取，通过信号返回结果
     */
    void fetchLatestNews();

    /**
     * @brief 获取指定时间之后的新闻
     * @param sinceTime 起始时间
     */
    void fetchNewsSince(const QDateTime &sinceTime);

signals:
    /**
     * @brief 新闻获取完成信号
     * @param newsList 获取到的新闻列表
     * @param success 是否成功
     */
    void newsFetched(QList<NewsItem*> newsList, bool success);

private:
    /**
     * @brief 生成模拟新闻数据
     * @param count 生成数量
     * @return 新闻列表
     */
    QList<NewsItem*> generateMockNews(int count);

    /**
     * @brief 生成模拟新闻标题
     */
    QString generateMockTitle();

    /**
     * @brief 生成模拟新闻内容
     */
    QString generateMockContent();

    /**
     * @brief 生成模拟新闻来源
     */
    QString generateMockSource();

    // 模拟数据源
    QStringList m_titleTemplates;
    QStringList m_contentTemplates;
    QStringList m_sources;
    int m_newsCounter;
};

#endif // NEWSSERVICE_H
