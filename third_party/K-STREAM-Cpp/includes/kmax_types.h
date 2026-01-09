/*-----------------------------------------------------------------------
 Copyright (c) 开源证券，保留所有权利。

 功能：
    为客户端提供接口及库的工程。
 修改：

-----------------------------------------------------------------------*/

#ifndef KMAX_TYPES
#define KMAX_TYPES

#include <stdint.h>

namespace kmax
{
    //数据表操作
    enum DBOperation :int8_t
    {
        ADD_ONE = 0,                                   //增加
        DElETE_ONE = 1,                                //删除
        UPDATE_FULL = 2,                               //更新所有字段
        UPDATE_PART = 3,                               //更新部分字段
    };

    //连接类型
    enum SocketType
    {
        AuthServer,                         //登录服务
        QueryServer,                        //查询服务
        TradeServer,                        //交易服务
        TradeFrontServer,                   //交易前置
        MarketServer,                       //行情服务
    };

    // 连接状态
    enum SocketState
    {
        UnknownSocketState,                 // 未知
        ConnectingSocketState,              // 正在连接
        ConnectedSocketState,               // 连接成功
        DisconnectedSocketState,            // 断开连接
        DisposedSocketState,                // 连接释放
    };

    //回报模式
    enum CallbackMode
    {
        Queue,                              // 队列
        Direct,                             // 直接
    };

    //交易所
    enum Exchange :uint8_t
    {
        EX_Unknown = 0,                     //未知
        EX_SH = 1,                          //上海
        EX_SZ = 2,                          //深圳
        EX_BJ = 3,                          //北交所
        EX_HK = 4,                          //港股
    };

    //交易所状态
    enum ExchangeStatus :uint8_t
    {
        STATUS_PREOPEN = 0,                 //盘前
        STATUS_AUCT = 1,                    //集合竞价
        STATUS_OBTRD = 2,                   //连续交易
        STATUS_BREAK = 3,                   //休盘
        STATUS_CLOSE = 4,                   //闭市
        STATUS_UNKNOWN = 5
    };

    //币种
    enum Currency :uint8_t
    {
        UnknownCurrency = 0,                //未知
        CNY = 1,                            //人民币
        HKD = 2                             //港币
    };

    //交易市场
    enum Market :uint8_t
    {
        Unknown_Market = 0,                 //未知
        SH_A = 1,                           //上海A股
        SH_B = 2,                           //上海B股
        SH_HK = 3,                          //沪港通
        SZ_A = 4,                           //深圳A股
        SZ_B = 5,                           //深圳B股
        SZ_HK = 6,                          //深港通
        SH_OPTION = 7,                      //上海期权
        SZ_OPTION = 8,                      //深圳期权
        HK = 9,                             //港交所
        HK_SH = 10,                         //陆港通-上海
        HK_SZ = 11,                         //陆港通-深圳
        NQ_A = 12,                          //全国中小企业股份转让系统
        NQ_B = 13,                          //全国中小企业股份转让系统
        BJ_A = 14,                          //北京A股
        BJ_B = 15,                          //北京B股
    };

    //订单状态
    enum OrdStatus :uint8_t
    {
        UNKNOWN_STATUS = 0,                 //未知
        NEW = 1,                            //新订单    
        PARTIALLY_FILLED = 2,               //部分成交
        FILLED = 3,                         //全部成交
        CANCELED = 4,                       //已撤
        PENDING_CANCEL = 5,                 //待撤
        REJECTED = 6,                       //拒单
        PENDING_NEW = 7,                    //待报
    };

    //执行类型
    enum ExecType :uint8_t
    {
        UNKNOWN_ExecType = 0,               //未知
        RUNNING_ExecType = 1,               //运行中
        SUSPENDED_ExecType = 2,             //挂起
        STOPPED_ExecType = 3,               //停止
        RESUMED_ExecType = 4                //恢复
    };

