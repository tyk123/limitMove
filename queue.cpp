


#include "concurrentqueue.h"
#include "blockingconcurrentqueue.h"

#include "queue.h"



moodycamel::BlockingConcurrentQueue<UnifiedData> g_queue;



void queue_push(const CTimerData* data)
{
	UnifiedData ud;
	ud.type = DataType::T_TIME;
	memcpy(&ud.data.tm, data, sizeof(CTimerData));
	g_queue.enqueue(ud);
}

void queue_push(const CHSNsqSecuDepthMarketDataField* data)
{
	UnifiedData ud;
	ud.type = DataType::T_MD;
	memcpy(&ud.data.md, data, sizeof(CHSNsqSecuDepthMarketDataField));
	g_queue.enqueue( ud );
}

void queue_push(const kmax::TradeReport* data)
{
	UnifiedData ud;
	ud.type = DataType::T_TRADE;
	memcpy(&ud.data.trade, data, sizeof(kmax::TradeReport));
	g_queue.enqueue(ud);
}

void queue_push(const kmax::OrderReport* data)
{
	UnifiedData ud;
	ud.type = DataType::T_ORDER;
	memcpy(&ud.data.order, data, sizeof(kmax::OrderReport));
	g_queue.enqueue(ud);
}

void queue_push(const CTSActionData* data)
{
	UnifiedData ud;
	ud.type = DataType::T_TSACTIONDATA;
	memcpy(&ud.data.action, data, sizeof(CTSActionData));
	g_queue.enqueue(ud);
}



UnifiedData queue_pop( )
{
	UnifiedData data;
	g_queue.wait_dequeue(data );

	return data;
}



