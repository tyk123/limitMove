#pragma once






#include <thread>
#include <chrono>
#include <atomic>
#include <functional>
#include <ctime>
#include <iomanip>
#include <sstream>







class PeriodicTimestampTimer {
public:
    // 回调函数类型：接收 int 格式时间戳 (HHMMSSmmm)
    using Callback = std::function<void(int)>;

    explicit PeriodicTimestampTimer(Callback callback, int interval_ms = 50)
        : callback_(std::move(callback))
        , interval_(std::chrono::milliseconds(interval_ms))
        , running_(false)
    {}

    ~PeriodicTimestampTimer() {
        stop();
    }

    void start() {
        if (running_.exchange(true)) return; // 防止重复启动

        worker_ = std::thread([this]() {
            auto next = std::chrono::steady_clock::now();
            while (running_) {
                int timestamp = getCurrentTimestamp();
                callback_(timestamp);

                next += interval_;
                std::this_thread::sleep_until(next);
            }
            });

        worker_.join();
    }

    void stop() {
        running_ = false;
        if (worker_.joinable()) {
            worker_.join();
        }
    }

private:
    // 获取当前系统时间，格式化为 HHMMSSmmm 的 int
    static int getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
        auto time_t = std::chrono::system_clock::to_time_t(now);

        // 使用 localtime（线程不安全但简单）或 localtime_r（POSIX）
        // 为兼容性，这里用标准方式（C++11 没有线程安全的本地时间转换）
        std::tm tm;
#ifdef _WIN32
        localtime_s(&tm, &time_t); // Windows 安全版本
#else
        localtime_r(&time_t, &tm); // POSIX 安全版本
#endif

        int hh = tm.tm_hour;
        int mm = tm.tm_min;
        int ss = tm.tm_sec;
        int millis = static_cast<int>(ms.count());

        return hh * 10000000 + mm * 100000 + ss * 1000 + millis;
    }

    Callback callback_;
    std::chrono::milliseconds interval_;
    std::atomic<bool> running_;
    std::thread worker_;
};