    //订单类型
    enum OrdType :uint8_t
    {
        Unknown_OrdType = 0,                //未知
        LIMIT = 1,                          //普通限价, 沪A/沪B/沪科创板/沪期权/深A/深B/中金所期货
        HK_ENHANCED_LIMIT = 2,              //香港增强限价盘
        BEST_OR_CANCEL = 3,                 //即时成交剩余转撤销，深A/深B(OPB)
        BEST5_OR_LIMIT = 4,                 //最优五档即时成交剩余转限价，沪A/沪B/沪科创板/沪期权(OPD)
        BEST5_OR_CANCEL = 5,                //最优5档即时成交剩余转撤销，沪A/沪B/沪科创板/深A/深B
        NEAR_BEST = 6,                      //本方最优，深A/深B/沪科创板
        FAR_BEST = 7,                       //对方最优，深A/深B/沪科创板
        LIMIT_FILL_OR_KILL = 8,             //沪期权限价申报FOK(OPA)
        FILL_OR_KILL = 9,                   //全部成交或撤销,深A/深B/沪期权市价FOK(OPC)
        HK_AUCTION_LIMIT = 10               //香港竞价限价盘
    };

    //委托方向
    enum Side :uint8_t
    {
        UNKNOWN_SIDE = 0,                   //未知
        BUY = 1,                            //普通买,担保品买入
        SELL = 2,                           //普通卖,担保品卖出
        MarginBuy = 3,                      //融资买入
        ShortSell = 4,                      //融券卖出
        BuyRepay = 5,                       //买券还券
        SellRepay = 6,                      //卖券还款
        CashRepay = 7,                      //现金还款
        StockRepay = 8,                     //现券还券
        CollateralTransIn = 9,              //担保品转入（普通账户---》两融账户）
        CollateralTransOut = 10,            //担保品转出（两融账户---》普通账户）
        Creation = 11,                      //申购
        Redemption = 12,                    //赎回
        Exercise = 13,                      //期权行权
        CombinationExercise = 14,           //期权组合行权
    };

    //交易类型
    enum BusinessType :uint8_t
    {
        UnknownBusinessType = 0,            //未知
        Auction = 1,                        //普通竞价交易
        Repo = 2,                           //回购交易
        IPO = 3,                            //网上发行（包括IPO，LOF发行，可转债申购发行）
        Convert = 4,                        //深圳：债券转股
        PutBack = 5,                        //债券回售
        RightsOffering = 6,                 //配股认购，上海：配转债
        ETFCR = 7,                          //两个市场：ETF申赎
        OFCR = 8,                           //两个市场：开放式基金申赎
        MoneyCR = 9,                        //上交所：实时申赎货币基金申赎
        Margin = 10,                        //信用交易
        Option = 11,                        //期权交易
        BlockIntentOrders = 12,             //大宗意向委托
        BlockPricingOrders = 13,            //大宗定价委托(对应上交所固定价格委托，对应深交所定价委托)
        BlockExecutionOrders = 14,          //大宗成交委托
        BlockOtherTypesOfOrders = 15,       //大宗点击成交委托
        BlockOrdersAfterHourClosePx = 16,   //大宗盘后收盘价交易
        BlockOrdersAfterHourAvgPx = 17,     //大宗盘后加权平均价交易
        AfterHourPricingTrading = 18,       //盘后定价交易：科创板和创业板
        OnlineVoting = 19,                  //网络投票
        AdditionalIssue = 20                //增发
    };

    //新股申购结果
    enum IPOStatus :uint8_t
    {
        UnknownIPOStatus = 0,               //未知
        CashShort = 1,                      //认购资金不足额
        CashOK = 2,                         //认购资金足额
        Unprocessed = 3,                    //未处理状态
    };

    //新股申报状态
    enum IPOReportStatus :uint8_t
    {
        UnknownIPOReportStatus = 0,         //未知
        Reported = 1,                       //已申报
        NotReported = 2,                    //未申报
    };

    //大宗交易是否为受限股
    enum StockLiquidityType :uint8_t
    {
        UnknownStockLiquidityType = 0,      //未知
        LiquidityRestrictedStock = 1,       //受限股份委托
        NonRestrictedStock = 2              //非受限股份委托
    };

    //开平
    enum OpenClose :uint8_t
    {
        UNKNOWN_OPENCLOSE = 0,              //未知
        OPEN = 1,                           //开仓
        CLOSE = 2,                          //平仓
        CLOSE_TODAY = 3,                    //平今
        CLOSE_YESTERDAY = 4                 //平昨
    };

    enum HedgeFlag :uint8_t
    {
        UnknownHedgeFlag = 0,	            //未知
        HF_Speculation,                     //投机
        HF_Arbitrage,                       //套利
        HF_Hedge,                           //套保
        HF_MarketHF,                        //做市
    };

