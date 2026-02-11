#include <iostream>
#include <windows.h>
#include <iphlpapi.h>
#include <intrin.h>
#include <iomanip>
#include <string>

#pragma comment(lib, "iphlpapi.lib")

using namespace std;

/* ================= IP ADDRESS ================= */

void ShowIPAddress()
{
    system("color 4");
    cout << "\nWARNING: Sensitive Information\n";
    cout << "This will display your public network information.\n";
    cout << "Do you want to continue? (y/n): ";

    char choice;
    cin >> choice;

    if (choice != 'y' && choice != 'Y')
    {
        system("color 7");
        cout << "Operation cancelled.\n";
        return;
    }

    system("color 7");
    system("ipconfig | findstr /i \"IPv4\"");
}

/* ================= MAC ADDRESS ================= */

void ShowMACAddress()
{
    IP_ADAPTER_INFO adapterInfo[32];
    DWORD bufferSize = sizeof(adapterInfo);

    if (GetAdaptersInfo(adapterInfo, &bufferSize) == NO_ERROR)
    {
        PIP_ADAPTER_INFO adapter = adapterInfo;

        cout << "\nMAC Address:\n";

        while (adapter)
        {
            printf(" - %02X-%02X-%02X-%02X-%02X-%02X\n",
                adapter->Address[0],
                adapter->Address[1],
                adapter->Address[2],
                adapter->Address[3],
                adapter->Address[4],
                adapter->Address[5]);

            adapter = adapter->Next;
        }
    }
    else
    {
        cout << "Failed to get MAC address.\n";
    }
}

/* ================= CPU INFO ================= */

void ShowCPUInfo()
{
    int cpuInfo[4] = { 0 };
    char cpuBrand[48];

    __cpuid(cpuInfo, 0x80000002);
    memcpy(cpuBrand, cpuInfo, sizeof(cpuInfo));

    __cpuid(cpuInfo, 0x80000003);
    memcpy(cpuBrand + 16, cpuInfo, sizeof(cpuInfo));

    __cpuid(cpuInfo, 0x80000004);
    memcpy(cpuBrand + 32, cpuInfo, sizeof(cpuInfo));

    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);

    cout << "\nCPU Information:\n";
    cout << "Model: " << cpuBrand << endl;
    cout << "Cores: " << sysInfo.dwNumberOfProcessors << endl;
}

/* ================= RAM INFO ================= */

void ShowRAMInfo()
{
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(memInfo);

    GlobalMemoryStatusEx(&memInfo);

    DWORDLONG totalRAM = memInfo.ullTotalPhys;
    DWORDLONG freeRAM = memInfo.ullAvailPhys;

    cout << "\nRAM Information:\n";
    cout << "Total: " << (totalRAM / (1024 * 1024 * 1024)) << " GB\n";
    cout << "Free : " << (freeRAM / (1024 * 1024 * 1024)) << " GB\n";
}

/* ================= GPU INFO ================= */

void ShowGPUInfo()
{
    DISPLAY_DEVICE dd;
    dd.cb = sizeof(dd);

    cout << "\nGPU Information:\n";

    int device = 0;

    while (EnumDisplayDevices(NULL, device, &dd, 0))
    {
        if (dd.StateFlags & DISPLAY_DEVICE_ACTIVE)
        {
            wcout << L"Name: " << dd.DeviceString << endl;
        }

        device++;
    }
}

/* ================= MENU ================= */

void ShowMenu()
{
    cout << "\n==============================\n";
    cout << "   SYSTEM INFO TOOL\n";
    cout << "==============================\n";
    cout << "1. Show IP Address\n";
    cout << "2. Show MAC Address\n";
    cout << "3. Show CPU Info\n";
    cout << "4. Show RAM Info\n";
    cout << "5. Show GPU Info\n";
    cout << "6. Show All\n";
    cout << "0. Exit\n";
    cout << "==============================\n";
    cout << "Choice: ";
}

/* ================= MAIN ================= */

int main()
{
    int choice;

    cout << "Welcome to System Info Tool\n";
    cout << "Developed with pure C++ and it's open-source for you!\n";

    while (true)
    {
        ShowMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            ShowIPAddress();
            break;

        case 2:
            ShowMACAddress();
            break;

        case 3:
            ShowCPUInfo();
            break;

        case 4:
            ShowRAMInfo();
            break;

        case 5:
            ShowGPUInfo();
            break;

        case 6:
            ShowIPAddress();
            ShowMACAddress();
            ShowCPUInfo();
            ShowRAMInfo();
            ShowGPUInfo();
            break;
        case 7:
            cout << "Thanks for using the app." << endl;
            break;

        case 0:
            cout << "Goodbye!\n";
            return 0;

        default:
            cout << "Invalid choice!\n";
        }
    }
}