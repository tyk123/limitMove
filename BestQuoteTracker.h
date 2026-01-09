#pragma once

#include <map>
#include <unordered_map>
#include <string>
#include <shared_mutex> // C++17 读写锁
#include <mutex>
#include <memory>       // for std::shared_ptr
#include <iostream>
#include <chrono>

// 保持 v3.0-Lite-BBO 的基础结构定义
#ifndef SECURITY_SIDE_BUY
#define SECURITY_SIDE_BUY '1'
#define SECURITY_SIDE_SEL '2'
#endif

#ifndef SECURITY_ORDTYPE_FIXPX
#define SECURITY_ORDTYPE_FIXPX '0'
#endif

/**
 * @brief 逐笔委托扩展结构 (Extended Order Struct)
 * * 这是交易所推送的原始逐笔委托数据。
 * 在内存布局上采用 1 字节对齐 (#pragma pack(1)) 以节省带宽和内存。
 * * 关键用途:
 * 1. 构建盘口: 只有限价单 (Limit Order) 会进入 m_bids/m_asks。
 * 2. 索引维护: unRecNo 是全局唯一的，用于构建 m_orderIndex。
 */
/**
处理流程： 
1. unRecNo (ID)
--> m_orderIndex (Key): 用于 O(1) 查找。
2. unOrderPrice (Price)
--> m_bids / m_asks (Key): 用于红黑树排序。
3. cFunctionCode (Side)
--> m_orderIndex (Value): 记录在索引中，以便成交时知道去买盘还是卖盘扣量。
--> 逻辑判断: 决定插入 m_bids 还是 m_asks。
4. cOrderKind (Type)
--> 过滤器: if (cOrderKind != '0') return;
 */
struct COrderEx {
    /**
     * @brief 委托序列号 / 记录号 (Record Number)
     * * - 类型: uint64_t (8字节)
     * - 含义: 交易所生成的全局唯一编号，通常随时间单调递增。
     * - 作用: 
     * 1. 作为 m_orderIndex 的 Key (Hash Key)。
     * 2. 在处理逐笔成交 (Transaction) 时，通过此 ID 匹配原始挂单。
     * - 注意: 在沪深交易所中，RecNo 是定位订单的唯一凭证。
     */
    uint64_t unRecNo;

    /**
     * @brief 委托价格 (Order Price)
     * * - 类型: uint64_t (8字节)
     * - 含义: 委托的挂单价格。
     * - 精度: 通常为扩大 10000 倍或 1000 倍的整数 (如 10.50元 -> 105000)，避免浮点误差。
     * - 作用: 
     * 1. 作为 m_bids / m_asks 的 Key (Red-Black Tree Key)。
     * 2. 决定了该订单在盘口中的档位排名。
     */
    uint64_t unOrderPrice;

    /**
     * @brief 委托数量 (Order Volume)
     * * - 类型: uint64_t (8字节)
     * - 含义: 该笔委托的原始挂单量 (股/手)。
     * - 作用: 
     * 1. 累加到对应价格档位的 totalVolume 中。
     * 2. 当收到成交回报时，从此数量中扣减，直到为 0 则移除索引。
     */
    uint64_t unOrderVolumn;

    /**
     * @brief 委托方向 / 功能码 (Function Code / Side)
     * * - 类型: char (1字节)
     * - 取值: 
     * - '1' (SECURITY_SIDE_BUY): 买单 -> 进入 m_bids
     * - '2' (SECURITY_SIDE_SEL): 卖单 -> 进入 m_asks
     * - 'G': 借入 (部分融资融券业务，视情况过滤)
     * - 'F': 归还
     */
    char     cFunctionCode;

    /**
     * @brief 委托类型 (Order Kind)
     * * - 类型: char (1字节)
     * - 取值:
     * - '0' (SECURITY_ORDTYPE_FIXPX): 限价委托 (Limit Order) -> **核心处理对象**
     * - '1' (SECURITY_ORDTYPE_MKTPX): 市价委托 (Market Order) -> **通常不过滤或特殊处理**
     * - 'U': 本方最优
     * - 作用: 
     * 在 BestQuoteTracker::OnOrder 中，我们通常只处理 '0' (限价单)，
     * 因为市价单是即时成交的，不应停留在盘口快照上。
     */
    char     cOrderKind;
    /**
     * @brief 股票标的 (szCode)
     * * - 类型: char (32字节)
     * - 含义: 用于明确标识一个股票。
    */
    // char     szCode[32]; 
};

/**
 * @brief 逐笔成交扩展结构 (Extended Transaction Struct)
 * * 这是交易所推送的原始逐笔成交数据。
 * * 关键用途:
 * 1. 盘口消耗: 它是 Order Book 的"减法"指令。
 * 2. 价格发现: 最新成交价 (Last Price) 的来源。
 * 3. 撤单识别: 在某些交易所(如深交所)，撤单也通过此结构推送(TradeKind='C')。
 */
