#include "processreader.h"
#include <fstream>
#include <sstream>
#include <dirent.h>
#include <unistd.h>
#include <cctype>

ProcessReader::ProcessReader()
    : lastTotalJiffies(0), lastIdleJiffies(0),
      totalCPUUsage(0), memoryUsage(0) {}

long long ProcessReader::readTotalAndIdle(long long& idleOut) {
    std::ifstream file("/proc/stat");
    std::string cpu;
    long long user,nice,system,idle,iowait,irq,softirq,steal;
    file >> cpu >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;
    idleOut = idle + iowait;
    return user + nice + system + idle + iowait + irq + softirq + steal;
}

void ProcessReader::update() {
    // Skip first sample to avoid wrong CPU calculation
    if (lastTotalJiffies == 0) {
        lastTotalJiffies = readTotalAndIdle(lastIdleJiffies);
        return;
    }

    long long idleNow;
    long long totalNow = readTotalAndIdle(idleNow);
    long long diffTotal = totalNow - lastTotalJiffies;
    long long diffIdle  = idleNow  - lastIdleJiffies;
    if (diffTotal <= 0) diffTotal = 1;

    totalCPUUsage = (1.0 - (double)diffIdle / diffTotal) * 100.0;
    lastTotalJiffies = totalNow;
    lastIdleJiffies  = idleNow;

    std::ifstream mem("/proc/meminfo");
    std::string key;
    long value, totalMem=0, availMem=0;
    while (mem >> key >> value) {
        if (key == "MemTotal:") totalMem = value;
        if (key == "MemAvailable:") availMem = value;
    }
    memoryUsage = totalMem ? (float)(totalMem - availMem) / totalMem * 100 : 0;

    processes.clear();
    DIR* dir = opendir("/proc");
    if (!dir) return;

    struct dirent* entry;
    std::unordered_map<int,long long> newMap;

    while ((entry = readdir(dir)) != nullptr) {
        if (!isdigit(entry->d_name[0])) continue;

        int pid = atoi(entry->d_name);
        std::ifstream stat("/proc/" + std::string(entry->d_name) + "/stat");
        if (!stat) continue;

        std::string comm,state,tmp;
        long long ut,st,cut,cst;
        stat >> pid >> comm >> state;
        for(int i=0;i<10;i++) stat >> tmp;
        stat >> ut >> st >> cut >> cst;

        long long totalProc = ut + st + cut + cst;
        double cpu = (double)(totalProc - prevProcCpu[pid]) * 100 / diffTotal;
        newMap[pid] = totalProc;

        std::ifstream status("/proc/" + std::string(entry->d_name) + "/status");
        ProcessInfo p{pid,"",state,cpu,0};
        std::string line;
        while (getline(status,line)) {
            if (line.rfind("Name:",0)==0) p.name = line.substr(6);
            if (line.rfind("VmRSS:",0)==0) {
                std::stringstream ss(line.substr(6));
                ss >> p.memoryKB;
            }
        }
        processes.push_back(p);
    }
    closedir(dir);
    prevProcCpu.swap(newMap);
}
