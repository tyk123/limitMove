#ifndef _KMAX_STRATEGY_MSG_H_
#define _KMAX_STRATEGY_MSG_H_

#include <cstdint>
#include <string>
#include <vector>

namespace kmax
{
	using namespace std;

	///策略执行状态
	enum StrategyExecStatus :uint8_t
	{
		UNKNOWN_StrategyExecStatus = 0, //未知
		RUNNING = 1,                    //启动
		SUSPENDED = 2,                  //暂停
		STOPPED = 3,                    //停止
		INITSUCC = 4,                   //初始化成功
		INITFAIL = 5,                   //初始化失败
	};

	///策略服务状态
	enum StrategyServiceStatus :uint8_t
	{
		SES_UNKNOWN = 0,                 //未知
		SES_PREOPEN = 1,                 //待启动
		SES_OPEN = 2,                    //已启动
		SES_CLOSE = 3,                   //关闭
	};

	//策略执行操作
	enum StrategyActionType :uint8_t
	{
		SAT_UNKNOWN = 0,                //未知
		SAT_START = 1,                  //启动
		SAT_SUSPEND = 2,                //暂停
		SAT_STOP = 3                    //停止
	};

	//策略执行类型
	enum StrategyExecType :uint8_t
	{
		SET_MANUALLY = 0,                //手动
		SET_AUTO = 1,                    //自动
	};

