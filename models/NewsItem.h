#ifndef NEWSITEM_H
#define NEWSITEM_H

#include <QString>
#include <QDateTime>
#include <QObject>

/**
 * @brief 新闻数据模型类 (Model层)
 * 表示单条新闻的所有属性数据
 */
class NewsItem : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString id READ id CONSTANT)
    Q_PROPERTY(QString title READ title CONSTANT)
    Q_PROPERTY(QString content READ content CONSTANT)
    Q_PROPERTY(QString source READ source CONSTANT)
    Q_PROPERTY(QDateTime publishTime READ publishTime CONSTANT)

public:
    explicit NewsItem(QObject *parent = nullptr);
    NewsItem(const QString &id, const QString &title, const QString &content,
             const QString &source, const QDateTime &publishTime, QObject *parent = nullptr);
    NewsItem(const NewsItem &other);
    NewsItem& operator=(const NewsItem &other);
    ~NewsItem() override = default;

    // Getters
    QString id() const;
    QString title() const;
    QString content() const;
    QString source() const;
    QDateTime publishTime() const;

    // Setters
    void setId(const QString &id);
    void setTitle(const QString &title);
    void setContent(const QString &content);
    void setSource(const QString &source);
    void setPublishTime(const QDateTime &time);

private:
    QString m_id;           // 新闻唯一标识
    QString m_title;        // 新闻标题
    QString m_content;      // 新闻内容
    QString m_source;       // 新闻来源
    QDateTime m_publishTime;// 发布时间
};

#endif // NEWSITEM_H
