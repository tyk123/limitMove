#include "util_log.h"
#include "utils_common.h"
#include "utils_ip.h"
#include "td.h"
#include "data.h"

kmax::KMAXApi *g_pKMAXApi;
CTSSpi *g_pTDSpi;

// 订单数据更新回调函数指针
extern OrderUpdatedCallback g_orderUpdatedCallback;

// 成交数据更新回调函数指针
extern TradeUpdatedCallback g_tradeUpdatedCallback;

// 持仓数据更新回调函数指针
extern PositionUpdatedCallback g_positionUpdatedCallback;

// 资金数据更新回调函数指针
extern AccountCashUpdatedCallback g_accountCashUpdatedCallback;

// 资金信息数据更新回调函数指针
extern BalanceUpdatedCallback g_balanceUpdatedCallback;

int init_td()
{
	std::string path = "log/";
	path += get_date() + "/";
	g_pKMAXApi = kmax::KMAXApi::CreateApi(path.c_str(), kmax::LogLevel::TRACE, true);
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, g_pKMAXApi->GetVersion());
	g_pKMAXApi->SetEncoding(kmax::Encoding::UTF8);
	g_pTDSpi = new CTSSpi(g_pKMAXApi);
	g_pKMAXApi->RegisterSpi(g_pTDSpi);

	// 192.168.101.29 8C:32:23:0C:73:33
	const std::string strIPAddr = g_pTDSpi->GetIPAddress();
	const std::string strMACAddr = g_pTDSpi->GetMACAddress();
	const std::string strMACAddr2 = removeColonsErase(strMACAddr);
	char text[512] = {0};
	sprintf(text, "PC;IIP=%s;IPORT=5009;LIP=%ss;MAC=%ss;HD=1-0000;PCN=PCName;CPU=CPUNumber;PI=D^NTFS^488G^工作;VOL=8EBA-DE89@K-STREAM;v1.0.6.0",
			strIPAddr.c_str(), strIPAddr.c_str(), strMACAddr2.c_str());

	FMTLOG(fmtlog::INF, "td {} {} {} {} {}", __FUNCTION__, strIPAddr, strMACAddr, strMACAddr2, text);

	kmax::LoginRequest loginRequest;
	loginRequest.clientId = 63631105;
	loginRequest.SetPassword("Admin@123");
	loginRequest.SetLoginURL("tcp://123.58.99.219:6003");
	loginRequest.SetLoginURLSlave("tcp://123.58.99.219:6003");
	loginRequest.SetIP(strIPAddr.c_str());
	loginRequest.SetMac(strMACAddr.c_str());
	loginRequest.SetDisk("WD-WX42D21EP3S1");
	loginRequest.SetText(text);
	loginRequest.nsv = kmax::NetworkServiceVendor::Unicom;

	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, loginRequest.tostring());
	auto errorCode = g_pKMAXApi->Login(&loginRequest);
	return errorCode;
}

int Buy(const char *symbol, double price, int volume, kmax::order_id_t *out)
{
	FMTLOG(fmtlog::INF, "td {} {} {} {}", __FUNCTION__, symbol, price, volume);

	return g_pTDSpi->ReqOrderInsert(kmax::Side::BUY, symbol, price, volume, out);
}

int Sell(const char *symbol, double price, int volume, kmax::order_id_t *out)
{
	FMTLOG(fmtlog::INF, "td {} {} {} {}", __FUNCTION__, symbol, price, volume);
	return g_pTDSpi->ReqOrderInsert(kmax::Side::SELL, symbol, price, volume, out);
}

int DeleteOrder(kmax::order_id_t origClientOrderId, kmax::order_id_t origOrderId)
{
	FMTLOG(fmtlog::INF, "td {} {} {}", __FUNCTION__, origClientOrderId, origOrderId);
	return g_pTDSpi->ReqOrderDelete(origClientOrderId, origOrderId);
}

int ReqQryAccountCash()
{
	FMTLOG(fmtlog::INF, "td {}", __FUNCTION__);
	return g_pTDSpi->ReqQryAccountCash();
}

int ReqQryBalance()
{
	FMTLOG(fmtlog::INF, "td {}", __FUNCTION__);
	return g_pTDSpi->ReqQryBalance();
}

int ReqTwoMarketTransferCash( const uint8_t side, const double amount, const uint8_t transferCashType )
{
	FMTLOG(fmtlog::INF, "td {} {} {} {}", __FUNCTION__, side, amount, transferCashType);
	kmax::TransferSide _side = kmax::TransferSide::UnknownTransferSide;
	if ( side == 1 )
		_side = kmax::TransferSide::TransferIn;
	else if ( side == 2 )
		_side = kmax::TransferSide::TransferOut;

	kmax::TransferCashType _transferCashType = kmax::TransferCashType::UNKNOWN;
	if ( transferCashType == 1 )
		_transferCashType = kmax::TransferCashType::MAIN_DESK;
	else if ( transferCashType == 2 )
		_transferCashType = kmax::TransferCashType::TWO_MARKET;
		
	return g_pTDSpi->ReqTwoMarketTransferCash(_side, amount, _transferCashType);
}