    //港股订单平台（整股、零股）
    enum OrderLotType :uint8_t
    {
        Unknown_HkOrderLotType = 0,         //未知
        BoardLot = 1,                       //整股
        OddLot = 2,                         //零股
    };

    //信用头寸类型
    enum CreditPositionType :uint8_t
    {
        Unknown_CreditPositionType = 0,     //未知
        NormalPosition = 1,                 //普通头寸
        SpecialPosition = 2                 //专项头寸
    };

    //算法操作类型
    enum AlgoActionType :uint8_t
    {
        UnknownActionType = 0,              //未知
        CANCEL_ACTION = 1,                  //取消操作
        SUSPEND_ACTION = 2,                 //挂起操作
        RESUME_ACTION = 3                   //恢复操作
    };

    //证券持仓类型
    enum SecurityPositionType :uint8_t
    {
        UnknownPositionType = 0,           //未知
        CommonStockPositionType = 1,       //股票
        FundPositionType = 2,              //基金
        RightsOfferingPositionType = 3,    //配股
        RepoPositionType = 4,              //回购
        BondPositionType = 5,              //债券
        REITsType = 6,                     //公募REITs
        OptionType = 7,                    //期权
        AdditionalPositionType = 8,        //增发
    };

    //算法类型
    enum AlgoType :uint8_t
    {
        TWAP = 0,
        VWAP = 1,
        POV = 2
    };

    //期权持仓类型
    enum OptionPositionType :uint8_t
    {
        UnknownOptionPositionType = 0,      //未知
        LongPosition = 1,                   //权利方
        ShortPosition = 2,                  //义务方
        CoveredPosition = 3                 //备兑方
    };

    //认购或认沽
    enum CallOrPut :uint8_t
    {
        UnknownCallOrPut = 0,               //未知
        CALL = 1,                           //认购
        PUT = 2                             //认沽
    };

    //指定交易类型
    enum DesignationTransType :uint8_t
    {
        New_TransType = 0,                  //新建
        Cancel_TransType = 1                //撤销
    };

    //网络密码服务
    enum PasswordServiceType :uint8_t
    {
        Open_PST = 0,                       //激活
        Close_PST = 1                       //注销
    };

    //账号类型
    enum AccountType :uint8_t
    {
        UnknownAccountType = 0,             //未知
        CommonAccount = 1,                  //现货账户
        OptionAccount = 2,                  //期权账户
        CreditAccount = 3                   //信用账户
    };

    //账号状态
    enum AccountStatus :uint8_t
    {
        Active = 0,                         //正常
        Frozen = 1,                         //冻结
        Close = 2,                          //注销
    };

    //交易模式
    enum TradeMode :uint8_t
    {
        OneMarket = 0,                      //单中心
        TwoMarket = 1,                      //双中心
    };

    //持仓损益计算规则
    enum PositionPNLRule :uint8_t
    {
        NoContainsSellCommission = 0,       //不计算卖出费用（缺省）
        ContainsSellCommission = 1,         //计算卖出费用，成本价、盈亏时，根据实际费用计算卖出费用
        PNLContainsCommission = 2,          //成本价不计卖出费用，盈亏计卖出费用
    };

    //成本价计算规则
    enum CostPriceRule :uint8_t
    {
        BuyAvgPrice = 0,                    //买入均价
        HoldingCostPrice = 1,               //持仓成本
        ShareCostPrice = 2,                 //摊薄持仓成本
        BreakEvenPrice = 3,                 //保本价
    };

    //账户指定状态
    enum AccountDesignationStatus :uint8_t
    {
        Completed = 0                       //单中心
    };

    //连接状态
    enum ConnectionStatus :uint8_t
    {
        UnknownConnectionStatus = 0,        //未知
        Connected = 1,                      //连接
        Disconnected = 2                    //断开
    };

    //用户类型
    enum ClientUserType :uint8_t
    {
        Account = 0,                        //资金账号登录
        Trader = 1                          //交易员登录
    };

    //客户连接模式
    enum ClientConnMode :uint8_t
    {
        UnknownClientConnMod = 0,           //未知
        OnlyTradeFront = 1,                 //仅交易前置
        OnlyTradeServer = 2,                //仅交易服务
        Strategy = 3,                       //策略服务
    };

    //划转方向
    enum TransferSide :uint8_t
    {
        UnknownTransferSide = 0,            //未知
        TransferIn = 1,                     //划入资金
        TransferOut = 2,                    //划出资金
    };

