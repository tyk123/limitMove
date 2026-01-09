#include "BestQuoteTracker.h"
#include <iomanip>

// =============================================================
// BestQuoteTracker 实现
// =============================================================

BestQuoteTracker::BestQuoteTracker(const std::string& symbol) 
    : m_symbol(symbol)
{
}

BestQuoteTracker::~BestQuoteTracker()
{
    ClearDay();
}

void BestQuoteTracker::Init()
{
    ClearDay();
}

void BestQuoteTracker::ClearDay()
{
    // 写锁：独占访问，清空数据
    std::unique_lock<std::shared_mutex> lock(m_rwLock);
    m_bids.clear();
    m_asks.clear();
    m_orderIndex.clear();
    m_stats.Reset(); // 重置统计
}

void BestQuoteTracker::OnOrder(const COrderEx* pOrder)
{
    // 1. 基础校验
    if (!pOrder) return;
    if (pOrder->cOrderKind != SECURITY_ORDTYPE_FIXPX) return;

    // [计时开始]
    auto start_time = std::chrono::high_resolution_clock::now();

    // 写锁：保护 Map 和 Index 的写入
    std::unique_lock<std::shared_mutex> lock(m_rwLock);

    try {
        uint64_t recNo = pOrder->unRecNo;
        uint64_t price = pOrder->unOrderPrice;
        uint64_t vol   = pOrder->unOrderVolumn;
        char     side  = pOrder->cFunctionCode;

        // 更新索引
        m_orderIndex[recNo] = { price, side };

        // 更新价格树
        if (side == SECURITY_SIDE_BUY) {
            m_bids[price] += vol;
        } 
        else if (side == SECURITY_SIDE_SEL) {
            m_asks[price] += vol;
        }

        // [统计更新]
        m_stats.orderCount++;
    }
    catch (const std::exception& e) {
        // 异常捕获，防止单笔坏数据导致崩溃
        std::cerr << "[Error] OnOrder failed for " << m_symbol << ": " << e.what() << std::endl;
    }

    // [计时结束]
    auto end_time = std::chrono::high_resolution_clock::now();
    uint64_t duration_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count();
    
    // 依然在锁内，安全更新统计
    m_stats.totalLatencyNs += duration_ns;
    m_stats.lastLatencyNs = duration_ns;
    if (duration_ns > m_stats.maxLatencyNs) {
        m_stats.maxLatencyNs = duration_ns;
    }
}

void BestQuoteTracker::OnTransaction(const CTransaction* pTrans)
{
    if (!pTrans) return;

    // [计时开始]
    auto start_time = std::chrono::high_resolution_clock::now();

    // 写锁
    std::unique_lock<std::shared_mutex> lock(m_rwLock);

    try {
        if (pTrans->unBuyOrderRecNo > 0) {
            ReduceVolume(pTrans->unBuyOrderRecNo, pTrans->unTradeVolumn);
        }
        if (pTrans->unSellOrderRecNo > 0) {
            ReduceVolume(pTrans->unSellOrderRecNo, pTrans->unTradeVolumn);
        }
        // [统计更新]
        m_stats.transCount++;
    }
    catch (const std::exception& e) {
        std::cerr << "[Error] OnTransaction failed for " << m_symbol << ": " << e.what() << std::endl;
    }

    // [计时结束]
    auto end_time = std::chrono::high_resolution_clock::now();
    uint64_t duration_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count();

    m_stats.totalLatencyNs += duration_ns;
    m_stats.lastLatencyNs = duration_ns;
    if (duration_ns > m_stats.maxLatencyNs) {
        m_stats.maxLatencyNs = duration_ns;
    }
}

// 内部私有函数，假设外部已加锁，无需再次加锁
void BestQuoteTracker::ReduceVolume(uint64_t orderID, uint64_t vol)
{
    auto itIdx = m_orderIndex.find(orderID);
    if (itIdx == m_orderIndex.end()) return;

    uint64_t price = itIdx->second.price;
    char     side  = itIdx->second.side;

    if (side == SECURITY_SIDE_BUY) {
        auto it = m_bids.find(price);
        if (it != m_bids.end()) {
            if (it->second > vol) it->second -= vol;
            else m_bids.erase(it);
        }
    }
    else if (side == SECURITY_SIDE_SEL) {
        auto it = m_asks.find(price);
        if (it != m_asks.end()) {
            if (it->second > vol) it->second -= vol;
            else m_asks.erase(it);
        }
    }
    // 注意：这里不删除 m_orderIndex，防止异常情况，也可以避免重哈希开销
}

