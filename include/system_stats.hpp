#ifndef PROCESS_PULSE_SYSTEM_STATS_HPP
#define PROCESS_PULSE_SYSTEM_STATS_HPP

#include <cstdint>
#include <vector>
#include <string>

namespace process_pulse {

struct CpuStats {
    uint64_t user;
    uint64_t nice;
    uint64_t system;
    uint64_t idle;
    uint64_t iowait;
    uint64_t irq;
    uint64_t softirq;
    uint64_t steal;

    CpuStats()
        : user(0), nice(0), system(0), idle(0)
        , iowait(0), irq(0), softirq(0), steal(0)
    {}

    uint64_t total_active() const {
        return user + nice + system + irq + softirq + steal;
    }

    uint64_t total() const {
        return total_active() + idle + iowait;
    }
};

struct MemoryStats {
    uint64_t total_bytes;
    uint64_t available_bytes;
    uint64_t used_bytes;
    uint64_t cached_bytes;
    uint64_t buffers_bytes;
    uint64_t swap_total_bytes;
    uint64_t swap_used_bytes;

    MemoryStats()
        : total_bytes(0), available_bytes(0), used_bytes(0)
        , cached_bytes(0), buffers_bytes(0)
        , swap_total_bytes(0), swap_used_bytes(0)
    {}

    double usage_percent() const {
        if (total_bytes == 0) return 0.0;
        return (static_cast<double>(used_bytes) / total_bytes) * 100.0;
    }

    double swap_usage_percent() const {
        if (swap_total_bytes == 0) return 0.0;
        return (static_cast<double>(swap_used_bytes) / swap_total_bytes) * 100.0;
    }
};

struct SystemStats {
    double cpu_usage_percent;
    std::vector<double> per_core_usage;
    MemoryStats memory;
    uint32_t process_count;
    uint32_t thread_count;
    double load_average_1min;
    double load_average_5min;
    double load_average_15min;
    uint64_t uptime_seconds;

    SystemStats()
        : cpu_usage_percent(0.0)
        , process_count(0)
        , thread_count(0)
        , load_average_1min(0.0)
        , load_average_5min(0.0)
        , load_average_15min(0.0)
        , uptime_seconds(0)
    {}
};

// Utility functions for formatting
std::string format_bytes(uint64_t bytes);
std::string format_duration(uint64_t seconds);
std::string format_percent(double percent, int precision = 1);

} // namespace process_pulse

#endif // PROCESS_PULSE_SYSTEM_STATS_HPP
