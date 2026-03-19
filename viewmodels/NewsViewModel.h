#ifndef NEWSVIEWMODEL_H
#define NEWSVIEWMODEL_H

#include "NewsItem.h"
#include "NewsStorage.h"
#include "NewsService.h"
#include <QObject>
#include <QAbstractListModel>
#include <QTimer>
#include <QList>

/**
 * @brief 新闻列表模型类
 * 为 QML/视图提供新闻列表数据
 */
class NewsListModel : public QAbstractListModel {
    Q_OBJECT

public:
    enum NewsRoles {
        IdRole = Qt::UserRole + 1,
        TitleRole,
        ContentRole,
        SourceRole,
        PublishTimeRole,
        PublishTimeDisplayRole  // 格式化后的时间显示
    };

    explicit NewsListModel(QObject *parent = nullptr);
    ~NewsListModel() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setNewsList(const QList<NewsItem*> &news);
    void prependNews(NewsItem *news);
    void clear();

private:
    QString formatDateTime(const QDateTime &dateTime) const;
    QList<NewsItem*> m_newsList;
};

/**
 * @brief 新闻视图模型类 (ViewModel层)
 * 负责协调 Model 和 View，处理业务逻辑
 * 提供新闻数据的展示、更新、存储功能
 */
class NewsViewModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(NewsListModel* newsModel READ newsModel CONSTANT)
    Q_PROPERTY(int newsCount READ newsCount NOTIFY newsCountChanged)
    Q_PROPERTY(bool isLoading READ isLoading NOTIFY isLoadingChanged)
    Q_PROPERTY(QString lastUpdateTime READ lastUpdateTime NOTIFY lastUpdateTimeChanged)

public:
    explicit NewsViewModel(QObject *parent = nullptr);
    ~NewsViewModel() override;

    // 属性访问器
    NewsListModel* newsModel();
    int newsCount() const;
    bool isLoading() const;
    QString lastUpdateTime() const;

    /**
     * @brief 初始化视图模型
     * 加载本地存储的新闻并启动定时更新
     */
    Q_INVOKABLE void initialize();

    /**
     * @brief 手动刷新新闻
     */
    Q_INVOKABLE void refreshNews();

    /**
     * @brief 设置自动刷新间隔（秒）
     * @param seconds 间隔秒数，0表示不自动刷新
     */
    Q_INVOKABLE void setAutoRefreshInterval(int seconds);

signals:
    void newsCountChanged();
    void isLoadingChanged();
    void lastUpdateTimeChanged();
    void errorOccurred(const QString &errorMessage);

private slots:
    void onNewsFetched(QList<NewsItem*> newsList, bool success);

private:
    void loadLocalNews();
    void saveNews(const QList<NewsItem*> &newsList);
    void updateLastUpdateTime();

    NewsListModel *m_newsModel;
    NewsStorage m_storage;
    NewsService *m_service;
    QTimer *m_refreshTimer;
    bool m_isLoading;
    QDateTime m_lastUpdateTime;
    int m_autoRefreshSeconds;
};

#endif // NEWSVIEWMODEL_H
