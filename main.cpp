#include <iostream>
#include <Windows.h>
#include <psapi.h>

using namespace std;


double GetCPUUsage() {
    static ULARGE_INTEGER lastIdle = {0}, lastKernel = {0}, lastUser = {0};
    ULARGE_INTEGER idle, kernel, user;


    GetSystemTimes(
        (FILETIME*)&idle,
        (FILETIME*)&kernel,
        (FILETIME*)&user
    );

    double idleDiff = static_cast<double>(idle.QuadPart - lastIdle.QuadPart);

    double kernelDiff = static_cast<double>(kernel.QuadPart - lastKernel.QuadPart);

    double userDiff = static_cast<double>(user.QuadPart - lastUser.QuadPart);

    double totalDiff = kernelDiff + userDiff;

    lastIdle = idle;
    lastKernel = kernel;
    lastUser = user;

    if(totalDiff == 0)
        return 0.0;

    return 100.0 * (1.0 - idleDiff / totalDiff);
}

void GetMemoryUsage() {
    MEMORYSTATUSEX mem;
    mem.dwLength = sizeof(mem);
    GlobalMemoryStatusEx(&mem);

    cout << "RAM Used: " 
    << (mem.ullTotalPhys - mem.ullAvailPhys) / (1024 * 1024) 
    << " MB / " 
    << mem.ullTotalPhys / (1024 * 1024) << " MB\n";
}



void GetFreeDisk(const wchar_t* drive) {

    ULARGE_INTEGER freeBytes, totalBytes;

    if (GetDiskFreeSpaceExW(
        drive,
        &freeBytes,
        &totalBytes,
        nullptr
    )) {
        wcout << drive << L" Free: " 
        << freeBytes.QuadPart / (1024ULL * 1024 * 1024)
        << L" GB /"
        << totalBytes.QuadPart /  (1024ULL * 1024 * 1024)
        << L" GB\n";
    }
};

int main() {
    while(true) {
        system("cls");

        cout << "CPU Usage: " << GetCPUUsage() << "%\n";

        GetMemoryUsage();
        GetFreeDisk(L"C:\\");
        GetFreeDisk(L"D:\\");

        Sleep(1000);
    }
    return 0;
}