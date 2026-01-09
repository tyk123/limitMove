#pragma once




#include <iostream>

#include "kmax_api.h"
#include "queue.h"


// 买
int Buy(const char* symbol, double price, int volume, kmax::order_id_t* out);
// 卖
int Sell(const char* symbol, double price, int volume, kmax::order_id_t* out);
// 撤单
int DeleteOrder(kmax::order_id_t origClientOrderId, kmax::order_id_t origOrderId);
// 查询主柜台资金
int ReqQryAccountCash();
// 查询资金信息
int ReqQryBalance();
// 双中心资金调拨 
int ReqTwoMarketTransferCash();
// 等待交易数据就绪
void WaitTDReady();






class CTSSpi : public kmax::KMAXSpi
{
public:
	CTSSpi( kmax::KMAXApi* api );
	virtual ~CTSSpi();

private:
	kmax::KMAXApi* m_pApi;
	kmax::order_id_t m_nOrderRef;
	kmax::requestid_t m_nRequestID;
	kmax::account_t m_accountId;
	kmax::securityAccount_t m_securityAccount;
	bool m_bReady;

#define printObj(obj)__printObj(obj,__func__);
private:
	template<class T>
	void __printObj(T obj, std::string str)
	{
		std::cout << "[" << str << "(" << typeid(T).name() << ")]:" << obj->tostring().c_str() << std::endl;
	}

public:
	int ReqQryClientAccount( );
	int ReqQryClientSecurityAccount();
	int ReqQryBalance();
	int ReqQryAccountCash( );
	int ReqQryPosition( );
	int ReqQryTrade( );
	int ReqQryOrder( );
	int ReqTwoMarketTransferCash( const kmax::TransferSide side, const kmax::amount_d amount, const kmax::TransferCashType transferCashType );
	int ReqOrderInsert(kmax::Side direction, const char* symbol, double price, int volume, kmax::order_id_t* out);
	int ReqOrderDelete(kmax::order_id_t origClientOrderId, kmax::order_id_t origOrderId);
	std::string GetIPAddress( );
	std::string GetMACAddress( );
	bool IsReady( ) { return this->m_bReady; };
	std::string to_string( kmax::OrdStatus orderstatus );
public:
	/**
		 * @brief 登录响应回调,调用方应在登录成功之后进行后续操作
		 *
		 * @param response 登录回报
		 */
	virtual void OnLogin(const kmax::LoginResponse* response) noexcept;

	/**
	 * @brief 算法平台登录响应回调,调用方应在登录成功之后进行后续操作
	 *
	 * @param response 算法平台登录回报
	 */
	virtual void OnLoginAlgoPlatform(const kmax::LoginAlgoPlatformResponse* response) noexcept;

	/**
	 * @brief 注销响应回调
	 *
	 * @param response 注销回报
	 */
	virtual void OnLogout(const kmax::LogoutResponse* response) noexcept;

	/**
	 * @brief 委托回报响应
	 *
	 * @param report 订单回报
	 */
	virtual void OnOrderEvent(const kmax::OrderReport* report) noexcept;

	/**
	 * @brief 算法母单回报响应
	 *
	 * @param report 算法母单回报
	 */
	virtual void OnAlgoParentOrderEvent(const kmax::AlgoParentOrderReport* report) noexcept;

	/**
	 * @brief 算法操作拒绝响应
	 *
	 * @param report 算法操作拒绝回报
	 */
	virtual void OnAlgoActionReject(const kmax::AlgoActionReject* report) noexcept;

	/**
	 * @brief 成交回报响应
	 *
	 * @param report 成交回报
	 */
	virtual void OnTradeEvent(const kmax::TradeReport* report) noexcept;

	/**
	 * @brief 持仓回报响应
	 *
	 * @param report 持仓回报
	 */
	virtual void OnPositionReport(const kmax::PositionReport* report) noexcept;

	/**
	 * @brief 资金回报响应
	 *
	 * @param report 资金回报
	 */
	virtual void OnBalanceReport(const kmax::BalanceReport* report) noexcept;

	/**
	 * @brief 撤单被拒绝回报响应
	 *
	 * @param cancelReject 撤单拒绝
	 */
	virtual void OnCancelReject(const kmax::OrderCancelReject* cancelReject) noexcept;

	/**
	 * @brief 资金调拨请求回报响应
	 *
	 * @param report 资金调拨请求回报
	 */
	virtual void OnTransferCash(const kmax::BankTransferCashReport* report) noexcept;

	/**
	 * @brief 双中心资金调拨回报响应
	 *
	 * @param report 双中心资金调拨回报
	 */
	virtual void OnTwoMarketTransferCash(const kmax::TwoMarketTransferCashReport* report) noexcept;

	/**
	 * @brief 账户资金查询返回结果
	 *
	 * @param list 资金查询回报列表
	 */
	virtual void OnQueryBalance(const kmax::BalanceReportList* list) noexcept;

	/**
	 * @brief 委托查询返回结果
	 *
	 * @param list 委托查询回报列表
	 */
	virtual void OnQueryOrder(const kmax::OrderReportList* list) noexcept;

	/**
	 * @brief 持仓查询返回结果
	 *
	 * @param list 持仓查询回报列表
	 */
	virtual void OnQueryPosition(const kmax::PositionReportList* list) noexcept;

	/**
	 * @brief 成交回报查询返回结果
	 *
	 * @param list 成交查询回报列表
	 */
	virtual void OnQueryTrade(const kmax::TradeReportList* list) noexcept;

	/**
	 * @brief 算法母单回报查询返回结果
	 *
	 * @param list 算法母单回报列表
	 */
	virtual void OnAlgoParentOrder(const kmax::AlgoParentOrderReportList* list) noexcept;

	/**
	 * @brief 双中心调拨订单回报查询返回结果
	 *
	 * @param list 双中心调拨订单回报列表
	 */
	virtual void OnQueryTmFundTransferOrder(const kmax::TmFundTransferOrderReportList* list) noexcept;

	/**
	 * @brief 柜台（主，双中心）资金查询返回结果
	 *
	 * @param list 柜台（主，双中心）资金查询结果
	 */
	virtual void OnQueryAccountCash(const kmax::QueryAccountCashReport* report) noexcept;

	/**
	 * @brief 可交易证券列表查询返回结果
	 *
	 * @param report 可交易证券
	 */
	virtual void OnQueryTradingSecurity(const kmax::TradingSecurityReport* report) noexcept;

	/**
	 * @brief 非交易证券列表查询返回结果
	 *
	 * @param report 非交易证券
	 */
	virtual void OnQueryNonTradingSecurity(const kmax::NonTradingSecurityReport* report) noexcept;

	/**
	 * @brief 系统错误信息
	 *
	 * @param systemError 系统错误信息
	 */
	virtual void OnSystemError(const kmax::SystemError* systemError) noexcept;

	/**
	* @brief 客户资金查询返回结果
	*
	* @param report 客户证券账户查询报告
	*/
	virtual void OnQueryClientSecurityAccount(const kmax::QueryClientSecurityAccountReport* report) noexcept;

	/**
	* @brief 新股申购额度查询返回结果
	*
	* @param list 新股申购额度回报
	*/
	virtual void OnIPOQuotaReport(const kmax::IPOQuotaReportList* list) noexcept;

	/**
	* @brief 账户基本信息查询返回结果
	*
	* @param list 账户基本信息回报
	*/
	virtual void OnQueryClientAccountReport(const kmax::AccountInfoList* list) noexcept;

};

