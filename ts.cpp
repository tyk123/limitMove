

#include "ts.h"
#include "md.h"
#include "td.h"
#include "queue.h"
#include "util_log.h"
#include "utils_tostring.h"
#include "utils_common.h"
#include "data.h"
#include <sstream>



int init_ts()
{
    CTSManager *pTSManager = new CTSManager();
    pTSManager->run();

    return 0;
}

// 静态实例变量初始化
CTSManager *CTSManager::m_instance = nullptr;

CTSManager::CTSManager()
{
    m_instance = this;
}

CTSManager::~CTSManager()
{
    m_instance = nullptr;
}

// 单例访问方法实现
CTSManager *CTSManager::instance()
{
    return m_instance;
}

void CTSManager::on_tm(const CTimerData *tm)
{
    for ( auto iter = this->m_mapOrder.begin(); iter != this->m_mapOrder.end( ); iter++ )
    {
        const kmax::order_id_t orderRef = iter->first;
        const size_t _time = iter->second._time;
        const kmax::OrderReport* _order = &iter->second._order;
        const char* symbol = _order->symbol;
        const kmax::order_id_t origOrderId = _order->orderId;
        auto itcfg = this->m_mapConfig.find(symbol);
        if ( itcfg != this->m_mapConfig.end( ) )
        {
            const CTSConfig& config = itcfg->second;
            if ( _time > config.m_delayTime)
            {
                FMTLOG(fmtlog::INF, "{} {} {} 开始 撤单逻辑", __FUNCTION__, tm->Time, orderRef);
                // 检查订单是否已经完成或处于撤销状态
                bool isCompleted = (_order->orderStatus == kmax::FILLED ||
                                    _order->orderStatus == kmax::CANCELED ||
                                    _order->orderStatus == kmax::PENDING_CANCEL ||
                                    _order->orderStatus == kmax::REJECTED);
                
                if (isCompleted)
                {
                    FMTLOG(fmtlog::INF, "订单已完成或者在途撤单中 {} {}", orderRef, symbol );
                    continue;
                }

                if (config.m_condition1)
                {
                    //config.m_pSlidingWindowCalculator.process_new_data(tm->Time, 0);

                    const bool bNeedCancel = false;     // todo 需要写个单独的判断

                    // 撤单 
                    if ( bNeedCancel )
                    {
                        const int rc = DeleteOrder(orderRef, origOrderId);
                        if( rc == 0 )
                        {
                            iter->second._order.orderStatus = kmax::PENDING_CANCEL;
                            FMTLOG(fmtlog::INF, "condition1 撤单成功 {} {} {} {}", orderRef, origOrderId, symbol, rc);
                        }
                        else
                        {
                            FMTLOG(fmtlog::ERR, "condition1 撤单失败 {} {} {} {}", orderRef, origOrderId, symbol, rc);
                        }
                    }
                }

                if (config.m_condition2)
                {
                    const bool bNeedCancel = false;     // todo 需要写个单独的判断

                    // 撤单 
                    if (bNeedCancel)
                    {
                        const int rc = DeleteOrder(orderRef, origOrderId);
                        if( rc == 0 )
                        {
                            iter->second._order.orderStatus = kmax::PENDING_CANCEL;
                            FMTLOG(fmtlog::INF, "condition2 撤单成功 {} {} {} {}", orderRef, origOrderId, symbol, rc);
                        }
                        else
                        {
                            FMTLOG(fmtlog::ERR, "condition2 撤单失败 {} {} {} {}", orderRef, origOrderId, symbol, rc);
                        }
                    }
                }
            }
        }
    }
}

void CTSManager::on_md(const CHSNsqSecuDepthMarketDataField *md)
{
    FMTLOG(fmtlog::INF, "{}: ExchangeID {}, InstrumentID {}, TradeDate {}, UpdateTime {}, LastPrice {}, UpperLimitPrice {}", __FUNCTION__, md->ExchangeID, md->InstrumentID, md->TradeDate, md->UpdateTime, md->LastPrice, md->UpperLimitPrice);
    
    auto iter = this->m_mapConfig.find(md->InstrumentID);
    if (iter != this->m_mapConfig.end())
    {
        const CTSConfig &config = iter->second;
        FMTLOG(fmtlog::INF, "{} {}", __FUNCTION__, to_string(&config));

        if ( config.m_status == 123456 ) 
        {
           // 1. 排版策略
            if (config.m_boardStrategy)
            {
                this->doboardStrategy(config, md);
            }

            // 2. 扫版策略
            if (config.m_sweepStrategy)
            {
                this->dosweepStrategy(config, md);
            }
        }
        else
        {
            // todo 
        }
        
    }
}

