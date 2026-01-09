

#include <stdio.h>
#include <string.h>
#include <time.h>

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <sstream>

#include "md.h"
#include "util_log.h"
#include "queue.h"
#include "utils_common.h"
#include "data.h"


#define PRId64 "lld"


CHSNsqSpiImpl* g_pHSNsqSpiImpl;


int SubscribMarketData(const char* symbol)
{
    FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, symbol);
    return g_pHSNsqSpiImpl->SubMarketData( symbol );
}

int UnSubscribMarketData(const char* symbol)
{
    FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, symbol);
    return g_pHSNsqSpiImpl->UnSubMarketData(symbol);
}

void WaitMDReady()
{
    while (g_pHSNsqSpiImpl == NULL || (g_pHSNsqSpiImpl != NULL && !g_pHSNsqSpiImpl->IsReady())) {
        FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, "等待行情数据就绪");
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, "行情数据就绪");
}


int init_md()
{
    FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, GetNsqApiVersion());

    std::string path = "log/";
    path += get_date() + "/";

    int nRequestID = 0;
    int iRetries = 0;

    //初始化行情api
    CHSNsqApi* lpNsqApi = NewNsqApiExt(path.c_str(), "./sdk_config.ini");
    g_pHSNsqSpiImpl = new CHSNsqSpiImpl(lpNsqApi);
    lpNsqApi->RegisterSpi(g_pHSNsqSpiImpl);

    // 说明：RegisterFront接口NSQ中无用，NSQ通过配置文件配置行情站点和灾备地址。为了和恒生经纪柜台保持兼容而保留该接口，调用无效
    lpNsqApi->RegisterFront("tcp://127.0.0.1:8888");

    // 说明：Init接口需调用，NSQ中接口参数均可不填，初始化参数从配置文件中读取。为了和恒生经纪柜台保持兼容
    int iRet = lpNsqApi->Init("license_3rd.dat");
    if (iRet != 0) {
        printf("init failed: iRet %d, error: %s\n", iRet, lpNsqApi->GetApiErrorMsg(iRet));
        return -1;
    }

    lpNsqApi->Join();

    return 0;
}





void SplitString(std::string& s, std::vector<std::string>& v, const std::string& c)
{
#if 1
    size_t n = s.find_last_not_of("\r\n");
    if (n != std::string::npos)
    {
        s.erase(n + 1, s.size() - n);
    }
    n = s.find_first_not_of("\r\n");
    if (n != std::string::npos)
    {
        s.erase(0, n);
    }
#endif
    std::string::size_type pos1, pos2;
    pos2 = s.find(c);
    pos1 = 0;
    while (std::string::npos != pos2) {
        v.push_back(s.substr(pos1, pos2 - pos1));
        pos1 = pos2 + c.size();
        pos2 = s.find(c, pos1);
    }
    if (pos1 != s.length()) {
        v.push_back(s.substr(pos1));
    }
}
std::vector<std::string> sh_codes, sz_codes, shhkt_codes, szhkt_codes;

void readUserFile(CHSNsqReqUserLoginField& reqLoginField, CHSNsqReqSecuTransactionRebuildField& reqTransRebuild)
{

    std::ifstream fin("user.properties");
    if (!fin.is_open()) {
        printf("Failed to open userlogin file user.properties, using default username/password!\n");
    }
    else {
        std::string temp_str;
        std::map<std::string, std::string> user_file;
        while (getline(fin, temp_str)) {
            size_t pos = temp_str.find("=");
            if (pos < temp_str.length() - 1) {
                std::string key = temp_str.substr(0, pos);
                key = key.substr(key.find_first_not_of(' '), key.find_last_not_of(' ') + 1);
                std::string value = temp_str.substr(pos + 1, temp_str.length());
                if (value != "") {
                    value = value.substr(value.find_first_not_of(' '), value.find_last_not_of(' ') + 1);
                    pos = value.find('\n');
                    value = value.substr(0, pos);
                    user_file[key] = value;
                }
            }
        }
        std::map<std::string, std::string>::iterator it = user_file.find("username");
        if (it != user_file.end()) {
            if (it->second.length() != 0 && it->second.length() < 18) {
                strncpy(reqLoginField.AccountID, it->second.c_str(), sizeof(reqLoginField.AccountID) - 1);
            }
            else {
                printf("UserName is too long, must be less than 18 characters!\n");
            }
        }
        it = user_file.find("password");
        if (it != user_file.end()) {
            if (it->second.length() != 0 && it->second.length() < 16) {
                strncpy(reqLoginField.Password, it->second.c_str(), sizeof(reqLoginField.Password) - 1);
            }
            else {
                printf("Password is too long, must be less than 16 characters!\n");
            }
        }
        it = user_file.find("sh_codes");
        if (it != user_file.end()) {
            if (it->second.length() != 0) {
                SplitString(it->second, sh_codes, ",");
            }
            else {
                printf("sh_codes is empty, using default all market subscription!\n");
            }
        }
        it = user_file.find("sz_codes");
        if (it != user_file.end()) {
            if (it->second.length() != 0) {
                SplitString(it->second, sz_codes, ",");
            }
            else {
                printf("sz_codes is empty, using default all market subscription!\n");
            }
        }
        it = user_file.find("shhkt_codes");
        if (it != user_file.end()) {
            if (it->second.length() != 0) {
                SplitString(it->second, shhkt_codes, ",");
            }
            else {
                printf("shhkt_codes is empty, using default all market subscription!\n");
            }
        }
        it = user_file.find("szhkt_codes");
        if (it != user_file.end()) {
            if (it->second.length() != 0) {
                SplitString(it->second, szhkt_codes, ",");
            }
            else {
                printf("szhkt_codes is empty, using default all market subscription!\n");
            }
        }
        it = user_file.find("ExchangeID");
        if (it != user_file.end()) {
            strncpy(reqTransRebuild.ExchangeID, it->second.c_str(), sizeof(reqTransRebuild.ExchangeID));
        }
        it = user_file.find("ChannelNo");
        if (it != user_file.end()) {
            reqTransRebuild.ChannelNo = atoi(it->second.c_str());
        }
        it = user_file.find("BeginSeqNo");
        if (it != user_file.end()) {
            reqTransRebuild.BeginSeqNo = atoi(it->second.c_str());
        }
        it = user_file.find("EndSeqNo");
        if (it != user_file.end()) {
            reqTransRebuild.EndSeqNo = atoi(it->second.c_str());
        }
        it = user_file.find("RebuildType");
        if (it != user_file.end()) {
            reqTransRebuild.RebuildType = it->second[0];
        }
        fin.close();
        printf("Load username[%s]/password[%s] from user.properties file successfully!\n", reqLoginField.AccountID, reqLoginField.Password);
    }
}




