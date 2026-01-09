#pragma once


#include <string>
#include <vector>
#include <thread>
#include <iostream>
#include <map>

#include "../struct.h"


struct ParamTS
{
	char symbol[8];
	int64_t deltimout;
};


class CTSManager
{
public:
	CTSManager();
	virtual ~CTSManager();

private:
	std::map<kmax::order_id_t, CThostFtdcOrderField> m_mapOrder;
	std::map<char*, ParamTS> m_mapParam;

private:
	void on_tm(const CTimerData* tm);
	void on_md(const CHSNsqSecuDepthMarketDataField* md);
	void on_td(const kmax::TradeReport* trade);
	void on_od(const kmax::OrderReport* order);

private:
    void thread_fun();

public:
	int init();
	void run();
};