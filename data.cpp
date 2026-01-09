#include "data.h"
#include <string>
#include <map>
#include <cstring>  // 用于memset函数
#include "HSNsqStruct.h"
#include "struct.h"
#include <QString>
#include <QMap>
#include "configmodel.h"

// 全局数据结构定义
std::map<std::string, CHSNsqSecuInstrumentStaticInfoField> g_instrumentMap;
std::map<std::string, CHSNsqSecuDepthMarketDataField> g_marketDataMap;
std::map<std::string, CTSConfig> g_configMap;

// 行情数据更新回调函数指针
static MarketDataUpdatedCallback g_marketDataUpdatedCallback = NULL;

// 订单数据更新回调函数指针
OrderUpdatedCallback g_orderUpdatedCallback = NULL;

// 成交数据更新回调函数指针
TradeUpdatedCallback g_tradeUpdatedCallback = NULL;

// 持仓数据更新回调函数指针
PositionUpdatedCallback g_positionUpdatedCallback = NULL;

// 资金数据更新回调函数指针
AccountCashUpdatedCallback g_accountCashUpdatedCallback = NULL;

// 资金信息数据更新回调函数指针
BalanceUpdatedCallback g_balanceUpdatedCallback = NULL;

// 将证券数据添加到全局map
void AddInstrumentData(const std::string& code, const CHSNsqSecuInstrumentStaticInfoField& data)
{
    g_instrumentMap[code] = data;
}

// 根据股票代码获取证券数据
CHSNsqSecuInstrumentStaticInfoField* GetInstrumentData(const std::string& code)
{
    auto it = g_instrumentMap.find(code);
    if (it != g_instrumentMap.end()) {
        return &(it->second);
    }
    return nullptr;
}

// 清空所有证券数据
void ClearInstrumentData()
{
    g_instrumentMap.clear();
}

// 将行情数据添加到全局map
void AddMarketData(const std::string& code, const CHSNsqSecuDepthMarketDataField& data)
{
    g_marketDataMap[code] = data;
    
    // 计算涨跌幅 
    double change = 0.0; 
    if (data.PreClosePrice > 0) { 
        change = data.LastPrice / data.PreClosePrice - 1; 
    } 
    
    // 调用回调函数通知行情数据更新 
    if (g_marketDataUpdatedCallback != NULL) { 
        g_marketDataUpdatedCallback(code.c_str(), change); 
    }
}

// 根据股票代码获取行情数据
CHSNsqSecuDepthMarketDataField* GetMarketData(const std::string& code)
{
    auto it = g_marketDataMap.find(code);
    if (it != g_marketDataMap.end()) {
        return &(it->second);
    }
    return nullptr;
}

// 清空所有行情数据
void ClearMarketData()
{
    g_marketDataMap.clear();
}

// 注册行情数据更新回调函数
void RegisterMarketDataUpdatedCallback(MarketDataUpdatedCallback callback)
{
    g_marketDataUpdatedCallback = callback;
}

// 注册订单数据更新回调函数
void RegisterOrderUpdatedCallback(OrderUpdatedCallback callback)
{
    g_orderUpdatedCallback = callback;
}

// 注册成交数据更新回调函数
void RegisterTradeUpdatedCallback(TradeUpdatedCallback callback)
{
    g_tradeUpdatedCallback = callback;
}

// 注册持仓数据更新回调函数
void RegisterPositionUpdatedCallback(PositionUpdatedCallback callback)
{
    g_positionUpdatedCallback = callback;
}

// 注册资金数据更新回调函数
void RegisterAccountCashUpdatedCallback(AccountCashUpdatedCallback callback)
{
    g_accountCashUpdatedCallback = callback;
}

// 注册资金信息数据更新回调函数
void RegisterBalanceUpdatedCallback(BalanceUpdatedCallback callback)
{
    g_balanceUpdatedCallback = callback;
}

// 将ConfigModel转换为CTSConfig
CTSConfig ConfigModelToCTSConfig(const ConfigModel* model)
{
    CTSConfig config;
    memset(&config, 0, sizeof(config)); // 初始化结构体
    if (model) {
        // QString转char[]
        strncpy(config.m_stockCode, model->stockCode().toUtf8().constData(), sizeof(config.m_stockCode) - 1);
        strncpy(config.m_stockName, model->stockName().toUtf8().constData(), sizeof(config.m_stockName) - 1);
        
        // QString转double
        config.m_maxAmount = model->maxAmount().toDouble();
        config.m_boardAmount = model->boardAmount().toDouble();
        config.m_sweepAmount = model->sweepAmount().toDouble();
        config.m_cancelAmount = model->cancelAmount().toDouble();
        config.m_condition1Percent = model->condition1Percent().toDouble();
        config.m_condition2Amount = model->condition2Amount().toDouble();
        
        // QString转int
        config.m_maxTimes = model->maxTimes().toInt();
        config.m_delayTime = model->delayTime().toInt();
        config.m_condition1Time = model->condition1Time().toInt();
        
        // bool类型直接赋值
        config.m_copyStrategy = model->copyStrategy();
        config.m_boardStrategy = model->boardStrategy();
        config.m_sweepStrategy = model->sweepStrategy();
        config.m_cancelStrategy = model->cancelStrategy();
        config.m_condition1 = model->condition1();
        config.m_condition2 = model->condition2();
        config.m_condition3 = model->condition3();
    }
    return config;
}

// 将QMap<QString, ConfigModel*>转换为std::map<std::string, CTSConfig>
void ConvertQMapToStdMap(const QMap<QString, ConfigModel*>& qtMap, std::map<std::string, CTSConfig>& stdMap)
{
    stdMap.clear();
    for (auto it = qtMap.begin(); it != qtMap.end(); ++it) {
        const QString& key = it.key();
        ConfigModel* model = it.value();
        if (model) {
            std::string code = key.toStdString();
            CTSConfig config = ConfigModelToCTSConfig(model);
            stdMap[code] = config;
        }
    }
}

// 根据股票代码获取CTSConfig数据
CTSConfig* GetConfigData(const std::string& code)
{
    auto it = g_configMap.find(code);
    if (it != g_configMap.end()) {
        return &(it->second);
    }
    return nullptr;
}
