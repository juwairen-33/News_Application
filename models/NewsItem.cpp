#include "NewsItem.h"

NewsItem::NewsItem(QObject *parent)
    : QObject(parent)
{
}

NewsItem::NewsItem(const QString &id, const QString &title, const QString &content,
                   const QString &source, const QDateTime &publishTime, QObject *parent)
    : QObject(parent)
    , m_id(id)
    , m_title(title)
    , m_content(content)
    , m_source(source)
    , m_publishTime(publishTime)
{
}

NewsItem::NewsItem(const NewsItem &other)
    : QObject(other.parent())
    , m_id(other.m_id)
    , m_title(other.m_title)
    , m_content(other.m_content)
    , m_source(other.m_source)
    , m_publishTime(other.m_publishTime)
{
}

NewsItem& NewsItem::operator=(const NewsItem &other)
{
    if (this != &other) {
        m_id = other.m_id;
        m_title = other.m_title;
        m_content = other.m_content;
        m_source = other.m_source;
        m_publishTime = other.m_publishTime;
    }
    return *this;
}

QString NewsItem::id() const
{
    return m_id;
}

QString NewsItem::title() const
{
    return m_title;
}

QString NewsItem::content() const
{
    return m_content;
}

QString NewsItem::source() const
{
    return m_source;
}

QDateTime NewsItem::publishTime() const
{
    return m_publishTime;
}

void NewsItem::setId(const QString &id)
{
    m_id = id;
}

void NewsItem::setTitle(const QString &title)
{
    m_title = title;
}

void NewsItem::setContent(const QString &content)
{
    m_content = content;
}

void NewsItem::setSource(const QString &source)
{
    m_source = source;
}

void NewsItem::setPublishTime(const QDateTime &time)
{
    m_publishTime = time;
}
