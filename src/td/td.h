#pragma once




#include <iostream>

#include "kmax_api.h"
#include "../queue.h"


int Buy(const char* symbol, double price, int volume, kmax::order_id_t* out);

int Sell(const char* symbol, double price, int volume, kmax::order_id_t* out);

int DeleteOrder(kmax::order_id_t origClientOrderId, kmax::order_id_t origOrderId);




class CTSSpi : public kmax::KMAXSpi
{
public:
	CTSSpi( kmax::KMAXApi* api )
	{
		this->m_pApi = api;
		this->m_nOrderRef = 1;
		this->m_nRequestID = 1;
		
		this->m_accountId = 63631105;
		strcpy(this->m_securityAccount, "A740713261");
	}

	virtual ~CTSSpi()
	{

	}

private:
	kmax::KMAXApi* m_pApi;
	kmax::order_id_t m_nOrderRef;
	kmax::requestid_t m_nRequestID;
	kmax::account_t m_accountId;
	kmax::securityAccount_t m_securityAccount;


private:
	int ReqQryClientAccount( )
	{
		kmax::QueryClientAccountRequest req;
		req.requestId = this->m_nRequestID++;

		return this->m_pApi->QueryClientAccount(&req);
	}

	int ReqQryClientSecurityAccount()
	{
		kmax::QueryClientSecurityAccountRequest req;
		req.requestId = this->m_nRequestID++;
		req.account = 63631105;

		return this->m_pApi->QueryClientSecurityAccount(&req);
	}


public:
	int ReqOrderInsert(kmax::Side direction, const char* symbol, double price, int volume, kmax::order_id_t* out)
	{
		kmax::NewSingleOrder newSingleOrder{};
		newSingleOrder.SetSymbol(symbol);
		newSingleOrder.account = this->m_accountId;
		newSingleOrder.clientOrderId = this->m_nOrderRef++;
		*out = newSingleOrder.clientOrderId;
		if (symbol[0] == '6')
			newSingleOrder.market = kmax::Market::SH_A;
		else if (symbol[0] == '0' || symbol[0] == '3')
			newSingleOrder.market = kmax::Market::SZ_A;
		newSingleOrder.side = direction;
		newSingleOrder.orderQty = volume;
		newSingleOrder.orderType = kmax::OrdType::LIMIT;
		newSingleOrder.price = price;
		newSingleOrder.businessType = kmax::BusinessType::Auction;
		newSingleOrder.SetSecurityAccount( this->m_securityAccount );
		newSingleOrder.creditPositionType = kmax::CreditPositionType::Unknown_CreditPositionType;
		newSingleOrder.orderLotType = kmax::OrderLotType::Unknown_HkOrderLotType;
		return this->m_pApi->PlaceOrder(&newSingleOrder);
	}

	int ReqOrderDelete(kmax::order_id_t origClientOrderId, kmax::order_id_t origOrderId)
	{
		kmax::OrderCancelRequest req;
		req.account = this->m_accountId;
		req.clientOrderId = this->m_nOrderRef++;
		req.origClientOrderId = origClientOrderId;
		req.origOrderId = origOrderId;
		req.basketId = 0;
		return this->m_pApi->CancelOrder(&req);
	}

public:
	/**
		 * @brief 登录响应回调,调用方应在登录成功之后进行后续操作
		 *
		 * @param response 登录回报
		 */
	virtual void OnLogin(const kmax::LoginResponse* response) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo"  << std::endl;

