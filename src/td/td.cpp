

#include "../util_log.h"
#include "../utils_common.h"
#include "td.h"



kmax::KMAXApi* g_pKMAXApi;
CTSSpi* g_pTDSpi;

int init_td()
{
	std::string path = "log/";
	path += get_date() + "/";
	g_pKMAXApi = kmax::KMAXApi::CreateApi(path.c_str(), kmax::LogLevel::TRACE, true);
	FMTLOG(fmtlog::INF, "{} {} ", __FUNCTION__, g_pKMAXApi->GetVersion());
	g_pKMAXApi->SetEncoding(kmax::Encoding::UTF8);
	g_pTDSpi = new CTSSpi(g_pKMAXApi);
	g_pKMAXApi->RegisterSpi(g_pTDSpi);

	kmax::LoginRequest loginRequest
	{
		63631105,
			"Admin@123",
			"tcp://123.58.99.219:6003",
			"tcp://123.58.99.219:6003",
			"192.168.43.93",
			"10:6F:D9:F5:ED:C1",
			"WD-WX42D21EP3S1",
			"PC;IIP=192.168.43.93;IPORT=5009;LIP=192.168.43.93;MAC=106FD9F5ED:C1;HD=1-0000;PCN=PCName;CPU=CPUNumber;PI=D^NTFS^488G^นคื๗;VOL=8EBA-DE89@K-STREAM;v1.0.6.0",
			kmax::NetworkServiceVendor::Unicom
	};
	auto errorCode = g_pKMAXApi->Login(&loginRequest);

	return 0;
}

int Buy( const char* symbol, double price, int volume, kmax::order_id_t* out)
{
	return g_pTDSpi->ReqOrderInsert(kmax::Side::BUY, symbol, price, volume, out );
}

int Sell(const char* symbol, double price, int volume, kmax::order_id_t* out)
{
	return g_pTDSpi->ReqOrderInsert(kmax::Side::SELL, symbol, price, volume, out);
}


int DeleteOrder(kmax::order_id_t origClientOrderId, kmax::order_id_t origOrderId)
{
	return g_pTDSpi->ReqOrderDelete(origClientOrderId, origOrderId);
}



