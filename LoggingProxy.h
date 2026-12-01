#pragma once
#include <memory>
#include <string>
#include "ILogger.h"
#include "ILogFormatter.h"

class LoggingProxy : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger;
    std::shared_ptr<ILogFormatter> formatter;

public:
    LoggingProxy() {
        formatter = std::make_shared<TextFormatter>();
        currentLogger = std::make_unique<ConsoleLogger>();
    }

    void setLogger(std::unique_ptr<ILogger> logger) {
        currentLogger = std::move(logger);
    }

    void setFormatter(std::shared_ptr<ILogFormatter> fmt) {
        formatter = fmt;
    }

    void log(const std::string& formattedMessage) override {
        if (currentLogger) {
            currentLogger->log(formattedMessage);
        }
    }

    void log(const LogEvent& event) {
        std::string formatted = formatter->format(event);
        log(formatted);
    }

    void setLoggerFromString(const std::string& type, const std::string& filename = "game_log.txt") {
        if (type == "console") {
            setLogger(std::make_unique<ConsoleLogger>());
        }
        else if (type == "null") {
            setLogger(std::make_unique<NullLogger>());
        }
        else if (type == "file") {
            setLogger(std::make_unique<FileLogger>(filename));
        }
    }

    void setFormatterFromString(const std::string& type) {
        if (auto f = createFormatter(type)) setFormatter(f);
    }
};