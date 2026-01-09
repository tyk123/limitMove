#pragma once

#include <string>
#include <vector>
#include <deque>
#include <utility>
#include <algorithm> 
#include <iomanip>

#include "HSNsqStruct.h"
#include "kmax_api.h"

struct CTimerData
{
	int64_t Time;
};

struct CTSActionData
{
	char symbol[32];
	char action[32];
};

struct CThostFtdcOrderField
{
	int64_t _time;
	kmax::OrderReport _order;
};





// 定义数据点类型
using DataPoint = std::pair<int, double>; // { time_in_seconds, price }

class SlidingWindowCalculator {
private:
    std::deque<DataPoint> window; // 存储时间戳和价格的滑动窗口
    const int window_duration;    // 窗口持续时间

public:
    explicit SlidingWindowCalculator(int duration = 5) : window_duration(duration) {}

    double process_new_data(int current_time, double current_price) {
        // 1. 清理过期数据：移除窗口中时间戳小于 (current_time - window_duration) 的所有数据点
        while (!window.empty() && window.front().first < (current_time - window_duration)) {
            window.pop_front();
        }

        // 2. 将新数据点添加到窗口末尾
        window.emplace_back(current_time, current_price);

        // 3. 计算窗口内的最高价和最低价
        if (window.empty()) {
            // 理论上不应该发生，因为刚添加了一个新点，但以防万一
            return 0.0;
        }

        // 提取窗口内的价格
        std::vector<double> prices_in_window;
        prices_in_window.reserve(window.size()); // 预分配空间，提高效率
        for (const auto& dp : window) {
            prices_in_window.push_back(dp.second);
        }

        double max_price = *std::max_element(prices_in_window.begin(), prices_in_window.end());
        double min_price = *std::min_element(prices_in_window.begin(), prices_in_window.end());

        // 4. 计算价格减少幅度 (Max - Min) / Max * 100%
        double amplitude = 0.0;
        if (max_price != 0) { // 防止除以零
            amplitude = (max_price - min_price) / max_price * 100.0;
        }

        // 5. 返回计算结果
        return amplitude;
    }

    // 辅助函数：获取窗口内数据点数量（可选）
    size_t get_window_size() const {
        return window.size();
    }
};



struct CTSConfig
{
	SlidingWindowCalculator* m_pSlidingWindowCalculator;
	int m_status;			//状态
	char m_stockCode[32];
	char m_stockName[32];
	double m_maxAmount;
	int m_maxTimes;
	bool m_copyStrategy;
	bool m_boardStrategy;
	double m_boardAmount;
	double m_boardMinVolume;	// 排版策略：最小封单金额（万元）
	bool m_sweepStrategy;
	double m_sweepAmount;
	double m_sweepBuy1Price;	// 扫版策略：买一价格阈值
	bool m_cancelStrategy;
	double m_cancelAmount;
	int m_cancelDelay;		// 撤单延迟时间（毫秒）
	int m_cancelTimeout;		// 撤单超时时间（毫秒）
	double m_cancelDropPercent;	// 撤单条件：封单减少百分比
	double m_cancelMinVolume;	// 撤单条件：最小封单金额（万元）
	int m_delayTime;
	bool m_condition1;
	int m_condition1Time;
	double m_condition1Percent;
	bool m_condition2;
	double m_condition2Amount;
	bool m_condition3;
};