cmake_minimum_required(VERSION 3.16)

project(StockMonitor VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置Qt 6的安装路径
set(CMAKE_PREFIX_PATH "D:/WorkSofteware/QT/6.7.3/msvc2019_64")

# 查找Qt模块
find_package(Qt6 REQUIRED COMPONENTS Core Quick Qml)

qt_standard_project_setup()

# 添加可执行文件
qt_add_executable(StockMonitor
    main.cpp
    UIModelTSRunInfo.cpp
    UIModelTSRunInfo.h
    configmodel.cpp
    configmodel.h
    UIStruct.cpp
    UIStruct.h
    UIClient.cpp
    UIClient.h
    app.cpp
    app.h
    queue.cpp
    md.cpp
    td.cpp
    ts.cpp
    data.cpp
    data.h
    utils_ip.h
    utils_ip.cpp
    BestQuoteTracker.h
    BestQuoteTracker.cpp
    qml.qrc
)

# 添加third_party的include路径
target_include_directories(StockMonitor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/K-STREAM-Cpp/includes
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/concurrentqueue
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/fmtlog
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/nsq_api/include
)

# 链接Qt库和第三方库
target_link_libraries(StockMonitor PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::Qml
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/nsq_api/win64/HSNsqApi.lib
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/K-STREAM-Cpp/libs/Windows/kmax_apid.lib
)

# 设置编译选项
if(WIN32)
    set_target_properties(StockMonitor PROPERTIES
        WIN32_EXECUTABLE FALSE
    )
    # 禁用特定警告
    target_compile_options(StockMonitor PRIVATE
        /wd4828  /wd4996    # 关闭文件编码警告
    )
endif()
