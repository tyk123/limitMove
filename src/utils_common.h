#pragma once

#include <stdlib.h>
#include <time.h>

#include <string>


/**
* @brief 获取当前日期字符串，格式为yyyyMMdd
*/
inline static std::string get_date()
{
	time_t time_now = time(nullptr);
	tm* pTmp = localtime(&time_now);
	char timestr[22];
	sprintf(timestr, "%04d%02d%02d", pTmp->tm_year + 1900, pTmp->tm_mon + 1, pTmp->tm_mday);
	return timestr;
}