    //银行划转方向
    enum BankTransferSide :uint8_t
    {
        UnknownBankTransferSide = 0,        //未知
        BankToMainSystem = 1,               //银行到主柜台
        MainSystemToBank = 2,               //从主柜台到银行
    };

    //调拨操作
    enum TransferOperation :uint8_t
    {
        UnknownOperation = 0,
        FrozenCash = 1,                     //冻结资金
        ReleaseCash = 2,                    //释放冻结资金
        CashIn = 3,                         //增加资金
        CashOut = 4,                        //扣减资金
    };

    //双中心调拨方向
    enum TwoMarketDirection :uint8_t
    {
        TMD_UnknownOperation = 0,               //未知
        TMD_Local = 1,                          //本端
        TMD_Peer = 2,                           //对端
    };

    //用户状态
    enum UserStatus :uint8_t
    {
        US_Active = 0,                      //正常
        US_Frozen = 1,                      //冻结
        US_Close = 2                        //注销
    };

    //证券类别
    enum SecurityCategory :uint8_t
    {
        Unknown_SecurityCategory = 0,       //未知
        STOCK = 1,                          //股票
        FUND = 2,                           //基金
        BOND = 3,                           //债券
        REITs = 4,                          //公募REITs
        OPTION = 5                          //期权
    };

    //证券二级分类
    enum SecuritySecCategory :uint8_t
    {
        Unknown_SecuritySecCategory = 0,    //未知
        SH_CS_A = 1,                        //上交所以人民币交易的股票（主板）
        SH_CS_STAR = 2,                     //上交所以人民币交易的股票（科创板）
        SH_CDR_STAR = 3,                    //上交所以人民币交易的存托凭证（科创板）
        SH_CS_B = 4,                        //上交所以美元交易的股票
        SH_OEQ = 5,                         //上交所其它股票
        SH_OPS = 6,                         //上交所公开发行优先股
        SH_PPS = 7,                         //上交所非公开发行优先股
        SZ_CS_A = 8,                        //深交所以人民币交易的股票（主板）
        SZ_CS_GEM = 9,                      //深交所以人民币交易的股票（创业板）
        SZ_CDR_A = 10,                      //深交所以人民币交易的存托凭证（主板）
        SZ_CDR_GEM = 11,                    //深交所以人民币交易的存托凭证（创业板）
        SZ_CS_B = 12,                       //深交所以港币交易的股票
        SZ_OPS = 13,                        //深交所公开优先股
        SH_CEF = 14,                        //上交所封闭式基金
        SH_OEF = 15,                        //上交所开放式基金
        SH_OFN = 16,                        //上交所其它基金
        SH_LOF = 17,                        //上交所LOF基金
        SH_LOF_STAR = 18,                   //上交所科创板LOF基金
        SH_EBS_CS_S = 19,                   //上交所单市场股票（沪）ETF
        SH_EBS_CS_SS = 20,                  //上交所跨市场股票（沪深）ETF
        SH_EBS_CS_SHS = 21,                 //上交所跨市场股票（沪港深）ETF
        SH_EBS_CS_S_STAR = 22,              //上交所单市场股票（科创板）ETF
        SH_EBS_CS_SS_STAR = 23,             //上交所跨市场股票（含科创板）ETF
        SH_EBS_BOND_S = 24,                 //上交所单市场债券（沪）ETF
        SH_EBS_BOND_SS = 25,                //上交所跨市场债券（沪深）ETF
        SH_EBS_BOND_CASH = 26,              //上交所现金申赎类债券ETF
        SH_EBS_CBF = 27,                    //上交所跨境ETF
        SH_EBS_GOLD = 28,                   //上交所黄金ETF
        SH_EBS_CF = 29,                     //上交所商品期货ETF
        SH_EBS_CUR = 30,                    //上交所交易型货币基金
        SZ_EBS_CS_S = 31,                   //深交所本市场股票ETF
        SZ_EBS_CS_SS = 32,                  //深交所跨市场股票ETF
        SZ_EBS_CBF = 33,                    //深交所跨境ETF
        SZ_EBS_BOND_S = 34,                 //深交所本市场实物债券ETF
        SZ_EBS_BOND_CASH = 35,              //深交所现金债券ETF
        SZ_EBS_GOLD = 36,                   //深交所黄金ETF
        SZ_EBS_CUR = 37,                    //深交所货币ETF
        SZ_EBS_BOND_CB = 38,                //深交所跨银行间实物债券ETF
        SZ_EBS_LEV = 39,                    //深交所杠杆ETF（预留）
        SZ_EBS_CF = 40,                     //深交所商品期货ETF
        SZ_LOF = 41,                        //深交所标准LOF
        SZ_LEV_SUB = 42,                    //深交所分级子基金
        SZ_CEF = 43,                        //深交所封闭式基金
        SZ_OEF = 44,                        //深交所仅申赎基金
        SH_GBF = 45,                        //上交所国债、地方债、政府支持债、政策性金融债
        SH_DST = 46,                        //上交所国债分销（仅用于分销阶段）
        SH_DVP = 47,                        //上交所公司债（地方债）分销
        SH_CBF = 48,                        //上交所企业债
        SH_CCF = 49,                        //上交所可转换企业债
        SH_CPF = 50,                        //上交所公司债、企业债、可交换债、政府支持债
        SH_CRP = 51,                        //上交所通用质押式回购
        SH_OBD = 52,                        //上交所其它债券
        SH_WIT = 53,                        //上交所国债预发行
        SH_QRP = 54,                        //上交所报价回购
        SH_AMP = 55,                        //上交所集合资产管理计划
        SH_TCB = 56,                        //上交所定向可转债
        SZ_GBF = 57,                        //深交所国债（含地方债）
        SZ_CBF = 58,                        //深交所企业债
        SZ_CPF = 59,                        //深交所公司债
        SZ_CCF = 60,                        //深交所可转债
        SZ_PD = 61,                         //深交所私募债
        SZ_PCD = 62,                        //深交所可交换私募债
        SZ_SLD = 63,                        //深交所证券公司次级债
        SZ_CRP = 64,                        //深交所质押式回购
        SZ_ABS = 65,                        //深交所资产支持证券
        SZ_SSD = 66,                        //深交所证券公司短期债
        SZ_CEB = 67,                        //深交所可交换公司债
        SZ_TCB = 68,                        //深交所定向可转债
        SH_RET = 69,                        //上交所公募REITs
        SZ_RET = 70,                        //深交所基础设施基金
        SZ_PPS = 71,                        //深交所非公开优先股
    };