void WaitTDReady()
{
	while (g_pTDSpi == NULL || (g_pTDSpi != NULL && !g_pTDSpi->IsReady()))
	{
		FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, "等待交易数据就绪");
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	}

	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, "交易数据就绪");
}



CTSSpi::CTSSpi(kmax::KMAXApi *api)
{
	this->m_pApi = api;
	this->m_nOrderRef = std::atoi(get_time_hhmmss().c_str());
	this->m_nRequestID = 1;
	this->m_bReady = false;

	this->m_accountId = 63631105;
	strcpy(this->m_securityAccount, "A740713261");
}

CTSSpi::~CTSSpi()
{
}

int CTSSpi::ReqOrderInsert(kmax::Side direction, const char *symbol, double price, int volume, kmax::order_id_t *out)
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
	newSingleOrder.SetSecurityAccount(this->m_securityAccount);
	newSingleOrder.creditPositionType = kmax::CreditPositionType::Unknown_CreditPositionType;
	newSingleOrder.orderLotType = kmax::OrderLotType::Unknown_HkOrderLotType;
	return this->m_pApi->PlaceOrder(&newSingleOrder);
}

int CTSSpi::ReqOrderDelete(kmax::order_id_t origClientOrderId, kmax::order_id_t origOrderId)
{
	kmax::OrderCancelRequest req;
	req.account = this->m_accountId;
	req.clientOrderId = this->m_nOrderRef++;
	req.origClientOrderId = origClientOrderId;
	req.origOrderId = origOrderId;
	req.basketId = 0;
	return this->m_pApi->CancelOrder(&req);
}

int CTSSpi::ReqTwoMarketTransferCash( const kmax::TransferSide side, const kmax::amount_d amount, const kmax::TransferCashType transferCashType )
{
	kmax::TwoMarketTransferCashRequest req;
	req.clientOrderId = this->m_nOrderRef++;
	req.account = this->m_accountId;
	req.currency = kmax::Currency::CNY;
	req.side = side;
	req.amount = amount;
	req.transferCashType = transferCashType;
	return this->m_pApi->TwoMarketTransferCash(&req);
}

int CTSSpi::ReqQryClientAccount()
{
	kmax::QueryClientAccountRequest req;
	req.requestId = this->m_nRequestID++;

	return this->m_pApi->QueryClientAccount(&req);
}

int CTSSpi::ReqQryClientSecurityAccount()
{
	kmax::QueryClientSecurityAccountRequest req;
	req.requestId = this->m_nRequestID++;
	req.account = 63631105;

	return this->m_pApi->QueryClientSecurityAccount(&req);
}

std::string CTSSpi::GetIPAddress()
{
	std::string ret = get_ip_address();
	return ret;
}

std::string CTSSpi::GetMACAddress()
{
	std::string ret = get_mac_address();
	return ret;
}

std::string CTSSpi::to_string(kmax::OrdStatus orderstatus)
{
	std::string orderStatusStr = "未知";
	switch (orderstatus)
	{
	case kmax::NEW:
	{
		orderStatusStr = "新订单";
		break;
	}
	case kmax::PARTIALLY_FILLED:
	{
		orderStatusStr = "部分成交";
		break;
	}
	case kmax::FILLED:
	{
		orderStatusStr = "全部成交";
		break;
	}
	case kmax::PENDING_CANCEL:
	{
		orderStatusStr = "待撤销";
		break;
	}
	case kmax::CANCELED:
	{
		orderStatusStr = "已撤销";
		break;
	}

	case kmax::REJECTED:
	{
		orderStatusStr = "已拒绝";
		break;
	}
	default:
	{
		orderStatusStr = "未知状态";
		break;
	}
	}

	return orderStatusStr;
}

int CTSSpi::ReqQryBalance()
{
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, "开始查资金信息");

	kmax::QueryBalanceRequest req;
	req.requestId = this->m_nRequestID++;
	req.account = this->m_accountId;

	return this->m_pApi->QueryBalance(&req);
}

int CTSSpi::ReqQryAccountCash()
{
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, "开始查主柜台资金");

	kmax::QueryAccountCashRequest req;
	req.requestId = this->m_nRequestID++;
	req.transferCashType = kmax::TransferCashType::MAIN_DESK;
	req.account = this->m_accountId;

	return this->m_pApi->QueryAccountCash(&req);
}

