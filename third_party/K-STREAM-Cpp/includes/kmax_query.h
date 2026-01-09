/*-----------------------------------------------------------------------
 Copyright (c) 开源证券，保留所有权利。

 功能：
	为客户端提供接口及库的工程。
 修改：

-----------------------------------------------------------------------*/

#ifndef KMAX_QUERYMSG
#define KMAX_QUERYMSG

#include <vector>
#include <sstream>
#include <kmax_defines.h>
#include <kmax_trade.h>
#include <kmax_types.h>
#include <typeinfo>
#include <iomanip>

namespace kmax
{
	//股卡状态查询请求
	struct QuerySecurityAccountRequest
	{
		requestid_t              requestId;              //请求号
		account_t                account;                //资金账号
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QuerySecurityAccountRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< "}";
			return oss.str();
		}
	};

	//股卡状态
	struct SecurityAccountReport
	{
		account_t                account;                //资金账号
		Market                   market;                 //市场
		stock_account_t          securityAccount;        //证券账户
		pbuCode_t                pbuCode;                //席位号
		ShareHolderStatus        status;                 //股东卡状态
		ConnectionStatus         connStatus;             //连接状态
	public:
		void SetSecurityAccoun(const char* _securityAccount)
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

		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "SecurityAccountReport:{"
				<< "account:" << account
				<< ",market:" << market
				<< ",securityAccount:" << securityAccount
				<< ",pbuCode:" << pbuCode
				<< ",status:" << status
				<< ",connStatus:" << connStatus
				<< "}";
			return oss.str();
		}
	};

	//资金查询请求
	struct QueryBalanceRequest
	{
		requestid_t              requestId;               //请求号
		account_t                account;                 //资金账号
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryBalanceRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< "}";
			return oss.str();
		}
	};

	//资金回报
	struct BalanceReport
	{
		account_t                account;                   //资金账号
		amount_d                 initialBalance;            //期初资金
		amount_d                 availableBalance;          //可用资金
		amount_d                 hKAvailableBalance;        //港股可用资金
		amount_d                 marketValue;               //证券市值
		amount_d                 totalAsset;                //总资产
		amount_d                 cashAsset;                 //现金资产
		amount_d                 withdrawableBalance;       //可取资金
		amount_d                 margin;                    //保证金(期货、期权)
		amount_d                 availableMargin;           //可用保证金
		amount_d                 usedMarginByCombStrategy;  //组合占用保证金
		amount_d                 normalBorrowingCash;       //普通头寸可融资金
		amount_d                 specialBorrowingCash;      //专项头寸可融资金
		date                     tradingDay;                //交易日
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "BalanceReport:{"
				<< std::fixed << std::setprecision(3)
				<< "account:" << account
				<< ",initialBalance:" << initialBalance
				<< ",availableBalance:" << availableBalance
				<< ",hKAvailableBalance:" << hKAvailableBalance
				<< ",marketValue:" << marketValue
				<< ",totalAsset:" << totalAsset
				<< ",cashAsset:" << cashAsset
				<< ",withdrawableBalance:" << withdrawableBalance
				<< ",margin:" << margin
				<< ",availableMargin:" << availableMargin
				<< ",usedMarginByCombStrategy:" << usedMarginByCombStrategy
				<< ",normalBorrowingCash:" << normalBorrowingCash
				<< ",specialBorrowingCash:" << specialBorrowingCash
				<< ",tradingDay:" << tradingDay
				<< "}";
			return oss.str();
		}
	};

	//持仓查询请求
	struct QueryPositionRequest
	{
		requestid_t              requestId;              //请求号
		account_t                account;                //资金账号
		symbol_t                 symbol;                 //证券代码
	public:
		void SetSymbol(const char* _symbol)
		{
			if (_symbol)
			{
				kmemcpy(symbol, _symbol, 20);
			}
		}
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryPositionRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< ",symbol:" << symbol
				<< "}";
			return oss.str();
		}
	};

	//持仓回报
	struct PositionReport
	{
		account_t                account;                //资金账号
		symbol_t                 symbol;                 //证券代码
		Market                   market;                 //交易市场
		SecurityPositionType     positionType;           //持仓类型
		Side                     side;                   //交易方向；买卖方向，期权
		quantity_t               yesterdayQty;           //昨仓（日初持仓）
		quantity_t               availableQty;           //可用数量
		quantity_t               lastestQty;             //最新数量
		quantity_t               frozenQty;              //冻结数量
		amount_d                 margin;                 //保证金(期货、期权)
		price_d                  costPrice;              //成本价
		amount_d                 profitAndLoss;          //损益
		quantity_t               combinationQty;         //组合数量
		OptionPositionType       optionPositionType;     //期权持仓类型
		CallOrPut                callOrPut;              //认购或认沽
		quantity_t               openQty;                //开仓量
		quantity_t               closeQty;               //平仓量
		date                     tradingDay;             //交易日
		amount_d                 marketValue;            //市值
		securityAccount_t        securityAccount;        //证券账号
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
				memcpy(securityAccount, _securityAccount, 13);
			}
		}
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "PositionReport:{"
				<< std::fixed << std::setprecision(3)
				<< "account:" << account
				<< ",symbol:" << symbol
				<< ",market:" << (int)market
				<< ",positionType:" << (int)positionType
				<< ",side:" << (int)side
				<< ",yesterdayQty:" << yesterdayQty
				<< ",availableQty:" << availableQty
				<< ",lastestQty:" << lastestQty
				<< ",frozenQty:" << frozenQty
				<< ",margin:" << margin
				<< ",costPrice:" << costPrice
				<< ",profitAndLoss:" << profitAndLoss
				<< ",combinationQty:" << combinationQty
				<< ",optionPositionType:" << (int)optionPositionType
				<< ",callOrPut:" << (int)callOrPut
				<< ",openQty:" << openQty
				<< ",closeQty:" << closeQty
				<< ",tradingDay:" << tradingDay
				<< ",securityAccount:" << securityAccount
				<< "}";
			return oss.str();
		}
	};

	//成交查询请求
	struct QueryTradeRequest
	{
		requestid_t              requestId;              //请求号
		account_t                account;                //资金账号
		order_id_t               clientOrderId;          //客户订单号
		order_id_t               orderId;                //柜台订单编号
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryTradeRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< ",clientOrderId:" << clientOrderId
				<< ",orderId:" << orderId
				<< "}";
			return oss.str();
		}
	};

	//查询柜台（主，双中心）资金请求
	struct QueryAccountCashRequest
	{
		requestid_t              requestId;              //请求号
		account_t                account;                //资金账号
		TransferCashType         transferCashType;       //资金调拨类型
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryAccountCashRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< ",transferCashType:" << (int)transferCashType
				<< "}";
			return oss.str();
		}
	};

	//查询双中心调拨订单
	struct QueryTmFundTransferOrderRequest
	{
		requestid_t              requestId;              //请求号
		account_t                account;                //资金账号 
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryTmFundTransferOrderRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< "}";
			return oss.str();
		}
	};

	//委托查询请求
	struct QueryOrderRequest
	{
		requestid_t              requestId;              //请求号
		account_t                account;                //资金账号
		order_id_t               clientOrderId;          //客户订单号
		order_id_t               orderId;                //柜台订单编号
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryOrderRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< ",clientOrderId:" << clientOrderId
				<< ",orderId:" << orderId
				<< "}";
			return oss.str();
		}
	};

	//查询主柜台资金请求
	struct QueryMainDeskBalanceRequest {
		int64_t                  requestId;               //请求号
		account_t                account;                 //资金账号
	};

	//主柜台资金查询回报
	struct MainDeskBalanceReport
	{
		int64_t                 requestId;                //请求号
		bool                    isSuccess;                //是否成功
		BalanceReport           report;                   //资金回报
		text_t                  text;                     //错误消息
	};

	//查询主柜台持仓请求                                      
	struct QueryMainDeskPositionRequest
	{
		int64_t                 requestId;                //请求号
		account_t               account;                  //资金账号
		text_t                  symbol;                   //证券代码
	};
	//持仓查询回报                                                  
	struct MainDeskPositionReportList
	{
		int64_t                 requestId;               //请求号
		bool                    isSuccess;               //是否成功
		bool                    isLast;                  //资金回报
		std::vector<PositionReport> reports;             //持仓报告
		text_t                  text;                    //错误消息
	};

	//查询双中心对端资金                                              
	struct QueryPeerBalanceRequest
	{
		int64_t                 requestId;               //请求号
		account_t               account;                 //资金账号
	};

	//双中心对端资金查询回报
	struct PeerBalanceReport
	{
		int64_t                 requestId;               //请求号
		bool                    isSuccess;               //是否成功
		BalanceReport           report;                  //资金回报
		text_t                  text;                    //错误消息
	};

	//查询可交易证券列表                                              
	struct QueryTradingSecurityRequest
	{
		requestid_t             requestId;               //请求号
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryTradingSecurityRequest:{"
				<< "requestId:" << requestId
				<< "}";
			return oss.str();
		}
	};

	//可交易证券
	struct TradingSecurity :public IData
	{
		symbol_t                mdSymbol;               //证券代码(带交易所代码)
		Market                  market;                 //证券市场
		symbol_t                symbol;                 //证券代码
		symbol_name_t           name;                   //证券名称
		quantity_t              buyLotSize;             //限价买数量单位
		quantity_t              sellLotSize;            //限价卖数量单位
		dtime                   modifyTime;             //编辑时间
		//追加字段
		bool                    isDelisted;             //是否退市
		Exchange                exchange;               //交易所
		SecurityCategory        securityCategory;       //证券类别
		SecuritySecCategory     securitySecCategory;    //证券二级分类
		quantity_t              minQty;                 //限价申报数量下限
		quantity_t              buyMaxQty;              //限价买申报数量上限
		quantity_t              sellMaxQty;             //限价卖申报数量上限
		price_d                 tickSize;               //价格档位
		quantity_t              marketBuyMaxQty;        //市价最大买入数量
		quantity_t              marketSellMaxQty;       //市价最大卖出数量
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "TradingSecurity:{"
				<< "mdSymbol:" << mdSymbol
				<< ",market:" << market
				<< ",symbol:" << symbol
				<< ",name:" << name
				<< ",buyLotSize:" << buyLotSize
				<< ",sellLotSize:" << sellLotSize
				<< ",modifyTime:" << modifyTime
				<< ",isDelisted:" << isDelisted
				<< ",exchange:" << exchange
				<< ",securityCategory:" << securityCategory
				<< ",securitySecCategory:" << securitySecCategory
				<< ",minQty:" << minQty
				<< ",buyMaxQty:" << buyMaxQty
				<< ",sellMaxQty:" << sellMaxQty
				<< ",tickSize:" << tickSize
				<< ",marketBuyMaxQty:" << marketBuyMaxQty
				<< ",marketSellMaxQty:" << marketSellMaxQty
				<< "}";
			return oss.str();
		}
		void SetMdSymbol(const char* _mdSymbol)
		{
			if (_mdSymbol)
			{
				kmemcpy(mdSymbol, _mdSymbol, 20);
			}
		}
		void SetSymbol(const char* _symbol)
		{
			if (_symbol)
			{
				kmemcpy(symbol, _symbol, 20);
			}
		}
		void SetName(const char* _name)
		{
			if (_name)
			{
				kmemcpy(name, _name, 16);
			}
		}
	private:
		std::string GetKey() override
		{
			return mdSymbol;
		}
		int64_t GetUpdateTime() override
		{
			return modifyTime;
		}
	};

	//查询可交易证券列表回报
	struct TradingSecurityReport
	{
		int64_t                 requestId;           //请求编号
		bool                    isSuccess;           //是否成功
		bool                    isLast;              //是否最后一条
		int64_t                 totalCount;          //总条数
		std::vector<TradingSecurity> reports;        //可交易证券代码集合
		text_t                  text;                //错误消息
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "TradingSecurityReport:{"
				<< "requestId:" << requestId
				<< ",isSuccess:" << isSuccess
				<< ",isLast:" << isLast
				<< ",count:" << reports.size()
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
		void SetText(const char* _text)
		{
			if (_text)
			{
				kmemcpy(text, _text, 50);
			}
		}
	};

	//查询非交易证券列表                                            
	struct QueryNonTradingSecurityRequest
	{
		requestid_t             requestId;              //请求号
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryNonTradingSecurityRequest:{"
				<< "requestId:" << requestId
				<< "}";
			return oss.str();
		}
	};

	//非交易证券
	struct NonTradingSecurity :public IData
	{
		symbol_t                mdSymbol;               //证券代码(带交易所代码)
		Market                  market;                 //证券市场
		symbol_t                symbol;                 //证券代码
		symbol_name_t           name;                   //证券名称
		symbol_t                underlyingMdsymbol;     //标的代码（带交易代码）
		symbol_t                underlyingSymbol;       //标的代码
		dtime                   updateTime;             //更新时间
		NonTradingType          nonTradingType;         //非交易类型
		price_d                 lastPrice;              //价格
		quantity_t              highQty;                //最大报单数量
		quantity_t              lowQty;                 //最小报单数量
		quantity_t              lotSize;                //买入单位
		price_d                 tickSize;               //最小价差
		SecurityCategory        securityCategory;       //证券类别
		SecuritySecCategory     securitySecCategory;    //证券二级分类
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "NonTradingSecurity:{"
				<< "mdSymbol:" << mdSymbol
				<< ",market:" << (int)market
				<< ",symbol:" << symbol
				<< ",stockName:" << name
				<< ",underlyingMdsymbol:" << underlyingMdsymbol
				<< ",underlyingSymbol:" << underlyingSymbol
				<< ",nonTradingType:" << nonTradingType
				<< ",updateTime:" << updateTime
				<< "}";
			return oss.str();
		}
		void SetMdSymbol(const char* _mdSymbol)
		{
			if (_mdSymbol)
			{
				kmemcpy(mdSymbol, _mdSymbol, 20);
			}
		}
		void SetSymbol(const char* _symbol)
		{
			if (_symbol)
			{
				kmemcpy(symbol, _symbol, 20);
			}
		}
		void SetName(const char* _name)
		{
			if (_name)
			{
				kmemcpy(name, _name, 16);
			}
		}
		void SetUnderlyingMdsymbol(const char* _underlyingMdsymbol)
		{
			if (_underlyingMdsymbol)
			{
				kmemcpy(underlyingMdsymbol, _underlyingMdsymbol, 20);
			}
		}
		void SetUnderlyingSymbol(const char* _underlyingSymbol)
		{
			if (_underlyingSymbol)
			{
				kmemcpy(underlyingSymbol, _underlyingSymbol, 20);
			}
		}
	private:
		std::string GetKey() override
		{
			return mdSymbol;
		}
		int64_t GetUpdateTime() override
		{
			return updateTime;
		}
	};

	//查询非交易证券列表回报
	struct NonTradingSecurityReport
	{
		int64_t                 requestId;          //请求编号
		bool                    isSuccess;          //是否成功
		bool                    isLast;             //是否最后一条
		int64_t                 totalCount;         //总条数
		std::vector<NonTradingSecurity> reports;    //非交易证券集合
		text_t                  text;               //错误消息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "NonTradingSecurityReport:{"
				<< "requestId:" << requestId
				<< ",isSuccess:" << isSuccess
				<< ",isLast:" << isLast
				<< ",count:" << reports.size()
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
		void SetText(const char* _text)
		{
			if (_text)
			{
				kmemcpy(text, _text, 50);
			}
		}
	};

	//算法母单查询
	struct QueryAlgoParentOrderRequest
	{
		int64_t                 requestId;               //请求号
		account_t               account;                 //资金账号
		order_id_t              clientOrderId;           //客户订单号
		order_id_t              orderId;                 //柜台订单编号
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryAlgoParentOrderRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< ",clientOrderId:" << clientOrderId
				<< ",orderId:" << orderId
				<< "}";
			return oss.str();
		}
	};

	//历史算法母单查询
	struct QueryHistoryAlgoParentOrderRequest
	{
		int64_t                requestId;              //请求编号
		int64_t                account;                //资金账户
		int64_t                clientOrderId;          //客户订单号
		int64_t                orderId;                //柜台订单编号
		int64_t                beginDate;              //开始日期(yyyyMMddHHmmssfff)
		int64_t                endDate;                //结束日期(yyyyMMddHHmmssfff)
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryHistoryAlgoParentOrderRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< ",clientOrderId:" << clientOrderId
				<< ",orderId:" << orderId
				<< ",orderId:" << beginDate
				<< ",orderId:" << endDate
				<< "}";
			return oss.str();
		}
	};

	//回报列表
	template<class T>
	struct ReportList
	{
		requestid_t              requestId;              //请求号
		bool                     isSuccess;              //是否成功
		bool                     isLast;                 //是否最后一条
		bool                     isHistory;              //是否历史记录
		char                     text[50];               //回报消息
		std::vector<T>           reports;                //回报集合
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
			oss << typeid(T).name() << "List:{"
				<< "requestId:" << requestId
				<< ",isSuccess:" << isSuccess
				<< ",isLast:" << isLast
				<< ",isHistory:" << isHistory
				<< ",text:" << text
				<< ",count:" << reports.size()
				<< ",reports:[";
			for (auto& it : reports)
			{
				oss << it.tostring()
					<< ",";
			}
			oss << "]}";
			return oss.str();
		}
	};

	//查询证券账号请求
	struct QueryClientSecurityAccountRequest
	{
		int64_t                 requestId;               //请求号
		account_t               account;                 //资金账号
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryClientSecurityAccountRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< "}";
			return oss.str();
		}
	};

	//查询证券账号信息
	struct CsrSecurityAccountInfo
	{
		int64_t                 securityAccountId;        //证券账号编号
		account_t               accountId;                //资金账号
		Market                  market;                   //市场
		securityAccount_t       securityAccount;          //证券账号
		SecurityAccountCategory category;				  //证券账号类型
		SecurityAccountStatus   status;					  //证券账号状态
		DesignationStatus       designationStatus;        //账户指定状态
		void SetSecurityAccount(const char* _securityAccount)
		{
			if (_securityAccount)
			{
				memcpy(securityAccount, _securityAccount, 13);
			}
		}
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "CsrSecurityAccountInfo:{"
				<< "securityAccountId:" << securityAccountId
				<< ",accountId:" << accountId
				<< ",market:" << (int)market
				<< ",securityAccount:" << securityAccount
				<< ",category:" << (int)category
				<< ",status:" << (int)status
				<< ",designationStatus:" << (int)designationStatus
				<< "}";
			return oss.str();
		}
	};

	//查询历史委托请求
	struct QueryHistoryOrderRequest
	{
		requestid_t              requestId;              //请求号
		account_t                account;                //资金账号
		order_id_t               clientOrderId;          //客户订单号
		order_id_t               orderId;                //柜台订单编号
		int64_t                  beginDate;				 //开始日期(yyyyMMddHHmmssfff)
		int64_t                  endDate;		    	 //结束日期(yyyyMMddHHmmssfff)
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryHistoryOrderRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< ",clientOrderId:" << clientOrderId
				<< ",orderId:" << orderId
				<< ",beginDate:" << beginDate
				<< ",endDate:" << endDate
				<< "}";
			return oss.str();
		}
	};

	//查询历史成交请求
	struct QueryHistoryTradeRequest
	{
		requestid_t              requestId;              //请求号
		account_t                account;                //资金账号
		order_id_t               clientOrderId;          //客户订单号
		order_id_t               orderId;                //柜台订单编号
		int64_t                  beginDate;				 //开始日期(yyyyMMddHHmmssfff)
		int64_t                  endDate;		    	 //结束日期(yyyyMMddHHmmssfff)
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryHistoryTradeRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< ",clientOrderId:" << clientOrderId
				<< ",orderId:" << orderId
				<< ",beginDate:" << beginDate
				<< ",endDate:" << endDate
				<< "}";
			return oss.str();
		}
	};

	//查询新股额度请求
	struct QueryIPOQuotaRequest
	{
		requestid_t              requestId;              //请求号
		account_t                account;                //资金账号
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryIPOQuotaRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< "}";
			return oss.str();
		}
	};

	//新股申购额度
	struct IPOQuotaReport
	{
		int64_t                   quotaId;			     //额度编号
		account_t                 account;				 //资金账号
		securityAccount_t		  securityAccount;		 //证券账户
		Market					  market;				 //市场
		quantity_t				  availableQty;			 //可用数量
		amount_d				  starAvailableQuota;    //科创版可申购额度
		int64_t					  registerDate;			 //登记日期
	public:
		void SetSecurityAccount(const char* _securityAccount)
		{
			if (_securityAccount)
			{
				memcpy(securityAccount, _securityAccount, 13);
			}
		}

		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "IPOQuotaReport:{"
				<< "quotaId:" << quotaId
				<< ",account:" << account
				<< ",securityAccount:" << securityAccount
				<< ",market:" << market
				<< ",availableQty:" << availableQty
				<< ",starAvailableQuota:" << starAvailableQuota
				<< ",registerDate:" << registerDate
				<< "}";
			return oss.str();
		}
	};

	//查询交易用户资金账户请求
	struct QueryClientAccountRequest
	{
		requestid_t              requestId;              //请求号
		account_t                account;                //资金账号
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryClientAccountRequest:{"
				<< "requestId:" << requestId
				<< ",account:" << account
				<< "}";
			return oss.str();
		}
	};

	//账户基本信息
	struct AccountInfomation
	{
		account_t                 account;				 //资金账号
		account_name_t    		  accountName;	     	 //账户名称
		AccountType			      accountType;	     	 //账户类型
		AccountStatus			  accountStatus;     	 //账户状态
	public:
		void SetAccountName(const char* _accountName)
		{
			if (_accountName)
			{
				memcpy(accountName, _accountName, 200);
			}
		}
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "CsrAccountInfo:{"
				<< "account:" << account
				<< ",accountName:" << accountName
				<< ",accountType:" << accountType
				<< ",accountStatus:" << accountStatus
				<< "}";
			return oss.str();
		}
	};
}
#endif // !KMAX_QUERYMSG
