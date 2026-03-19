#ifndef NEWSLISTVIEW_H
#define NEWSLISTVIEW_H

#include <QWidget>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStatusBar>
#include <QProgressBar>
#include "NewsItemWidget.h"
#include "NewsViewModel.h"

/**
 * @brief 新闻列表主视图 (View层)
 * 展示新闻列表，包含标题栏、刷新按钮、状态栏
 * 支持滚动浏览
 */
class NewsListView : public QWidget {
    Q_OBJECT

public:
    explicit NewsListView(QWidget *parent = nullptr);
    ~NewsListView() override = default;

    /**
     * @brief 设置视图模型
     * @param viewModel 视图模型实例
     */
    void setViewModel(NewsViewModel *viewModel);

private slots:
    void onRefreshClicked();
    void onNewsCountChanged();
    void onLoadingChanged();
    void onUpdateTimeChanged();
    void onErrorOccurred(const QString &message);

private:
    void setupUI();
    void applyStyle();
    void updateNewsList();
    void showLoadingIndicator();
    void hideLoadingIndicator();

    // UI组件
    QWidget *m_headerWidget;        // 标题栏
    QLabel *m_titleLabel;           // 标题
    QLabel *m_countLabel;           // 新闻数量
    QLabel *m_updateTimeLabel;      // 更新时间
    QPushButton *m_refreshButton;   // 刷新按钮
    QProgressBar *m_loadingBar;     // 加载进度条
    QScrollArea *m_scrollArea;      // 滚动区域
    QWidget *m_listContainer;       // 列表容器
    QVBoxLayout *m_listLayout;      // 列表布局
    QLabel *m_emptyLabel;           // 空状态提示

    // 数据
    NewsViewModel *m_viewModel;
    QList<NewsItemWidget*> m_newsWidgets;
};

#endif // NEWSLISTVIEW_H
