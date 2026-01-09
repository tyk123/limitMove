#pragma once



#include "struct.h"




enum DataType
{
	T_TIME = 1,
	T_MD = 2,
	T_TRADE = 3,
	T_ORDER = 4,
	T_TSACTIONDATA = 5
};

struct UnifiedData
{
	DataType type;
	union {
		CTimerData tm;
		CHSNsqSecuDepthMarketDataField md;
		kmax::TradeReport trade;
		kmax::OrderReport order;
		CTSActionData action;
	}data;
};

void queue_push(const CTimerData* data);
void queue_push(const CHSNsqSecuDepthMarketDataField* data);
void queue_push(const kmax::TradeReport* data);
void queue_push(const kmax::OrderReport* data);
void queue_push(const CTSActionData* data);


UnifiedData queue_pop();





