



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>
#include <iostream>
#include <filesystem>
#include <thread>

#include "util_log.h"
#include "utils_common.h"
#include "./td/td.h"
#include "./md/md.h"
#include "./ts/ts.h"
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

	std::thread thread_td([]() {
		init_td();
		});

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
		});

	thread_md.join();
	thread_td.join();
	thread_ts.join();
	thread_other.join();

	return 0;
}
















