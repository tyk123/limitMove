/*-----------------------------------------------------------------------
 Copyright (c) 开源证券，保留所有权利。

 功能：
	为客户端提供接口及库的工程。
 字符集:
	GB2312
 修改：

-----------------------------------------------------------------------*/

#ifndef KMAX_API
#define KMAX_API

#if defined(ISLIB) && defined(WIN32)
#ifdef LIB_TRADER_API_EXPORT
#define TRADER_API_EXPORT __declspec(dllexport)
#else
#define TRADER_API_EXPORT __declspec(dllimport)
#endif
#else
#define TRADER_API_EXPORT
#endif

#include <kmax_message.h>

namespace kmax
{
	// 连接状态
	struct SocketStatus
	{
		SocketType socketType;   // 连接类型
		SocketState socketState; // 连接状态
		text_t message;          // 错误消息
		void SetMessage(const char* _message)
		{
			if (_message)
			{
				memcpy(message, _message, 50);
			}
		}
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "SocketStatus:{"
				<< "socketType:" << socketType
				<< ",socketState:" << socketState
				<< ",message:" << message
				<< "}";
			return oss.str();
		}
	};

	// 连接回调
	class ConnectionSpi
	{
	public:
		ConnectionSpi() {}
		virtual ~ConnectionSpi() {}
		/**
		 * @brief 连接状态变更
		 *
		 * @param status 连接状态
		 */
		virtual void OnSocketConnectStatusChanged(const SocketStatus* status) noexcept {}
	};

	// 回调接口 spi回报对象请进行拷贝，api在完成回调后将进行内存回收
	class KMAXSpi : public ConnectionSpi
	{
	public:
		KMAXSpi() {}
		virtual ~KMAXSpi() {}
		/**
		 * @brief 登录响应回调,调用方应在登录成功之后进行后续操作
		 *
		 * @param response 登录回报
		 */
		virtual void OnLogin(const LoginResponse* response) noexcept {}
		/**
		 * @brief 算法平台登录响应回调,调用方应在登录成功之后进行后续操作
		 *
		 * @param response 算法平台登录回报
		 */
		virtual void OnLoginAlgoPlatform(const LoginAlgoPlatformResponse* response) noexcept {}
		/**
		 * @brief 注销响应回调
		 *
		 * @param response 注销回报
		 */
		virtual void OnLogout(const LogoutResponse* response) noexcept {}
		/**
		 * @brief 委托回报响应
		 *
		 * @param report 订单回报
		 */
		virtual void OnOrderEvent(const OrderReport* report) noexcept {}
		/**
		 * @brief 算法母单回报响应
		 *
		 * @param report 算法母单回报
		 */
		virtual void OnAlgoParentOrderEvent(const AlgoParentOrderReport* report) noexcept {}
		/**
		 * @brief 算法操作拒绝响应
		 *
		 * @param report 算法操作拒绝回报
		 */
		virtual void OnAlgoActionReject(const AlgoActionReject* report) noexcept {}

		/**
		 * @brief 成交回报响应
		 *
		 * @param report 成交回报
		 */
		virtual void OnTradeEvent(const TradeReport* report) noexcept {}
		/**
		 * @brief 持仓回报响应
		 *
		 * @param report 持仓回报
		 */
		virtual void OnPositionReport(const PositionReport* report) noexcept {}
		/**
		 * @brief 资金回报响应
		 *
		 * @param report 资金回报
		 */
		virtual void OnBalanceReport(const BalanceReport* report) noexcept {}
		/**
		 * @brief 撤单被拒绝回报响应
		 *
		 * @param cancelReject 撤单拒绝
		 */
		virtual void OnCancelReject(const OrderCancelReject* cancelReject) noexcept {}
		/**
		 * @brief 资金调拨请求回报响应
		 *
		 * @param report 资金调拨请求回报
		 */
		virtual void OnTransferCash(const BankTransferCashReport* report) noexcept {}
		/**
		 * @brief 双中心资金调拨回报响应
		 *
		 * @param report 双中心资金调拨回报
		 */
		virtual void OnTwoMarketTransferCash(const TwoMarketTransferCashReport* report) noexcept {}
		/**
		 * @brief 账户资金查询返回结果
		 *
		 * @param list 资金查询回报列表
		 */
		virtual void OnQueryBalance(const BalanceReportList* list) noexcept {}
		/**
		 * @brief 委托查询返回结果
		 *
		 * @param list 委托查询回报列表
		 */
		virtual void OnQueryOrder(const OrderReportList* list) noexcept {}
		/**
		 * @brief 持仓查询返回结果
		 *
		 * @param list 持仓查询回报列表
		 */
		virtual void OnQueryPosition(const PositionReportList* list) noexcept {}
		/**
		 * @brief 成交回报查询返回结果
		 *
		 * @param list 成交查询回报列表
		 */
		virtual void OnQueryTrade(const TradeReportList* list) noexcept {}
		/**
		 * @brief 算法母单回报查询返回结果
		 *
		 * @param list 算法母单回报列表
		 */
		virtual void OnAlgoParentOrder(const AlgoParentOrderReportList* list) noexcept {}
		/**
		 * @brief 双中心调拨订单回报查询返回结果
		 *
		 * @param list 双中心调拨订单回报列表
		 */
		virtual void OnQueryTmFundTransferOrder(const TmFundTransferOrderReportList* list) noexcept {}
		/**
		 * @brief 柜台（主，双中心）资金查询返回结果
		 *
		 * @param list 柜台（主，双中心）资金查询结果
		 */
		virtual void OnQueryAccountCash(const QueryAccountCashReport* report) noexcept {}
		/**
		 * @brief 可交易证券列表查询返回结果
		 *
		 * @param report 可交易证券
		 */
		virtual void OnQueryTradingSecurity(const TradingSecurityReport* report) noexcept {}
		/**
		 * @brief 非交易证券列表查询返回结果
		 *
		 * @param report 非交易证券
		 */
		virtual void OnQueryNonTradingSecurity(const NonTradingSecurityReport* report) noexcept {}
		/**
		 * @brief 系统错误信息
		 *
		 * @param systemError 系统错误信息
		 */
		virtual void OnSystemError(const SystemError* systemError) noexcept {}
		/**
		* @brief 客户资金查询返回结果
		*
		* @param report 客户证券账户查询报告
		*/
		virtual void OnQueryClientSecurityAccount(const QueryClientSecurityAccountReport* report) noexcept {}
		/**
		* @brief 新股申购额度查询返回结果
		* 
		* @param list 新股申购额度回报
		*/
		virtual void OnIPOQuotaReport(const IPOQuotaReportList* list) noexcept {}
		/**
		* @brief 账户基本信息查询返回结果
		*
		* @param list 账户基本信息回报
		*/
		virtual void OnQueryClientAccountReport(const AccountInfoList* list) noexcept {}
	};

	// KMAXApi对象
	class TRADER_API_EXPORT KMAXApi
	{
	public:
		virtual ~KMAXApi() {}
		/**
		 * @brief 创建KMAXApi对象
		 *
		 * @param saveFilePath 日志文件路径
		 * @param logLevel 日志等级
		 * @param enableColor 开启控制台颜色配置,该设置在windows控制台无效请设置为false
		 * @return KMAXApi对象
		 */
		static KMAXApi* CreateApi(const char* saveFilePath = "", LogLevel logLevel = INFO, bool enableColor = false);
		/**
		 * @brief 设置连接线程参数
		 * @param param 线程参数
		 */
		virtual void SetThreadParam(ThreadParam param) noexcept = 0;
		/**
		 * @brief 设置回报模式(默认队列模式)
		 * @param model 回报模式
		 */
		virtual void SetCallbackMode(CallbackMode model) noexcept = 0;
		/**
		 * @brief 设置缓存大小
		 * @param sizeKb 缓存大小(单位kb)，默认值为16，该值必须是2的N次方,登录完成后不支持修改
		 */
		virtual void SetCacheSize(int sizeKb) noexcept = 0;
		/**
		 * @brief 设置编码格式
		 * @param encoding 编码格式，默认值为GB2312
		 */
		virtual void SetEncoding(Encoding encoding) noexcept = 0;
		/**
		 * @brief 通过CreateApi必须调用该方法销毁对象
		 */
		virtual void Release() noexcept = 0;
		/**
		 * @brief 注册回调接口
		 *
		 * @param spi 派生自回调接口类的实例，请在登录之前设定
		 */
		virtual void RegisterSpi(KMAXSpi* spi) noexcept = 0;
		/**
		 * @brief 登录请求
		 *
		 * @param request 登录请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode Login(const LoginRequest* request) noexcept = 0;
		/**
		 * @brief 登录算法平台请求
		 */
		virtual ErrorCode LoginAlgo() noexcept = 0;
		/**
		 * @brief 注销请求
		 *
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode Logout() noexcept = 0;
		/**
		 * @brief 报单
		 *
		 * @param order 新订单
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode PlaceOrder(const NewSingleOrder* order) noexcept = 0;
		/**
		 * @brief 报单
		 *
		 * @param order 新算法订单
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode PlaceAlgoOrder(const AlgoParentSingleOrder* order) noexcept = 0;
		/**
		 * @brief 算法操作请求
		 *
		 * @param order 算法操作请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode AlgoAction(const AlgoActionRequest* request) noexcept = 0;
		/**
		 * @brief 撤销单个订单
		 *
		 * @param request 撤单请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode CancelOrder(const OrderCancelRequest* request) noexcept = 0;
		/**
		 * @brief 资金调拨
		 *
		 * @param basket 资金调拨请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode TransferCash(const BankTransferCashRequest* request) noexcept = 0;
		/**
		 * @brief 双中心资金调拨
		 *
		 * @param basket 双中心资金调拨请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode TwoMarketTransferCash(const TwoMarketTransferCashRequest* request) noexcept = 0;
		/**
		 * @brief 查询委托信息
		 *
		 * @param request 委托查询请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode QueryOrder(const QueryOrderRequest* request) noexcept = 0;
		/**
		 * @brief 查询资金信息
		 *
		 * @param request 资金查询请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode QueryBalance(const QueryBalanceRequest* request) noexcept = 0;
		/**
		 * @brief 查询持仓信息
		 *
		 * @param request 持仓查询请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode QueryPosition(const QueryPositionRequest* request) noexcept = 0;
		/**
		 * @brief 查询成交信息
		 *
		 * @param request 成交查询请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode QueryTrade(const QueryTradeRequest* request) noexcept = 0;
		/**
		 * @brief 查询主柜台资金
		 *
		 * @param request 查询柜主柜台资金请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode QueryAccountCash(const QueryAccountCashRequest* request) noexcept = 0;
		/**
		 * @brief 查询双中心调拨订单
		 *
		 * @param request 查询双中心调拨订单请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode QueryTmFundTransferOrder(const QueryTmFundTransferOrderRequest* request) noexcept = 0;
		/**
		 * @brief 查询可交易证券列表
		 *
		 * @param request 查询可交易证券列表请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode QueryTradingSecurity(const QueryTradingSecurityRequest* request) noexcept = 0;
		/**
		 * @brief 查询非交易证券列表
		 *
		 * @param request 查询非交易证券列表请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode QueryNonTradingSecurity(const QueryNonTradingSecurityRequest* request) noexcept = 0;
		/**
		 * @brief 查询算法母单
		 *
		 * @param request 查询算法母单请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode QueryAlgoParentOrder(const QueryAlgoParentOrderRequest* request) noexcept = 0;
		/**
		 * @brief 查询历史算法母单
		 *
		 * @param request 查询历史算法母单请求
		 * @return ErrorCode 错误代码
		 */
		virtual ErrorCode QueryHistoryAlgoParentOrder(const QueryHistoryAlgoParentOrderRequest* request) noexcept = 0;
		/**
		 * @brief 获取错误消息
		 *
		 * @param errorCode 错误代码
		 * @return string 错误消息
		 */
		virtual const char* GetErrorMsg(ErrorCode errorCode) noexcept = 0;
		/**
		* @brief 获取版本号信息
		*/
		virtual const char* GetVersion() noexcept = 0;
		/**
		* @brief 获取互联网地址(nsv为local模式获取到的地址为本地地址,address格式: IP:Port,该接口只有在登录后有效)
		*/
		virtual const char* GetInternetAddress() noexcept = 0;
		/**
		* @brief 查询历史订单
		*
		* @param request 查询历史订单请求
		* @return ErrorCode 错误代码
		*/
		virtual ErrorCode QueryHistoryOrder(const QueryHistoryOrderRequest* request) noexcept = 0;
		/**
		* @brief 查询历史成交
		*
		* @param request 查询历史成交请求
		* @return ErrorCode 错误代码
		*/
		virtual ErrorCode QueryHistoryTrade(const QueryHistoryTradeRequest* request) noexcept = 0;
		/**
		* @brief 查询客户证券账户
		*
		* @param request 查询客户证券账户请求
		* @return ErrorCode 错误代码
		*/
		virtual ErrorCode QueryClientSecurityAccount(const QueryClientSecurityAccountRequest* request) noexcept = 0;
		/**
		* @brief 查询新股额度
		*
		* @param request 查询新股额度请求
		* @return ErrorCode 错误代码
		*/
		virtual ErrorCode QueryIPOQuota(const QueryIPOQuotaRequest* request) noexcept = 0;
		/**
		* @brief 交易用户资金账户查询
		*
		* @param request 交易用户资金账户查询请求
		* @return ErrorCode 错误代码
		*/
		virtual ErrorCode QueryClientAccount(const QueryClientAccountRequest* request) noexcept = 0;
	};
}

#endif // !KMAX_API
