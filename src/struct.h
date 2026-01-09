#pragma once




#include "HSNsqStruct.h"
#include "kmax_api.h"



struct CTimerData
{
	int64_t Time;
};

struct CThostFtdcOrderField
{
	int64_t _time;
	kmax::OrderReport _order;
};