    //发行类型
    enum IssueType :uint8_t
    {
        UnknownIssueType = 0,                //未知
        InitialIssueType = 1,                //首次发行
        AdditionalIssueType = 2,             //增发发行
        ConvertibleBondsIssueType = 3,       //可转债发行
        BookbuildingIssueTypeBook = 4,       //询价发行询价
        BookbuildingIssueTypePurchase = 5,   //询价发行申购
        FixedIssueType = 6,                  //定价发行
        BiddingIssueType = 7,                //竞价发行
    };

    //非交易类型
    enum NonTradingType :uint8_t
    {
        Unknown_NonTradingType = 0,          //未知
        SH_IN_NonTradingType = 1,            //上交所上网证券发行申购
        SH_IS_NonTradingType = 2,            //上交所老股东增发证券发行申购
        SH_PH_NonTradingType = 3,            //上交所IPO配号
        SH_KK_NonTradingType = 4,            //上交所IPO扣款
        SH_HK_NonTradingType = 5,            //上交所IPO还款
        SH_R1_NonTradingType = 6,            //上交所股票配股或科创板股票配售行权
        SH_R2_NonTradingType = 7,            //上交所股票转配股配股行权
        SH_R3_NonTradingType = 8,            //上交所职工股转配股配股行权
        SH_R4_NonTradingType = 9,            //上交所股票配转债行权
        SH_OS_NonTradingType = 10,           //上交所开放式基金认购
        SH_OC_NonTradingType = 11,           //上交所开放式基金申购
        SH_OR_NonTradingType = 12,           //上交所开放式基金赎回
        SH_OD_NonTradingType = 13,           //上交所开放式基金分红选择
        SH_OT_NonTradingType = 14,           //上交所开放式基金份额转出
        SH_OV_NonTradingType = 15,           //上交所开放式基金转换
        SH_FS_NonTradingType = 16,           //上交所要约预受
        SH_FC_NonTradingType = 17,           //上交所要约撤销
        SH_ST_NonTradingType = 18,           //上交所余券划转
        SH_SR_NonTradingType = 19,           //上交所还券划转
        SH_CI_NonTradingType = 20,           //上交所担保品划入
        SH_CO_NonTradingType = 21,           //上交所担保品划出
        SH_SI_NonTradingType = 22,           //上交所券源划入
        SH_SO_NonTradingType = 23,           //上交所券源划出
        SH_PA_NonTradingType = 24,           //上交所密码激活(注销)
        SH_DT_NonTradingType = 25,           //上交所指定登记
        SH_DC_NonTradingType = 26,           //上交所指定撤销
        SH_QT_NonTradingType = 27,           //上交所其它
        SZ_IN_NonTradingType = 28,           //深交所IPO发行
        SZ_IS_NonTradingType = 29,           //深交所增发发行
        SZ_IF_NonTradingType = 30,           //深交所基金发行
        SZ_R = 31,                           //深交所配股配债
        SZ_IS_CFF = 32,                      //深交所可转债申购发行
        SZ_IN_CEB = 33,                      //深交所可交换债申购发行
    };