CHSNsqSpiImpl::CHSNsqSpiImpl(CHSNsqApi* lpHSNsqApi)
	{
        this->m_nRequestID = 1;
        this->m_qryInstrument = 0;
        this->m_bReady = false;
        this->m_symbolinfofile = "symbol_" + get_date() + ".csv";

		m_lpHSNsqApi = lpHSNsqApi;
		m_isConnected = false;
		m_isLogined = false;
		m_isAllInstrReady = false;
		m_iAllInstrCount = 0;

        f_sh_stock_init = NULL;
        f_sz_stock_init = NULL;
        f_sh_opt_init = NULL;
        f_sz_opt_init = NULL;
        f_sh_hkt_init = NULL;
        f_sz_hkt_init = NULL;
	}

CHSNsqSpiImpl::~CHSNsqSpiImpl()
{

}


int CHSNsqSpiImpl::SubMarketData(const char* symbol)
{
    CHSNsqReqSecuDepthMarketDataField req;
    strcpy(req.ExchangeID, HS_EI_SSE);
    strcpy(req.InstrumentID, symbol);

    return m_lpHSNsqApi->ReqSecuDepthMarketDataSubscribe(&req, 1, this->m_nRequestID++);
}

int CHSNsqSpiImpl::UnSubMarketData(const char* symbol)
{
    CHSNsqReqSecuDepthMarketDataField req;
    strcpy(req.ExchangeID, HS_EI_SSE);
    strcpy(req.InstrumentID, symbol);

    return m_lpHSNsqApi->ReqSecuDepthMarketDataCancel(&req, 1, this->m_nRequestID++);
}





CHSNsqReqUserLoginField g_reqLoginField;
void CHSNsqSpiImpl::OnFrontConnected()
{
    FMTLOG(fmtlog::INF, "md {} ", __FUNCTION__ );

	printf("OnFrontConnected\n");

    static int _s_nLoginReqId = 10000;
    //// 连接成功或断开重连后，需要调用登录接口

    strcpy(g_reqLoginField.AccountID, "test08");
    strcpy(g_reqLoginField.Password, "Hs1234");
        

    int iRet = m_lpHSNsqApi->ReqUserLogin(&g_reqLoginField, _s_nLoginReqId++);
    if (iRet != 0) {
        printf("login failed: iRet %d, error: %s\n", iRet, m_lpHSNsqApi->GetApiErrorMsg(iRet));
    }

	m_isConnected = true;


    FMTLOG(fmtlog::INF, "md {} ReqUserLogin: {}", __FUNCTION__, iRet);
}

void CHSNsqSpiImpl::OnFrontDisconnected(int nResult)
{
	printf("OnFrontDisconnected: nResult %d\n", nResult);
	//断线后，可以重新连接
	//重新连接成功后，需要重新向服务器发起订阅请求
}

