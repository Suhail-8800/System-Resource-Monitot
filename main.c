// main.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#ifdef _WIN32
#include <windows.h>
#include <sysinfoapi.h>
#else
#include <sys/sysinfo.h>
#include <sys/statvfs.h>
#endif

// Function declarations
double get_cpu_usage();
void get_memory_usage(double *used_mem_mb, double *total_mem_mb);
void get_disk_usage(double *used_disk_gb, double *total_disk_gb);
void clear_console();

int main() {
    printf("=== System Resource Monitor (C) ===\n");
    printf("Press Ctrl + C to exit.\n\n");

    while (1) {
        double cpu_usage = get_cpu_usage();

        double used_mem = 0, total_mem = 0;
        get_memory_usage(&used_mem, &total_mem);

        double used_disk = 0, total_disk = 0;
        get_disk_usage(&used_disk, &total_disk);

        clear_console();
        printf("=== System Resource Monitor (C) ===\n");
        printf("Time: ");
        time_t now = time(NULL);
        printf("%s", ctime(&now));
        printf("------------------------------------\n");
        printf("CPU Usage     : %.2f%%\n", cpu_usage);
        printf("Memory Usage  : %.2f MB / %.2f MB (%.2f%%)\n",
               used_mem, total_mem, (used_mem / total_mem) * 100);
        printf("Disk Usage    : %.2f GB / %.2f GB (%.2f%%)\n",
               used_disk, total_disk, (used_disk / total_disk) * 100);
        printf("------------------------------------\n");
        printf("Updating every 2 seconds...\n");

        sleep(2); // wait for 2 seconds
    }

    return 0;
}

// ================= CPU USAGE =====================
#ifdef _WIN32
double get_cpu_usage() {
    // Windows simple fallback (not precise)
    static FILETIME prevIdleTime, prevKernelTime, prevUserTime;
    FILETIME idleTime, kernelTime, userTime;

    if (!GetSystemTimes(&idleTime, &kernelTime, &userTime)) {
        return 0.0;
    }

    ULONGLONG idle = ((ULONGLONG)idleTime.dwHighDateTime << 32) | idleTime.dwLowDateTime;
    ULONGLONG kernel = ((ULONGLONG)kernelTime.dwHighDateTime << 32) | kernelTime.dwLowDateTime;
    ULONGLONG user = ((ULONGLONG)userTime.dwHighDateTime << 32) | userTime.dwLowDateTime;

    static int firstRun = 1;
    if (firstRun) {
        prevIdleTime = idleTime;
        prevKernelTime = kernelTime;
        prevUserTime = userTime;
        firstRun = 0;
        return 0.0;
    }

    ULONGLONG prevIdle = ((ULONGLONG)prevIdleTime.dwHighDateTime << 32) | prevIdleTime.dwLowDateTime;
    ULONGLONG prevKernel = ((ULONGLONG)prevKernelTime.dwHighDateTime << 32) | prevKernelTime.dwLowDateTime;
    ULONGLONG prevUser = ((ULONGLONG)prevUserTime.dwHighDateTime << 32) | prevUserTime.dwLowDateTime;

    ULONGLONG idleDiff = idle - prevIdle;
    ULONGLONG kernelDiff = kernel - prevKernel;
    ULONGLONG userDiff = user - prevUser;
    ULONGLONG sysDiff = kernelDiff + userDiff;

    prevIdleTime = idleTime;
    prevKernelTime = kernelTime;
    prevUserTime = userTime;

    double cpuUsage = (sysDiff - idleDiff) * 100.0 / sysDiff;
    return cpuUsage;
}
#else
double get_cpu_usage() {
    static long prevIdle = 0, prevTotal = 0;
    FILE *fp = fopen("/proc/stat", "r");
    if (!fp) return 0.0;

    char buffer[1024];
    fgets(buffer, sizeof(buffer), fp);
    fclose(fp);

    long user, nice, system, idle, iowait, irq, softirq;
    sscanf(buffer, "cpu %ld %ld %ld %ld %ld %ld %ld",
           &user, &nice, &system, &idle, &iowait, &irq, &softirq);

    long idleAll = idle + iowait;
    long total = user + nice + system + idle + iowait + irq + softirq;

    long diffIdle = idleAll - prevIdle;
    long diffTotal = total - prevTotal;
    double cpu = (1.0 - ((double)diffIdle / diffTotal)) * 100.0;

    prevIdle = idleAll;
    prevTotal = total;

    return cpu;
}
#endif

// ================= MEMORY USAGE =====================
void get_memory_usage(double *used_mem_mb, double *total_mem_mb) {
#ifdef _WIN32
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&memInfo);

    DWORDLONG totalPhys = memInfo.ullTotalPhys;
    DWORDLONG freePhys = memInfo.ullAvailPhys;
    *total_mem_mb = (double)totalPhys / (1024 * 1024);
    *used_mem_mb = (double)(totalPhys - freePhys) / (1024 * 1024);
#else
    struct sysinfo info;
    sysinfo(&info);

    *total_mem_mb = (double)info.totalram * info.mem_unit / (1024 * 1024);
    *used_mem_mb = (double)(info.totalram - info.freeram) * info.mem_unit / (1024 * 1024);
#endif
}

// ================= DISK USAGE =====================
void get_disk_usage(double *used_disk_gb, double *total_disk_gb) {
#ifdef _WIN32
    ULARGE_INTEGER freeBytes, totalBytes, totalFree;
    GetDiskFreeSpaceEx("C:\\", &freeBytes, &totalBytes, &totalFree);

    *total_disk_gb = (double)totalBytes.QuadPart / (1024 * 1024 * 1024);
    *used_disk_gb = (double)(totalBytes.QuadPart - freeBytes.QuadPart) / (1024 * 1024 * 1024);
#else
    struct statvfs stat;
    if (statvfs("/", &stat) != 0) return;

    double total = (double)stat.f_blocks * stat.f_frsize;
    double free = (double)stat.f_bfree * stat.f_frsize;

    *total_disk_gb = total / (1024 * 1024 * 1024);
    *used_disk_gb = (total - free) / (1024 * 1024 * 1024);
#endif
}

// ================= CLEAR CONSOLE =====================
void clear_console() {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[H\033[2J");
    fflush(stdout);
#endif
}