    //债券投资者适当性管理分类
    enum QualificationClass :uint8_t
    {
        Unknown_QualificationClass = 0,      //未知
        All_Investor = 1,                    //包括普通投资者、专业投资者在内的所有投资者
        Professional_Investor = 2,           //仅专业投资者
        Institutional_Investor = 3           //仅专业投资者中的机构投资者
    };

    enum StarGrowthLayer:uint8_t
    {
        Unknown                    = 0, //未知（默认值）
        Increment                  = 1, //增量
        Stock                      = 2  //存量
    };
    
    //风险预警类型
    enum STType :uint8_t
    {
        Unknown_STType = 0,                  //未知
        Normal_STType = 1,                   //正常交易
        ST_STType = 2,                       //ST
        SST_STType = 3,                      //*ST
        DP_STType = 4,                       //退市整理期
        PT_STType = 5                        //退市转让
    };

    //上市类型
    enum ListType :uint8_t
    {
        Unknown_ListType = 0,                //未知
        Normal_ListType = 1,                 //正常交易
        FirstDay = 2,                        //上市首日
        ResumeFirstDay = 3,                  //恢复或重新上市首日
        AdditionalSharesListed = 4,          //增发股份上市
        FirstDayDelistingPeriod = 5          //退市整理期首日
    };

    enum SecurityAccountStatus :uint8_t
    {
        UnknownSecurityAccountStatus = 0,    //未知
        NormalSecurityAccountStatus = 1,     //正常
        FrozenSecurityAccountStatus = 2,     //冻结
        CloseSecurityAccountStatus = 3,      //注销
    };

    //股东卡状态
    enum ShareHolderStatus :uint8_t
    {
        SHS_UnknownStatus = 0,               //未知
        SHS_Normal = 1,                      //正常
        SHS_Frozen = 2                       //冻结
    };

    //委托消息类型
    enum OrderMsgType :uint8_t
    {
        NewOrder = 0,                        //新订单
        CancelOrder = 1                      //撤销订单
    };

    //证券账户类型
    enum SecurityAccountCategory :uint8_t
    {
        NormalSecurityAccountCategory = 0,      //普通证券账户
        InstitutionSecurityAccountCategory = 1, //机构证券账户
        FundSecurityAccountCategory = 2,        //基金证券账户
        CorporationSecurityAccountCategory = 3  //法人证券账户
    };

    //证券状态
    enum SecurityStatus :uint8_t
    {
        UnknownSecurityStatus = 0,           //未知
        NormalSecurityStatus = 1,            //正常
        SuspendSecurityStatus = 2,           //暂停
        DiscardSecurityStatus = 3            //废弃
    };

    //网络供应商
    enum NetworkServiceVendor :uint8_t
    {
        UnknownNetworkServiceVendor = 0,     //未知
        Local = 1,                           //本地
        Unicom = 2,                          //联通
        Telecom = 3                          //电信
    };

    //登录状态
    enum LoginStatus :uint8_t
    {
        LoginIn = 0,                         //登录
        LoginFail = 1,                       //登录失败
        LoginOut = 2                         //登出
    };

    //篮子类型
    enum BasketType :uint8_t
    {                                        //普通篮子
        NormalBaseket,                       //算法篮子
        AlgoBasket,
    };

    //网关状态
    enum GateStatus :uint8_t
    {
        GateActive = 0,                      //正常
        GateFrozen = 1,                      //冻结
        GateClose = 2                        //注销
    };