void CHSNsqSpiImpl::OnRspUserLogin(CHSNsqRspUserLoginField *pRspUserLogin, CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    FMTLOG(fmtlog::INF, "md {} ", __FUNCTION__);
    if (0 == pRspInfo->ErrorID)
    {
        FMTLOG(fmtlog::INF, "md {} 登录成功 ", __FUNCTION__);
        this->m_isLogined = true;

        this->from_file( this->m_symbolinfofile, &this->m_vSecuInstrumentStaticInfo );
        if ( this->m_vSecuInstrumentStaticInfo.size() == 0 )
        {
            FMTLOG(fmtlog::INF, "md {} 从文件 {} 读取到的合约信息为空", __FUNCTION__, this->m_symbolinfofile);
            CHSNsqReqSecuDepthMarketDataField req;
            memcpy( req.ExchangeID, HS_EI_SZSE, sizeof(HS_EI_SZSE));
            m_lpHSNsqApi->ReqQrySecuInstruments( &req, 0, m_nRequestID++ );
        }
        else
        {
            FMTLOG(fmtlog::INF, "md {} 从文件 {} 读取到的合约信息成功", __FUNCTION__, this->m_symbolinfofile);
            this->m_bReady = true;
        }
    }
}

void CHSNsqSpiImpl::OnRspSecuDepthMarketDataSubscribe(CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    FMTLOG(fmtlog::INF, "md {} {} {} {} {}", __FUNCTION__, pRspInfo->ErrorID, pRspInfo->ErrorMsg, nRequestID, bIsLast);
}

void CHSNsqSpiImpl::OnRspSecuDepthMarketDataCancel(CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    FMTLOG(fmtlog::INF, "md {} {} {} {} {}", __FUNCTION__, pRspInfo->ErrorID, pRspInfo->ErrorMsg, nRequestID, bIsLast);
}

void CHSNsqSpiImpl::OnRtnSecuDepthMarketData(CHSNsqSecuDepthMarketDataField *pSecuDepthMarketData, HSIntVolume Bid1Volume[], HSNum Bid1Count, HSNum MaxBid1Count, HSIntVolume Ask1Volume[], HSNum Ask1Count, HSNum MaxAsk1Count)
{
#ifdef _DEBUG_MD
    printf("[OnRtnSecuDepthMarketData]: ExchangeID %s, InstrumentID %s, TradeDate %d, UpdateTime %d, PreClosePrice %lf, "
        "UpperLimitPrice %lf, LowerLimitPrice %lf, LastPrice %lf, AveragePrice %lf, TradeVolume %" PRId64 ", ChannelNo %d,\n"
        "\tBid1Price %lf, Bid1Volume %" PRId64 ", Bid1Volume[0] %" PRId64 ", Bid1Count %d, MaxBid1Count %d\n"
        "\tAsk1Price %lf, Ask1Volume %" PRId64 ", Ask1Volume[0] %" PRId64 ", Ask1Count %d, MaxAsk1Count %d\n",
        pSecuDepthMarketData->ExchangeID,
        pSecuDepthMarketData->InstrumentID,
        pSecuDepthMarketData->TradeDate,
        pSecuDepthMarketData->UpdateTime,
        pSecuDepthMarketData->PreClosePrice,
        pSecuDepthMarketData->UpperLimitPrice,
        pSecuDepthMarketData->LowerLimitPrice,
        pSecuDepthMarketData->LastPrice,
        pSecuDepthMarketData->AveragePrice,
        pSecuDepthMarketData->TradeVolume,
        pSecuDepthMarketData->ChannelNo,

        pSecuDepthMarketData->BidPrice[0], pSecuDepthMarketData->BidVolume[0], Bid1Volume[0], Bid1Count, MaxBid1Count,
        pSecuDepthMarketData->AskPrice[0], pSecuDepthMarketData->AskVolume[0], Ask1Volume[0], Ask1Count, MaxAsk1Count
    );
#endif
    
    queue_push(pSecuDepthMarketData);

    // 将行情数据保存到全局map
    std::string code = pSecuDepthMarketData->InstrumentID;
    AddMarketData(code, *pSecuDepthMarketData);
}

void CHSNsqSpiImpl::OnRtnSecuATPMarketData(CHSNsqSecuATPMarketDataField *pSecuDepthMarketData, HSIntVolume Bid1Volume[], HSNum Bid1Count, HSNum MaxBid1Count, HSIntVolume Ask1Volume[], HSNum Ask1Count, HSNum MaxAsk1Count)
{
    printf("OnRtnSecuATPMarketData: ExchangeID %s, InstrumentID %s, TradeDate %d, UpdateTime %d, PreClosePrice %lf, "
        "ClosePrice %lf, InstrumentTradeStatus %c, TradeVolume  %" PRId64 ", ChannelNo %d,\n"
        "\tBidPrice1 %lf, BidVolume1 %" PRId64 ", Bid1Volume[0] %" PRId64 ", Bid1Count %d, MaxBid1Count %d\n"
        "\tAskPrice1 %lf, AskVolume1 %" PRId64 ", Ask1Volume[0] %" PRId64 ", Ask1Count %d, MaxAsk1Count %d\n",
        pSecuDepthMarketData->ExchangeID,
        pSecuDepthMarketData->InstrumentID,
        pSecuDepthMarketData->TradeDate,
        pSecuDepthMarketData->UpdateTime,
        pSecuDepthMarketData->PreClosePrice,
        pSecuDepthMarketData->ClosePrice,
        pSecuDepthMarketData->InstrumentTradeStatus,
        pSecuDepthMarketData->TradeVolume,
        pSecuDepthMarketData->ChannelNo,

        pSecuDepthMarketData->BidPrice1, pSecuDepthMarketData->BidVolume1, Bid1Volume[0], Bid1Count, MaxBid1Count,
        pSecuDepthMarketData->AskPrice1, pSecuDepthMarketData->AskVolume1, Ask1Volume[0], Ask1Count, MaxAsk1Count
    );
}

