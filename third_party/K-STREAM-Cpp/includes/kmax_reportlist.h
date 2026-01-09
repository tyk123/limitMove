/*-----------------------------------------------------------------------
 Copyright (c) 开源证券，保留所有权利。

 功能：
	为客户端提供接口及库的工程。
 修改：

-----------------------------------------------------------------------*/

#ifndef KMAX_REPORTLIST
#define KMAX_REPORTLIST

#include <kmax_query.h>
#include <kmax_algo.h>

namespace kmax
{
	//股东卡状态回报列表
	struct SecurityAccountReportList :public ReportList<SecurityAccountReport>
	{
	};

	//资金查询回报列表
	struct BalanceReportList :public ReportList<BalanceReport>
	{

	};

	//持仓查询回报列表
	struct PositionReportList :public ReportList<PositionReport>
	{
	};

	//成交查询回报列表
	struct TradeReportList :public ReportList<TradeReport>
	{
	};

	//委托查询回报列表
	struct OrderReportList :public ReportList<OrderReport>
	{
	};

	//双中心调拨订单回报
	struct TmFundTransferOrderReportList :public ReportList<TwoMarketTransferCashReport>
	{
	};

	//算法母单回报
	struct AlgoParentOrderReportList :public ReportList<AlgoParentOrderReport>
	{
	};

	//客户证券账户回报
	struct QueryClientSecurityAccountReport :public ReportList<CsrSecurityAccountInfo>
	{
	};

	//新股申购额度回报
	struct IPOQuotaReportList : public ReportList<IPOQuotaReport>
	{
	};

	/// <summary>
	/// 账户基本信息回报
	/// </summary>
	struct AccountInfoList :public ReportList<AccountInfomation>
	{
	};
}
#endif // !KMAX_REPORTLIST
