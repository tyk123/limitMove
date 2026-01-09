/*-----------------------------------------------------------------------
 Copyright (c) 开源证券，保留所有权利。

 功能：
    为客户端提供接口及库的工程。
 修改：

-----------------------------------------------------------------------*/
#ifndef KMAX_DEFINES
#define KMAX_DEFINES

#include <string>
#include <string.h>
#include <vector>

#define UNNULL 0X01                                                                                                  //非空常量定义;
#define My_offset(type, member) ((size_t)(&((type *)UNNULL)->member) - UNNULL)                                       //偏移量计算

namespace kmax
{
    // 线程上下文
    struct ThreadParam
    {
        ThreadParam() :
            threadCount(0),
            isLowLatency(false)
        {
        }
        ThreadParam(int threadCount, bool isLowLatency, std::vector<int> bindCpus = std::vector<int>()) :
            threadCount(threadCount),
            isLowLatency(isLowLatency),
            bindCpus(bindCpus)
        {
        }
        int threadCount;           // 线程数量
        bool isLowLatency;         // 是否低延迟
        std::vector<int> bindCpus; // 绑定cpu集合
    };

    typedef char basket_name_t[20];			// 篮子名称
    typedef char branchCode_t[8];			// 营业部代码
    typedef char contact_name_t[12];        // 大宗:联系人
    typedef char contact_phone_t[30];       // 大宗:联系方式
    typedef char contract_no_t[8];          // 大宗:约定号
    typedef char counter_seat_no_t[17];     // 大宗:对方席位号
    typedef char ex_exec_id_t[16];          // 交易所回报编号;深圳（单个交易日内不重复）;上海没有这个字段
    typedef char ex_ord_id_t[16];			// 交易所订单编号
    typedef char password_t[30];			// 密码
    typedef char pbuCode_t[8];				// 席位号
    typedef char reject_text_t[50];			// 拒单消息
    typedef char stock_account_t[13];       // 证券账户
    typedef char symbol_name_t[16];			// 证券名称
    typedef char symbol_t[20];				// 证券代码
    typedef char text_t[50];			    // 文本
    typedef char trade_id_t[17];            // 成交编号
    typedef char validation_code_t[20];     // 激活码
    typedef char url_t[32];                 // 地址
    typedef char userinfo_t[32];            // 用户信息
    typedef char submitOrderId_t[10];       // 交易所申报订单号
    typedef char securityAccount_t[13];     // 证券账号
    typedef char trdalgoParam_t[1024];      // 厂商参数(Json格式)
    typedef char name_t[32];                // 名称
    typedef char order_str_t[50];           // 订单编号字符串

    typedef double amount_d;				// 金额类型
    typedef double price_d;					// 价格类型
    typedef double ratio_t;					// 比例类型

    typedef int64_t date;                   // 日期(yyyyMMdd)
    typedef int32_t timespan;               // 时间(HHmmssSSS)
    typedef int64_t dtime;                  // 时间日期(yyyyMMddHHmmssSSS)

    typedef int32_t clientId_t;             // 客户端编号

    typedef int32_t gateId_t;               // 网关编号
    typedef int32_t partitionNo_t;          // 平台内分区号  
    typedef int32_t platformId_t;           // 平台编号
    typedef int32_t randomFlag_t;           // 随机码
    typedef int32_t rejectNo_t;             // 拒单编号

    typedef int64_t account_t;			    // 资金账号
    typedef int64_t contractId_t;           // 合约号
    typedef int64_t order_id_t;		    	// 客户编号类型
    typedef int64_t basket_id_t;            // 篮子编号
    typedef int64_t quantity_t;				// 数量类型
    typedef int64_t reportIndex_t;          // 平台内分区号    
    typedef int64_t requestid_t;            // 请求号
    typedef int64_t strategyId_t;           // 策略编号

    typedef char error_info_t[256];         //错误信息
    typedef char account_name_t[200];       //账户名称
    /**
     * @brief 数据接口
     *
     */
    class IData
    {
    public:
        virtual ~IData(){}
        /**
         * @brief 获取键
         *
         * @return std::string
         */
        virtual std::string GetKey() = 0;
        /**
         * @brief 获取更新时间
         *
         * @return int64_t
         */
        virtual int64_t GetUpdateTime() = 0;
    };
    inline void kmemcpy(void* vdestination, void const* const vsource, std::size_t const _tdestination_size)
    {
        if (nullptr == vsource)
        {
            return;
        }
        auto tsource_size = strlen((char*)vsource);
        memset(vdestination, 0, _tdestination_size);
        std::size_t iMin = (_tdestination_size >= tsource_size) ? tsource_size : _tdestination_size;
        memcpy(vdestination, vsource, iMin);
    }


    template<typename T>
    inline std::string arr_tostring(T& s)
    {
        return std::string(s, strnlen(s, sizeof(s)));
    }
}

#endif // !KMAX_DEFINES