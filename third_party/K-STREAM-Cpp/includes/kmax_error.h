/*-----------------------------------------------------------------------
 Copyright (c) 开源证券，保留所有权利。

 功能：
    为客户端提供接口及库的工程。
 修改：

-----------------------------------------------------------------------*/

#ifndef KMAX_ERROR
#define KMAX_ERROR

namespace kmax
{
    enum ErrorCode
    {
        ERROR_NULL_SPI = -3,                               //错误:未注册回调接口
        ERROR_UNKNOWN_REASONS = -2,                        //错误:未知错误
        ERROR_NULL_PARAMETERS = -1,                        //错误:参数空指针

        CORRECT = 0,                                       //正确

        ERROR_ALREADY_LOGIN = 1001,                        //错误:已登录
        ERROR_LOGIN_TIMEOUT,                               //错误:登录超时
        ERROR_NOT_LOGIN,                                   //错误:未登录
        ERROR_TRADING_DAY_UNMATCH,                         //错误:交易日不匹配
        ERROR_LOGIN_ERROR,                                 //错误:登录失败
        ERROR_MARKET_TIMEOUT,                              //错误:行情连接超时
        ERROR_TRADEADDRESS_TIMEOUT,                        //错误:交易地址同步超时

        ERROR_CREATE_AUTH_SERVICE,                         //错误:认证服务连接创建失败
        ERROR_CREATE_TRADE_SERVICE,                        //错误:交易服务连接创建失败
        ERROR_CREATE_QUERY_SERVICE,                        //错误:查询服务连接创建失败
        ERROR_CREATE_MARKET_SERVICE,                       //错误:行情服务连接创建失败

        ERROR_NOT_CONNECTED_TO_AUTH_SERVICE = 1101,        //错误:认证服务未连接
        ERROR_NOT_CONNECTED_TO_QUERY_SERVICE,              //错误:查询服务未连接
        ERROR_NOT_CONNECTED_TO_TRADE_SERVICE,              //错误:交易服务未连接
        ERROR_NOT_CONNECTED_TO_TRADE_FRONT,                //错误:交易前置未连接
        ERROR_NOT_CONNECTED_TO_MARKET_SERVICE,             //错误:行情服务未连接
        ERROR_TOKEN_MISSED,                                //错误:登录认证失效

        ERROR_CLIENT_ID_MISSED = 1201,                     //错误:登录账号缺失或无效
        ERROR_PASSWORD_MISSED,                             //错误:登录密码缺失或无效
        ERROR_LOCAL_IP_ADDRESS_MISSED,                     //错误:本地IP地址缺失或无效（要求IP必须属于本机且与登录请求的text中一致）
        ERROR_LOCAL_MAC_ADDRESS_MISSED,                    //错误:本地Mac地址缺失或无效（要求Mac必须属于本机且与登录请求的text中一致）
        ERROR_LOGIN_URL_MISSED,                            //错误:登录URL缺失或无效
        ERROR_ACCOUNT_MISSED,                              //错误:资金账号缺失或无效或无权限
        ERROR_BUSINESS_MISSED,                             //错误:业务类型缺失或无效
        ERROR_CLIENT_ORDER_ID_MISSED,                      //错误:客户端订单ID缺失或无效
        ERROR_MARKET_MISSED,                               //错误:市场缺失或无效
        ERROR_SECURITYACCOUNT_MISSED,                      //错误:证券账户缺失或无效
        ERROR_ORDER_QTY_ZERO,                              //错误:订单数量为0
        ERROR_NO_BASKET_LEGS,                              //错误:未找到任何篮子Leg
        ERROR_TOO_MANY_BASKET_LEGS,                        //错误:篮子leg过多，最大数量为1000
        ERROR_CLIENT_BASKET_ID_MISSED,                     //错误:篮子客户端ID缺失或无效
        ERROR_DUPLICATED_SYMBOL,                           //错误:篮子重复的证券代码
        ERROR_ORDER_SIDE_MISSED,                           //错误:订单方向缺失或无效
        ERROR_ORDER_OPENCLOSE,                             //错误:订单开平无效
        ERROR_ORDER_CREDITPOSITIONTYPE,                    //错误:订单信用头寸无效
        ERROR_ORDER_ORDERLOTTYPE,                          //错误:订单港股报盘类型寸无效
        ERROR_ORDER_STRATEGYTYPE,                          //错误:订单策略类型无效
        ERROR_DUPLICATED_CLIENT_ORDER_ID,                  //错误:重复的客户端订单ID
        ERROR_ORDER_ID_MISSED,                             //错误:订单ID缺失或无效
        ERROR_BASKET_ID_MISSED,                            //错误:篮子ID缺失或无效
        ERROR_TOO_MANY_QUERY_REQUEST,                      //错误:查询请求过快
        ERROR_REQUEST_ID_MISSED,                           //错误:请求ID缺失或无效
        ERROR_SYMBOL_MISSED,                               //错误:证券代码缺失或无效
        ERROR_NOACCOUNT_PERMISSION,                        //错误:无账户授权
        ERROR_PBU_MISSION,                                 //错误:PBU缺失或无效
        ERROR_BANKNO_MISSION,                              //错误:银行代号缺失或无效
        ERROR_CURRENCY_MISSION,                            //错误:币种缺失或无效
        ERROR_AMOUNT_MISSION,                              //错误:金额缺失或无效
        ERROR_BEGIN_MISSION,                               //错误:开始时间缺失或无效
        ERROR_UNKNOWNACTIONTYPE,                           //错误:未知的算法操作类型
        ERROR_TRANSFERCASHTYPE_MISSION,                    //错误:划转方向缺失或无效
        ERROR_MULT_QUERYTRADINGSECURITY,                   //错误:当前有在途查询可交易证券列表
        ERROR_MULT_QUERYNONTRADINGSECURITY,                //错误:当前有在途查询非交易证券列表
        ERROR_ORDERTYPE_MISSION,                           //错误:订单类型缺失或无效
        ERROR_PARAMS_NEGATIVE,                             //错误:参数为负
        ERROR_PRICE_NEGATIVE,                              //错误:价格为负
        ERROR_LOGINREQUEST_TEXT_FORMAT,                    //错误:登录请求交易所报单信息格式错误
        ERROR_NONE_ALGONODENO,                             //错误:未找到算法节点
		ERROR_URL_FORMAT,                                  //错误:URL格式错误,请使用tcp://ip:port (端口0~65535)

        ERROR_ALGO_START_TIME_MISSED = 1301,               //错误:算法开始时间缺失或无效
        ERROR_ALGO_END_TIME_MISSED,                        //错误:算法结束时间缺失或无效
    };
}
#endif // !KMAX_ERROR