void CHSNsqSpiImpl::OnRspSecuTransactionSubscribe(CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	printf("OnRspSecuTransactionSubscribe: nRequestID[%d], ErrorID[%d], ErrorMsg[%s]---------------------\n", nRequestID, pRspInfo->ErrorID, pRspInfo->ErrorMsg);
}

void CHSNsqSpiImpl::OnRspSecuTransactionCancel(CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	printf("OnRspSecuTransactionCancel: nRequestID[%d], ErrorID[%d], ErrorMsg[%s]---------------------\n", nRequestID, pRspInfo->ErrorID, pRspInfo->ErrorMsg);
}

void CHSNsqSpiImpl::OnRtnSecuTransactionTradeData(CHSNsqSecuTransactionTradeDataField *pSecuTransactionTradeData)
{
    // 主推-现货逐笔成交行情 
    /*CTransaction trans;
    trans.unRecNo = pSecuTransactionTradeData->SeqNo;
    trans.unBuyOrderRecNo = pSecuTransactionTradeData->TrdBuyNo;
    trans.unSellOrderRecNo = pSecuTransactionTradeData->TrdSellNo;
    trans.unTradePrice = pSecuTransactionTradeData->TrdPrice;
    trans.unTradeVolumn = pSecuTransactionTradeData->TrdVolume;
    trans.unTradeTime = pSecuTransactionTradeData->TransactTime;
    // todo
    if ( HS_TRD_Cancel == pSecuTransactionTradeData->TrdBSFlag )
        trans.cTradeKind = 'C';
    else
        trans.cTradeKind = '0';
    trans.cSide = 0; // todo
    

    this->m_quoteManager.OnTransaction(pSecuTransactionTradeData->InstrumentID, &trans);*/

    printf("[OnRtnSecuTransactionTradeData]: ExchangeID %s, InstrumentID %s, TransFlag %d, SeqNo %" PRId64 ", ChannelNo %d,"
        " TradeDate %d, TransactTime %d, TrdPrice %lf, TrdVolume %" PRId64 ", TrdMoney %lf,"
        " TrdBuyNo %" PRId64 ", TrdSellNo %" PRId64 ", TrdBSFlag %c, BizIndex %" PRId64 "\n",
        pSecuTransactionTradeData->ExchangeID,
        pSecuTransactionTradeData->InstrumentID,
        pSecuTransactionTradeData->TransFlag,
        pSecuTransactionTradeData->SeqNo,
        pSecuTransactionTradeData->ChannelNo,
        pSecuTransactionTradeData->TradeDate,
        pSecuTransactionTradeData->TransactTime,
        pSecuTransactionTradeData->TrdPrice,
        pSecuTransactionTradeData->TrdVolume,
        pSecuTransactionTradeData->TrdMoney,
        pSecuTransactionTradeData->TrdBuyNo,
        pSecuTransactionTradeData->TrdSellNo,
        pSecuTransactionTradeData->TrdBSFlag,
        pSecuTransactionTradeData->BizIndex
    );
}

void CHSNsqSpiImpl::OnRtnSecuTransactionEntrustData(CHSNsqSecuTransactionEntrustDataField *pSecuTransactionEntrustData)
{
    // 主推-现货逐笔委托行情 
    /*COrderEx order;
    order.unRecNo = pSecuTransactionEntrustData->SeqNo;
    order.unOrderPrice = pSecuTransactionEntrustData->OrdPrice;
    order.unOrderVolumn = pSecuTransactionEntrustData->OrdVolume;
    if ( HS_DC_Buy == pSecuTransactionEntrustData->OrdSide )
        order.cFunctionCode = '1';
    else if ( HS_DC_Sell == pSecuTransactionEntrustData->OrdSide )
        order.cFunctionCode = '2';
    if ( HS_ORT_Limit == pSecuTransactionEntrustData->OrdType )
        order.cOrderKind = '0';
    else if ( HS_ORT_Market == pSecuTransactionEntrustData->OrdType )
        order.cOrderKind = '1';
    else if ( HS_ORT_MarketSelf == pSecuTransactionEntrustData->OrdType )
        order.cOrderKind = 'U';
    this->m_quoteManager.OnOrder(pSecuTransactionEntrustData->InstrumentID, &order);*/

    printf("[OnRtnSecuTransactionEntrustData]: ExchangeID %s, InstrumentID %s, TransFlag %d, SeqNo %" PRId64 ", ChannelNo %d,"
        " TradeDate %d, TransactTime %d, OrdPrice %lf, OrdVolume %" PRId64 ", OrdSide %c,"
        " OrdType %c, OrdNo %" PRId64 ", BizIndex %" PRId64 ", TrdVolume %" PRId64 "\n",
        pSecuTransactionEntrustData->ExchangeID,
        pSecuTransactionEntrustData->InstrumentID,
        pSecuTransactionEntrustData->TransFlag,
        pSecuTransactionEntrustData->SeqNo,
        pSecuTransactionEntrustData->ChannelNo,
        pSecuTransactionEntrustData->TradeDate,
        pSecuTransactionEntrustData->TransactTime,
        pSecuTransactionEntrustData->OrdPrice,
        pSecuTransactionEntrustData->OrdVolume,
        pSecuTransactionEntrustData->OrdSide,
        pSecuTransactionEntrustData->OrdType,
        pSecuTransactionEntrustData->OrdNo,
        pSecuTransactionEntrustData->BizIndex,
        pSecuTransactionEntrustData->TrdVolume
    );
}

