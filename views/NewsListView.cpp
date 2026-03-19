#include "NewsListView.h"
#include <QScrollBar>
#include <QMessageBox>

NewsListView::NewsListView(QWidget *parent)
    : QWidget(parent)
    , m_viewModel(nullptr)
{
    setupUI();
    applyStyle();
}

void NewsListView::setViewModel(NewsViewModel *viewModel)
{
    m_viewModel = viewModel;
    
    if (m_viewModel) {
        // 连接信号
        connect(m_viewModel, &NewsViewModel::newsCountChanged, this, &NewsListView::onNewsCountChanged);
        connect(m_viewModel, &NewsViewModel::isLoadingChanged, this, &NewsListView::onLoadingChanged);
        connect(m_viewModel, &NewsViewModel::lastUpdateTimeChanged, this, &NewsListView::onUpdateTimeChanged);
        connect(m_viewModel, &NewsViewModel::errorOccurred, this, &NewsListView::onErrorOccurred);
        
        // 初始化视图模型
        m_viewModel->initialize();
    }
}

void NewsListView::setupUI()
{
    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // ===== 标题栏 =====
    m_headerWidget = new QWidget(this);
    m_headerWidget->setObjectName("headerWidget");
    m_headerWidget->setFixedHeight(70);
    
    QHBoxLayout *headerLayout = new QHBoxLayout(m_headerWidget);
    headerLayout->setContentsMargins(20, 10, 20, 10);
    headerLayout->setSpacing(16);
    
    // 标题
    QVBoxLayout *titleLayout = new QVBoxLayout();
    titleLayout->setSpacing(4);
    
    m_titleLabel = new QLabel(tr("实时新闻"), m_headerWidget);
    m_titleLabel->setObjectName("titleLabel");
    titleLayout->addWidget(m_titleLabel);
    
    QHBoxLayout *infoLayout = new QHBoxLayout();
    infoLayout->setSpacing(16);
    
    m_countLabel = new QLabel(tr("共 0 条新闻"), m_headerWidget);
    m_countLabel->setObjectName("countLabel");
    infoLayout->addWidget(m_countLabel);
    
    m_updateTimeLabel = new QLabel(tr("尚未更新"), m_headerWidget);
    m_updateTimeLabel->setObjectName("updateTimeLabel");
    infoLayout->addWidget(m_updateTimeLabel);
    
    titleLayout->addLayout(infoLayout);
    headerLayout->addLayout(titleLayout);
    
    headerLayout->addStretch();
    
    // 刷新按钮
    m_refreshButton = new QPushButton(tr("刷新"), m_headerWidget);
    m_refreshButton->setObjectName("refreshButton");
    m_refreshButton->setFixedSize(80, 36);
    connect(m_refreshButton, &QPushButton::clicked, this, &NewsListView::onRefreshClicked);
    headerLayout->addWidget(m_refreshButton);
    
    mainLayout->addWidget(m_headerWidget);
    
    // ===== 加载进度条 =====
    m_loadingBar = new QProgressBar(this);
    m_loadingBar->setObjectName("loadingBar");
    m_loadingBar->setFixedHeight(3);
    m_loadingBar->setRange(0, 0);  // 不确定进度模式
    m_loadingBar->setTextVisible(false);
    m_loadingBar->hide();
    mainLayout->addWidget(m_loadingBar);
    
    // ===== 新闻列表区域 =====
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setObjectName("scrollArea");
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    
    // 列表容器
    m_listContainer = new QWidget(m_scrollArea);
    m_listContainer->setObjectName("listContainer");
    m_listLayout = new QVBoxLayout(m_listContainer);
    m_listLayout->setContentsMargins(8, 8, 8, 8);
    m_listLayout->setSpacing(8);
    m_listLayout->addStretch();
    
    m_scrollArea->setWidget(m_listContainer);
    mainLayout->addWidget(m_scrollArea);
    
    // ===== 空状态提示 =====
    m_emptyLabel = new QLabel(tr("暂无新闻\n点击刷新按钮获取最新资讯"), this);
    m_emptyLabel->setObjectName("emptyLabel");
    m_emptyLabel->setAlignment(Qt::AlignCenter);
    m_emptyLabel->hide();
    
    QVBoxLayout *emptyLayout = new QVBoxLayout();
    emptyLayout->addStretch();
    emptyLayout->addWidget(m_emptyLabel);
    emptyLayout->addStretch();
    m_listContainer->setLayout(emptyLayout);
}

