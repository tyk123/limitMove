



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>
#include <iostream>
#include <filesystem>
#include <thread>

#include "util_log.h"
#include "utils_common.h"
#include "td.h"
#include "md.h"
#include "ts.h"
#include "timer.h"
#include "queue.h"
#include "app.h"


extern int init_md();
extern int init_td();
extern int init_ts();

namespace fs = std::filesystem;


 int app_main(int argc, char* argv[])
{
	std::string path = "log/";
	path += get_date();
	fs::create_directory(path);
	
	path += "/app.log";
	fmtlog::setLogFile(path.c_str(), false);
	fmtlog::startPollingThread(3000000000);
	FMTLOG(fmtlog::INF, "------------------------------------------- start -------------------------------------------");

	std::thread thread_md([]() {
		init_md();
		});
	WaitMDReady( );
	
	std::thread thread_td([]() {
		init_td();
		});	
	WaitTDReady( );

	std::this_thread::sleep_for(std::chrono::seconds(5));
	std::thread thread_ts([]() {
		init_ts();
		});
	
	std::thread thread_other([]() {

		PeriodicTimestampTimer timer([](int timestamp) {
			CTimerData t;
			t.Time = timestamp;
			queue_push(&t);
			}, 500);

		timer.start();
		
		// 10秒定时器，用于查询账户资金
		PeriodicTimestampTimer accountCashTimer([](int timestamp) {
			ReqQryAccountCash();
			}, 10000);

		accountCashTimer.start();
		});

	thread_md.join();
	thread_td.join();
	thread_ts.join();
	thread_other.join();

	return 0;
}
