void CHSNsqSpiImpl::OnRtnSecuATPTransactionTradeData(CHSNsqSecuTransactionTradeDataField *pSecuTransactionTradeData)
{

}



void CHSNsqSpiImpl::OnRspQrySecuInstruments(CHSNsqSecuInstrumentStaticInfoField *pSecuInstrumentStaticInfo, CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    if (pSecuInstrumentStaticInfo != nullptr) {
        if ( pSecuInstrumentStaticInfo->SecurityType == HS_SET_Stock ) 
        {
            FMTLOG(fmtlog::INF, "md {} {} {} {} {} {}", __FUNCTION__, pSecuInstrumentStaticInfo->InstrumentID, pSecuInstrumentStaticInfo->InstrumentName, pRspInfo->ErrorID, pRspInfo->ErrorMsg, nRequestID, bIsLast);
            // 将股票数据保存到全局map中
            std::string instrumentId(pSecuInstrumentStaticInfo->InstrumentID);
            AddInstrumentData(instrumentId, *pSecuInstrumentStaticInfo);
            this->m_vSecuInstrumentStaticInfo.push_back(*pSecuInstrumentStaticInfo);
        }
    }

    if ( bIsLast && m_qryInstrument == 0 )
    {
        FMTLOG(fmtlog::INF, "md {} {} {} {} {} {}", __FUNCTION__, pSecuInstrumentStaticInfo->InstrumentID, pSecuInstrumentStaticInfo->InstrumentName, pRspInfo->ErrorID, pRspInfo->ErrorMsg, nRequestID, bIsLast);

        CHSNsqReqSecuDepthMarketDataField req;
        memcpy( req.ExchangeID, HS_EI_SSE, sizeof(HS_EI_SSE));
        m_lpHSNsqApi->ReqQrySecuInstruments( &req, 0, m_nRequestID++ );
        m_qryInstrument++;
    }
    else if( bIsLast && m_qryInstrument == 1 )
    {
        this->m_bReady = true;
        // 写入本地文件
        this->to_file(&this->m_vSecuInstrumentStaticInfo, this->m_symbolinfofile);
    }
}

/// Description: 期权订阅-行情应答
void CHSNsqSpiImpl::OnRspOptDepthMarketDataSubscribe(CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast) 
{
	printf("OnRspOptDepthMarketDataSubscribe: nRequestID[%d], ErrorID[%d], ErrorMsg[%s]---------------------\n", nRequestID, pRspInfo->ErrorID, pRspInfo->ErrorMsg);
}

/// Description: 期权订阅取消-行情应答
void CHSNsqSpiImpl:: OnRspOptDepthMarketDataCancel(CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast) 
{
	printf("OnRspOptDepthMarketDataCancel: nRequestID[%d], ErrorID[%d], ErrorMsg[%s]---------------------\n", nRequestID, pRspInfo->ErrorID, pRspInfo->ErrorMsg);
}

/// Description: 主推-期权行情
void CHSNsqSpiImpl::OnRtnOptDepthMarketData(CHSNsqOptDepthMarketDataField *pOptDepthMarketData) 
{
    CHSNsqOptDepthMarketDataField *p = pOptDepthMarketData;

    printf("[OnRtnOptDepthMarketData] %s,%lf,%lf,%lf,%lf,%lf,%lf,%" PRId64 ",%" PRId64 ",%lf,%lf,%lf,%lf,%lf,%lf,%" PRId64 ",%" PRId64 ",%lf,%lf,%" PRId64 ",%c,%c,%lf,%" PRId64 ",%d,%" PRId64 "\n",
        p->InstrumentID,p->LastPrice, p->PreClosePrice,p->OpenPrice, p->HighPrice, p->LowPrice, p->ClosePrice,p->PreOpenInterest, p->OpenInterest, p->PreSettlementPrice, p->SettlementPrice,
        p->UpperLimitPrice, p->LowerLimitPrice, p->PreDelta, p->CurDelta,(uint64)p->TradeDate*1000000000+p->UpdateTime, p->TradeVolume, p->TradeBalance,p->AveragePrice,
        p->TradesNum, p->InstrumentTradeStatus, p->OpenRestriction[0],p->AuctionPrice, p->AuctionVolume, p->LastEnquiryTime, p->LeaveQty);
    int i ;
    for(i = 0; i<10; i++)
    {
        printf("bid[%d]:%lf,%" PRId64 "\n",i, p->BidPrice[i], p->BidVolume[i]);
    }
    for(i = 0; i<10; i++)
    {
        printf("ask[%d]:%lf,%" PRId64 "\n", i, p->AskPrice[i], p->AskVolume[i]);
    }
}

 /// Description: 获取当前交易日合约应答