    //平台状态
    enum PlatformStatus :uint8_t
    {
        PlatformActive = 0,                  //正常
        PlatformFrozen = 1,                  //冻结
        PlatformClose = 2                    //注销
    };

    //系统站点
    enum SysSite :uint8_t
    {
        TwoMarket_SH = 0,                    //上海中心
        TwoMarket_SZ = 1,                    //深圳中心
    };

    enum CheckMode :uint8_t
    {
        NoCheck = 0,
        Check = 1,
    };

    //初始数据类型
    enum AccountInitType :uint8_t
    {
        AIT_AccountInit = 0,                     //全部初始化
        AIT_AccountFundInit = 1,                 //账户期初资金初始化
        AIT_AccountPositionInit = 2,             //账户期初持仓初始化
        AIT_AccountPermissionInit = 3,           //账户权限初始化
        AIT_SecurityAccountPermissionInit = 4,   //股东账户权限初始化
        AIT_AccountNewStockQuotaInit = 5,        //账户新股申购额度初始化
        AIT_AccountNewStockMatchNoInit = 6,      //账户新股配号数据初始化
        AIT_AccountNewStockIPOInit = 7,          //账户新股中签数据初始化
    };

    //初始数据状态
    enum InitDataStatus :uint8_t
    {
        IDS_Pending = 0,                    //待处理
        IDS_Processing = 1,                 //正在处理
        IDS_Complete = 2,                   //处理完成
        IDS_PartialError = 3,               //部分错误
        IDS_FatalError = 4,                 //致命错误
    };

    //股票属性
    enum StockAttribute :uint8_t
    {
        NormalStock = 0,                     //普通股票
        InnovativeEnterpriseStock = 1,       //创新企业股票
    };

    //开放式基金状态                         
    enum OpenFundStatus :uint8_t
    {
        UnknownOpenFundStatus = 0,           //未知
        CreationRedemption = 1,              //申购赎回
        InIssue = 2,                         //发行（不能交易）
        IssueSuccessed = 3,                  //发行成功
        IssueFailed = 4,                     //发行失败（不能交易）
        StopCreationRedemption = 5,          //停止申购赎回
        StopCreation = 6,                    //停止申购
        StopRedemption = 7,                  //停止赎回
        InterestsRegistration = 8,           //权益登记
        DividendPayment = 9,                 //红利发放
        FundClosure = 10,                    //基金封闭
        FundTermination = 11,                //基金终止（不能交易）
    };

    //指定状态
    enum DesignationStatus :uint8_t
    {
        Undesignated = 0,                    //未指定
        Designated = 1,                      //指定
        NewDesignated = 2,                   //新指定
        Designating = 3,                     //指定中
        CancelDesignating = 4,               //撤指中
        CancelNewDesignating = 5,            //新指撤指中
    };

    //组织类型
    enum OrganizationType :uint8_t
    {
        UnknownOrganizationType = 0,         //未知
        Person = 1,                          //个人
        Institution = 2,                     //机构
        Production = 3,                      //产品
        Corporation = 4                      //法人
    };

    //资金调拨类型
    enum TransferCashType :uint8_t
    {
        UNKNOWN = 0,                         //未知
        MAIN_DESK = 1,                       //主柜台资金调拨
        TWO_MARKET = 2                       //双中心资金调拨
    };

    //交易规则代码
    enum TradingRuleCode :uint8_t
    {
        TRC_TradingSecurity = 0,             //可交易证券
        TRC_NonTradingSecurity = 1,          //非交易证券
        TRC_TradingDay = 2,                  //交易日
        TRC_MarketRate = 3,                  //市场汇率
        TRC_TradingSecurityDynamic = 4,      //可交易证券动态信息
        TRC_PreTradingSecurity = 5,          //预读可交易证券
        TRC_PreNonTradingSecurity = 6,       //预读非交易证券
        TRC_PreTradingSecurityDynamic = 7,   //预读可交易证券动态信息
    };

    //清算步骤
    enum EodStep :uint8_t
    {
        ES_Normal = 0,                       //正常交易
        ES_DataPostBack = 1,                 //数据回传
        ES_DataSync = 2,                     //数据同步
        ES_DataCheck = 3,                    //数据核对
        ES_DataArchive = 4,                  //数据归档
        ES_InitTradingDay = 5,               //初始化到下一交易日
        ES_AccountInit = 6,                  //账户初始化
        ES_TradingRuleInit = 7,              //交易规则初始化
        ES_SystemInit = 8,                   //系统初始化完成
    };