	//策略列表查询
	struct QueryStrategyListRequest
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryStrategyListRequest:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< "}";
			return oss.str();
		}
	};

	struct StrategyParams
	{
		string                paramCode;             //参数代码
		string                paramName;             //参数名称
		ParamType             paramType;             //参数类型
		string                paramDesc;             //参数描述
		string                paramUnit;             //参数单位
	};

	//策略回报
	struct StrategyReport
	{
		string                     strategyCode;       //策略代码
		string                     strategyName;       //策略名称
		StrategyServiceStatus      serviceStatus;      //策略服务状态
		string                     strategyDesc;       //策略描述
		vector<StrategyParams>     paramList;          //策略参数集合
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyReport:{"
				<< "strategyCode:" << strategyCode
				<< ",strategyName:" << strategyName
				<< ",serviceStatus:" << serviceStatus
				<< ",strategyDesc:" << strategyDesc
				<< "}";
			return oss.str();
		}
	};

	//策略列表应答
	struct StrategyListReport
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		vector<StrategyReport>     reports;            //回报集合
		bool                       isSuccess;          //是否成功
		string                     text;               //错误消息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyListReport:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< ",reports:[";
			for (auto& report : reports)
			{
				oss << report.tostring() << ",";
			}
			oss << "],isSuccess:" << isSuccess
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
	};

	//策略证券                     
	struct StrategyStock
	{
		string                     symbol;             //证券代码
		Exchange                   exchange;           //交易所
		string                     strategyParameter;  //策略参数（预留，卖出策略可能需要使用）
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "{"
				<< "symbol:" << symbol
				<< ",exchange:" << exchange
				<< ",strategyParameter:" << strategyParameter
				<< "}";
			return oss.str();
		}
	};

	//持仓列表
	struct StockPosition
	{
		string                  symbol;               //证券代码
		Exchange                exchange;             //交易所
		int64_t                 quantity;             //数量
		int64_t			     	account;			  //资金账户
		string                  strategyParameter;    //策略参数（预留，卖出策略可能需要使用）
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "{"
				<< "symbol:" << symbol
				<< ",exchange:" << exchange
				<< ",quantity:" << quantity
				<< ",account:" << account
				<< ",strategyParameter:" << strategyParameter
				<< "}";
			return oss.str();
		}
	};

	//执行策略列表查询请求
	struct QueryExecStrategyListRequest
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryExecStrategyListRequest:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< "}";
			return oss.str();
		}
	};

	//策略执行回报(策略应用->策略管理->前端)
	struct StrategyActionBody
	{
		int64_t                    strategyExecId;    //策略执行编号
		StrategyExecStatus         execStatus;        //策略执行状态
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyActionBody:{"
				<< "strategyExecId:" << strategyExecId
				<< ",execStatus:" << execStatus
				<< "}";
			return oss.str();
		}
	};

	//策略执行状态变更通知
	struct StrategyExecStatusNotice
	{
		int32_t                   userId;              //用户编号
		string                    strategyCode;        //策略代码
		vector<StrategyActionBody> execStatusList;     //策略执行状态列表
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyExecStatusNotice:{"
				<< "userId:" << userId
				<< ",strategyCode:" << strategyCode
				<< ",execStatusList:[";
			for (auto& status : execStatusList)
			{
				oss << status.tostring() << ",";
			}
			oss << "}";
			return oss.str();
		}
	};

	//执行策略回报
	struct ExecStrategyReport
	{
		int64_t                    userId;             //用户编号
		int64_t                    strategyExecId;     //策略执行编号
		int64_t                    clientExecId;       //客户端执行ID
		string                     strategyCode;       //策略代码
		string                     strategyName;       //策略名称
		StrategyExecStatus         execStatus;         //策略执行状态
		string                     strategyParameter;  //策略参数
		string                     strategyFormula;    //策略公式
		vector<long>               accounts;           //资金账号
		string                     execCode;           //执行记录名称
		vector<StrategyStock>      blackList;          //票池（黑名单）
		vector<StrategyStock>      whiteList;          //票池（白名单）
		vector<StockPosition>      positionList;       //卖出票池(持仓列表)
		string                     remark;             //错误消息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "ExecStrategyReport:{"
				<< "userId:" << userId
				<< ",strategyExecId:" << strategyExecId
                << ",clientExecId:" << clientExecId
				<< ",strategyCode:" << strategyCode
				<< ",strategyName:" << strategyName
				<< ",execStatus:" << execStatus
				<< ",strategyParameter:" << strategyParameter
				<< ",strategyFormula:" << strategyFormula
				<< ",blackList:[";
			for (auto& stock : blackList)
			{
				oss << stock.tostring() << ",";
			}
			oss << "]";
			oss << ",accounts:[";
			for (auto& account : accounts)
			{
				oss << account << ",";
			}
			oss << ",whiteList:[";
			for (auto& stock : whiteList)
			{
				oss << stock.tostring() << ",";
			}
			oss << "],positionList:[";
			for (auto& position : positionList)
			{
				oss << position.tostring() << ",";
			}
			oss << "]}";
			return oss.str();
		}
	};

	//执行策略列表应答
	struct ExecStrategyListReport
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		vector<ExecStrategyReport> reports;            //执行策略回报列表
		bool                       isSuccess;          //是否成功
		string                     text;               //策略描述
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "ExecStrategyListReport:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< ",reports:[";
			for (auto& report : reports)
			{
				oss << report.tostring() << ",";
			}
			oss << "],isSuccess:" << isSuccess
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
	};

	//策略初始化请求（前端->策略管理）
	struct BatchInitRequest
	{
		int64_t                    requestId;          //请求序号
		vector<int64_t>            confitIds;          //策略模板ID集合
		int64_t                    userId;             //用户编号
		std::string                password;           //用户密码
		std::string                siteInfo;           //站点信息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "BatchInitRequest:{"
				<< "requestId:" << requestId
				<< ",confitIds:[";
			for (auto& id : confitIds)
			{
				oss << id << ",";
			}
			oss << "],userId:" << userId
				<< ",password:" << password
				<< ",siteInfo:" << siteInfo
				<< "}";
			return oss.str();
		}
	};

	//策略初始化
	struct StrategyInitBody
	{
		int64_t                    strategyExecId;     //策略执行编号
		int64_t                    clientExecId;       //客户端执行ID
		std::string                strategyParameter;  //策略参数
		std::string                strategyFormula;    //策略公式
		string                     execCode;           //执行记录名称
		vector<long>               accounts;           //资金账户
		vector<StrategyStock>      blackList;          //票池（黑名单）
		vector<StrategyStock>      whiteList;          //票池（白名单）
		vector<StockPosition>      positionList;       //卖出票池(持仓列表)
		StrategyExecStatus         execStatus;         //策略执行状态
		bool                       isSuccess;          //是否成功
		string                     text;               //消息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyInitBody:{"
				<< "strategyExecId:" << strategyExecId
				<< ",clientExecId:" << clientExecId
				<< ",strategyParameter:" << strategyParameter
				<< ",strategyFormula:" << strategyFormula
				<< ",accounts[";
			for (auto account : accounts)
			{
				oss << account << ",";
			}
			oss << "],blackList:[";
			for (auto& stock : blackList)
			{
				oss << stock.tostring() << ",";
			}
			oss << "],whiteList:[";
			for (auto& stock : whiteList)
			{
				oss << stock.tostring() << ",";
			}
			oss << "],positionList:[";
			for (auto& position : positionList)
			{
				oss << position.tostring() << ",";
			}
			oss << "],execStatus:" << execStatus
				<< ",isSuccess:" << isSuccess
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
	};

	//策略初始化请求(策略管理->策略应用)
	struct StrategyInitRequest
	{
		int64_t                    requestId;          //请求序号
		string                     strategyCode;       //策略代码
		std::vector<StrategyInitBody> body;            //策略信息
		int64_t                    userId;             //用户编号
		string                     password;           //用户密码
		string                     siteInfo;           //站点信息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyInitRequest:{"
				<< "requestId:" << requestId
				<< ",strategyCode:" << strategyCode
				<< ",body:[";
			for (auto& initbody : body)
			{
				oss << initbody.tostring() << ",";
			}
			oss << "],userId:" << userId
				<< ",password:" << password
				<< ",siteInfo:" << siteInfo
				<< "}";
			return oss.str();
		}
	};

	//策略初始化响应(策略应用->策略管理->前端)
	struct StrategyInitReport
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		string                     strategyCode;       //策略代码
		std::vector<StrategyInitBody> body;            //策略信息
		bool                       isSuccess;          //是否成功
		string                     text;               //错误消息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyInitReport:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< ",strategyCode:" << strategyCode
				<< ",body:[";
			for (auto& initbody : body)
			{
				oss << initbody.tostring() << ",";
			}
			oss << ",isSuccess:" << isSuccess
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
	};

	//策略执行请求（前端->策略管理->策略应用）
	struct StrategyActionRequest
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		std::vector<long>          strategyExecIds;    //策略执行编号集合
		string                     strategyCode;       //策略代码
		StrategyActionType         actionType;         //策略执行操作
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyActionRequest:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< ",strategyExecIds:[";
			for (auto id : strategyExecIds)
			{
				oss << id << ",";
			}
			oss << "],strategyCode:" << strategyCode
				<< ",actionType:" << actionType
				<< "}";
			return oss.str();
		}
	};

	//策略执行回报
	struct StrategyActionReport
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		string                     strategyCode;       //策略代码
		std::vector<StrategyActionBody> body;          //策略执行结果集
		StrategyActionType         actionType;         //策略执行操作
		bool                       isSuccess;          //是否成功
		string                     text;               //错误消息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyActionReport:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< ",strategyCode:" << strategyCode
				<< ",body:[";
			for (auto& action : body)
			{
				oss << action.tostring() << ",";
			}
			oss << "],actionType:" << actionType
				<< ",isSuccess:" << isSuccess
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
	};

	//策略更新请求
	struct StrategyUpdateRequest
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		int64_t                    strategyExecId;     //策略执行编号
		string                     strategyCode;       //策略代码
		string                     strategyParameter;  //策略参数
		string                     strategyFormula;    //策略公式
		vector<long>               accounts;           //资金账号
		vector<StrategyStock>      blackList;          //票池（黑名单）
		vector<StrategyStock>      whiteList;          //票池（白名单）
		vector<StockPosition>      positionList;       //卖出票池(持仓列表)
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyUpdateRequest:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< ",strategyExecId:" << strategyExecId
				<< ",strategyCode:" << strategyCode
				<< ",strategyParameter:" << strategyParameter
				<< ",strategyFormula:" << strategyFormula;
			oss << ",accounts:[";
			for (auto& account : accounts)
			{
				oss << account << ",";
			}
			oss << "],blackList:[";
			for (auto& stock : blackList)
			{
				oss << stock.tostring() << ",";
			}
			oss << ",whiteList:[";
			for (auto& stock : whiteList)
			{
				oss << stock.tostring() << ",";
			}
			oss << "],positionList:[";
			for (auto& position : positionList)
			{
				oss << position.tostring() << ",";
			}
			oss << "]}";
			return oss.str();
		}
	};

	//策略更新响应
	struct StrategyUpdateReport
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		int64_t                    strategyExecId;     //策略执行编号
		string                     strategyCode;       //策略代码
		string                     strategyParameter;  //策略参数
		string                     strategyFormula;    //策略公式
		vector<long>               accounts;           //资金账号
		vector<StrategyStock>      blackList;          //票池（黑名单）
		vector<StrategyStock>      whiteList;          //票池（白名单）
		vector<StockPosition>      positionList;       //卖出票池(持仓列表)
		bool                       isSuccess;          //是否成功
		string                     text;               //错误消息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyUpdateReport:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< ",strategyExecId:" << strategyExecId
				<< ",strategyCode:" << strategyCode
				<< ",strategyParameter:" << strategyParameter
				<< ",strategyFormula:" << strategyFormula;
			oss << ",accounts:[";
			for (auto& account : accounts)
			{
				oss << account << ",";
			}
			oss << "】,blackList:[";
			for (auto& stock : blackList)
			{
				oss << stock.tostring() << ",";
			}
			oss << ",whiteList:[";
			for (auto& stock : whiteList)
			{
				oss << stock.tostring() << ",";
			}
			oss << "],positionList:[";
			for (auto& position : positionList)
			{
				oss << position.tostring() << ",";
			}
			oss << "],isSuccess:" << isSuccess
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
	};

	//策略注册请求
	struct StrategyRegisterRequest
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		string                     strategyCode;       //策略代码
		string                     authCode;           //策略认证码
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyRegisterRequest:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< ",strategyCode:" << strategyCode
				<< ",authCode:" << authCode
				<< "}";
			return oss.str();
		}
	};

	//策略注册响应
	struct StrategyRegisterReport
	{
		int64_t                    requestId;          //请求编号
		int64_t                    userId;             //用户编号
		string                     strategyCode;       //策略代码
		bool                       isSuccess;          //是否成功
		string                     text;               //错误消息
		vector<StrategyStock>      blackList;          //黑名单
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyRegisterReport:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< ",strategyCode:" << strategyCode
				<< ",isSuccess:" << isSuccess
				<< ",text:" << text
				<< ",blackList:[";
			for (auto& stock : blackList)
			{
				oss << stock.tostring() << ",";
			}
			oss << "]}";
			return oss.str();
		}
	};

	//用户策略模板
	struct StrategyTemplate
	{
		int64_t                    strategyConfigID;   //策略配置编号
		int32_t                    userID;             //用户编号
		string                     strategyCode;       //策略代码
		string                     strategyFormula;    //策略公式
		std::vector<long>          accounts;           //资金账号
		string                     strategyParam;      //策略参数
		int64_t                    autoStartTime;      //自动启动时间
		int64_t                    autoStopTime;       //自动停止时间
		vector<StrategyStock>      blackList;          //票池（黑名单）
		vector<StrategyStock>      whiteList;          //票池（白名单）
		vector<StockPosition>      positionList;       //卖出票池(持仓列表)
		string                     configCode;         //配置代码
		string                     configDesc;         //配置描述
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "StrategyTemplate:{"
				<< "strategyConfigID:" << strategyConfigID
				<< ",userID:" << userID
				<< ",strategyCode:" << strategyCode
				<< ",strategyFormula:" << strategyFormula
				<< ",configCode:" << configCode
				<< ",configDesc:" << configDesc
				<< ",accounts:[";
			for (auto account : accounts)
			{
				oss << account << ",";
			}
			oss << "],strategyParam:" << strategyParam
				<< ",autoStartTime:" << autoStartTime
				<< ",autoStopTime:" << autoStopTime
				<< ",blackList:[";
			for (auto& stock : blackList)
			{
				oss << stock.tostring() << ",";
			}
			oss << ",whiteList:[";
			for (auto& stock : whiteList)
			{
				oss << stock.tostring() << ",";
			}
			oss << "],positionList:[";
			for (auto& position : positionList)
			{
				oss << position.tostring() << ",";
			}
			oss << "}";
			return oss.str();
		}
	};

	//策略模板查询请求
	struct QueryTraStrategyTemplateRequest
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryTraStrategyTemplateRequest:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< "}";
			return oss.str();
		}
	};

	//策略模板查询响应
	struct QueryTraStrategyTemplateReport
	{
		int64_t                     requestId;         //请求序号
		vector<StrategyTemplate> data;              //策略模板列表
		bool                        isSuccess;         //是否成功
		string                      text;              //错误消息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryTraStrategyTemplateReport:{"
				<< "requestId:" << requestId
				<< ",data:[";
			for (auto& csrTemplate : data)
			{
				oss << csrTemplate.tostring() << ",";
			}
			oss << ",isSuccess:" << isSuccess
				<< ",text:" << text
				<< "]}";
			return oss.str();
		}
	};

	struct ColData
	{
		text_t                  ColName;               //数据对象的属性名
		text_t                  ColValue;              //数据对象值
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "{"
				<< "ColName:" << ColName
				<< ",ColValue:" << ColValue
				<< "}";
			return oss.str();
		}
	};

	//策略模板操作请求
	struct TraStrategyTemplateActionRequest
	{
		int64_t                    requestId;          //请求序号
		int64_t                    userId;             //用户编号
		DBOperation                operation;          //数据表操作
		std::vector<StrategyTemplate>  data;           //用户策略模板
		vector<ColData>            colDatas;           //部分更新数据
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "TraStrategyTemplateActionRequest:{"
				<< "requestId:" << requestId
				<< ",userId:" << userId
				<< ",operation:" << operation
				<< ",data:[";
			for (auto& _template : data)
			{
				oss << _template.tostring() << ",";
			}
			oss << "],colDatas:[";
			for (auto& colData : colDatas)
			{
				oss << colData.tostring() << ",";
			}
			oss << "]}";
			return oss.str();
		}
	};

	//策略模板操作响应
	struct TraStrategyTemplateActionReport
	{
		int64_t                    requestId;          //请求序号
		DBOperation                operation;          //数据表操作
		std::vector<StrategyTemplate>  data;           //用户策略模板
		bool                       isSuccess;          //是否成功
		string                     text;               //错误消息
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "TraStrategyTemplateActionReport:{"
				<< "requestId:" << requestId
				<< ",operation:" << operation
				<< ",data:[";
			for (auto& sTemplate : data)
			{
				oss << sTemplate.tostring() << ",";
			}
			oss << "],isSuccess:" << isSuccess
				<< ",text:" << text
				<< "]}";
			return oss.str();
		}
	};


	////策略监控消息
	//struct StrategyMonitorMsg
	//{
	//    int64_t                    msgId;              //消息号
	//    string                     msgType;            //消息类型
	//    string                     msgText;            //消息内容
	//    int64_t                    transactionTime;    //消息时间（yyyyMMddHHmmssSSS）
	//};

	////策略执行
	//struct TraStrategyExec
	//{
	//    int64_t                    strategyExecID;     //策略执行编号
	//    int32_t                    userID;             //用户编号
	//    int64_t                    account;            //资金账户
	//    string                     strategyCode;       //策略代码
	//    string                     strategyParam;      //策略参数
	//    string                     strategyFormula;    //策略公式
	//    StrategyExecStatus         execStatus;         //策略执行状态
	//    StrategyExecType           execType;           //策略执行类型
	//    int64_t                    execTime;           //执行时间
	//    int64_t                    symbolScope;        //
	//    string                     remark;             //备注
	//};

	////策略执行票池
	//struct TraStrategySecurityPool
	//{
	//    int64_t                    strategyExecID;     //策略执行编号
	//    Exchange                   exchange;           //交易所
	//    string                     symbol;             //证券代码
	//};

	////用户策略模板
	//struct StrategyTemplate
	//{
	//    int64_t                    strategyConfigID;   //策略配置编号
	//    int32_t                    userID;             //用户编号
	//    int64_t                    account;            //资金账户
	//    string                     strategyCode;       //策略代码
	//    string                     strategyFormula;    //策略公式
	//    string                     strategyParam;      //策略参数
	//    int64_t                    autoStartTime;      //自动启动时间
	//    int64_t                    autoStopTime;       //自动停止时间
	//};

	////策略模板查询请求
	//struct QueryCsrStrategyTemplateRequest
	//{
	//    int64_t                    requestId;          //请求序号
	//    int64_t                    account;            //资金账户
	//};

	////策略模板查询响应
	//struct QueryCsrStrategyTemplateReport
	//{
	//    int64_t                    requestId;          //请求序号
	//    vector<StrategyTemplate>   data;               //策略模板列表
	//    bool                       isSuccess;          //是否成功
	//    string                     text;               //错误消息
	//};

}
#endif