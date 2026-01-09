

#include "ts.h"
#include "../md/md.h"
#include "../td/td.h"
#include "../queue.h"
#include "../util_log.h"




int init_ts()
{
    CTSManager* pTSManager = new CTSManager();
    pTSManager->run();

    return 0;
}





CTSManager::CTSManager()
{

}

CTSManager::~CTSManager()
{

}

void CTSManager::on_tm(const CTimerData* tm)
{
    //FMTLOG(fmtlog::INF, "{} {}", __FUNCTION__, tm->Time);

    for (auto& [key, value] : this->m_mapOrder) {
        if (tm->Time > value._time + 500)
        {
            const kmax::order_id_t origClientOrderId  = value._order.clientOrderId;
            const kmax::order_id_t origOrderId = value._order.orderId;
            const bool bf = value._order.orderStatus == kmax::FILLED || value._order.orderStatus == kmax::CANCELED || value._order.orderStatus == kmax::PENDING_CANCEL || value._order.orderStatus == kmax::REJECTED;
            if (origClientOrderId > 0 && origOrderId > 0 && false == bf )
            {                
                if (0 == DeleteOrder(origClientOrderId, origOrderId))
                {
                    value._order.orderStatus = kmax::PENDING_CANCEL;
                }
            }
            
        }
    }
    
}

void CTSManager::on_md(const CHSNsqSecuDepthMarketDataField* md)
{
    FMTLOG(fmtlog::INF, "[OnRtnSecuDepthMarketData]: ExchangeID {}, InstrumentID {}, TradeDate {}, UpdateTime {}", __FUNCTION__, md->ExchangeID, md->InstrumentID, md->TradeDate, md->UpdateTime);

    char* symbol = (char*)md->InstrumentID;
    auto iter = this->m_mapParam.find(symbol);
    if (iter != this->m_mapParam.end())
    {
        // 
        bool bflag = false;
        if (md->LastPrice >= md->UpperLimitPrice)
        {
            bflag = true;
        }
        
        if (bflag)
        {
            const char* symbol = iter->second.symbol;
            const double price = md->LastPrice;
            const int volume = 1800;
            kmax::order_id_t orderRef;
            const int rc = Buy(symbol, price, volume, &orderRef);
            FMTLOG(fmtlog::INF, "{} Buy: {} {} {} {} {}", __FUNCTION__, symbol, price, volume, rc, orderRef);

            CThostFtdcOrderField order;
            order._time = 0;
            order._order.clientOrderId = orderRef;
            order._order.orderId = 0;
            this->m_mapOrder.insert(std::make_pair(orderRef, order));
        }
    }
}

void CTSManager::on_td(const kmax::TradeReport* trade)
{
    FMTLOG(fmtlog::INF, "{} {}", __FUNCTION__, trade->tostring());
}

void CTSManager::on_od(const kmax::OrderReport* order)
{
    auto iter = this->m_mapOrder.find(order->clientOrderId);
    if (iter != this->m_mapOrder.end())
    {
        memcpy(&iter->second._order, order, sizeof(kmax::OrderReport));
    }

    FMTLOG(fmtlog::INF, "{} {}", __FUNCTION__, order->tostring());
}

void CTSManager::thread_fun( ) 
{
    while (true)
    {
        UnifiedData ud = queue_pop();
        switch (ud.type)
        {
        case DataType::T_TIME:
        {
            const CTimerData* tm = &ud.data.tm;
            this->on_tm(tm);
            break;
        }
        case DataType::T_MD:
        {
            const CHSNsqSecuDepthMarketDataField* md = &ud.data.md;
            this->on_md( md );
            break;
        }
        case DataType::T_TRADE:
        {
            const kmax::TradeReport* trade = &ud.data.trade;
            this->on_td(trade);
            break;
        }
        case DataType::T_ORDER:
        {
            const kmax::OrderReport* order = &ud.data.order;
            this->on_od(order);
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

int CTSManager::init()
{
    ParamTS param;
    strcpy(param.symbol, "600880");
    param.deltimout = 1000 * 3;
    this->m_mapParam.insert(std::make_pair(param.symbol, param));

    strcpy(param.symbol, "600018");
    param.deltimout = 1000 * 5;
    this->m_mapParam.insert(std::make_pair(param.symbol, param));


    SubscribMarketData("600880");
    SubscribMarketData("600018");

    return 0;
}

void CTSManager::run()
{
    this->init();
    std::thread t(&CTSManager::thread_fun, this);
    t.join();
}