void CHSNsqSpiImpl:: OnRspQryOptInstruments(CHSNsqOptInstrumentStaticInfoField *pOptInstrumentStaticInfo, CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast) 
{
    
}
 
 /// Description: 获取合约的最新快照信息应答
void CHSNsqSpiImpl::OnRspQryOptDepthMarketData(CHSNsqOptDepthMarketDataField *pOptDepthMarketData, CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast) 
{
}

void CHSNsqSpiImpl::OnRspSecuTransactionData(CHSNsqSecuTransactionDataField *pSecuTransactionData, CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    printf("[OnRspSecuTransactionData]: CHSNsqRspInfoField ErrorID %d ErrorMsg %s bIsLast %d\n", pRspInfo->ErrorID, pRspInfo->ErrorMsg, bIsLast);
    if(pRspInfo->ErrorID == 0)
    {
        CHSNsqSecuTransactionDataField *p = pSecuTransactionData;
        if(p->TransType == HS_RTT_Trade) {
            printf("[OnRspSecuTransactionData]: ExchangeID %s, InstrumentID %s, TransFlag %d, SeqNo %" PRId64 ", ChannelNo %d,"
            " TradeDate %d, TransactTime %d, TrdPrice %lf, TrdVolume %" PRId64 ", TrdMoney %lf,"
            " TrdBuyNo %" PRId64 ", TrdSellNo %" PRId64 ", TrdBSFlag %c, BizIndex %" PRId64 "\n",
            p->TradeData.ExchangeID,
            p->TradeData.InstrumentID,
            p->TradeData.TransFlag,
            p->TradeData.SeqNo,
            p->TradeData.ChannelNo,
            p->TradeData.TradeDate,
            p->TradeData.TransactTime,
            p->TradeData.TrdPrice,
            p->TradeData.TrdVolume,
            p->TradeData.TrdMoney,
            p->TradeData.TrdBuyNo,
            p->TradeData.TrdSellNo,
            p->TradeData.TrdBSFlag,
            p->TradeData.BizIndex
            );
        } else if(p->TransType == HS_RTT_Entrust){
            printf("[OnRspSecuTransactionData]: ExchangeID %s, InstrumentID %s, TransFlag %d, SeqNo %" PRId64 ", ChannelNo %d,"
            " TradeDate %d, TransactTime %d, OrdPrice %lf, OrdVolume %" PRId64 ", OrdSide %c,"
            " OrdType %c, OrdNo %" PRId64 ", BizIndex %" PRId64 ", TrdVolume %" PRId64 "\n",
            p->EntrustData.ExchangeID,
            p->EntrustData.InstrumentID,
            p->EntrustData.TransFlag,
            p->EntrustData.SeqNo,
            p->EntrustData.ChannelNo,
            p->EntrustData.TradeDate,
            p->EntrustData.TransactTime,
            p->EntrustData.OrdPrice,
            p->EntrustData.OrdVolume,
            p->EntrustData.OrdSide,
            p->EntrustData.OrdType,
            p->EntrustData.OrdNo,
            p->EntrustData.BizIndex,
            p->EntrustData.TrdVolume
            );
        } else if (p->TransType == HS_RTT_BOND_Trade) {

            CHSNsqBondTransactionTradeDataField* pTransactionTradeData = &(p->BondTradeData);
            printf("ExchangeID %s, InstrumentID %s, TransFlag %d, SeqNo %" PRId64 ", ChannelNo %d,"
                    " TradeDate %d, TransactTime %d, TrdPrice %lf, TrdVolume %" PRId64 ","
                    " TrdBuyNo %" PRId64 ", TrdSellNo %" PRId64 ", TrdBSFlag %c, TradeType %d, SettlPeriod %d, SettlType %d\n",
                    pTransactionTradeData->ExchangeID,
                    pTransactionTradeData->InstrumentID,
                    pTransactionTradeData->TransFlag,
                    pTransactionTradeData->SeqNo,
                    pTransactionTradeData->ChannelNo,
                    pTransactionTradeData->TradeDate,
                    pTransactionTradeData->TransactTime,
                    pTransactionTradeData->TrdPrice,
                    pTransactionTradeData->TrdVolume,
                    pTransactionTradeData->TrdBuyNo,
                    pTransactionTradeData->TrdSellNo,
                    pTransactionTradeData->TrdBSFlag,
                    pTransactionTradeData->TradeType,
                    pTransactionTradeData->SettlPeriod,
                    pTransactionTradeData->SettlType
                );

        } else if (p->TransType == HS_RTT_BOND_Entrust) {
            CHSNsqBondTransactionEntrustDataField* pTransactionEntrustData = &(p->BondEntrustData);
            printf("ExchangeID %s, InstrumentID %s, TransFlag %d, SeqNo %" PRId64 ", ChannelNo %d,"
                " TradeDate %d, TransactTime %d, OrdPrice %lf, OrdVolume %" PRId64 ", OrdSide %c,"
                " OrdType %c, TradeType %d, SettlPeriod %d, SettlType %d, QuoteID %s, MemberID %s, InvestorType %s, InvestorID %s, TraderCode %s\n",
                pTransactionEntrustData->ExchangeID,
                pTransactionEntrustData->InstrumentID,
                pTransactionEntrustData->TransFlag,
                pTransactionEntrustData->SeqNo,
                pTransactionEntrustData->ChannelNo,
                pTransactionEntrustData->TradeDate,
                pTransactionEntrustData->TransactTime,
                pTransactionEntrustData->OrdPrice,
                pTransactionEntrustData->OrdVolume,
                pTransactionEntrustData->OrdSide,
                pTransactionEntrustData->OrdType,
                pTransactionEntrustData->TradeType,
                pTransactionEntrustData->SettlPeriod,
                pTransactionEntrustData->SettlType,
                pTransactionEntrustData->QuoteID,
                pTransactionEntrustData->MemberID,
                pTransactionEntrustData->InvestorType,
                pTransactionEntrustData->InvestorID,
                pTransactionEntrustData->TraderCode
            );

        } else {
            printf("error TransType:%c\n", p->TransType);
        }
    }
}

