#include <QApplication>
#include <QMainWindow>
#include "viewmodels/NewsViewModel.h"
#include "views/NewsListView.h"

/**
 * @brief 实时更新新闻桌面软件
 * 
 * 功能特性：
 * 1. 自动加载并展示新闻列表
 * 2. 按最新发布时间倒序排列
 * 3. 本地持久化存储，自动保存半年
 * 4. 定时拉取最新新闻并刷新界面
 * 5. 展示：标题、发布时间、内容、来源
 * 
 * 架构：MVVM模式
 * - Model: NewsItem, NewsStorage
 * - ViewModel: NewsViewModel, NewsListModel
 * - View: NewsListView, NewsItemWidget
 * - Service: NewsService
 */
int main(int argc, char *argv[])
{
    // 创建应用
    QApplication app(argc, argv);
    
    // 设置应用信息
    app.setApplicationName("实时新闻");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("NewsApp");
    
    // 创建主窗口
    QMainWindow mainWindow;
    mainWindow.setWindowTitle(QObject::tr("实时新闻"));
    mainWindow.setMinimumSize(800, 600);
    mainWindow.resize(900, 700);
    
    // 创建视图模型（MVVM架构核心）
    NewsViewModel *viewModel = new NewsViewModel(&mainWindow);
    
    // 创建主视图
    NewsListView *newsView = new NewsListView(&mainWindow);
    newsView->setViewModel(viewModel);
    
    // 设置中央控件
    mainWindow.setCentralWidget(newsView);
    
    // 显示窗口
    mainWindow.show();
    
    // 运行事件循环
    return app.exec();
}
