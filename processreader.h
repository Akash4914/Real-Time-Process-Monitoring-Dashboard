#ifndef PROCESSREADER_H
#define PROCESSREADER_H

#include <vector>
#include <string>
#include <unordered_map>

struct ProcessInfo {
    int pid;
    std::string name;
    std::string state;
    double cpuPercent;
    long memoryKB;
};

class ProcessReader {
public:
    ProcessReader();
    void update();

    float getTotalCPUUsage() const { return totalCPUUsage; }
    float getMemoryUsage() const { return memoryUsage; }
    const std::vector<ProcessInfo>& getProcesses() const { return processes; }

private:
    long long lastTotalJiffies;
    long long lastIdleJiffies;
    float totalCPUUsage;
    float memoryUsage;

    std::vector<ProcessInfo> processes;
    std::unordered_map<int, long long> prevProcCpu;

    long long readTotalAndIdle(long long& idleOut);
};

#endif
