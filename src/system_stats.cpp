#include "system_stats.hpp"
#include <sstream>
#include <iomanip>
#include <cmath>

namespace process_pulse {

std::string format_bytes(uint64_t bytes) {
    const char* units[] = {"B", "KB", "MB", "GB", "TB", "PB"};
    const int num_units = sizeof(units) / sizeof(units[0]);
    
    if (bytes == 0) {
        return "0 B";
    }

    int unit_index = 0;
    double size = static_cast<double>(bytes);

    while (size >= 1024.0 && unit_index < num_units - 1) {
        size /= 1024.0;
        unit_index++;
    }

    std::ostringstream oss;
    if (size < 10.0) {
        oss << std::fixed << std::setprecision(2) << size;
    } else if (size < 100.0) {
        oss << std::fixed << std::setprecision(1) << size;
    } else {
        oss << std::fixed << std::setprecision(0) << size;
    }
    oss << " " << units[unit_index];

    return oss.str();
}

std::string format_duration(uint64_t seconds) {
    std::ostringstream oss;

    if (seconds < 60) {
        oss << seconds << "s";
    } else if (seconds < 3600) {
        uint64_t mins = seconds / 60;
        uint64_t secs = seconds % 60;
        oss << mins << "m " << secs << "s";
    } else if (seconds < 86400) {
        uint64_t hours = seconds / 3600;
        uint64_t mins = (seconds % 3600) / 60;
        oss << hours << "h " << mins << "m";
    } else {
        uint64_t days = seconds / 86400;
        uint64_t hours = (seconds % 86400) / 3600;
        oss << days << "d " << hours << "h";
    }

    return oss.str();
}

std::string format_percent(double percent, int precision) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << percent << "%";
    return oss.str();
}

} // namespace process_pulse