int CTSSpi::ReqQryPosition()
{
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, "开始查持仓");

	kmax::QueryPositionRequest req;
	req.requestId = this->m_nRequestID++;
	req.account = this->m_accountId;
	memset(req.symbol, 0, sizeof(kmax::symbol_t));
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, req.tostring());

	return this->m_pApi->QueryPosition(&req);
}

int CTSSpi::ReqQryTrade()
{
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, "开始查成交");

	kmax::QueryTradeRequest req;
	req.requestId = this->m_nRequestID++;
	req.account = this->m_accountId;
	req.clientOrderId = 0;
	req.orderId = 0;

	return this->m_pApi->QueryTrade(&req);
}

int CTSSpi::ReqQryOrder()
{
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, "开始查委托");

	kmax::QueryOrderRequest req;
	req.requestId = this->m_nRequestID++;
	req.account = this->m_accountId;
	req.clientOrderId = 0;
	req.orderId = 0;
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, req.tostring());

	return this->m_pApi->QueryOrder(&req);
}

void CTSSpi::OnLogin(const kmax::LoginResponse *response) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, response->tostring());

	if (response->success)
	{
		this->m_nRequestID = (int64_t)response->loginSeq * 100000000;

		FMTLOG(fmtlog::INF, "td {} 登录成功 ", __FUNCTION__);
		if (!this->m_bReady)
		{
			this->ReqQryClientSecurityAccount();
		}
	}
}

void CTSSpi::OnLoginAlgoPlatform(const kmax::LoginAlgoPlatformResponse *response) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, response->tostring());
}

void CTSSpi::OnLogout(const kmax::LogoutResponse *response) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, response->tostring());
}

void CTSSpi::OnOrderEvent(const kmax::OrderReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());
	queue_push(report);

	// 获取订单状态字符串
	const kmax::OrderReport *order = report;
	std::string orderStatusStr = this->to_string(order->orderStatus);

	FMTLOG(fmtlog::INF, "[订单回报] 订单号: {} 股票: {} 价格: {} 数量: {} 状态: {} 成交数量: {} 客户订单号: {} 柜台订单号: {}",
		   order->clientOrderId, order->symbol, order->price, order->orderQty,
		   orderStatusStr, order->cumQty, order->clientOrderId, order->orderId);

	// 调用回调函数通知UIClient
	if (g_orderUpdatedCallback != NULL)
	{
		std::string sideStr = (order->side == kmax::Side::BUY) ? "买入" : "卖出";
		std::string timeStr = std::to_string(order->orderTime);
		g_orderUpdatedCallback(
			timeStr.c_str(),
			order->symbol,
			sideStr.c_str(),
			order->price,
			order->orderQty,
			order->cumQty,
			order->leavesQty,
			orderStatusStr.c_str(),
			order->clientOrderId,
			order->orderId);
	}
}

void CTSSpi::OnAlgoParentOrderEvent(const kmax::AlgoParentOrderReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());
}

void CTSSpi::OnAlgoActionReject(const kmax::AlgoActionReject *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());
}

void CTSSpi::OnTradeEvent(const kmax::TradeReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());
	queue_push(report);

	// 调用回调函数通知UIClient
	const kmax::TradeReport *trade = report;
	if (g_tradeUpdatedCallback != NULL)
	{
		std::string sideStr = (trade->side == kmax::Side::BUY) ? "买入" : "卖出";
		std::string timeStr = std::to_string(trade->tradeTime);
		g_tradeUpdatedCallback(
			timeStr.c_str(),
			trade->symbol,
			sideStr.c_str(),
			trade->lastPx,
			trade->lastQty,
			trade->cumQty,
			trade->lastPx * trade->lastQty);
	}
}

void CTSSpi::OnPositionReport(const kmax::PositionReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());

	// 调用回调函数通知UIClient
	if (g_positionUpdatedCallback != NULL)
	{
		g_positionUpdatedCallback(
			report->symbol,
			report->securityAccount,
			report->availableQty,
			report->lastestQty,
			report->frozenQty,
			report->costPrice,
			report->profitAndLoss,
			report->marketValue);
	}
}

void CTSSpi::OnBalanceReport(const kmax::BalanceReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());
}

void CTSSpi::OnCancelReject(const kmax::OrderCancelReject *cancelReject) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, cancelReject->tostring());
}

void CTSSpi::OnTransferCash(const kmax::BankTransferCashReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());
}

void CTSSpi::OnTwoMarketTransferCash(const kmax::TwoMarketTransferCashReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());
}