		if (response->success)
		{
			this->ReqQryClientSecurityAccount();
		}
	}
	/**
	 * @brief 算法平台登录响应回调,调用方应在登录成功之后进行后续操作
	 *
	 * @param response 算法平台登录回报
	 */
	virtual void OnLoginAlgoPlatform(const kmax::LoginAlgoPlatformResponse* response) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}
	/**
	 * @brief 注销响应回调
	 *
	 * @param response 注销回报
	 */
	virtual void OnLogout(const kmax::LogoutResponse* response) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}
	/**
	 * @brief 委托回报响应
	 *
	 * @param report 订单回报
	 */
	virtual void OnOrderEvent(const kmax::OrderReport* report) noexcept 
	{
		queue_push(report);
	}

	/**
	 * @brief 算法母单回报响应
	 *
	 * @param report 算法母单回报
	 */
	virtual void OnAlgoParentOrderEvent(const kmax::AlgoParentOrderReport* report) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 算法操作拒绝响应
	 *
	 * @param report 算法操作拒绝回报
	 */
	virtual void OnAlgoActionReject(const kmax::AlgoActionReject* report) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 成交回报响应
	 *
	 * @param report 成交回报
	 */
	virtual void OnTradeEvent(const kmax::TradeReport* report) noexcept 
	{
		queue_push(report);
	}
	/**
	 * @brief 持仓回报响应
	 *
	 * @param report 持仓回报
	 */
	virtual void OnPositionReport(const kmax::PositionReport* report) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 资金回报响应
	 *
	 * @param report 资金回报
	 */
	virtual void OnBalanceReport(const kmax::BalanceReport* report) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 撤单被拒绝回报响应
	 *
	 * @param cancelReject 撤单拒绝
	 */
	virtual void OnCancelReject(const kmax::OrderCancelReject* cancelReject) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 资金调拨请求回报响应
	 *
	 * @param report 资金调拨请求回报
	 */
	virtual void OnTransferCash(const kmax::BankTransferCashReport* report) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 双中心资金调拨回报响应
	 *
	 * @param report 双中心资金调拨回报
	 */
	virtual void OnTwoMarketTransferCash(const kmax::TwoMarketTransferCashReport* report) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 账户资金查询返回结果
	 *
	 * @param list 资金查询回报列表
	 */
	virtual void OnQueryBalance(const kmax::BalanceReportList* list) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 委托查询返回结果
	 *
	 * @param list 委托查询回报列表
	 */
	virtual void OnQueryOrder(const kmax::OrderReportList* list) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 持仓查询返回结果
	 *
	 * @param list 持仓查询回报列表
	 */
	virtual void OnQueryPosition(const kmax::PositionReportList* list) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 成交回报查询返回结果
	 *
	 * @param list 成交查询回报列表
	 */
	virtual void OnQueryTrade(const kmax::TradeReportList* list) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 算法母单回报查询返回结果
	 *
	 * @param list 算法母单回报列表
	 */
	virtual void OnAlgoParentOrder(const kmax::AlgoParentOrderReportList* list) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 双中心调拨订单回报查询返回结果
	 *
	 * @param list 双中心调拨订单回报列表
	 */
	virtual void OnQueryTmFundTransferOrder(const kmax::TmFundTransferOrderReportList* list) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 柜台（主，双中心）资金查询返回结果
	 *
	 * @param list 柜台（主，双中心）资金查询结果
	 */
	virtual void OnQueryAccountCash(const kmax::QueryAccountCashReport* report) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 可交易证券列表查询返回结果
	 *
	 * @param report 可交易证券
	 */
	virtual void OnQueryTradingSecurity(const kmax::TradingSecurityReport* report) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 非交易证券列表查询返回结果
	 *
	 * @param report 非交易证券
	 */
	virtual void OnQueryNonTradingSecurity(const kmax::NonTradingSecurityReport* report) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	 * @brief 系统错误信息
	 *
	 * @param systemError 系统错误信息
	 */
	virtual void OnSystemError(const kmax::SystemError* systemError) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	* @brief 客户资金查询返回结果
	*
	* @param report 客户证券账户查询报告
	*/
	virtual void OnQueryClientSecurityAccount(const kmax::QueryClientSecurityAccountReport* report) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
		std::cout << report->tostring() << std::endl;
	}

	/**
	* @brief 新股申购额度查询返回结果
	*
	* @param list 新股申购额度回报
	*/
	virtual void OnIPOQuotaReport(const kmax::IPOQuotaReportList* list) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
	}

	/**
	* @brief 账户基本信息查询返回结果
	*
	* @param list 账户基本信息回报
	*/
	virtual void OnQueryClientAccountReport(const kmax::AccountInfoList* list) noexcept 
	{
		std::cout << __FUNCTION__ << " ----------todo" << std::endl;
		std::cout << list->tostring() << std::endl;
	}

};

