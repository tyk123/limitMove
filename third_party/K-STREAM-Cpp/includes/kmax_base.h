#ifndef KMAX_BASEMSG
#define KMAX_BASEMSG

#include <vector>
#include <string>
#include <string.h>
#include <stdint.h>
#include <kmax_types.h>
#include <kmax_defines.h>
#include <sstream>

namespace kmax
{
	//账号信息
	struct AccountInfo
	{
		account_t      account;                        //资金账号
		int32_t        accountSeq;                     //账号索引
		int32_t        tradeNodeNo;                    //交易节点（普通交易、信用交易等）
		int32_t        strategyNodeNo;                 //策略节点
		AccountType    accountType;                    //资金账号类型
		int32_t        algoNodeNo;                     //算法交易节点
		int32_t        aiTradeNodeNo;                  //智能交易节点
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "AccountInfo:{"
				<< "account:" << account
				<< ",accountSeq:" << accountSeq
				<< ",tradeNodeNo:" << (int)tradeNodeNo
				<< ",strategyNodeNo:" << (int)strategyNodeNo
				<< ",accountType:" << (int)accountType
				<< ",algoNodeNo:" << algoNodeNo
				<< ",aiTradeNodeNo:" << aiTradeNodeNo
				<< "}";
			return oss.str();
		}
	};

	// 登录请求
	struct LoginRequest
	{
		clientId_t             clientId;            //登录用户
		password_t             password;            //密码，加密
		char                   loginURL[32];        //登录地址
		char                   loginURLSlave[32];   //登录备机地址
		char                   ip[16];              //本地IP
		char                   mac[18];             //本地MAC(XX:XX:XX:XX:XX:XX)
		char                   disk[40];            //硬盘序列号
		char                   text[400];           //交易所报单信息，格式:PC;IIP=xx.xx.xx.xx;IPORT=xx;LIP=xx.xx.xx.xx;MAC=XXXXXXXXXXXX;HD=xx;PCN=xx;CPU=xx;PI=x^xxxx^xxx^xx;VOL=xxxx-xxxx@K-STREAM
		NetworkServiceVendor   nsv;                 //网络供应商
	public:
		void SetPassword(const char* _password)
		{
			if (_password)
			{
				kmemcpy(password, _password, 30);
			}
		}
		void SetIP(const char* _ip)
		{
			if (_ip)
			{
				kmemcpy(ip, _ip, 16);
			}
		}
		void SetMac(const char* _mac)
		{
			if (_mac)
			{
				kmemcpy(mac, _mac, 18);
			}
		}
		void SetDisk(const char* _disk)
		{
			if (_disk)
			{
				kmemcpy(disk, _disk, 40);
			}
		}
		void SetText(const char* _text)
		{
			if (_text)
			{
				kmemcpy(text, _text, 400);
			}
		}
		void SetLoginURL(const char* _loginURL)
		{
			if (_loginURL)
			{
				kmemcpy(loginURL, _loginURL, 32);
			}
		}
		void SetLoginURLSlave(const char* _loginURLSlave)
		{
			if (_loginURLSlave)
			{
				memcpy(loginURLSlave, _loginURLSlave, 32);
			}
		}
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "LoginRequest:{"
				<< "clientId:" << clientId
				<< ",password:******"
				<< ",loginURL:" << loginURL
				<< ",ip:" << ip
				<< ",mac:" << mac
				<< ",disk:" << disk
				<< ",text:" << text
				<< ",nsv:" << nsv
				<< "}";
			return oss.str();
		}
	};

	//服务地址信息
	struct TradeServiceAddress
	{
		int32_t            groupId;               //分组号
		ProcessType        processType;           //进程类型
		std::vector<std::string> addresses;       //地址列表
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "groupId:" << groupId << ",processType:" << processType << "addresses:[";
			for (auto& address : addresses)
			{
				oss << address << ",";
			}
			oss << "]";
			return oss.str();
		}
	};

	//登录回报
	struct LoginResponse
	{
		clientId_t             clientId;                  //登录用户
		bool                   success;                   //是否成功
		int16_t                loginSeq;                  //登录序号
		ClientConnMode         connMode;                  //连接模式
		text_t                 environment;               //连接环境
		text_t                 text;                      //错误消息
	public:
		void SetText(const char* _text)
		{
			if (_text)
			{
				kmemcpy(text, _text, sizeof(text));
			}
		}
		void SetEnvironment(const char* _environment)
		{
			if (_environment)
			{
				kmemcpy(environment, _environment, sizeof(environment));
			}
		}
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "LoginResponse:{"
				<< "clientId:" << clientId
				<< ",success:" << success
				<< ",loginSeq:" << loginSeq
				<< ",connMode:" << (int)connMode
				<< ",environment:" << environment
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
	};

	// 登录算法平台回报
	struct LoginAlgoPlatformResponse
	{
		clientId_t             clientId;           //登录用户
		bool                   success;            //是否成功
		text_t                 text;               //错误消息
		text_t                 environment;        //连接环境
		void SetText(const char* _text)
		{
			if (_text)
			{
				memcpy(text, _text, sizeof(text_t));
			}
		}
		void SetEnvironment(const char* _environment)
		{
			if (_environment)
			{
				memcpy(environment, _environment, sizeof(text_t));
			}
		}
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "LoginAlgoPlatformResponse:{"
				<< "clientId:" << clientId
				<< ",success:" << success
				<< ",text:" << text
				<< ",environment:" << environment
				<< "}";
			return oss.str();
		}
	};

	//注销请求
	struct LogoutRequest
	{
		clientId_t             clientId;            //登录用户
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "LogoutRequest:{"
				<< "clientId:" << clientId
				<< "}";
			return oss.str();
		}
	};

	//注销回报
	struct LogoutResponse
	{
		clientId_t             clientId;            //登录用户
		bool                   success;             //是否成功
		text_t                 text;                //错误消息
	public:
		void SetText(const char* _text)
		{
			if (_text)
			{
				kmemcpy(text, _text, 100);
			}
		}
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "LogoutResponse:{"
				<< "clientId:" << clientId
				<< ",success:" << success
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
	};

	//订阅请求
	struct Subscription
	{
		requestid_t                  requestId;           //请求号
		std::vector<std::string>     topics;              //订阅主题
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "Subscription:{"
				<< "requestId:" << requestId
				<< ",topics:[";
			for (auto it = topics.begin(); it != topics.end(); it++)
			{
				oss << *it;
				if (it + 1 != topics.end())
				{
					oss << ",";
				}
			}
			oss << "]}";
			return oss.str();
		}
	};

	//订阅回报
	struct SubscriptionResponse
	{
		SubscriptionResponse() {}
		SubscriptionResponse(requestid_t _requestId, bool _success, std::string _text, std::vector<std::string> _topics)
		{
			requestId = _requestId;
			success = _success;
			text = _text;
			topics = _topics;
		}
		requestid_t               requestId;           //请求号
		bool                      success;             //是否成功
		std::string               text;                //错误消息
		std::vector<std::string>  topics;              //订阅主题
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "SubscriptionResponse:{"
				<< "requestId:" << requestId
				<< ",success:" << success
				<< ",text:" << text
				<< ",topics:[";
			for (auto it = topics.begin(); it != topics.end(); it++)
			{
				oss << *it;
				if (it + 1 != topics.end())
				{
					oss << ",";
				}
			}
			oss << "]}";
			return oss.str();
		}
	};

	//取消订阅请求
	struct UnSubscription
	{
		requestid_t              requestId;           //请求号
		std::vector<std::string> topics;              //订阅主题
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "UnSubscription:{"
				<< "requestId:" << requestId
				<< ",topics:[";
			for (auto it = topics.begin(); it != topics.end(); it++)
			{
				oss << *it;
				if (it + 1 != topics.end())
				{
					oss << ",";
				}
			}
			oss << "]}";
			return oss.str();
		}
	};

	//取消订阅回报
	struct UnSubscriptionResponse
	{
		UnSubscriptionResponse() {}
		UnSubscriptionResponse(requestid_t _requestId, bool _success, std::string _text, std::vector<std::string> _topics)
		{
			requestId = _requestId;
			success = _success;
			text = _text;
			topics = _topics;
		}
		requestid_t               requestId;           //请求号
		bool                      success;             //是否成功
		std::string               text;                //错误消息
		std::vector<std::string>  topics;              //订阅主题
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "UnSubscriptionResponse:{"
				<< "requestId:" << requestId
				<< ",success:" << success
				<< ",text:" << text
				<< ",topics:[";
			for (auto it = topics.begin(); it != topics.end(); it++)
			{
				oss << *it;
				if (it + 1 != topics.end())
				{
					oss << ",";
				}
			}
			oss << "]}";
			return oss.str();
		}
	};

	//获取主交易地址， 适用于直连核心的客户
	struct QueryTradeAddressRequest
	{
		int64_t                   requestId;           //请求号
		int32_t                   groupId;             //分组号
		int                       processType;         //进程类型
	public:
		std::string tostring() const
		{
			std::ostringstream oss;
			oss << "QueryTradeAddressRequest:{"
				<< "requestId:" << requestId
				<< ",groupId:" << groupId
				<< ",processType:" << processType
				<< "}";
			return oss.str();
		}
	};

	struct TradeAddressReport
	{
		int64_t                   requestId;           //请求号
		bool                      isSuccess;           //是否成功
		url_t                     tradeServerURL;      //交易核心地址
		int32_t                   groupId;             //分组号
		int                       processType;         //进程类型
		text_t                    text;
	public:
		void SetTradeServerURL(const char* _tradeServerURL)
		{
			if (_tradeServerURL)
			{
				kmemcpy(tradeServerURL, _tradeServerURL, 32);
			}
		}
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
			oss << "TradeAddressReport:{"
				<< "requestId:" << requestId
				<< ",isSuccess:" << isSuccess
				<< ",tradeServerURL:" << tradeServerURL
				<< ",groupId:" << groupId
				<< ",processType:" << processType
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
	};

	//系统错误
	struct SystemError
	{
		int64_t processId;           //进程编号
		int64_t errorCode;           //错误代码
		text_t  text;                //错误消息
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
			oss << "SystemError:{"
				<< "processId:" << processId
				<< ",errorCode:" << errorCode
				<< ",text:" << text
				<< "}";
			return oss.str();
		}
	};
}
#endif // !KMAX_BASEMSG