void CTSManager::on_td(const kmax::TradeReport *trade)
{
    FMTLOG(fmtlog::INF, "[成交回报] 订单号: {} 股票: {} 价格: {} 数量: {} 成交时间: {}",
           trade->clientOrderId, trade->symbol, trade->lastPx, trade->lastQty, trade->tradeTime);

}

void CTSManager::on_od(const kmax::OrderReport *order)
{
    auto iter = this->m_mapOrder.find(order->clientOrderId);
    if (iter != this->m_mapOrder.end())
    {
        memcpy(&iter->second._order, order, sizeof(kmax::OrderReport));
    }
}

void CTSManager::doboardStrategy(const CTSConfig &config, const CHSNsqSecuDepthMarketDataField *md)
{
    // 当股票已经涨停，且封单金额大于等于配置值时买入

    const std::string symbol = config.m_stockCode;
    double buy1Price = md->BidPrice[0];  
    int buy1Volume = md->BidVolume[0];  
    double sell1Price = md->AskPrice[0];

    // 计算封单金额（万元）
    double orderBookValue = (buy1Price * buy1Volume) / 10000.0;
    ///m_mapLatestOrderBookValue[symbol] = orderBookValue;

    FMTLOG(fmtlog::INF, "[盘口数据] 股票: {} 买一价: {} 买一量: {} 卖一价: {} 封单金额: {:.2f}万元 涨停价: {}", symbol, buy1Price, buy1Volume, sell1Price, orderBookValue, md->UpperLimitPrice);

    // 检查是否已经涨停
    bool isLimitUp = (md->LastPrice >= md->UpperLimitPrice);
    if (isLimitUp)
    {
        // 检查封单金额是否满足条件
        // if (orderBookValue >= config.m_boardMinVolume)
        if (orderBookValue >= config.m_boardAmount)
        {
            // 检查买入次数限制
            if (m_mapBuyCount[symbol] >= config.m_maxTimes)
            {
                FMTLOG(fmtlog::INF, "{} 股票 {} 已达到最大买入次数限制: {}次", __FUNCTION__, symbol, config.m_maxTimes);
                return;
            }

            // 已经买入金额
            const double buyedAmount = this->m_mapBuyAmount[symbol];
            // 计算本次买入金额
            const double buyAmount = config.m_maxAmount - buyedAmount;

            // 检查累计买入金额限制
            if (buyAmount <  0)
            {
                FMTLOG(fmtlog::INF, "{} 股票 {} 已达到最大买入金额限制: {}元", __FUNCTION__, symbol, config.m_maxAmount);
                return;
            }

            const double price = md->LastPrice;
            const int volume = calculateBuyQuantity(symbol.c_str(), buyAmount, price);
            kmax::order_id_t orderRef;
            const int rc = Buy(symbol.c_str(), price, volume, &orderRef);
            if (rc == 0)
            {
                FMTLOG(fmtlog::INF, "[排版买入] 股票: {} 价格: {} 数量: {} 订单号: {} 封单金额: {:.2f}万元", price, volume, orderRef, orderBookValue);

                // 更新买入统计
                m_mapBuyCount[symbol]++;
                ///m_mapBuyAmount[symbol] += buyAmount;

                // 记录订单
                CThostFtdcOrderField order;
                order._time = getCurrentTimeMs();
                order._order.clientOrderId = orderRef;
                order._order.orderId = 0;
                this->m_mapOrder.insert(std::make_pair(orderRef, order));

                // 记录下单时封单金额
                ///m_mapOrderBookValueAtOrder[symbol] = orderBookValue;
                ///m_mapOrderTime[orderRef] = md->UpdateTime;
            }
            else
            {
                FMTLOG(fmtlog::ERR, "[排版买入失败] 股票: {} 价格: {} 数量: {} 错误码: {}", symbol, price, volume, rc);
            }
        }
        else
        {
            FMTLOG(fmtlog::INF, "[排版条件不满足] 股票: {} 封单金额: {:.2f}万元 小于最小要求: {:.2f}万元", symbol, orderBookValue, config.m_boardAmount);
        }
    }
}