/**
CTransaction 在 BestQuoteTracker::OnTransaction 中的处理流程：
1. unBuyOrderRecNo
--> 查 m_orderIndex --> 得到 Price (买单价)。
--> 去 m_bids[Price] 扣减 unTradeVolumn。
--> 触发：如果该档位量归零，m_bids.erase()，m_bids.begin() 变更为次高价。
2. unSellOrderRecNo
--> 查 m_orderIndex --> 得到 Price (卖单价)。
--> 去 m_asks[Price] 扣减 unTradeVolumn。
--> 触发：如果该档位量归零，m_asks.erase()，m_asks.begin() 变更为次低价。
*/
struct CTransaction {
    /**
     * @brief 成交记录号 (Transaction Record Number)
     * * - 类型: uint64_t
     * - 含义: 全局唯一的成交序列号。
     * - 作用: 用于数据去重或回放时的排序。
     */
    uint64_t unRecNo;

    /**
     * @brief 买方委托索引 (Buy Order Record Number)
     * * - 类型: uint64_t
     * - 含义: 买方那笔挂单的原始 RecNo。
     * - 关键逻辑:
     * 如果 unBuyOrderRecNo > 0，说明这笔成交消耗了买盘。
     * BestQuoteTracker 会拿着这个 ID 去 m_orderIndex 查找，
     * 找到对应的价格档位，然后扣减 unTradeVolumn。
     */
    uint64_t unBuyOrderRecNo;

    /**
     * @brief 卖方委托索引 (Sell Order Record Number)
     * * - 类型: uint64_t
     * - 含义: 卖方那笔挂单的原始 RecNo。
     * - 关键逻辑:
     * 如果 unSellOrderRecNo > 0，说明这笔成交消耗了卖盘。
     * 程序会去卖盘侧查找并扣减量。
     */
    uint64_t unSellOrderRecNo;

    /**
     * @brief 成交价格 (Trade Price)
     * * - 类型: uint64_t
     * - 含义: 本次撮合的成交价。
     * - 注意: 
     * 在 BBO 计算中，我们**不使用**此字段来定位扣减哪个价格档位。
     * 因为成交价可能是对手价，不一定是挂单价。
     * 我们必须通过 OrderRecNo 查索引找到原始挂单价。
     */
    uint64_t unTradePrice;

    /**
     * @brief 成交数量 (Trade Volume)
     * * - 类型: uint64_t
     * - 含义: 本次成交/撤单的量。
     * - 作用: 
     * 直接从 m_bids 或 m_asks 的对应档位中减去此数值。
     * 如果减到 0，触发 map::erase，买一/卖一自动更新。
     */
    uint64_t unTradeVolumn;

    /**
     * @brief 成交时间 (Trade Time)
     * * - 类型: uint64_t (HHMMSSsss)
     * - 作用: 用于生成行情快照的时间戳。
     */
    uint64_t unTradeTime;

    /**
     * @brief 成交类型 (Trade Kind / Exec Type)
     * * - 类型: char
     * - 取值:
     * - '0' (SECURITY_EXECTYPE_DEAL): 普通成交 -> 同时扣减买卖双方(若RecNo有效)
     * - 'C' (SECURITY_EXECTYPE_CANCEL): 撤单 -> 仅扣减撤单方
     * - 作用:
     * 决定了这笔数据是真实的“换手”还是仅仅是“撤单”。
     * 在 Lite-BBO 逻辑中，无论成交还是撤单，本质都是挂单量的减少，
     * 所以处理逻辑通常是统一的：看哪个 RecNo 有效就扣哪个。
     */
    char     cTradeKind;
    
    /**
     * @brief 买卖方向 (Side) - 仅在单边成交/撤单时有效
     * * - 某些交易所推撤单时可能不带 RecNo，只带 Side，需特殊处理。
     */
    char     cSide; 

    /**
     * @brief 股票标的 (szCode)
     * * - 类型: char (32字节)
     * - 含义: 用于明确标识一个股票。
    */
    // char     szCode[32]; 
};

struct LevelOneTick {
    uint64_t bidPrice = 0;
    uint64_t bidVol   = 0;
    uint64_t askPrice = 0;
    uint64_t askVol   = 0;
};

/**
 * @brief 订单索引项
 * 用于在 m_orderIndex 中存储。
 * * 内存对齐: 
 * - uint64_t (8 bytes) + char (1 byte) + padding (7 bytes) = 16 bytes
 * - 建议: 如果追求极致内存，可用位域压缩到 8 bytes (uint64_t: price 60bit + side 4bit)
 */
struct OrderIndexItem {
    uint64_t price;
    char     side;
};

// [新增] 性能统计结构
/**
 * @brief 性能统计指标
 * 用于监控系统健康度和延迟抖动
 */
struct TrackerStats {
    uint64_t orderCount = 0;        // 委托处理总数
    uint64_t transCount = 0;        // 成交处理总数
    uint64_t errorCount = 0;        // 异常总数,非0即意味着发生过 try-catch 捕获，需报警
    