void CHSNsqSpiImpl::OnRspSecuTransactionDataTimeout(int nRequestID)
{
    printf("OnRspSecuTransactionDataTimeout nRequestID=%d\n", nRequestID);
}


/// Description: 获取港股通当前交易日合约应答
void CHSNsqSpiImpl::OnRspQryHktInstruments(CHSNsqHktInstrumentStaticInfoField *pHktInstrumentStaticInfo, CHSNsqRspInfoField *pRspInfo, int nRequestID, bool bIsLast) 
{
}

// Description: 主推-港股通行情
void CHSNsqSpiImpl::OnRtnHktDepthMarketData(CHSNsqHktDepthMarketDataField *pHktDepthMarketData) 
{
    printf("[OnRtnHktDepthMarketData]: ExchangeID %s, InstrumentID %s, TradeDate %d, UpdateTime %d, PreClosePrice %lf, "
        "UpperPrice %lf, LowPrice %lf, LastPrice %lf, NomianlPrice %lf, TradeVolume %" PRId64 ", ChannelNo %d,\n"
        "\tBid1Price %lf, Bid1Volume %" PRId64 "\n"
        "\tAsk1Price %lf, Ask1Volume %" PRId64 "\n",
        pHktDepthMarketData->ExchangeID,
        pHktDepthMarketData->InstrumentID,
        pHktDepthMarketData->TradeDate,
        pHktDepthMarketData->UpdateTime,
        pHktDepthMarketData->PreClosePrice,
        pHktDepthMarketData->HighPrice,
        pHktDepthMarketData->LowPrice,
        pHktDepthMarketData->LastPrice,
        pHktDepthMarketData->NomianlPrice,
        pHktDepthMarketData->TradeVolume,
        pHktDepthMarketData->ChannelNo,

        pHktDepthMarketData->BidPrice[0], pHktDepthMarketData->BidVolume[0],
        pHktDepthMarketData->AskPrice[0], pHktDepthMarketData->AskVolume[0]
    );

}


/// Description: 主推-深证债券逐笔成交行情
void CHSNsqSpiImpl::OnRtnBondTransactionTradeData(CHSNsqBondTransactionTradeDataField* pTransactionTradeData)
{
   
    printf("[OnRtnBondTransactionTradeData]: ExchangeID %s, InstrumentID %s, TransFlag %d, SeqNo %" PRId64 ", ChannelNo %d,"
        " TradeDate %d, TransactTime %d, TrdPrice %lf, TrdVolume %" PRId64 ","
        " TrdBuyNo %" PRId64 ", TrdSellNo %" PRId64 ", TrdBSFlag %c, TradeType %d, SettlPeriod %d, SettlType %d\n",
        pTransactionTradeData->ExchangeID,
        pTransactionTradeData->InstrumentID,
        pTransactionTradeData->TransFlag,
        pTransactionTradeData->SeqNo,
        pTransactionTradeData->ChannelNo,
        pTransactionTradeData->TradeDate,
        pTransactionTradeData->TransactTime,
        pTransactionTradeData->TrdPrice,
        pTransactionTradeData->TrdVolume,
        pTransactionTradeData->TrdBuyNo,
        pTransactionTradeData->TrdSellNo,
        pTransactionTradeData->TrdBSFlag,
        pTransactionTradeData->TradeType,
        pTransactionTradeData->SettlPeriod,
        pTransactionTradeData->SettlType
    );
}

