#include "NewsItemWidget.h"
#include <QDateTime>
#include <QStyle>

NewsItemWidget::NewsItemWidget(QWidget *parent)
    : QWidget(parent)
    , m_highlighted(false)
{
    setupUI();
    applyStyle();
}

void NewsItemWidget::setupUI()
{
    // 创建容器
    m_container = new QWidget(this);
    m_container->setObjectName("newsContainer");
    
    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 4, 8, 4);
    mainLayout->addWidget(m_container);
    
    // 容器内部布局
    QVBoxLayout *containerLayout = new QVBoxLayout(m_container);
    containerLayout->setContentsMargins(12, 10, 12, 10);
    containerLayout->setSpacing(6);
    
    // 标题
    m_titleLabel = new QLabel(m_container);
    m_titleLabel->setObjectName("newsTitle");
    m_titleLabel->setWordWrap(true);
    m_titleLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    containerLayout->addWidget(m_titleLabel);
    
    // 内容
    m_contentLabel = new QLabel(m_container);
    m_contentLabel->setObjectName("newsContent");
    m_contentLabel->setWordWrap(true);
    m_contentLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    containerLayout->addWidget(m_contentLabel);
    
    // 底部信息栏
    QHBoxLayout *infoLayout = new QHBoxLayout();
    infoLayout->setSpacing(16);
    
    m_sourceLabel = new QLabel(m_container);
    m_sourceLabel->setObjectName("newsSource");
    infoLayout->addWidget(m_sourceLabel);
    
    infoLayout->addStretch();
    
    m_timeLabel = new QLabel(m_container);
    m_timeLabel->setObjectName("newsTime");
    m_timeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    infoLayout->addWidget(m_timeLabel);
    
    containerLayout->addLayout(infoLayout);
}

void NewsItemWidget::applyStyle()
{
    // 使用内联样式表
    QString style = R"(
        NewsItemWidget {
            background: transparent;
        }
        
        #newsContainer {
            background-color: #ffffff;
            border: 1px solid #e0e0e0;
            border-radius: 8px;
        }
        
        #newsContainer:hover {
            border: 1px solid #1976d2;
            background-color: #f5f9ff;
        }
        
        #newsContainer[highlighted="true"] {
            border: 2px solid #1976d2;
            background-color: #e3f2fd;
        }
        
        #newsTitle {
            color: #212121;
            font-size: 15px;
            font-weight: bold;
            line-height: 1.4;
        }
        
        #newsContent {
            color: #616161;
            font-size: 13px;
            line-height: 1.5;
        }
        
        #newsSource {
            color: #1976d2;
            font-size: 12px;
        }
        
        #newsTime {
            color: #9e9e9e;
            font-size: 12px;
        }
    )";
    
    setStyleSheet(style);
}

void NewsItemWidget::setNewsData(NewsItem *news)
{
    if (!news) {
        return;
    }
    
    m_titleLabel->setText(news->title());
    m_contentLabel->setText(news->content());
    m_sourceLabel->setText(tr("来源：%1").arg(news->source()));
    
    // 格式化时间显示
    QDateTime publishTime = news->publishTime();
    QString timeDisplay;
    qint64 secondsDiff = publishTime.secsTo(QDateTime::currentDateTime());
    
    if (secondsDiff < 60) {
        timeDisplay = tr("刚刚");
    } else if (secondsDiff < 3600) {
        timeDisplay = tr("%1分钟前").arg(secondsDiff / 60);
    } else if (secondsDiff < 86400) {
        timeDisplay = tr("%1小时前").arg(secondsDiff / 3600);
    } else if (secondsDiff < 604800) {
        timeDisplay = tr("%1天前").arg(secondsDiff / 86400);
    } else {
        timeDisplay = publishTime.toString("yyyy-MM-dd hh:mm");
    }
    
    m_timeLabel->setText(timeDisplay);
}

void NewsItemWidget::setHighlighted(bool highlighted)
{
    m_highlighted = highlighted;
    m_container->setProperty("highlighted", highlighted);
    m_container->style()->unpolish(m_container);
    m_container->style()->polish(m_container);
}
