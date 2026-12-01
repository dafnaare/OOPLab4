#pragma once
#include <string>
#include <chrono>
#include <ctime>

struct LogEvent {
    std::string timestamp;
    std::string level;
    std::string source;
    std::string message;

    LogEvent(const std::string& lvl, const std::string& src, const std::string& msg)
        : level(lvl), source(src), message(msg) {
        timestamp = getCurrentTimestamp();
    }

    static std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t now_c = std::chrono::system_clock::to_time_t(now);

        std::tm timeInfo;

        localtime_s(&timeInfo, &now_c);

        char buf[100];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeInfo);
        return std::string(buf);
    }
};