#ifndef PROCESS_PULSE_PROCESS_HPP
#define PROCESS_PULSE_PROCESS_HPP

#include <string>
#include <chrono>
#include <cstdint>

namespace process_pulse {

struct ProcessInfo {
    int32_t pid;
    std::string name;
    std::string user;
    double cpu_percent;
    uint64_t memory_bytes;
    double memory_percent;
    std::chrono::seconds runtime;
    int priority;
    char state;
    std::string command_line;

    ProcessInfo() 
        : pid(0)
        , cpu_percent(0.0)
        , memory_bytes(0)
        , memory_percent(0.0)
        , runtime(0)
        , priority(0)
        , state('?') 
    {}

    bool operator<(const ProcessInfo& other) const {
        return pid < other.pid;
    }

    bool operator==(const ProcessInfo& other) const {
        return pid == other.pid;
    }
};

enum class SortColumn {
    PID,
    NAME,
    USER,
    CPU,
    MEMORY,
    RUNTIME,
    PRIORITY
};

enum class SortOrder {
    ASCENDING,
    DESCENDING
};

struct SortConfig {
    SortColumn column = SortColumn::CPU;
    SortOrder order = SortOrder::DESCENDING;
};

// Comparison functions for sorting
struct ProcessComparator {
    SortConfig config;

    explicit ProcessComparator(SortConfig cfg) : config(cfg) {}

    bool operator()(const ProcessInfo& a, const ProcessInfo& b) const {
        bool result = false;
        
        switch (config.column) {
            case SortColumn::PID:
                result = a.pid < b.pid;
                break;
            case SortColumn::NAME:
                result = a.name < b.name;
                break;
            case SortColumn::USER:
                result = a.user < b.user;
                break;
            case SortColumn::CPU:
                result = a.cpu_percent < b.cpu_percent;
                break;
            case SortColumn::MEMORY:
                result = a.memory_bytes < b.memory_bytes;
                break;
            case SortColumn::RUNTIME:
                result = a.runtime < b.runtime;
                break;
            case SortColumn::PRIORITY:
                result = a.priority < b.priority;
                break;
        }

        return config.order == SortOrder::ASCENDING ? result : !result;
    }
};

} // namespace process_pulse

#endif // PROCESS_PULSE_PROCESS_HPP
