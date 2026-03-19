#ifndef NEWSITEMWIDGET_H
#define NEWSITEMWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "NewsItem.h"

/**
 * @brief 单条新闻展示组件 (View层)
 * 显示新闻标题、内容、来源、发布时间
 * 样式简洁美观
 */
class NewsItemWidget : public QWidget {
    Q_OBJECT

public:
    explicit NewsItemWidget(QWidget *parent = nullptr);
    ~NewsItemWidget() override = default;

    /**
     * @brief 设置新闻数据
     * @param news 新闻条目
     */
    void setNewsData(NewsItem *news);

    /**
     * @brief 设置高亮状态
     * @param highlighted 是否高亮
     */
    void setHighlighted(bool highlighted);

private:
    void setupUI();
    void applyStyle();

    QLabel *m_titleLabel;       // 标题标签
    QLabel *m_contentLabel;     // 内容标签
    QLabel *m_sourceLabel;      // 来源标签
    QLabel *m_timeLabel;        // 时间标签
    QWidget *m_container;       // 容器
    bool m_highlighted;
};

#endif // NEWSITEMWIDGET_H
