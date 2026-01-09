






#include <iostream>
#include <winsock2.h> // 需要在 windows.h 之前
#include <iphlpapi.h> // 包含 GetAdaptersInfo
#include <windows.h>
#include <string>
#include <vector>

#pragma comment(lib, "IPHLPAPI.lib") // 链接 iphlpapi 库
#pragma comment(lib, "ws2_32.lib")   // 链接 winsock 库，GetAdaptersInfo 可能需要


#include "utils_ip.h"



// 定义一个结构体来存储IP和MAC信息
struct NetworkAdapterInfo {
    std::string adapterName; // 适配器名称 (Friendly Name)
    std::string ipAddress;
    std::string macAddress;
};

// 将MAC地址转换为字符串格式
std::string macToString(const unsigned char* mac, int length) {
    char macStr[18] = {0}; // 17 chars + null terminator
    if (length >= 6) {
        sprintf_s(macStr, "%.2X:%.2X:%.2X:%.2X:%.2X:%.2X",
                  mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    }
    return std::string(macStr);
}

// 获取网络适配器信息
std::vector<NetworkAdapterInfo> getNetworkAdapters() {
    std::vector<NetworkAdapterInfo> adapters;
    PIP_ADAPTER_INFO pAdapterInfo = nullptr;
    PIP_ADAPTER_INFO pAdapter = nullptr;
    ULONG ulOutBufLen = sizeof(IP_ADAPTER_INFO);

    // 首先调用 GetAdaptersInfo 获取所需缓冲区大小
    DWORD dwRetVal = GetAdaptersInfo(pAdapterInfo, &ulOutBufLen);

    if (dwRetVal == ERROR_BUFFER_OVERFLOW) {
        // 根据返回的大小分配缓冲区
        pAdapterInfo = (PIP_ADAPTER_INFO)malloc(ulOutBufLen);
        if (pAdapterInfo == nullptr) {
            std::cerr << "Error allocating memory needed to call GetAdaptersInfo\n";
            return adapters; // 返回空列表
        }

        // 再次调用 GetAdaptersInfo 获取实际数据
        dwRetVal = GetAdaptersInfo(pAdapterInfo, &ulOutBufLen);
    }

    if (dwRetVal == NO_ERROR) {
        pAdapter = pAdapterInfo;
        while (pAdapter) {
            // 检查是否为以太网或无线连接类型，避免回环等
            // dwType: 1 (MIB_IF_TYPE_OTHER), 6 (MIB_IF_TYPE_ETHERNET), 71 (IF_TYPE_IEEE80211)
            // 这里简单处理，获取所有类型（除了回环）
            if (pAdapter->Type != IF_TYPE_SOFTWARE_LOOPBACK) {
                 // 获取第一个IP地址 (pAdapter->IpAddressList)
                 // 注意：一个适配器可能有多个IP地址，这里只取第一个
                 if (strlen(pAdapter->IpAddressList.IpAddress.String) > 0) {
                     NetworkAdapterInfo info;
                     info.adapterName = std::string(pAdapter->Description); // 使用描述作为名称
                     info.ipAddress = std::string(pAdapter->IpAddressList.IpAddress.String);
                     info.macAddress = macToString(pAdapter->Address, pAdapter->AddressLength);
                     adapters.push_back(info);
                 }

                 // 如果需要获取所有IP地址，可以遍历 IpAddressList 链表
                 // IP_ADDR_STRING* pIpAddr = &(pAdapter->IpAddressList);
                 // while (pIpAddr) {
                 //     if (strlen(pIpAddr->IpAddress.String) > 0) {
                 //         NetworkAdapterInfo info;
                 //         info.adapterName = std::string(pAdapter->Description);
                 //         info.ipAddress = std::string(pIpAddr->IpAddress.String);
                 //         info.macAddress = macToString(pAdapter->Address, pAdapter->AddressLength);
                 //         adapters.push_back(info);
                 //     }
                 //     pIpAddr = pIpAddr->Next;
                 // }
            }
            pAdapter = pAdapter->Next;
        }
    } else {
        std::cerr << "GetAdaptersInfo failed with error: " << dwRetVal << std::endl;
    }

    // 释放内存
    if (pAdapterInfo) {
        free(pAdapterInfo);
    }

    return adapters;
}


std::string get_ip_address()
{
    std::vector<NetworkAdapterInfo> adapters = getNetworkAdapters();

    if (adapters.empty()) {
        std::cout << "No network adapters found or an error occurred.\n";
    } else {
        std::cout << "Network Adapters (excluding loopback):\n";
        for (const auto& adapter : adapters) {
            if ( adapter.ipAddress != "0.0.0.0" )
                return adapter.ipAddress;
        }
    }


    return "";
}



std::string get_mac_address()
{
    std::vector<NetworkAdapterInfo> adapters = getNetworkAdapters();

    if (adapters.empty()) {
        std::cout << "No network adapters found or an error occurred.\n";
    } else {
        std::cout << "Network Adapters (excluding loopback):\n";
        for (const auto& adapter : adapters) {
            if ( adapter.ipAddress != "0.0.0.0" )
                return adapter.macAddress;
        }
    }


    return "";
}


// 使用 std::remove 和 std::erase 替换冒号
std::string removeColonsErase(std::string mac_str) {
    mac_str.erase(std::remove(mac_str.begin(), mac_str.end(), ':'), mac_str.end());
    return mac_str;
}