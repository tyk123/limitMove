#pragma once


#include <string>
#include <vector>
#include <thread>
#include <iostream>
#include <map>


#include "struct.h"



class CTSManager
{
public:
	CTSManager();
	virtual ~CTSManager();

	// 获取单例实例
	static CTSManager* instance();

private:
	// 单例实例
	static CTSManager* m_instance;
	
	std::map<kmax::order_id_t, CThostFtdcOrderField> m_mapOrder;
	std::map<std::string, CTSConfig> m_mapConfig;
	std::map<std::string, int> m_mapBuyCount;
	std::map<std::string, double> m_mapBuyAmount;
	std::map<std::string, double> m_mapLatestOrderBookValue; // 最新封单金额（万元）
	std::map<std::string, double> m_mapOrderBookValueAtOrder; // 下单时封单金额（万元）
	std::map<kmax::order_id_t, int64_t> m_mapOrderTime; // 订单下单时间

private:
	void on_tm(const CTimerData* tm);
	void on_md(const CHSNsqSecuDepthMarketDataField* md);
	void on_td(const kmax::TradeReport* trade);
	void on_od(const kmax::OrderReport* order);
	void on_account_cash(const kmax::QueryAccountCashReport* report);
	void on_tsaction(const CTSActionData* action);

	// 排板逻辑
	void doboardStrategy(const CTSConfig& config, const CHSNsqSecuDepthMarketDataField *md);
	// 扫板逻辑
	void dosweepStrategy(const CTSConfig& config, const CHSNsqSecuDepthMarketDataField *md);

private:
    void thread_fun();

public:
	int init();
	void run();
	
	// 配置管理接口
	void updateConfig(const std::string& symbol, const CTSConfig& config);
	void addConfig(const std::string& symbol, const CTSConfig& config);
	void removeConfig(const std::string& symbol);
	bool hasConfig(const std::string& symbol) const;
	const CTSConfig* getConfig(const std::string& symbol) const;
};