void CTSManager::dosweepStrategy(const CTSConfig &config, const CHSNsqSecuDepthMarketDataField *md)
{    
    // 卖一价格涨停 且卖一金额小于等于【】万元 
    const std::string symbol = config.m_stockCode;
    const double sell1Price = md->AskPrice[0];
    const int sell1Volume = md->AskVolume[0];  

    // 检查卖一价格是否为涨停价
    const bool sell1IsLimitUp = (sell1Price >= md->UpperLimitPrice);
    const double sell1Amount = sell1Price * sell1Volume;
    const bool sellCondition = sell1Amount > config.m_sweepAmount;

    if (sell1IsLimitUp && sellCondition)
    {
        // 检查买入次数限制
        if (m_mapBuyCount[symbol] >= config.m_maxTimes)
        {
            FMTLOG(fmtlog::INF, "{} 股票 {} 已达到最大买入次数限制: {}次", __FUNCTION__, symbol, config.m_maxTimes);
            return;
        }

        // 已经买入金额
        const double buyedAmount = this->m_mapBuyAmount[symbol];
        // 计算本次买入金额
        const double buyAmount = config.m_maxAmount - buyedAmount;

        // 检查累计买入金额限制
        if (buyAmount <  0)
        {
            FMTLOG(fmtlog::INF, "{} 股票 {} 已达到最大买入金额限制: {}元", __FUNCTION__, symbol, config.m_maxAmount);
            return;
        }

        // 执行扫版买入操作
        const double price = md->LastPrice;
        const int volume = calculateBuyQuantity(symbol.c_str(), buyAmount, price);
        kmax::order_id_t orderRef;
        const int rc = Buy(symbol.c_str(), price, volume, &orderRef);

        if (rc == 0)
        {
            FMTLOG(fmtlog::INF, "[扫版买入] 股票: {} 价格: {} 数量: {} 订单号: {} ", symbol, price, volume, orderRef);

            // 更新买入统计
            m_mapBuyCount[symbol]++;
            ///m_mapBuyAmount[symbol] += buyAmount;

            // 记录订单
            CThostFtdcOrderField order;
            order._time = getCurrentTimeMs();
            order._order.clientOrderId = orderRef;
            order._order.orderId = 0;
            this->m_mapOrder.insert(std::make_pair(orderRef, order));

            // 记录下单时封单金额
            ///m_mapOrderBookValueAtOrder[symbol] = orderBookValue;
            ///m_mapOrderTime[orderRef] = md->UpdateTime;
        }
        else
        {
            FMTLOG(fmtlog::ERR, "[扫版买入失败] 股票: {} 价格: {} 数量: {} 错误码: {}", symbol, price, volume, rc);
        }
    }

    
}

void CTSManager::on_tsaction(const CTSActionData* action)
{
    FMTLOG(fmtlog::INF, "{} {}", __FUNCTION__, to_string(action));

    auto iter = this->m_mapConfig.find(action->symbol);
    if (iter != this->m_mapConfig.end())
    {
        if (strcmp(action->action, "start") == 0)
        {
            iter->second.m_status = 123456;
        }
        else if (strcmp(action->action, "stop") == 0)
        {
            iter->second.m_status = 0;
        }
    }
}

void CTSManager::thread_fun()
{
    while (true)
    {
        UnifiedData ud = queue_pop();
        switch (ud.type)
        {
        case DataType::T_TIME:
        {
            const CTimerData *tm = &ud.data.tm;
            this->on_tm(tm);
            break;
        }
        case DataType::T_MD:
        {
            const CHSNsqSecuDepthMarketDataField *md = &ud.data.md;
            this->on_md(md);
            break;
        }
        case DataType::T_TRADE:
        {
            const kmax::TradeReport *trade = &ud.data.trade;
            this->on_td(trade);
            break;
        }
        case DataType::T_ORDER:
        {
            const kmax::OrderReport *order = &ud.data.order;
            this->on_od(order);
            break;
        }
        case DataType::T_TSACTIONDATA:
        {
            const CTSActionData *action = &ud.data.action;
            this->on_tsaction(action);
            break;
        }
        default:
        {
            int type = ud.type;
            FMTLOG(fmtlog::INF, "{} unknow type {}", __FUNCTION__, type);
            break;
        }
        }
    }
}

