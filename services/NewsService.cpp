#include "NewsService.h"
#include <QUuid>
#include <QDateTime>
#include <QRandomGenerator>
#include <QTimer>

NewsService::NewsService(QObject *parent)
    : QObject(parent)
    , m_newsCounter(0)
{
    // 初始化模拟数据模板
    m_titleTemplates = {
        QT_TR_NOOP("科技突破：人工智能领域迎来重大进展"),
        QT_TR_NOOP("经济观察：全球市场走势分析与展望"),
        QT_TR_NOOP("国际新闻：多国领导人举行重要会谈"),
        QT_TR_NOOP("社会热点：新型城镇化建设成效显著"),
        QT_TR_NOOP("文化动态：传统艺术与现代科技融合创新"),
        QT_TR_NOOP("体育快讯：国际赛事精彩纷呈"),
        QT_TR_NOOP("健康生活：科学饮食与运动指南"),
        QT_TR_NOOP("教育改革：素质教育新政策解读"),
        QT_TR_NOOP("环保前沿：绿色发展理念深入人心"),
        QT_TR_NOOP("汽车行业：新能源汽车销量创新高"),
        QT_TR_NOOP("房产市场：调控政策持续优化"),
        QT_TR_NOOP("互联网：数字经济蓬勃发展"),
        QT_TR_NOOP("农业科技：智慧农业助力乡村振兴"),
        QT_TR_NOOP("航天探索：太空任务取得新突破"),
        QT_TR_NOOP("医疗健康：新药研发取得重要进展")
    };

    m_contentTemplates = {
        QT_TR_NOOP("据最新报道，相关领域专家表示，这一进展将对行业产生深远影响。"
                   "业内人士普遍认为，这标志着技术发展进入新阶段。"
                   "未来几年，该领域有望迎来更多突破性进展。"),
        QT_TR_NOOP("本次事件引起了广泛关注，各方纷纷发表看法。"
                   "分析人士指出，这一发展符合预期趋势。"
                   "相关部门表示将继续密切关注事态发展。"),
        QT_TR_NOOP("专家分析认为，当前形势总体向好。"
                   "多项指标显示，行业发展态势良好。"
                   "预计未来将保持稳定增长态势。"),
        QT_TR_NOOP("此次成果的取得来之不易，凝聚了众多人员的努力。"
                   "相关负责人表示，将继续推进相关工作。"
                   "社会各界对此给予了积极评价。"),
        QT_TR_NOOP("数据显示，相关领域发展迅速。"
                   "市场研究机构预测，未来潜力巨大。"
                   "投资者和从业者对前景充满信心。")
    };

    m_sources = {
        QT_TR_NOOP("新华社"),
        QT_TR_NOOP("人民日报"),
        QT_TR_NOOP("央视新闻"),
        QT_TR_NOOP("科技日报"),
        QT_TR_NOOP("经济日报"),
        QT_TR_NOOP("环球时报"),
        QT_TR_NOOP("中国新闻网"),
        QT_TR_NOOP("光明日报")
    };
}

void NewsService::fetchLatestNews()
{
    // 模拟网络延迟，异步返回结果
    QTimer::singleShot(100, [this]() {
        // 生成1-3条模拟新闻
        int count = QRandomGenerator::global()->bounded(1, 4);
        QList<NewsItem*> newsList = generateMockNews(count);
        emit newsFetched(newsList, true);
    });
}

void NewsService::fetchNewsSince(const QDateTime &sinceTime)
{
    Q_UNUSED(sinceTime)
    // 简化实现，直接获取最新新闻
    fetchLatestNews();
}

QList<NewsItem*> NewsService::generateMockNews(int count)
{
    QList<NewsItem*> newsList;
    QRandomGenerator *rng = QRandomGenerator::global();

    for (int i = 0; i < count; ++i) {
        QString id = QUuid::createUuid().toString(QUuid::WithoutBraces);
        
        // 随机选择标题模板并添加唯一编号
        QString title = m_titleTemplates[rng->bounded(m_titleTemplates.size())];
        title = QString("[%1] %2").arg(++m_newsCounter).arg(title);
        
        // 随机选择内容模板
        QString content = m_contentTemplates[rng->bounded(m_contentTemplates.size())];
        
        // 随机选择来源
        QString source = m_sources[rng->bounded(m_sources.size())];
        
        // 生成随机时间（最近24小时内）
        qint64 randomSeconds = rng->bounded(86400); // 24小时内的秒数
        QDateTime publishTime = QDateTime::currentDateTime().addSecs(-randomSeconds);

        NewsItem *news = new NewsItem(id, title, content, source, publishTime);
        newsList.append(news);
    }

    return newsList;
}

QString NewsService::generateMockTitle()
{
    return m_titleTemplates[QRandomGenerator::global()->bounded(m_titleTemplates.size())];
}

QString NewsService::generateMockContent()
{
    return m_contentTemplates[QRandomGenerator::global()->bounded(m_contentTemplates.size())];
}

QString NewsService::generateMockSource()
{
    return m_sources[QRandomGenerator::global()->bounded(m_sources.size())];
}
