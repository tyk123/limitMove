/*-----------------------------------------------------------------------
 Copyright (c) 开源证券，保留所有权利。

 功能：
    为客户端提供接口及库的工程。
 修改：

-----------------------------------------------------------------------*/

#ifndef KMAX_STRATEGY
#define KMAX_STRATEGY

#include <cstddef>
#include <kmax_types.h>
#include <kmax_defines.h>
#include <sstream>
#include <vector>
#include <iomanip>

namespace kmax
{
    // 算法参数
    struct AlgoParameter
    {
        AlgoParameter()
        {
            memset(this, 0, sizeof(AlgoParameter));
        }
        name_t                algoSupplier;            //算法厂商名称
        name_t                algoName;                //算法名称
        timespan              startTime;               //开始时间(HHmmss)
        timespan              endTime;                 //结束时间(HHmmss)
        trdalgoParam_t        param;                   //参数(Json格式)
    public:
        void SetAlgoSupplier(const char* _algoSupplier)
        {
            if (_algoSupplier)
            {
                strncpy(algoSupplier, _algoSupplier, sizeof(algoSupplier));
            }
        };
        void SetAlgoName(const char* _algoName)
        {
            if (_algoName)
            {
                strncpy(algoName, _algoName, sizeof(algoName));
            }
        }
        void SetParam(const char* _param)
        {
            if (_param)
            {
                strncpy(param, _param, sizeof(param));
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "AlgoParameter:{"
                << "algoSupplier:" << arr_tostring(algoSupplier)
                << ",algoName:" << arr_tostring(algoName)
                << ",startTime:" << startTime
                << ",endTime:" << endTime
                << ",param:" << arr_tostring(param)
                << "}";
            return oss.str();
        }
    };

    // 算法单
    struct AlgoParentSingleOrder
    {
        AlgoParentSingleOrder()
        {
            memset(this, 0, sizeof(AlgoParentSingleOrder));
        }
        account_t               account;                 //资金账号
        order_id_t              clientOrderId;           //客户订单号
        symbol_t                symbol;                  //证券代码
        Market                  market;                  //交易市场
        Side                    side;                    //交易方向
        OpenClose               openClose;               //开平方向
        quantity_t              orderQty;                //订单数量
        OrdType                 orderType;               //限价或市价类型
        price_d                 price;                   //订单价格
        BusinessType            businessType;            //业务类型
        CreditPositionType      creditPositionType;      //信用头寸类型
        OrderLotType            orderLotType;            //港股报盘类型
        AlgoParameter           algoParams;              //算法参数
        stock_account_t         securityAccount;         //证券账户
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                strncpy(symbol, _symbol, sizeof(symbol));
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                strncpy(securityAccount, _securityAccount, sizeof(securityAccount));
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "AlgoSingleOrder:{"
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",market:" << (int)market
                << ",symbol:" << arr_tostring(symbol)
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",orderQty:" << orderQty
                << ",orderType:" << (int)orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",creditPositionType:" << (int)creditPositionType
                << ",orderLotType:" << (int)orderLotType
                << ",algoParams:" << algoParams.tostring()
                << ",securityAccount:" << arr_tostring(securityAccount)
                << "}";
            return oss.str();
        }
    };

