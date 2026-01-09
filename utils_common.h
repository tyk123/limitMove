#pragma once

#include <stdlib.h>
#include <time.h>
#include <string>
#include <cstdint>
#include <chrono>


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

inline static std::string get_time_hhmmss()
{
    time_t time_now = time(nullptr);
    tm* pTmp = localtime(&time_now);
    char timestr[10];
    sprintf(timestr, "%02d%02d%02d",
            pTmp->tm_hour,    // Hour (0-23)
            pTmp->tm_min,     // Minute (0-59)
            pTmp->tm_sec);    // Second (0-60, 60 is for leap seconds)
    return timestr;
}

inline static int calculateBuyQuantity(const char* symbol,const double buy_amount, const double stock_price)
 {
	int kHandSize = 100;
	if ( symbol[0] == '6' && symbol[1] == '8' )
    	const int kHandSize = 200;

    int max_hands = static_cast<int>(std::floor(buy_amount / (stock_price * kHandSize)));
    const int quantity = max_hands * kHandSize;
    return quantity;
}



inline static int64_t getCurrentTimeMs( )
{
    auto now = std::chrono::high_resolution_clock::now();
    auto duration = now.time_since_epoch();
    return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
}
