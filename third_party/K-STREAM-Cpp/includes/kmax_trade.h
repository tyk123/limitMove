/*-----------------------------------------------------------------------
 Copyright (c) 开源证券，保留所有权利。

 功能：
    为客户端提供接口及库的工程。
 修改：

-----------------------------------------------------------------------*/

#ifndef KMAX_TRADEMSG
#define KMAX_TRADEMSG

#if defined _WIN32
#else
#include <cstring>
#endif
#include <cstddef>
#include <kmax_defines.h>
#include <kmax_types.h>
#include <sstream>
#include <stdint.h>
#include <string>
#include <vector>
#include <iomanip>

namespace kmax
{
    struct IBasket
    {
        virtual ~IBasket() {}
        virtual std::string getBuffer() = 0;
    };
    // 新订单
    struct NewSingleOrder
    {
        NewSingleOrder()
        {
            memset(this, 0, sizeof(NewSingleOrder));
        }
        account_t                 account;                    //资金账号
        order_id_t                clientOrderId;              //客户订单号
        symbol_t                  symbol;                     //证券代码
        Market                    market;                     //交易市场
        Side                      side;                       //交易方向
        OpenClose                 openClose;                  //开平方向
        quantity_t                orderQty;                   //订单数量
        OrdType                   orderType;                  //限价或市价类型
        price_d                   price;                      //订单价格
        BusinessType              businessType;               //业务类型
        CreditPositionType        creditPositionType;         //信用头寸类型
        OrderLotType              orderLotType;               //港股：订单数量类型
        account_t                 counterAccount;             //信用：担保品划转对方账号
        quantity_t                contractId;                 //信用：信用负债合约号，用于还特定合约负债
        bool                      isCovered;                  //期权：是否备兑
        price_d                   stopPx;                     //止损价
        stock_account_t           securityAccount;            //证券账户
        strategyId_t              strategyId;                 //策略编号
        StrategyType              strategyType;               //策略类型
        unsigned int              channelId;                  //交易通道(可空:0)
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "NewSingleOrder:{"
                << std::fixed << std::setprecision(4)
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",orderQty:" << orderQty
                << ",orderType:" << (int)orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",creditPositionType:" << (int)creditPositionType
                << ",orderLotType:" << (int)orderLotType
                << ",counterAccount:" << counterAccount
                << ",contractId:" << contractId
                << ",isCovered:" << isCovered
                << ",stopPx:" << stopPx
                << ",securityAccount:" << securityAccount
                << ",strategyId:" << strategyId
                << ",strategyType:" << strategyType
                << ",channelId:" << channelId
                << "}";
            return oss.str();
        }
    };

    // 订单回报
    struct OrderReport
    {
        account_t                 account;                    //资金账号
        order_id_t                clientOrderId;              //客户订单号
        order_id_t                orderId;                    //柜台订单编号
        ex_ord_id_t               exchangeOrderId;            //交易所订单编号
        order_id_t                clientBasketId;             //客户篮子单编号
        order_id_t                basketId;                   //柜台篮子单编号
        OrdStatus                 orderStatus;                //订单状态
        symbol_t                  symbol;                     //证券代码
        Market                    market;                     //交易市场
        Side                      side;                       //交易方向
        OpenClose                 openClose;                  //开平方向
        quantity_t                orderQty;                   //订单数量
        OrdType                   orderType;                  //限价或市价类型
        price_d                   price;                      //订单价格
        BusinessType              businessType;               //业务类型
        CreditPositionType        creditPositionType;         //信用头寸类型
        OrderLotType              orderLotType;               //港股报盘类型
        account_t                 counterAccount;             //信用：担保品划转对方账号
        quantity_t                contractId;                 //信用：信用负债合约号，用于还特定合约负债
        bool                      isCovered;                  //期权：是否备兑
        stock_account_t           securityAccount;            //证券账户
        quantity_t                cumQty;                     //累计成交数量
        quantity_t                leavesQty;                  //剩余数量
        dtime                     orderTime;                  //委托时间：yyyyMMddHHmmssSSS
        dtime                     transactTime;               //回报时间：yyyyMMddHHmmssSSS
        rejectNo_t                rejectNo;                   //交易所拒单编号
        reject_text_t             rejectText;                 //拒单原因
        date                      tradingDay;                 //交易日
        amount_d                  grossTradeAmt;              //累计成交金额，（上海市场会直接返回）
        price_d                   avgPrice;                   //成交均价
        strategyId_t              strategyId;                 //策略编号
        StrategyType              strategyType;               //策略类型

    public:
        void SetExchangeOrderId(const char* _exchangeOrderId)
        {
            if (_exchangeOrderId)
            {
                kmemcpy(exchangeOrderId, _exchangeOrderId, 16);
            }
        }
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        void SetRejectText(const char* _rejectText)
        {
            if (_rejectText)
            {
                kmemcpy(rejectText, _rejectText, 50);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "OrderReport:{"
                << std::fixed << std::setprecision(4)
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",exchangeOrderId:" << exchangeOrderId
                << ",clientBasketId:" << clientBasketId
                << ",basketId:" << basketId
                << ",orderStatus:" << (int)orderStatus
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",orderQty:" << orderQty
                << ",orderType:" << (int)orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",creditPositionType:" << (int)creditPositionType
                << ",orderLotType:" << (int)orderLotType
                << ",counterAccount:" << counterAccount
                << ",contractId:" << contractId
                << ",isCovered:" << isCovered
                << ",securityAccount:" << securityAccount
                << ",cumQty:" << cumQty
                << ",leavesQty:" << leavesQty
                << ",orderTime:" << orderTime
                << ",transactTime:" << transactTime
                << ",rejectNo:" << rejectNo
                << ",rejectText:" << rejectText
                << ",tradingDay:" << tradingDay
                << ",grossTradeAmt:" << grossTradeAmt
                << ",avgPrice:" << avgPrice
                << ",strategyId:" << strategyId
                << ",strategyType:" << strategyType
                << "}";
            return oss.str();
        }
    };

    // 成交回报
    struct TradeReport
    {
        account_t                 account;                    //资金账号
        order_id_t                clientOrderId;              //客户订单号
        order_id_t                orderId;                    //柜台订单编号
        order_id_t                clientBasketId;             //客户篮子单编号
        order_id_t                basketId;                   //柜台篮子单编号
        symbol_t                  symbol;                     //证券代码
        Market                    market;                     //交易市场
        Side                      side;                       //交易方向
        OpenClose                 openClose;                  //开平方向
        BusinessType              businessType;               //业务类型
        OrdStatus                 orderStatus;                //订单状态
        trade_id_t                tradeId;                    //成交编号：上交所TrdCnfmID，深交所ReportIndex
        quantity_t                lastQty;                    //本次成交数量
        price_d                   lastPx;                     //本次成交价格
        quantity_t                leavesQty;                  //剩余数量
        quantity_t                cumQty;                     //累计成交量 
        dtime                     tradeTime;                  //成交时间：yyyyMMddHHmmssSSS
        dtime                     transactTime;               //回报时间：yyyyMMddHHmmssSSS
        date                      tradingDay;                 //交易日
        amount_d                  tradeAmt;                   //成交金额，（上海市场会直接返回）
        order_id_t                strategyId;                 //交易策略号、算法母单号
        StrategyType              strategyType;               //策略类型
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetTradeId(const char* _tradeId)
        {
            if (_tradeId)
            {
                kmemcpy(tradeId, _tradeId, 17);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "TradeReport:{"
                << std::fixed << std::setprecision(4)
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",clientBasketId:" << clientBasketId
                << ",basketId:" << basketId
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",businessType:" << (int)businessType
                << ",orderStatus:" << (int)orderStatus
                << ",tradeId:" << tradeId
                << ",lastQty:" << lastQty
                << ",lastPx:" << lastPx
                << ",leavesQty:" << leavesQty
                << ",cumQty:" << cumQty
                << ",tradeTime:" << tradeTime
                << ",transactTime:" << transactTime
                << ",tradingDay:" << tradingDay
                << ",tradeAmt:" << tradeAmt
                << ",strategyId:" << strategyId
                << ",strategyType:" << strategyType
                << "}";
            return oss.str();
        }
    };

    //查询账户资金回报
    struct QueryAccountCashReport
    {
        requestid_t            requestId;               //请求编号
        account_t              account;                 //资金账号
        amount_d               currentBalance;          //资金余额
        amount_d               availableBalance;        //资金可用
        amount_d               withdrawableBalance;     //可取资金
        TransferCashType       transferCashType;        //查询方向，主柜台、双中心查询
        bool                   isSuccess;               //是否成功
        text_t                 text;                    //错误消息
    public:
        void SetText(const char* _text)
        {
            if (_text)
            {
                kmemcpy(text, _text, 50);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "QueryAccountCashReport:{"
                << std::fixed << std::setprecision(4)
                << "requestId:" << requestId
                << ",account:" << account
                << ",currentBalance:" << currentBalance
                << ",availableBalance:" << availableBalance
                << ",withdrawableBalance:" << withdrawableBalance
                << ",transferCashType:" << transferCashType
                << ",isSuccess:" << isSuccess
                << ",text:" << text
                << "}";
            return oss.str();
        }
    };

    // 篮子单子单
    struct NewBasketLeg
    {
        NewBasketLeg()
        {
            memset(this, 0, sizeof(NewBasketLeg));
        }
        order_id_t                clientOrderId;               //客户订单号
        symbol_t                  symbol;                      //证券代码
        Market                    market;                      //交易市场
        Side                      side;                        //交易方向
        OpenClose                 openClose;                   //开平方向
        quantity_t                orderQty;                    //订单数量
        OrdType                   orderType;                   //限价或市价类型
        price_d                   price;                       //订单价格
        BusinessType              businessType;                //业务类型
        CreditPositionType        creditPositionType;          //信用头寸类型
        OrderLotType              orderLotType;                //港股报盘类型
        account_t                 counterAccount;              //信用：担保品划转对方账号
        contractId_t              contractId;                  //信用：信用负债合约号，用于还特定合约负债
        bool                      isCovered;                   //期权：是否备兑
        stock_account_t           securityAccount;             //证券账户
        price_d                   stopPx;                      //止损价
        unsigned int              channelId;                   //交易通道(可空:0)
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "NewBasketLeg:{"
                << std::fixed << std::setprecision(4)
                << "clientOrderId:" << clientOrderId
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",orderQty:" << (int)orderQty
                << ",orderType:" << (int)orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",creditPositionType:" << (int)creditPositionType
                << ",orderLotType:" << (int)orderLotType
                << ",counterAccount:" << counterAccount
                << ",contractId:" << contractId
                << ",isCovered:" << isCovered
                << ",securityAccount:" << securityAccount
                << ",stopPx:" << stopPx
                << ",channelId:" << channelId
                << "}";
            return oss.str();
        }
    };

    // 篮子单
    struct NewBasketOrder :public IBasket
    {
        NewBasketOrder()
        {
            memset(this, 0, sizeof(NewBasketOrder));
        }
        NewBasketOrder(char* buffer, size_t ilen)
        {
            auto off = getOff();
            auto tSize = sizeof(NewBasketLeg);
            size_t count = (ilen - off) / tSize;
            kmemcpy(this, buffer, off);
            for (size_t i = 0; i < count; i++)
            {
                NewBasketLeg leg{};
                kmemcpy(&leg, buffer + off + i * tSize, tSize);
                orders.push_back(leg);
            }
        }
        account_t                   account;                   //资金账号
        order_id_t                  clientBasketId;            //客户篮子单编号
        basket_name_t               basketName;                //篮子名称
        std::vector<NewBasketLeg>   orders;                    //所有子单
    public:
        size_t getOff()
        {
            return My_offset(NewBasketOrder, orders);
        }
        std::string getBuffer() override
        {
            auto off = getOff();
            auto tSize = sizeof(NewBasketLeg);
            auto len = off + (unsigned long)tSize * orders.size();
            char* buff = new char[len];
            kmemcpy(buff, this, off);
            for (size_t i = 0; i < orders.size(); i++)
            {
                NewBasketLeg leg = orders[i];
                kmemcpy(buff + off + i * tSize, &leg, tSize);
            }
            return std::string(buff, len);
        }
        void push_back(NewBasketLeg& leg)
        {
            orders.push_back(leg);
        }
        void SetBasketName(const char* _basketName)
        {
            if (_basketName)
            {
                kmemcpy(basketName, _basketName, 20);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "NewBasketOrder:{"
                << "account:" << account
                << ",clientBasketId:" << clientBasketId
                << ",basketName:" << basketName
                << ",orders:[";
            for (auto it = orders.begin(); it != orders.end(); it++)
            {
                oss << it->tostring();
                if (it + 1 != orders.end())
                {
                    oss << ",";
                }
            }
            oss << "]}";
            return oss.str();
        }
    };

    // 篮子子单回报
    struct BasketReportLeg
    {
        order_id_t                  clientOrderId;             //客户订单号
        order_id_t                  orderId;                   //柜台订单编号
        OrdStatus                   orderStatus;               //订单状态
        symbol_t                    symbol;                    //证券代码
        Market                      market;                    //交易市场
        Side                        side;                      //交易方向
        OpenClose                   openClose;                 //开平方向
        quantity_t                  orderQty;                  //订单数量
        OrdType                     orderType;                 //限价或市价类型
        price_d                     price;                     //订单价格
        BusinessType                businessType;              //业务类型
        CreditPositionType          creditPositionType;        //信用头寸类型
        OrderLotType                orderLotType;              //港股报盘类型
        account_t                   counterAccount;            //信用：担保品划转对方账号
        contractId_t                contractId;                //信用：信用负债合约号，用于还特定合约负债
        bool                        isCovered;                 //期权：是否备兑
        stock_account_t             securityAccount;           //证券账户
        dtime                       orderTime;                 //委托时间：yyyyMMddHHmmssSSS
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                memcpy(symbol, _symbol, 20);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "BasketReportLeg:{"
                << std::fixed << std::setprecision(4)
                << "clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",orderStatus:" << orderStatus
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",orderQty:" << orderQty
                << ",orderType:" << orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",creditPositionType:" << (int)creditPositionType
                << ",orderLotType:" << (int)orderLotType
                << ",counterAccount:" << counterAccount
                << ",contractId:" << contractId
                << ",isCovered:" << isCovered
                << ",securityAccount:" << securityAccount
                << ",orderTime:" << orderTime
                << "}";
            return oss.str();
        }
    };

    //篮子回报
    struct BasketReport :public IBasket
    {
        BasketReport()
        {
        }
        BasketReport(char* buffer, size_t ilen)
        {
            auto off = getOff();
            auto tSize = sizeof(BasketReportLeg);
            size_t count = (ilen - off) / tSize;
            memcpy((void*)this, buffer, off);
            for (size_t i = 0; i < count; i++)
            {
                BasketReportLeg leg{};
                memcpy(&leg, buffer + off + i * tSize, tSize);
                reports.push_back(leg);
            }
        }
        account_t                    account;                  //资金账号
        order_id_t                   clientBasketId;           //客户篮子单编号
        order_id_t                   basketId;                 //柜台篮子单编号，由后台生成
        basket_name_t                basketName;               //篮子名称
        dtime                        transactTime;             //回报时间：yyyyMMddHHmmssSSS
        std::vector<BasketReportLeg> reports;                  //所有子单
    public:
        size_t getOff()
        {
            return My_offset(BasketReport, reports);
        }
        std::string getBuffer() override
        {
            auto off = getOff();
            auto tSize = sizeof(BasketReportLeg);
            auto len = off + tSize * reports.size();
            char* buff = new char[len];
            memcpy(buff, (void*)this, off);
            for (size_t i = 0; i < reports.size(); i++)
            {
                BasketReportLeg leg = reports[i];
                memcpy(buff + off + i * tSize, &leg, tSize);
            }
            return std::string(buff, len);
        }
        void push_back(BasketReportLeg& leg)
        {
            reports.push_back(leg);
        }
        void SetbasketName(const char* _basketName)
        {
            if (_basketName)
            {
                memcpy(basketName, _basketName, 20);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "BasketReport:{"
                << "account:" << account
                << ",clientBasketId:" << clientBasketId
                << ",basketId:" << basketId
                << ",basketName:" << basketName
                << ",transactTime:" << transactTime
                << ",reports:[";
            for (auto it = reports.begin(); it != reports.end(); it++)
            {
                oss << it->tostring();
                if (it + 1 != reports.end())
                {
                    oss << ",";
                }
            }
            oss << "]}";
            return oss.str();
        }
    };

    // 撤单请求
    struct OrderCancelRequest
    {
        account_t                    account;                  //资金账号
        order_id_t                   clientOrderId;            //客户撤单订单编号
        order_id_t                   origClientOrderId;        //原始委托订单编号
        order_id_t                   origOrderId;              //原始委托柜台订单编号
        order_id_t                   basketId;                 //柜台篮子单编号
    public:
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "OrderCancelRequest:{"
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",origClientOrderId:" << origClientOrderId
                << ",origOrderId:" << origOrderId
                << ",basketId:" << basketId
                << "}";
            return oss.str();
        }
    };

    // 撤单拒绝
    struct OrderCancelReject
    {
        account_t                    account;                  //资金账号
        order_id_t                   clientOrderId;            //客户撤单订单编号，如果是篮子撤单则为内部生成的子单撤单请求号
        order_id_t                   origClientOrderId;        //原始委托订单编号
        order_id_t                   origOrderId;              //原始委托柜台订单编号
        order_id_t                   clientBasketId;           //客户篮子单编号
        order_id_t                   basketId;                 //柜台篮子单编号
        order_id_t                   execId;                   //回报全局唯一编号
        rejectNo_t                   rejectNo;                 //交易所拒单编号
        reject_text_t                rejectText;               //拒单原因
        OrdStatus                    orderStatus;              //订单状态
        dtime                        transactTime;             //回报时间：yyyyMMddHHmmssSSS
    public:
        void SetRejectText(const char* _rejectText)
        {
            if (_rejectText)
            {
                kmemcpy(rejectText, _rejectText, 50);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "OrderCancelReject:{"
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",origClientOrderId:" << origClientOrderId
                << ",origOrderId:" << origOrderId
                << ",clientBasketId:" << clientBasketId
                << ",basketId:" << basketId
                << ",execId:" << execId
                << ",rejectNo:" << rejectNo
                << ",rejectText:" << rejectText
                << ",orderStatus:" << (int)orderStatus
                << ",transactTime:" << transactTime
                << "}";
            return oss.str();
        }
    };

    // 大宗订单
    struct BlockSingleOrder
    {
        BlockSingleOrder()
        {
            memset(this, 0, sizeof(BlockSingleOrder));
        }
        account_t                    account;                  //资金账号
        order_id_t                   clientOrderId;            //客户订单号
        symbol_t                     symbol;                   //证券代码
        Market                       market;                   //交易市场
        Side                         side;                     //交易方向
        quantity_t                   orderQty;                 //订单数量
        OrdType                      orderType;                //限价或市价类型
        price_d                      price;                    //订单价格
        BusinessType                 businessType;             //业务类型
        counter_seat_no_t            counterPbuId;             //大宗：对方席位号
        contract_no_t                contractNo;               //大宗：约定号
        StockLiquidityType           liquidityType;            //大宗：受限状态，默认因为非受限股
        contact_name_t               contactName;              //大宗：联系人
        contact_phone_t              contactPhone;             //大宗：联系电话
        stock_account_t              securityAccount;          //证券账户
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetCounterPbuId(const char* _counterPbuId)
        {
            if (_counterPbuId)
            {
                kmemcpy(counterPbuId, _counterPbuId, 17);
            }
        }
        void SetContractNo(const char* _contractNo)
        {
            if (_contractNo)
            {
                kmemcpy(contractNo, _contractNo, 8);
            }
        }
        void SetContactName(const char* _contactName)
        {
            if (_contactName)
            {
                kmemcpy(contactName, _contactName, 12);
            }
        }
        void SetContactPhone(const char* _contactPhone)
        {
            if (_contactPhone)
            {
                kmemcpy(contactPhone, _contactPhone, 30);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "BlockSingleOrder:{"
                << std::fixed << std::setprecision(4)
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",market:" << (int)market
                << ",symbol:" << symbol
                << ",side:" << (int)side
                << ",orderQty:" << orderQty
                << ",orderType:" << (int)orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",counterPbuId:" << counterPbuId
                << ",contractNo:" << contractNo
                << ",liquidityType:" << (int)liquidityType
                << ",contactName:" << contactName
                << ",contactPhone:" << contactPhone
                << ",securityAccount:" << securityAccount
                << "}";
            return oss.str();
        }
    };

    // 大宗订单回报
    struct BlockOrderReport
    {
        account_t                    account;                  //资金账号
        order_id_t                   clientOrderId;            //客户订单号
        order_id_t                   orderId;                  //柜台订单编号
        ex_ord_id_t                  exchangeOrderId;          //交易所订单编号
        OrdStatus                    orderStatus;              //订单状态
        symbol_t                     symbol;                   //证券代码
        Market                       market;                   //交易市场
        Side                         side;                     //交易方向
        OpenClose                    openClose;                //开平方向
        quantity_t                   orderQty;                 //订单数量
        OrdType                      orderType;                //限价或市价类型
        price_d                      price;                    //订单价格
        BusinessType                 businessType;             //业务类型
        counter_seat_no_t            counterPbuId;             //大宗：对方席位号
        contract_no_t                contractNo;               //大宗：约定号
        StockLiquidityType           liquidityType;            //大宗：受限状态，默认因为非受限股
        contact_name_t               contactName;              //大宗：联系人
        contact_phone_t              contactPhone;             //大宗：联系电话
        stock_account_t              securityAccount;          //证券账户
        quantity_t                   cumQty;                   //累计成交数量
        quantity_t                   leavesQty;                //剩余数量
        dtime                        orderTime;                //委托时间：yyyyMMddHHmmssSSS
        dtime                        transactTime;             //回报时间：yyyyMMddHHmmssSSS
        rejectNo_t                   rejectNo;                 //交易所拒单编号
        reject_text_t                rejectText;               //拒单原因
    public:
        void SetExchangeOrderId(const char* _exchangeOrderId)
        {
            if (_exchangeOrderId)
            {
                kmemcpy(exchangeOrderId, _exchangeOrderId, 16);
            }
        }
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetCounterPbuId(const char* _counterPbuId)
        {
            if (_counterPbuId)
            {
                kmemcpy(counterPbuId, _counterPbuId, 17);
            }
        }
        void SetContractNo(const char* _contractNo)
        {
            if (_contractNo)
            {
                kmemcpy(contractNo, _contractNo, 8);
            }
        }
        void SetContactName(const char* _contactName)
        {
            if (_contactName)
            {
                kmemcpy(contactName, _contactName, 12);
            }
        }
        void SetContactPhone(const char* _contactPhone)
        {
            if (_contactPhone)
            {
                kmemcpy(contactPhone, _contactPhone, 30);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        void SetRejectText(const char* _rejectText)
        {
            if (_rejectText)
            {
                kmemcpy(rejectText, _rejectText, 50);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "BlockOrderReport:{"
                << std::fixed << std::setprecision(4)
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",exchangeOrderId:" << exchangeOrderId
                << ",orderStatus:" << (int)orderStatus
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",orderQty:" << orderQty
                << ",orderType:" << (int)orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",counterPbuId:" << counterPbuId
                << ",contractNo:" << contractNo
                << ",liquidityType:" << (int)liquidityType
                << ",contactName:" << contactName
                << ",contactPhone:" << contactPhone
                << ",securityAccount:" << securityAccount
                << ",cumQty:" << cumQty
                << ",leavesQty:" << leavesQty
                << ",orderTime:" << orderTime
                << ",transactTime:" << transactTime
                << ",rejectNo:" << rejectNo
                << ",rejectText:" << rejectText
                << "}";
            return oss.str();
        }
    };

    //上海指定交易和深圳转托管请求
    struct DesignationOrderRequest
    {
        account_t                    account;                  //资金账号
        order_id_t                   clientOrderId;            //客户订单编号
        symbol_t                     symbol;                   //证券代码；上海指定登记（799999），指定撤销（799998）
        Market                       market;                   //交易市场
        stock_account_t              securityAccount;          //证券账户
        pbuCode_t                    pbuCode;                  //席位号
        DesignationTransType         transType;                //指定类型
        branchCode_t                 branchCode;               //营业部代码
        quantity_t                   orderQty;                 //深圳转托管：订单数量
        pbuCode_t                    transfereePbuCode;        //深圳转托管：转入交易单元代码
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        void SetPbuCode(const char* _pbuCode)
        {
            if (_pbuCode)
            {
                kmemcpy(pbuCode, _pbuCode, 8);
            }
        }
        void SetBranchCode(const char* _branchCode)
        {
            if (_branchCode)
            {
                kmemcpy(branchCode, _branchCode, 8);
            }
        }
        void SetTransfereePbuCode(const char* _transfereePbuCode)
        {
            if (_transfereePbuCode)
            {
                kmemcpy(transfereePbuCode, _transfereePbuCode, 8);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "DesignationOrderRequest:{"
                << std::fixed << std::setprecision(4)
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",securityAccount:" << securityAccount
                << ",pbuCode:" << pbuCode
                << ",transType:" << (int)transType
                << ",branchCode:" << branchCode
                << ",orderQty:" << orderQty
                << ",transfereePbuCode:" << transfereePbuCode
                << "}";
            return oss.str();
        }
    };

    //上海指定交易和深圳转托管请求回报
    struct DesignationOrderReport
    {
        account_t                    account;                  //资金账号
        order_id_t                   clientOrderId;            //客户订单编号
        order_id_t                   orderId;                  //柜台订单编号
        symbol_t                     symbol;                   //证券代码
        Market                       market;                   //交易市场
        OrdStatus                    orderStatus;              //订单状态
        stock_account_t              securityAccount;          //证券账户
        pbuCode_t                    pbuCode;                  //席位号
        branchCode_t                 branchCode;               //营业部代码
        DesignationTransType         transType;                //指定类型
        quantity_t                   orderQty;                 //深圳转托管：订单数量
        pbuCode_t                    transfereePbuCode;        //深圳转托管：转入交易单元代码
        rejectNo_t                   rejectNo;                 //交易所拒单编号
        reject_text_t                rejectText;               //拒单原因
        dtime                        transactTime;             //回报时间：yyyyMMddHHmmssSSS
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        void SetPbuCode(const char* _pbuCode)
        {
            if (_pbuCode)
            {
                kmemcpy(pbuCode, _pbuCode, 8);
            }
        }
        void SetBranchCode(const char* _branchCode)
        {
            if (_branchCode)
            {
                kmemcpy(branchCode, _branchCode, 8);
            }
        }
        void SetTransfereePbuCode(const char* _transfereePbuCode)
        {
            if (_transfereePbuCode)
            {
                kmemcpy(transfereePbuCode, _transfereePbuCode, 8);
            }
        }
        void SetRejectText(const char* _rejectText)
        {
            if (_rejectText)
            {
                kmemcpy(rejectText, _rejectText, 50);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "DesignationOrderReport:{"
                << "account:" << account
                << std::fixed << std::setprecision(4)
                << ",clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",orderStatus:" << (int)orderStatus
                << ",securityAccount:" << securityAccount
                << ",pbuCode:" << pbuCode
                << ",branchCode:" << branchCode
                << ",transType:" << (int)transType
                << ",orderQty:" << orderQty
                << ",transfereePbuCode:" << transfereePbuCode
                << ",rejectNo:" << rejectNo
                << ",rejectText:" << rejectText
                << ",transactTime:" << transactTime
                << "}";
            return oss.str();
        }
    };

    //网络密码
    struct PWDServiceOrderRequest
    {
        account_t                    account;                  //资金账号
        order_id_t                   clientOrderId;            //客户订单编号
        symbol_t                     symbol;                   //证券代码
        Market                       market;                   //交易市场
        stock_account_t              securityAccount;          //证券账户
        pbuCode_t                    pbuCode;                  //席位号
        branchCode_t                 branchCode;               //营业部代码
        PasswordServiceType          seviceType;               //密码操作
        validation_code_t            validationCode;           //激活码
        branchCode_t                 branchPrefix;             //营业部前缀
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        void SetPbuCode(const char* _pbuCode)
        {
            if (_pbuCode)
            {
                kmemcpy(pbuCode, _pbuCode, 8);
            }
        }
        void SetBranchCode(const char* _branchCode)
        {
            if (_branchCode)
            {
                kmemcpy(branchCode, _branchCode, 8);
            }
        }
        void SetValidationCode(const char* _validationCode)
        {
            if (_validationCode)
            {
                kmemcpy(validationCode, _validationCode, 20);
            }
        }
        void SetBranchPrefix(const char* _branchPrefix)
        {
            if (_branchPrefix)
            {
                memcpy(branchPrefix, _branchPrefix, 8);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "PWDServiceOrderRequest:{"
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",securityAccount:" << securityAccount
                << ",pbuCode:" << pbuCode
                << ",branchCode:" << branchCode
                << ",seviceType:" << (int)seviceType
                << ",validationCode:" << validationCode
                << "}";
            return oss.str();
        }
    };

    //网络密码回报
    struct PWDServicOrderReport
    {
        account_t                    account;                  //资金账号
        order_id_t                   clientOrderId;            //客户订单编号
        order_id_t                   orderId;                  //柜台订单编号
        symbol_t                     symbol;                   //证券代码
        Market                       market;                   //交易市场
        stock_account_t              securityAccount;          //证券账户
        pbuCode_t                    pbuCode;                  //席位号
        branchCode_t                 branchCode;               //营业部代码
        PasswordServiceType          seviceType;               //密码操作
        validation_code_t            validationCode;           //激活码
        rejectNo_t                   rejectNo;                 //交易所拒单编号
        reject_text_t                rejectText;               //拒单原因
        dtime                        transactTime;             //回报时间：yyyyMMddHHmmssSSS
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        void SetPbuCode(const char* _pbuCode)
        {
            if (_pbuCode)
            {
                kmemcpy(pbuCode, _pbuCode, 8);
            }
        }
        void SetBranchCode(const char* _branchCode)
        {
            if (_branchCode)
            {
                kmemcpy(branchCode, _branchCode, 8);
            }
        }
        void SetValidationCode(const char* _validationCode)
        {
            if (_validationCode)
            {
                kmemcpy(validationCode, _validationCode, 20);
            }
        }
        void SetRejectText(const char* _rejectText)
        {
            if (_rejectText)
            {
                kmemcpy(rejectText, _rejectText, 50);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "PWDServicOrderReport:{"
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",securityAccount:" << securityAccount
                << ",pbuCode:" << pbuCode
                << ",branchCode:" << branchCode
                << ",seviceType:" << (int)seviceType
                << ",validationCode:" << validationCode
                << ",rejectNo:" << rejectNo
                << ",rejectText:" << rejectText
                << ",transactTime:" << transactTime
                << "}";
            return oss.str();
        }
    };

    //资金调拨请求
    struct BankTransferCashRequest
    {
        order_id_t                   clientOrderId;            //请求号
        account_t                    account;                  //资金账号
        Currency                     currency;                 //币种
        BankTransferSide             side;                     //调拨方向
        amount_d                     transferAmount;           //调拨金额
        password_t                   cashPassword;             //资金密码
        password_t                   bankPassword;             //银行密码
        char                         bankNo[30];               //银行代号
    public:
        void SetCashPassword(const char* _cashPassword)
        {
            if (_cashPassword)
            {
                kmemcpy(cashPassword, _cashPassword, 30);
            }
        }
        void SetBankPassword(const char* _bankPassword)
        {
            if (_bankPassword)
            {
                kmemcpy(bankPassword, _bankPassword, 30);
            }
        }
        void SetBankNo(const char* _bankNo)
        {
            if (_bankNo)
            {
                kmemcpy(bankNo, _bankNo, 30);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "TransferCashRequest:{"
                << std::fixed << std::setprecision(4)
                << "clientOrderId:" << clientOrderId
                << ",account:" << account
                << ",currency:" << (int)currency
                << ",side:" << (int)side
                << ",transferAmount:" << transferAmount
                << ",cashPassword:" << cashPassword
                << ",bankPassword:" << bankPassword
                << ",bankNo:" << bankNo
                << "}";
            return oss.str();
        }
    };

    //资金调拨请求回报
    struct BankTransferCashReport
    {
        order_id_t                   clientOrderId;            //请求号
        order_id_t                   orderId;                  //柜台编号
        account_t                    account;                  //资金账号
        OrdStatus                    status;                   //订单状态 ;完成调拨操作的一半PARTIALLY_FILLED;全部完成FILLED
        Currency                     currency;                 //币种
        BankTransferSide             side;                     //调拨方向
        amount_d                     transferAmount;           //调拨金额
        std::string                  rejectText;               //拒单原因
        dtime                        transactTime;             //回报时间：yyyyMMddHHmmssSSS
    public:
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "TransferCashReport:{"
                << std::fixed << std::setprecision(4)
                << "clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",account:" << account
                << ",status:" << (int)status
                << ",currency:" << (int)currency
                << ",side:" << (int)side
                << ",transferAmount:" << transferAmount
                << ",rejectText:" << rejectText
                << ",transactTime:" << transactTime
                << "}";
            return oss.str();
        }
    };

    //股份调拨请求                                                 
    struct TransferPositionRequest
    {
        order_id_t                   clientOrderId;            //请求号
        account_t                    account;                  //资金账号
        TransferSide                 side;                     //调拨方向
        symbol_t                     symbol;                   //证券代码
        Market                       market;                   //交易市场
        quantity_t                   transferQty;              //调拨数量
        stock_account_t              securityAccount;          //证券账户
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "TransferPositionRequest:{"
                << "clientOrderId:" << clientOrderId
                << ",account:" << account
                << ",side:" << (int)side
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",transferQty:" << transferQty
                << ",securityAccount:" << securityAccount
                << "}";
            return oss.str();
        }
    };

    //股份调拨请求回报
    struct TransferPositionReport
    {
        order_id_t                   clientOrderId;            //请求号
        order_id_t                   orderId;                  //柜台编号
        account_t                    account;                  //资金账号
        OrdStatus                    status;                   //订单状态
        TransferSide                 side;                     //调拨方向
        symbol_t                     symbol;                   //证券代码
        Market                       market;                   //交易市场
        quantity_t                   transferQty;              //调拨数量
        reject_text_t                rejectText;               //拒单原因
        stock_account_t              securityAccount;          //证券账户
        dtime                        transactTime;             //回报时间：yyyyMMddHHmmssSSS
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                kmemcpy(symbol, _symbol, 20);
            }
        }
        void SetRejectText(const char* _rejectText)
        {
            if (_rejectText)
            {
                kmemcpy(rejectText, _rejectText, 50);
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                kmemcpy(securityAccount, _securityAccount, 13);
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "TransferPositionReport:{"
                << "clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",account:" << account
                << ",status:" << (int)status
                << ",side:" << (int)side
                << ",symbol:" << symbol
                << ",market:" << (int)market
                << ",transferQty:" << transferQty
                << ",rejectText:" << rejectText
                << ",securityAccount:" << securityAccount
                << ",transactTime:" << transactTime
                << "}";
            return oss.str();
        }
    };

    //主柜台/双中心资金调拨请求
    struct TwoMarketTransferCashRequest
    {
        order_id_t              clientOrderId;           //请求号
        account_t               account;                 //资金账号
        Currency                currency;                //币种
        TransferSide            side;                    //调拨方向
        amount_d                amount;                  //调拨金额
        TransferCashType        transferCashType;        //调拨类型
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "TwoMarketTransferCashRequest:{"
                << "clientOrderId:" << clientOrderId
                << ",account:" << account
                << ",currency:" << (int)currency
                << ",side:" << (int)side
                << ",amount:" << amount
                << ",transferCashType:" << transferCashType
                << "}";
            return oss.str();
        }
    };

    //双中心资金调拨回报
    struct TwoMarketTransferCashReport
    {
        order_id_t              clientOrderId;           //请求号
        order_id_t              orderId;                 //柜台编号
        account_t               account;                 //资金账号
        OrdStatus               status;                  //订单状态
        Currency                currency;                //币种
        TransferSide            side;                    //调拨方向
        amount_d                amount;                  //调拨金额
        amount_d                beforeAmount;            //调拨前可用金额
        amount_d                postAmount;              //调拨后可用金额
        TransferCashType        transferCashType;        //调拨类型
        TwoMarketDirection      direction;               //调拨方
        std::string             rejectText;              //拒单原因
        dtime                   transactTime;            //回报时间：yyyyMMddHHmmssSSS
    public:
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "TwoMarketTransferCashReport:{"
                << "clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",account:" << account
                << ",status:" << (int)status
                << ",currency:" << (int)currency
                << ",side:" << (int)side
                << ",amount:" << amount
                << ",beforeAmount:" << beforeAmount
                << ",postAmount:" << postAmount
                << ",transferCashType:" << transferCashType
                << ",direction:" << (int)direction
                << ",rejectText:" << rejectText
                << ",transactTime:" << transactTime
                << "}";
            return oss.str();
        }
    };

}
#endif // !KMAX_MSG