    uint64_t totalLatencyNs = 0;    // 总耗时(纳秒)，用于计算平均值
    uint64_t maxLatencyNs = 0;      // 最大耗时(纳秒)，用于检测抖动, P100延迟，用于检测 GC/缺页/锁竞争 引起的抖动
    uint64_t lastLatencyNs = 0;     // 最近一次耗时

    // 辅助计算平均延迟
    double GetAvgLatencyNs() const {
        uint64_t totalOps = orderCount + transCount;
        return totalOps > 0 ? (double)totalLatencyNs / totalOps : 0.0;
    }
    
    void Reset() {
        orderCount = 0; transCount = 0; errorCount = 0;
        totalLatencyNs = 0; maxLatencyNs = 0; lastLatencyNs = 0;
    }
};
// ==========================================
// 单个标的的追踪器 (增加了锁和异常保护)
// ==========================================
class BestQuoteTracker
{
public:
    BestQuoteTracker(const std::string& symbol);
    ~BestQuoteTracker();

    void Init();
    void ClearDay();

    // 线程安全的写入接口
    void OnOrder(const COrderEx* pOrder);
    void OnTransaction(const CTransaction* pTrans);

    // 线程安全的读取接口
    bool GetLevelOne(LevelOneTick& outTick) const;

    // [新增] 获取统计快照
    TrackerStats GetStats() const;

private:
    void ReduceVolume(uint64_t orderID, uint64_t vol);

private:
    std::string m_symbol; // 标的代码，用于日志

    // 数据结构 (v3.0 基准)
    // ----------------------------------------------------------
    // 核心数据结构 1: 买盘价格树 (Order Book - Bids)
    // ----------------------------------------------------------
    // 类型: 红黑树 (Red-Black Tree)
    // 键(Key): 价格 (uint64_t)
    // 值(Val): 该价格档位的总挂单量 (uint64_t)
    // 排序: std::greater (降序) -> 价格从高到低
    // 
    // 复杂度: 
    // - 插入(OnOrder): O(log N)
    // - 删除(OnTransaction吃光): O(log N)
    // - 获取买一(GetSnapshot): O(1) -> m_bids.begin() 永远是最大值    
    std::map<uint64_t, uint64_t, std::greater<uint64_t>> m_bids;
    // ----------------------------------------------------------
    // 核心数据结构 2: 卖盘价格树 (Order Book - Asks)
    // ----------------------------------------------------------
    // 排序: std::less (升序) -> 价格从低到高
    // 
    // 复杂度:
    // - 获取卖一(GetSnapshot): O(1) -> m_asks.begin() 永远是最小值
    std::map<uint64_t, uint64_t, std::less<uint64_t>>    m_asks;
    // ----------------------------------------------------------
    // 核心数据结构 3: 订单快速索引 (Order Index)
    // ----------------------------------------------------------
    // 类型: 哈希表 (Hash Map)
    // 键(Key): 委托号 (RecNo/OrderID)
    // 值(Val): {价格, 方向}
    //
    // 作用: 
    // 逐笔成交数据通常只包含"买方ID"和"卖方ID"，不包含"挂单价格"。
    // 必须通过此索引，在 O(1) 时间内找到该 ID 对应的价格，才能去 Map 中扣减量。
    //
    // 性能注意:
    // - 负载因子: 保持在 0.5~0.7 之间最佳。
    // - 预热: 系统启动时建议 reserve() 以避免运行时 rehash 造成的抖动。
    std::unordered_map<uint64_t, OrderIndexItem>         m_orderIndex;

    // [新增] 统计数据 (由 m_rwLock 保护)
    TrackerStats m_stats;


    // ----------------------------------------------------------
    // 并发控制: 读写锁
    // ----------------------------------------------------------
    // mutable 关键字允许在 const 函数 (如 GetLevelOne) 中修改锁的状态(加锁/解锁)
    // 策略:
    // - 写锁(unique_lock): OnOrder, OnTransaction -> 独占，即时更新
    // - 读锁(shared_lock): GetLevelOne -> 共享，多策略并发读取不阻塞
    // mutable 允许在 const 函数 (GetLevelOne) 中加锁
    mutable std::shared_mutex m_rwLock; 
};

// ==========================================
// 全局管理器 (管理50+个标的)
// ==========================================
class QuoteManager
{
public:
    QuoteManager();
    ~QuoteManager();

    // 初始化/预分配标的
    void RegisterTicker(const std::string& symbol);

    // 分发数据入口
    void OnOrder(const std::string& symbol, const COrderEx* pOrder);
    void OnTransaction(const std::string& symbol, const CTransaction* pTrans);

    // 获取快照
    bool GetSnapshot(const std::string& symbol, LevelOneTick& outTick);

    // [新增] 打印所有标的的性能汇总
    void PrintPerfReport();

private:
    // 获取指定标的的追踪器指针
    std::shared_ptr<BestQuoteTracker> GetTracker(const std::string& symbol);

private:
    // 标的映射表: Code -> Tracker
    std::unordered_map<std::string, std::shared_ptr<BestQuoteTracker>> m_tickers;
    
    // 保护 m_tickers 的锁 (仅在添加新股票时使用，频率极低)
    std::shared_mutex m_mapLock;
};