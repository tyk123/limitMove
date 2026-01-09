#pragma once
#include <string>
#include <map>
#include "HSNsqStruct.h"
#include "struct.h"
#include <QString>
#include <QMap>
#include "configmodel.h"

// 全局数据结构声明
extern std::map<std::string, CHSNsqSecuInstrumentStaticInfoField> g_instrumentMap;
extern std::map<std::string, CHSNsqSecuDepthMarketDataField> g_marketDataMap;
extern std::map<std::string, CTSConfig> g_configMap;

// 行情数据更新回调函数类型定义
typedef void (*MarketDataUpdatedCallback)(const char *code, double change);

// 订单数据更新回调函数类型定义
typedef void (*OrderUpdatedCallback)(const char *orderTime, const char *symbol, const char *side,
                                   double price, int orderQty, int cumQty, int leavesQty,
                                   const char *orderStatus, int64_t clientOrderId, int64_t orderId);

// 成交数据更新回调函数类型定义
typedef void (*TradeUpdatedCallback)(const char *tradeTime, const char *symbol, const char *side,
                                    double lastPx, int lastQty, int cumQty, double tradeAmt);

// 持仓数据更新回调函数类型定义
typedef void (*PositionUpdatedCallback)(const char *symbol, const char *securityAccount,
                                    int availableQty, int lastestQty, int frozenQty,
                                    double costPrice, double profitAndLoss, double marketValue);

// 资金数据更新回调函数类型定义
typedef void (*AccountCashUpdatedCallback)(int requestId, int account, double currentBalance,
                                          double availableBalance, double withdrawableBalance);

// 资金信息数据更新回调函数类型定义
typedef void (*BalanceUpdatedCallback)(int account, double initialBalance, double availableBalance,
                                     double hKAvailableBalance, double marketValue, double totalAsset,
                                     double cashAsset, double withdrawableBalance, double margin,
                                     double availableMargin, double usedMarginByCombStrategy,
                                     double normalBorrowingCash, double specialBorrowingCash);

// 操作函数声明
void AddInstrumentData(const std::string& code, const CHSNsqSecuInstrumentStaticInfoField& data);
CHSNsqSecuInstrumentStaticInfoField* GetInstrumentData(const std::string& code);
void ClearInstrumentData();

void AddMarketData(const std::string& code, const CHSNsqSecuDepthMarketDataField& data);
CHSNsqSecuDepthMarketDataField* GetMarketData(const std::string& code);
void ClearMarketData();

// 注册行情数据更新回调函数
void RegisterMarketDataUpdatedCallback(MarketDataUpdatedCallback callback);

// 注册订单数据更新回调函数
void RegisterOrderUpdatedCallback(OrderUpdatedCallback callback);

// 注册成交数据更新回调函数
void RegisterTradeUpdatedCallback(TradeUpdatedCallback callback);

// 注册持仓数据更新回调函数
void RegisterPositionUpdatedCallback(PositionUpdatedCallback callback);

// 注册资金数据更新回调函数
void RegisterAccountCashUpdatedCallback(AccountCashUpdatedCallback callback);

// 注册资金信息数据更新回调函数
void RegisterBalanceUpdatedCallback(BalanceUpdatedCallback callback);

// 配置数据转换函数
CTSConfig ConfigModelToCTSConfig(const ConfigModel* model);
void ConvertQMapToStdMap(const QMap<QString, ConfigModel*>& qtMap, std::map<std::string, CTSConfig>& stdMap);
CTSConfig* GetConfigData(const std::string& code);