    //算法母单回报
    struct AlgoParentOrderReport
    {
        account_t               account;                 //资金账号
        order_id_t              clientOrderId;           //客户订单号
        order_id_t              orderId;                 //平台的订单号
        order_str_t             exOrderId;               //算法系统生成的id
        symbol_t                symbol;                  //证券代码
        Market                  market;                  //交易市场
        Side                    side;                    //交易方向
        OpenClose               openClose;               //开平方向
        quantity_t              orderQty;                //订单数量
        OrdType                 orderType;               //限价或市价类型
        price_d                 price;                   //订单价格
        BusinessType            businessType;            //业务类型
        CreditPositionType      creditPositionType;      //信用头寸类型
        OrderLotType            orderLotType;            //港股报盘类型
        quantity_t              cumQty;                  //累计成交数量
        quantity_t              leavesQty;               //剩余数量
        price_d                 avgPrice;                //成交均价
        price_d                 lastPx;                  //本次成交价格
        quantity_t              lastQty;                 //本次成交量
        amount_d                lastTradeAmt;            //本次成交金额		
        AlgoStatus              algoStatus;              //算法母单状态
        AlgoParameter           algoParams;              //算法参数
        stock_account_t         securityAccount;         //证券账户
        std::string             rejectText;              //拒单原因
        dtime                   orderTime;               //委托时间：yyyyMMddHHmmssSSS
        dtime                   transactTime;            //回报时间：yyyyMMddHHmmssSSS
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                strncpy(symbol, _symbol, sizeof(symbol));
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                strncpy(securityAccount, _securityAccount, sizeof(securityAccount));
            }
        }
        void SetExOrderId(const char* _exOrderId)
        {
            if (_exOrderId)
            {
                memset(exOrderId, 0, sizeof(order_str_t));
                strncpy(exOrderId, _exOrderId, sizeof(order_str_t));
            }
        }
        void SetAlgoParameter(const AlgoParameter& orh)
        {
            strncpy(algoParams.algoSupplier, orh.algoSupplier, sizeof(name_t));
            strncpy(algoParams.algoName, orh.algoName, sizeof(name_t));
            strncpy(algoParams.param   , orh.param   , sizeof(trdalgoParam_t));
            algoParams.startTime = orh.startTime;
            algoParams.endTime   = orh.endTime;
        }

        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "AlgoParentOrderReport:{"
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",exOrderId:" << arr_tostring(exOrderId)
                << ",market:" << (int)market
                << ",symbol:" << arr_tostring(symbol)
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",orderQty:" << orderQty
                << ",orderType:" << (int)orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",creditPositionType:" << (int)creditPositionType
                << ",orderLotType:" << (int)orderLotType                
                << ",cumQty:" << cumQty
                << ",leavesQty:" << leavesQty
                << ",avgPrice:" << avgPrice
                << ",lastPx:" << lastPx
                << ",lastQty:" << lastQty
                << ",lastTradeAmt:" << lastTradeAmt
                << ",algoStatus:" << (int)algoStatus
                << ",algoParams:" << algoParams.tostring()
                << ",securityAccount:" << arr_tostring(securityAccount)
                << ",rejectText:" << rejectText.c_str()
                << ",orderTime:" << orderTime
                << ",transactTime:" << transactTime
                << "}";
            return oss.str();
        }
    };

    // 算法子单回报
    struct AlgoOrderReport
    {
        account_t               account;                 //资金账号
        order_id_t              clientOrderId;           //客户订单号
        order_id_t              orderId;                 //柜台订单编号
        ex_ord_id_t             exchangeOrderId;         //交易所订单编号
        order_id_t              clientBasketId;          //客户篮子单编号
        order_id_t              basketId;                //柜台篮子单编号
        OrdStatus               orderStatus;             //订单状态
        order_id_t              execId;                  //回报全局唯一编号
        ExecType                execType;                //执行类型
        symbol_t                symbol;                  //证券代码
        Market                  market;                  //交易市场
        Side                    side;                    //交易方向
        OpenClose               openClose;               //开平方向
        quantity_t              orderQty;                //订单数量
        OrdType                 orderType;               //限价或市价类型
        price_d                 price;                   //订单价格
        BusinessType            businessType;            //业务类型
        CreditPositionType      creditPositionType;      //信用头寸类型
        OrderLotType            orderLotType;            //港股报盘类型
        stock_account_t         securityAccount;         //证券账户
        AlgoParameter           algoParams;              //算法参数
        order_id_t              parentOrderId;           //母单号
        quantity_t              cumQty;                  //累计成交数量
        quantity_t              leavesQty;               //剩余数量
        dtime                   orderTime;               //委托时间：yyyyMMddHHmmssSSS
        dtime                   transactTime;            //回报时间：yyyyMMddHHmmssSSS
        reject_text_t           rejectText;              //拒单原因
    public:
        void SetExchangeOrderId(const char* _exchangeOrderId)
        {
            if (_exchangeOrderId)
            {
                strncpy(exchangeOrderId, _exchangeOrderId, sizeof(ex_ord_id_t));
            }
        }
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                strncpy(symbol, _symbol, sizeof(symbol_t));
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                strncpy(securityAccount, _securityAccount, sizeof(stock_account_t));
            }
        }
        void SetRejectText(const char* _rejectText)
        {
            if (_rejectText)
            {
                strncpy(rejectText, _rejectText, sizeof(reject_text_t));
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "AlgoOrderReport:{"
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",exchangeOrderId:" << exchangeOrderId
                << ",clientBasketId:" << clientBasketId
                << ",basketId:" << basketId
                << ",orderStatus:" << (int)orderStatus
                << ",execId:" << execId
                << ",execType:" << (int)execType
                << ",symbol:" << arr_tostring(symbol)
                << ",market:" << (int)market
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",orderQty:" << orderQty
                << ",orderType:" << (int)orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",creditPositionType:" << (int)creditPositionType
                << ",orderLotType:" << (int)orderLotType
                << ",securityAccount:" << arr_tostring(securityAccount)
                << ",algoParams:" << algoParams.tostring()
                << ",parentOrderId:" << parentOrderId
                << ",cumQty:" << cumQty
                << ",leavesQty:" << leavesQty
                << ",orderTime:" << orderTime
                << ",transactTime:" << transactTime
                << ",rejectText:" << arr_tostring(rejectText)
                << "}";
            return oss.str();
        }
    };

    // 算法成交回报
    struct AlgoTradeReport
    {
        account_t               account;                 //资金账号
        order_id_t              clientOrderId;           //客户订单号
        order_id_t              orderId;                 //柜台订单编号
        order_id_t              clientBasketId;          //客户篮子单编号
        order_id_t              basketId;                //柜台篮子单编号
        order_id_t              parentOrderId;           //母单号
        symbol_t                symbol;                  //证券代码
        Market                  market;                  //交易市场
        Side                    side;                    //交易方向
        OpenClose               openClose;               //开平方向
        BusinessType            businessType;            //业务类型
        order_id_t              execId;                  //回报全局唯一编号
        ExecType                execType;                //执行类型
        OrdStatus               orderStatus;             //子单状态
        trade_id_t              tradeId;                 //成交编号：上交所TrdCnfmID，深交所ReportIndex
        quantity_t              lastQty;                 //本次成交数量
        price_d                 lastPx;                  //本次成交价格
        quantity_t              leavesQty;               //剩余数量
        quantity_t              cumQty;                  //累计成交量
        dtime                   tradeTime;               //成交时间：yyyyMMddHHmmssSSS
        dtime                   transactTime;            //回报时间：yyyyMMddHHmmssSSS
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                strncpy(symbol, _symbol, sizeof(symbol));
            }
        }
        void SetTradeId(const char* _tradeId)
        {
            if (_tradeId)
            {
                strncpy(tradeId, _tradeId, sizeof(tradeId));
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "AlgoTradeReport:{"
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",clientBasketId:" << clientBasketId
                << ",basketId:" << basketId
                << ",parentOrderId:" << parentOrderId
                << ",symbol:" << arr_tostring(symbol)
                << ",market:" << (int)market
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",businessType:" << (int)businessType
                << ",execId:" << execId
                << ",execType:" << execType
                << ",orderStatus:" << (int)orderStatus
                << ",tradeId:" << tradeId
                << ",lastQty:" << lastQty
                << ",lastPx:" << lastPx
                << ",leavesQty:" << leavesQty
                << ",cumQty:" << cumQty
                << ",tradeTime:" << tradeTime
                << ",transactTime:" << transactTime
                << "}";
            return oss.str();
        }
    };
    
    struct AlgoSubOrderTradeReport //子单合并回报
    {
        account_t               account;                 //资金账号
        order_id_t              clientOrderId;           //平台订单号
        order_id_t              orderId;                 //柜台订单编号
        order_str_t             exOrderId;               //系统订单编号
        OrdStatus               orderStatus;             //订单状态
        symbol_t                symbol;                  //证券代码
        Market                  market;                  //交易市场
        Side                    side;                    //交易方向
        OpenClose               openClose;               //开平方向
        quantity_t              orderQty;                //订单数量
        OrdType                 orderType;               //限价或市价类型
        price_d                 price;                   //订单价格
        BusinessType            businessType;            //业务类型
        CreditPositionType      creditPositionType;      //信用头寸类型
        OrderLotType            orderLotType;            //港股报盘类型
        stock_account_t         securityAccount;         //股东账户
        quantity_t              cumQty;                  //累计成交数量
        quantity_t              leavesQty;               //剩余数量
        dtime                   orderTime;               //委托时间：yyyyMMddHHmmssSSS
        dtime                   transactTime;            //回报时间：yyyyMMddHHmmssSSS
        rejectNo_t              rejectNo;                //交易所拒单编号
        std::string             rejectText;              //拒单原因

        trade_id_t              tradeId;                 //成交编号：上交所TrdCnfmID，深交所ReportIndex
        quantity_t              lastQty;                 //本次成交数量
        price_d                 lastPx;                  //本次成交价格
        amount_d                tradeAmt;                //本次成交金额
        dtime                   tradeTime;               //本次成交时间：yyyyMMddHHmmssSSS
        order_id_t              parentOrderId;           //算法母单号

    public:
        void SetExOrderId(const char* _exOrderId)
        {
            if (_exOrderId)
            {
                strncpy(exOrderId, _exOrderId, sizeof(order_str_t));
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                strncpy(securityAccount, _securityAccount, sizeof(stock_account_t));
            }
        }
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                strncpy(symbol, _symbol, sizeof(symbol_t));
            }
        }
        void SetTradeId(const char* _tradeId)
        {
            if (_tradeId)
            {
                strncpy(tradeId, _tradeId, sizeof(trade_id_t));
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "OrderTradeReport:{"
                << std::fixed << std::setprecision(4)
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",exOrderId:" << arr_tostring(exOrderId)
                << ",orderStatus:" << orderStatus
                << ",symbol:" << arr_tostring(symbol)
                << ",market:" << market
                << ",side:" << side
                << ",openClose:" << openClose
                << ",orderQty:" << orderQty
                << ",orderType:" << orderType
                << ",price:" << price
                << ",businessType:" << businessType
                << ",creditPositionType:" << creditPositionType
                << ",orderLotType:" << orderLotType
                << ",securityAccount:" << arr_tostring(securityAccount)
                << ",cumQty:" << cumQty
                << ",leavesQty:" << leavesQty
                << ",orderTime:" << orderTime
                << ",transactTime:" << transactTime
                << ",rejectNo:" << rejectNo
                << ",rejectText:" << rejectText.c_str()
                << ",tradeId:" << tradeId
                << ",lastQty:" << lastQty
                << ",lastPx:" << lastPx
                << ",tradeAmt:" << tradeAmt
                << ",tradeTime:" << tradeTime
                << ",parentOrderId:" << parentOrderId
                << "}";
            return oss.str();
        }
    };

    // 算法篮子子单
    struct AlgoOrderLeg
    {
        order_id_t              clientOrderId;           //客户订单号
        order_id_t              orderId;                 //订单号：后台自动生成唯一编号
        Market                  market;                  //交易市场
        symbol_t                symbol;                  //证券代码
        Side                    side;                    //交易方向
        OpenClose               openClose;               //开平方向
        quantity_t              orderQty;                //订单数量
        OrdType                 orderType;               //限价或市价类型
        price_d                 price;                   //订单价格
        BusinessType            businessType;            //业务类型
        CreditPositionType      creditPositionType;      //信用头寸类型
        OrderLotType            orderLotType;            //港股报盘类型
        stock_account_t         securityAccount;         //证券账户
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                strncpy(symbol, _symbol, sizeof(symbol_t));
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                strncpy(securityAccount, _securityAccount, sizeof(stock_account_t));
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << ",AlgoOrderLeg:{"
                << ",clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",market:" << (int)market
                << ",symbol:" << arr_tostring(symbol)
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",orderQty:" << orderQty
                << ",orderType:" << (int)orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",creditPositionType:" << (int)creditPositionType
                << ",orderLotType:" << (int)orderLotType
                << ",securityAccount:" << arr_tostring(securityAccount)
                << "}";
            return oss.str();
        }
    };

    //算法篮子
    struct AlgoBasketOrder
    {
        AlgoBasketOrder()
        {
        }
        AlgoBasketOrder(char* buffer, size_t ilen)
        {
            auto off = getOff();
            auto tSize = sizeof(AlgoOrderLeg);
            auto count = (ilen - off) / tSize;
            memcpy(this, buffer, off);
            for (size_t i = 0; i < count; i++)
            {
                AlgoOrderLeg leg{};
                memcpy(&leg, buffer + off + i * tSize, tSize);
                orders.push_back(leg);
            }
        }
        account_t               account;                 //资金账号
        order_id_t              clientBasketId;          //客户篮子单编号
        order_id_t              basketId;                //柜台篮子单编号，由后台生成
        basket_name_t           basketName;              //篮子名称
        AlgoParameter           algoParams;              //算法参数
        std::vector<AlgoOrderLeg> orders;
    public:
        size_t getOff()
        {
            return My_offset(AlgoBasketOrder, orders);
        }
        std::string getBuffer()
        {
            auto off = getOff();
            auto tSize = sizeof(AlgoOrderLeg);
            auto len = off + tSize * orders.size();
            char* buff = new char[len];
            memcpy(buff, this, off);
            for (size_t i = 0; i < orders.size(); i++)
            {
                AlgoOrderLeg leg = orders[i];
                memcpy(buff + off + i * tSize, &leg, tSize);
            }
            return std::string(buff, len);
        }
        void push_back(AlgoOrderLeg& leg)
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
            oss << ",AlgoBasketOrder:{"
                << "account:" << account
                << ",clientBasketId:" << clientBasketId
                << ",basketId:" << basketId
                << ",basketName:" << arr_tostring(basketName)
                << ",algoParams:" << algoParams.tostring()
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

    // 算法篮子回报Leg
    struct AlgoBasketReportLeg
    {
        order_id_t              clientOrderId;           //客户订单号
        order_id_t              orderId;                 //柜台订单编号
        OrdStatus               orderStatus;             //订单状态
        order_id_t              execId;                  //回报全局唯一编号
        ExecType                execType;                //执行类型
        symbol_t                symbol;                  //证券代码
        Market                  market;                  //交易市场
        Side                    side;                    //交易方向
        OpenClose               openClose;               //开平方向
        quantity_t              orderQty;                //订单数量
        OrdType                 orderType;               //限价或市价类型
        price_d                 price;                   //订单价格
        BusinessType            businessType;            //业务类型
        CreditPositionType      creditPositionType;      //信用头寸类型
        OrderLotType            orderLotType;            //港股报盘类型
        stock_account_t         securityAccount;         //证券账户
        quantity_t              cumQty;                  //累计成交数量
        quantity_t              leavesQty;               //剩余数量
        dtime                   orderTime;               //委托时间：yyyyMMddHHmmssSSS
        dtime                   transactTime;            //回报时间：yyyyMMddHHmmssSSS
        rejectNo_t              rejectNo;                //交易所拒单编号
        reject_text_t           rejectText;              //拒单原因
    public:
        void SetSymbol(const char* _symbol)
        {
            if (_symbol)
            {
                strncpy(symbol, _symbol, sizeof(symbol_t));
            }
        }
        void SetSecurityAccount(const char* _securityAccount)
        {
            if (_securityAccount)
            {
                strncpy(securityAccount, _securityAccount, sizeof(stock_account_t));
            }
        }
        void SetRejectText(const char* _rejectText)
        {
            if (_rejectText)
            {
                strncpy(rejectText, _rejectText, sizeof(reject_text_t));
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "AlgoBasketReportLeg:{"
                << "clientOrderId:" << clientOrderId
                << ",orderId:" << orderId
                << ",orderStatus:" << (int)orderStatus
                << ",execId:" << execId
                << ",execType:" << execType
                << ",symbol:" << arr_tostring(symbol)
                << ",market:" << (int)market
                << ",side:" << (int)side
                << ",openClose:" << (int)openClose
                << ",orderQty:" << orderQty
                << ",orderType:" << (int)orderType
                << ",price:" << price
                << ",businessType:" << (int)businessType
                << ",creditPositionType:" << (int)creditPositionType
                << ",orderLotType:" << (int)orderLotType
                << ",securityAccount:" << arr_tostring(securityAccount)
                << ",cumQty:" << cumQty
                << ",leavesQty:" << leavesQty
                << ",orderTime:" << orderTime
                << ",transactTime:" << transactTime
                << ",rejectText:" << arr_tostring(rejectText)
                << "}";
            return oss.str();
        }
    };

    // 算法篮子回报
    struct AlgoBasketReport
    {
        AlgoBasketReport()
        {
        }
        AlgoBasketReport(char* buffer, size_t ilen)
        {
            auto off = getOff();
            auto tSize = sizeof(AlgoBasketReportLeg);
            size_t count = (ilen - off) / tSize;
            memcpy(this, buffer, off);
            for (size_t i = 0; i < count; i++)
            {
                AlgoBasketReportLeg leg{};
                memcpy(&leg, buffer + off + i * tSize, tSize);
                reports.push_back(leg);
            }
        }
        account_t               account;                 //资金账号
        order_id_t              clientBasketId;          //客户篮子单编号
        order_id_t              basketId;                //柜台篮子单编号，由后台生成
        basket_name_t           basketName;              //篮子名称
        AlgoParameter           algoParams;              //算法参数
        dtime                   transactTime;            //回报时间：yyyyMMddHHmmssSSS
        std::vector<AlgoBasketReportLeg> reports;        //所有子单
    public:
        size_t getOff()
        {
            return My_offset(AlgoBasketReport, reports);
        }
        std::string getBuffer()
        {
            auto off = getOff();
            auto tSize = sizeof(AlgoBasketReportLeg);
            auto len = off + tSize * reports.size();
            char* buff = new char[len];
            memcpy(buff, this, off);
            for (size_t i = 0; i < reports.size(); i++)
            {
                AlgoBasketReportLeg leg = reports[i];
                memcpy(buff + off + i * tSize, &leg, tSize);
            }
            return std::string(buff, len);
        }
        void push_back(AlgoBasketReportLeg& leg)
        {
            reports.push_back(leg);
        }
        void SetBasketName(const char* _basketName)
        {
            if (_basketName)
            {
                strncpy(basketName, _basketName, sizeof(basket_name_t));
            }
        }
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "AlgoBasketReport:{"
                << "account:" << account
                << ",clientBasketId:" << clientBasketId
                << ",basketId:" << basketId
                << ",basketName:" << arr_tostring(basketName)
                << ",algoParams:" << algoParams.tostring()
                << ",transactTime:" << transactTime
                << "reports:[";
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

    // 算法操作请求
    struct AlgoActionRequest
    {
        AlgoActionRequest()
        {
            memset(this, 0, sizeof(AlgoActionRequest));
        }
        account_t                 account;                //资金账号
        order_id_t                clientOrderId;          //客户撤单订单编号
        order_id_t                origClientOrderId;      //原始委托订单编号
        order_id_t                origOrderId;            //原始委托柜台订单编号
        AlgoActionType            actionType;             //算法操作类型
    public:
        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "AlgoActionRequest:{"
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",origClientOrderId:" << origClientOrderId
                << ",oriOrderId:" << origOrderId
                << ",actionType:" << (int)actionType
                << "}";
            return oss.str();
        }
    };

    // 算法操作拒绝
    struct AlgoActionReject
    {
        account_t                 account;                //资金账号
        order_id_t                clientOrderId;          //客户撤单订单编号，如果是篮子撤单则为内部生成的子单撤单请求号
        order_id_t                origClientOrderId;      //原始委托订单编号
        order_id_t                origOrderId;            //原始柜台订单编号
        AlgoActionType            actionType;             //算法操作类型
        std::string               rejectText;             //拒单原因
        AlgoStatus                algoStatus;             //订单状态
        dtime                     transactTime;           //回报时间：yyyyMMddHHmmssSSS

        std::string tostring() const
        {
            std::ostringstream oss;
            oss << "AlgoParentOrderActionReject:{"
                << "account:" << account
                << ",clientOrderId:" << clientOrderId
                << ",origClientOrderId:" << origClientOrderId
                << ",origOrderId:" << origOrderId
                << ",actionType:" << (int)actionType
                << ",rejectText:" << rejectText.c_str()
                << ",algoStatus:" << (int)algoStatus
                << ",transactTime:" << transactTime
                << "}";
            return oss.str();
        }
    };
}
#endif // !KMAX_STRATEGY