/// Description: 主推-深证债券逐笔委托行情
void CHSNsqSpiImpl::OnRtnBondTransactionEntrustData(CHSNsqBondTransactionEntrustDataField* pTransactionEntrustData)
{
    printf("[OnRtnBondTransactionEntrustData]: ExchangeID %s, InstrumentID %s, TransFlag %d, SeqNo %" PRId64 ", ChannelNo %d,"
        " TradeDate %d, TransactTime %d, OrdPrice %lf, OrdVolume %" PRId64 ", OrdSide %c,"
        " OrdType %c, TradeType %d, SettlPeriod %d, SettlType %d, QuoteID %s, MemberID %s, InvestorType %s, InvestorID %s, TraderCode %s\n",
        pTransactionEntrustData->ExchangeID,
        pTransactionEntrustData->InstrumentID,
        pTransactionEntrustData->TransFlag,
        pTransactionEntrustData->SeqNo,
        pTransactionEntrustData->ChannelNo,
        pTransactionEntrustData->TradeDate,
        pTransactionEntrustData->TransactTime,
        pTransactionEntrustData->OrdPrice,
        pTransactionEntrustData->OrdVolume,
        pTransactionEntrustData->OrdSide,
        pTransactionEntrustData->OrdType == 0 ? '-' : pTransactionEntrustData->OrdType,
        pTransactionEntrustData->TradeType,
        pTransactionEntrustData->SettlPeriod,
        pTransactionEntrustData->SettlType,
        pTransactionEntrustData->QuoteID,
        pTransactionEntrustData->MemberID,
        pTransactionEntrustData->InvestorType,
        pTransactionEntrustData->InvestorID,
        pTransactionEntrustData->TraderCode
    );
}

std::string CHSNsqSpiImpl::to_string(const CHSNsqSecuInstrumentStaticInfoField* info)
{
    std::stringstream ss;
    ss << info->ExchangeID << ",";
    ss << info->InstrumentID << ",";
    ss << info->InstrumentName << ",";
    ss << info->SecurityType << ",";
    ss << info->PreClosePrice << ",";
    ss << info->UpperLimitPrice << ",";
    ss << info->LowerLimitPrice << ",";
    ss << info->PriceTick << ",";
    ss << info->BuyVolumeUnit << ",";
    ss << info->SellVolumeUnit << ",";
    ss << info->TradeDate;
    return ss.str();
}

bool CHSNsqSpiImpl::from_string(const std::string& str, CHSNsqSecuInstrumentStaticInfoField* out)
{
    if (!out) return false;
    
    std::vector<std::string> fields;
    std::stringstream ss(str);
    std::string field;
    
    while (std::getline(ss, field, ',')) {
        fields.push_back(field);
    }
    
    if (fields.size() < 11) return false;
    
    strncpy(out->ExchangeID, fields[0].c_str(), sizeof(out->ExchangeID) - 1);
    strncpy(out->InstrumentID, fields[1].c_str(), sizeof(out->InstrumentID) - 1);
    strncpy(out->InstrumentName, fields[2].c_str(), sizeof(out->InstrumentName) - 1);
    out->SecurityType = fields[3][0];
    out->PreClosePrice = atof(fields[4].c_str());
    out->UpperLimitPrice = atof(fields[5].c_str());
    out->LowerLimitPrice = atof(fields[6].c_str());
    out->PriceTick = atof(fields[7].c_str());
    out->BuyVolumeUnit = atoi(fields[8].c_str());
    out->SellVolumeUnit = atoi(fields[9].c_str());
    out->TradeDate = atoi(fields[10].c_str());
    
    return true;
}

void CHSNsqSpiImpl::to_file(const std::vector<CHSNsqSecuInstrumentStaticInfoField>* vecInfos, const std::string& fileName)
{
    if (!vecInfos) return;
    
    std::ofstream file(fileName);
    if (!file.is_open()) {
        return;
    }
    
    file << "ExchangeID,InstrumentID,InstrumentName,SecurityType,PreClosePrice,UpperLimitPrice,LowerLimitPrice,PriceTick,BuyVolumeUnit,SellVolumeUnit,TradeDate" << std::endl;
    
    for (const auto& info : *vecInfos) {
        file << to_string(&info) << std::endl;
    }
    
    file.close();
}

void CHSNsqSpiImpl::from_file(const std::string& fileName, std::vector<CHSNsqSecuInstrumentStaticInfoField>* out)
{
    if (!out) return;
    
    std::ifstream file(fileName);
    if (!file.is_open()) {
        return;
    }
    
    std::string line;
    bool isFirstLine = true;
    
    while (std::getline(file, line)) {
        if (isFirstLine) {
            isFirstLine = false;
            continue;
        }
        
        CHSNsqSecuInstrumentStaticInfoField info;
        if (from_string(line, &info)) {
            out->push_back(info);
        }
    }
    
    file.close();
}