bool BestQuoteTracker::GetLevelOne(LevelOneTick& outTick) const
{
    // 读锁：允许多个策略线程同时获取快照，但不允许写入
    std::shared_lock<std::shared_mutex> lock(m_rwLock);

    try {
        bool hasBid = !m_bids.empty();
        bool hasAsk = !m_asks.empty();

        outTick.bidPrice = hasBid ? m_bids.begin()->first : 0;
        outTick.bidVol   = hasBid ? m_bids.begin()->second : 0;

        outTick.askPrice = hasAsk ? m_asks.begin()->first : 0;
        outTick.askVol   = hasAsk ? m_asks.begin()->second : 0;

        return hasBid || hasAsk;
    }
    catch (...) {
        return false;
    }
}

TrackerStats BestQuoteTracker::GetStats() const
{
    std::shared_lock<std::shared_mutex> lock(m_rwLock); // 读锁保护
    return m_stats; // 返回拷贝
}
// =============================================================
// QuoteManager 实现
// =============================================================

QuoteManager::QuoteManager() {
    // 预留桶大小，减少 rehash
    m_tickers.reserve(100);
}

QuoteManager::~QuoteManager() {}

void QuoteManager::RegisterTicker(const std::string& symbol)
{
    std::unique_lock<std::shared_mutex> lock(m_mapLock);
    if (m_tickers.find(symbol) == m_tickers.end()) {
        m_tickers[symbol] = std::make_shared<BestQuoteTracker>(symbol);
    }
}

std::shared_ptr<BestQuoteTracker> QuoteManager::GetTracker(const std::string& symbol)
{
    // 大部分时间是读操作（查找），用读锁
    std::shared_lock<std::shared_mutex> lock(m_mapLock);
    auto it = m_tickers.find(symbol);
    if (it != m_tickers.end()) {
        return it->second;
    }
    return nullptr;
}

void QuoteManager::OnOrder(const std::string& symbol, const COrderEx* pOrder)
{
    auto tracker = GetTracker(symbol);
    if (tracker) {
        // 委托给具体的 Tracker，它内部有自己的锁
        tracker->OnOrder(pOrder);
    } else {
        // 可选：自动注册或报错
        // RegisterTicker(symbol); 
        // GetTracker(symbol)->OnOrder(pOrder);
    }
}

void QuoteManager::OnTransaction(const std::string& symbol, const CTransaction* pTrans)
{
    auto tracker = GetTracker(symbol);
    if (tracker) tracker->OnTransaction(pTrans);
}

bool QuoteManager::GetSnapshot(const std::string& symbol, LevelOneTick& outTick)
{
    auto tracker = GetTracker(symbol);
    if (tracker) return tracker->GetLevelOne(outTick);
    return false;
}

//  打印性能报告
void QuoteManager::PrintPerfReport()
{
    std::shared_lock<std::shared_mutex> lock(m_mapLock);
    
    std::cout << "\n================ PERF REPORT ================\n";
    std::cout << std::left << std::setw(10) << "Symbol" 
              << std::setw(10) << "Orders" 
              << std::setw(10) << "Trans" 
              << std::setw(8) << "Errors"
              << std::setw(12) << "Avg(ns)"
              << std::setw(12) << "Max(ns)" << std::endl;
              
    for (const auto& pair : m_tickers) {
        TrackerStats stats = pair.second->GetStats();
        
        // 简单着色: 有错误或高延迟标红 (这里仅演示逻辑)
        bool isSlow = stats.GetAvgLatencyNs() > 5000; // 假设阈值 5us
        
        std::cout << std::left << std::setw(10) << pair.first
                  << std::setw(10) << stats.orderCount
                  << std::setw(10) << stats.transCount
                  << std::setw(8)  << stats.errorCount
                  << std::fixed << std::setprecision(1) << std::setw(12) << stats.GetAvgLatencyNs()
                  << std::setw(12) << stats.maxLatencyNs
                  << (isSlow ? " [SLOW]" : "") 
                  << (stats.errorCount > 0 ? " [ERR]" : "")
                  << std::endl;
    }
    std::cout << "=============================================\n";
}