void NewsListView::applyStyle()
{
    QString style = R"(
        NewsListView {
            background-color: #f5f5f5;
        }
        
        #headerWidget {
            background-color: #1976d2;
        }
        
        #titleLabel {
            color: #ffffff;
            font-size: 22px;
            font-weight: bold;
        }
        
        #countLabel {
            color: rgba(255, 255, 255, 0.9);
            font-size: 12px;
        }
        
        #updateTimeLabel {
            color: rgba(255, 255, 255, 0.7);
            font-size: 12px;
        }
        
        #refreshButton {
            background-color: rgba(255, 255, 255, 0.2);
            color: #ffffff;
            border: 1px solid rgba(255, 255, 255, 0.3);
            border-radius: 4px;
            font-size: 14px;
        }
        
        #refreshButton:hover {
            background-color: rgba(255, 255, 255, 0.3);
        }
        
        #refreshButton:pressed {
            background-color: rgba(255, 255, 255, 0.1);
        }
        
        #loadingBar {
            background-color: transparent;
            border: none;
        }
        
        #loadingBar::chunk {
            background-color: #ffeb3b;
        }
        
        #scrollArea {
            background-color: #f5f5f5;
            border: none;
        }
        
        #listContainer {
            background-color: #f5f5f5;
        }
        
        #emptyLabel {
            color: #9e9e9e;
            font-size: 16px;
        }
    )";
    
    setStyleSheet(style);
}

void NewsListView::onRefreshClicked()
{
    if (m_viewModel) {
        m_viewModel->refreshNews();
    }
}

void NewsListView::onNewsCountChanged()
{
    updateNewsList();
}

void NewsListView::onLoadingChanged()
{
    if (m_viewModel) {
        if (m_viewModel->isLoading()) {
            showLoadingIndicator();
            m_refreshButton->setEnabled(false);
        } else {
            hideLoadingIndicator();
            m_refreshButton->setEnabled(true);
        }
    }
}

void NewsListView::onUpdateTimeChanged()
{
    if (m_viewModel) {
        m_updateTimeLabel->setText(tr("更新于：%1").arg(m_viewModel->lastUpdateTime()));
    }
}

void NewsListView::onErrorOccurred(const QString &message)
{
    QMessageBox::warning(this, tr("错误"), message);
}

void NewsListView::updateNewsList()
{
    if (!m_viewModel) {
        return;
    }
    
    // 清理旧的新闻组件
    for (NewsItemWidget *widget : m_newsWidgets) {
        m_listLayout->removeWidget(widget);
        widget->deleteLater();
    }
    m_newsWidgets.clear();
    
    // 获取新闻模型
    NewsListModel *model = m_viewModel->newsModel();
    if (!model) {
        return;
    }
    
    int count = model->rowCount();
    m_countLabel->setText(tr("共 %1 条新闻").arg(count));
    
    if (count == 0) {
        m_emptyLabel->show();
        return;
    }
    
    m_emptyLabel->hide();
    
    // 创建新闻组件
    for (int i = 0; i < count; ++i) {
        QModelIndex index = model->index(i);
        
        // 创建新闻数据
        QString id = model->data(index, NewsListModel::IdRole).toString();
        QString title = model->data(index, NewsListModel::TitleRole).toString();
        QString content = model->data(index, NewsListModel::ContentRole).toString();
        QString source = model->data(index, NewsListModel::SourceRole).toString();
        QDateTime publishTime = model->data(index, NewsListModel::PublishTimeRole).toDateTime();
        
        NewsItem *news = new NewsItem(id, title, content, source, publishTime, this);
        
        NewsItemWidget *widget = new NewsItemWidget(m_listContainer);
        widget->setNewsData(news);
        
        // 最新3条新闻高亮显示
        widget->setHighlighted(i < 3);
        
        m_listLayout->insertWidget(i, widget);
        m_newsWidgets.append(widget);
        
        news->deleteLater();
    }
    
    // 滚动到顶部
    m_scrollArea->verticalScrollBar()->setValue(0);
}

void NewsListView::showLoadingIndicator()
{
    m_loadingBar->show();
}

void NewsListView::hideLoadingIndicator()
{
    m_loadingBar->hide();
}