    //清算操作类型
    enum EodOperationType :uint8_t
    {
        EOT_Auto = 0,                        // 自动
        EOT_Manual = 1,                      // 手动
    };

    //清算核对类型
    enum EodCheckType :uint8_t
    {
        ECT_Fund = 0,                        // 资金
        ECT_Position = 1,                    // 持仓
        ECT_Order = 2,                       // 委托
        ECT_Trade = 3,                       // 成交
    };

    //清算步骤
    enum ReckoningStep :uint8_t
    {
        RS_Normal = 0,                       // 正常交易
        RS_DataPostBack = 1,                 // 数据回传
        RS_DataSync = 2,                     // 数据同步
        RS_DataCheck = 3,                    // 数据核对
        RS_DataArchive = 4,                  // 数据归档
        RS_AccountInit = 5,                  // 账户初始化
        RS_TradingRuleInit = 6,              // 交易规则初始化
        RS_SystemInit = 7,                   // 系统初始化到下一交易日
    };

    //清算操作类型
    enum ReckoningOperationType :uint8_t
    {
        ROT_Auto = 0,                        // 自动
        ROT_Manual = 1,                      // 手动
    };

    //清算核对类型
    enum ReckoningCheckType :uint8_t
    {
        TCT_Fund = 0,                        // 资金
        TCT_Position = 1,                    // 持仓
        TCT_Order = 2,                       // 委托
        TCT_Trade = 3,                       // 成交
    };

    //进程类型
    enum ProcessType :uint8_t
    {
        PT_CommonTradeServer = 0,           //普通交易核心
        PT_OptionTradeServer = 1,           //期权交易核心
        PT_CreditTradeServer = 2,           //信用交易核心
        PT_Gateway = 3,                     //交易网关
        PT_QueryServer = 4,                 //查询核心
        PT_TradeAdmin = 5,                  //交易管理
        PT_TradeFront = 6,                  //交易前置
        PT_StrategyRouter = 7,              //策略路由
        PT_SysAdmin = 8,                    //系统管理
        PT_TradeAccount = 9,                //交易账户
        PT_TradeRule = 10,                  //交易规则
        PT_TradeMarket = 11,                //交易行情
        PT_Archive = 12,                    //数据归档
        PT_MessageCenter = 13,              //消息中心
        PT_MonitorCenter = 14,              //监控中心
    };

    //策略类型
    enum StrategyType :uint8_t
    {
        UnknownStrategyType = 0,            //未知
        AlgoTrading = 1,                    //算法交易
        T0Trading = 2,                      //T0交易
        QuantitativeTrading = 3,            //量化交易
        LimitUpBuy = 4,                     //涨停买入策略
    };

    //算法母单状态
    enum AlgoStatus :uint8_t
    {
        UnknownAlgoStatus = 0,              //未知
        AlgoNEW = 1,                        //已报     
        AlgoPARTIALLY_FILLED = 2,           //部分成交
        AlgoFILLED = 3,                     //全部成交
        AlgoCANCELED = 4,                   //已撤
        AlgoPENDING_CANCEL = 5,             //待撤
        AlgoREJECTED = 6,                   //拒单
        AlgoPENDING_NEW = 7,                //待报
        AlgoEXPIRED = 8,                    //过期
        AlgoPAUSED = 9,                     //暂停
    };

    //策略参数类型
    enum ParamType :uint8_t
    {
        BT_INT = 0,         //int
        BT_DOUBLE = 1,      //double
        BT_PERCENTAGE = 2,  //百分数
        BT_TEXT = 3,        //文本
        BT_BOOL = 4,        //布尔
    };

    //策略票池类型
    enum PoolType :uint8_t
    {
        BLACK = 0,  //黑名单
        WHITE = 1,  //白名单
    };

    //编码
    enum Encoding
    {
        GB2312,
        UTF8,
    };

    //日志级别
    enum LogLevel
    {
        TRACE = 0,                           //跟踪日志
        DEBUG,                               //调试日志
        INFO,                                //信息日志
        WARN,                                //警告日志
        ERR,                                 //错误日志
        CRITICAL,                            //致命错误
    };
}
#endif // !KMAX_TYPES