void CTSSpi::OnQueryBalance(const kmax::BalanceReportList *list) noexcept
{
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, list->tostring());
	
	// 遍历资金信息列表
	for (auto iter = list->reports.begin(); iter != list->reports.end(); iter++)
	{
		const kmax::BalanceReport* balance = &(*iter);
		
		// 调用回调函数通知UIClient
		if (g_balanceUpdatedCallback != NULL) {
			g_balanceUpdatedCallback(
				balance->account,
				balance->initialBalance,
				balance->availableBalance,
				balance->hKAvailableBalance,
				balance->marketValue,
				balance->totalAsset,
				balance->cashAsset,
				balance->withdrawableBalance,
				balance->margin,
				balance->availableMargin,
				balance->usedMarginByCombStrategy,
				balance->normalBorrowingCash,
				balance->specialBorrowingCash
			);
		}
	}
}

void CTSSpi::OnQueryOrder(const kmax::OrderReportList *list) noexcept
{
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, list->tostring());

	for (auto iter = list->reports.begin(); iter != list->reports.end(); iter++)
	{
		const kmax::OrderReport *order = &(*iter);

		std::string orderStatusStr = this->to_string(order->orderStatus);
		// 调用回调函数通知UIClient
		if (g_orderUpdatedCallback != NULL)
		{
			std::string sideStr = (order->side == kmax::Side::BUY) ? "买入" : "卖出";
			std::string timeStr = std::to_string(order->orderTime);
			g_orderUpdatedCallback(
				timeStr.c_str(),
				order->symbol,
				sideStr.c_str(),
				order->price,
				order->orderQty,
				order->cumQty,
				order->leavesQty,
				orderStatusStr.c_str(),
				order->clientOrderId,
				order->orderId);
		}
	}

	if (!this->m_bReady)
	{
		// 查询结束
		this->m_bReady = true;
	}
}

void CTSSpi::OnQueryPosition(const kmax::PositionReportList *list) noexcept
{
	for (auto iter = list->reports.begin(); iter != list->reports.end(); iter++)
	{
		const kmax::PositionReport *position = &(*iter);

		// 调用回调函数通知UIClient
		if (g_positionUpdatedCallback != NULL)
		{
			g_positionUpdatedCallback(
				position->symbol,
				position->securityAccount,
				position->availableQty,
				position->lastestQty,
				position->frozenQty,
				position->costPrice,
				position->profitAndLoss,
				position->marketValue);
		}
	}
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, list->tostring());
	if (!this->m_bReady)
	{
		// 查成交
		this->ReqQryTrade();
	}
}

void CTSSpi::OnQueryTrade(const kmax::TradeReportList *list) noexcept
{
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, list->tostring());

	for (auto iter = list->reports.begin(); iter != list->reports.end(); iter++)
	{
		const kmax::TradeReport *trade = &(*iter);

		// 调用回调函数通知UIClient
		if (g_tradeUpdatedCallback != NULL)
		{
			std::string sideStr = (trade->side == kmax::Side::BUY) ? "买入" : "卖出";
			std::string timeStr = std::to_string(trade->tradeTime);
			g_tradeUpdatedCallback(
				timeStr.c_str(),
				trade->symbol,
				sideStr.c_str(),
				trade->lastPx,
				trade->lastQty,
				trade->cumQty,
				trade->lastPx * trade->lastQty);
		}
	}

	if (!this->m_bReady)
	{
		// 查委托
		this->ReqQryOrder();
	}
}

void CTSSpi::OnAlgoParentOrder(const kmax::AlgoParentOrderReportList *list) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, list->tostring());
}

void CTSSpi::OnQueryTmFundTransferOrder(const kmax::TmFundTransferOrderReportList *list) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, list->tostring());
}

void CTSSpi::OnQueryAccountCash(const kmax::QueryAccountCashReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, report->tostring());
	
	// 调用回调函数通知UIClient
	if (g_accountCashUpdatedCallback != NULL) {
		g_accountCashUpdatedCallback(
			report->requestId,
			report->account,
			report->currentBalance,
			report->availableBalance,
			report->withdrawableBalance
		);
	}
	
	if (!this->m_bReady)
	{
		// 查持仓
		this->ReqQryPosition();
	}
}

void CTSSpi::OnQueryTradingSecurity(const kmax::TradingSecurityReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());
}

void CTSSpi::OnQueryNonTradingSecurity(const kmax::NonTradingSecurityReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());
}

void CTSSpi::OnSystemError(const kmax::SystemError *systemError) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, systemError->tostring());
}

void CTSSpi::OnQueryClientSecurityAccount(const kmax::QueryClientSecurityAccountReport *report) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, report->tostring());
	if (!this->m_bReady)
	{
		// 查资金
		this->ReqQryAccountCash();
	}
}

void CTSSpi::OnIPOQuotaReport(const kmax::IPOQuotaReportList *list) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, list->tostring());
}

void CTSSpi::OnQueryClientAccountReport(const kmax::AccountInfoList *list) noexcept
{
	FMTLOG(fmtlog::INF, "td {} {}", __FUNCTION__, list->tostring());
}