void CTSManager::updateConfig(const std::string &symbol, const CTSConfig &config)
{
    FMTLOG(fmtlog::INF, "CTSManager::updateConfig called for symbol: {}", symbol);
    FMTLOG(fmtlog::INF, "  股票代码: {}, 股票名称: {}", config.m_stockCode, config.m_stockName);
    FMTLOG(fmtlog::INF, "  最大金额: {}, 最大次数: {}", config.m_maxAmount, config.m_maxTimes);
    FMTLOG(fmtlog::INF, "  排板策略: {}, 排板金额: {}, 排板最小封单: {}",
           config.m_boardStrategy, config.m_boardAmount, config.m_boardMinVolume);
    FMTLOG(fmtlog::INF, "  扫板策略: {}, 扫板金额: {}, 扫板买一价格阈值: {}",
           config.m_sweepStrategy, config.m_sweepAmount, config.m_sweepBuy1Price);
    FMTLOG(fmtlog::INF, "  撤单策略: {}, 撤单金额: {}, 撤单延迟: {}, 撤单超时: {}",
           config.m_cancelStrategy, config.m_cancelAmount, config.m_cancelDelay, config.m_cancelTimeout);
    FMTLOG(fmtlog::INF, "  撤单跌幅阈值: {}, 撤单最小封单: {}",
           config.m_cancelDropPercent, config.m_cancelMinVolume);
    FMTLOG(fmtlog::INF, "  条件1: {}, 条件2: {}, 条件3: {}",
           config.m_condition1, config.m_condition2, config.m_condition3);

    this->m_mapConfig[symbol] = config;
    if (this->m_mapBuyCount.find(symbol) == this->m_mapBuyCount.end())
    {
        this->m_mapBuyCount[symbol] = 0;
        FMTLOG(fmtlog::INF, "  初始化买入次数: 0");
    }
    if (this->m_mapBuyAmount.find(symbol) == this->m_mapBuyAmount.end())
    {
        this->m_mapBuyAmount[symbol] = 0.0;
        FMTLOG(fmtlog::INF, "  初始化买入金额: 0.0");
    }
    if (this->m_mapLatestOrderBookValue.find(symbol) == this->m_mapLatestOrderBookValue.end())
    {
        this->m_mapLatestOrderBookValue[symbol] = 0.0;
        FMTLOG(fmtlog::INF, "  初始化最新封单金额: 0.0");
    }

    FMTLOG(fmtlog::INF, "  订阅行情数据");
    SubscribMarketData(symbol.c_str());
    FMTLOG(fmtlog::INF, "CTSManager::updateConfig completed for symbol: {}", symbol);
}

void CTSManager::addConfig(const std::string &symbol, const CTSConfig &config)
{
    FMTLOG(fmtlog::INF, "CTSManager::addConfig called for symbol: {}", symbol);
    updateConfig(symbol, config);
    FMTLOG(fmtlog::INF, "CTSManager::addConfig completed for symbol: {}", symbol);
}

void CTSManager::removeConfig(const std::string &symbol)
{
    FMTLOG(fmtlog::INF, "CTSManager::removeConfig called for symbol: {}", symbol);

    this->m_mapConfig.erase(symbol);
    this->m_mapBuyCount.erase(symbol);
    this->m_mapBuyAmount.erase(symbol);
    this->m_mapLatestOrderBookValue.erase(symbol);
    this->m_mapOrderBookValueAtOrder.erase(symbol);

    FMTLOG(fmtlog::INF, "CTSManager::removeConfig completed for symbol: {}", symbol);
}

bool CTSManager::hasConfig(const std::string &symbol) const
{
    bool hasConfig = this->m_mapConfig.find(symbol) != this->m_mapConfig.end();
    FMTLOG(fmtlog::INF, "CTSManager::hasConfig called for symbol: {}, result: {}", symbol, hasConfig);
    return hasConfig;
}

const CTSConfig *CTSManager::getConfig(const std::string &symbol) const
{
    FMTLOG(fmtlog::INF, "CTSManager::getConfig called for symbol: {}", symbol);

    auto iter = this->m_mapConfig.find(symbol);
    if (iter != this->m_mapConfig.end())
    {
        const CTSConfig &config = iter->second;
        FMTLOG(fmtlog::INF, "  找到配置: 股票代码: {}, 股票名称: {}", config.m_stockCode, config.m_stockName);
        return &(iter->second);
    }

    FMTLOG(fmtlog::INF, "  未找到配置");
    return nullptr;
}

int CTSManager::init()
{
    // 初始化函数，不再固定初始化特定股票配置
    // 配置将通过CUIClient::init()动态加载

    FMTLOG(fmtlog::INF, "CTSManager::init() called, waiting for dynamic config loading...");

    return 0;
}

void CTSManager::run()
{
    this->init();
    std::thread t(&CTSManager::thread_fun, this);
    t.join();
}
