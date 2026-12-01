#pragma once
#include <string>
#include <sstream>
#include <memory>
#include <cstdio>
#include "LogEvent.h"

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) = 0;
};

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& e) override {
        std::ostringstream os;
        os << "[" << e.timestamp << "] [" << e.level << "] [" << e.source << "] " << e.message;
        return os.str();
    }
};

class JsonFormatter : public ILogFormatter {
    static std::string escape(const std::string& s) {
        std::ostringstream os;
        for (unsigned char c : s) {
            switch (c) {
            case '"':  os << "\\\""; break;
            case '\\': os << "\\\\"; break;
            case '\n': os << "\\n";  break;
            case '\r': os << "\\r";  break;
            case '\t': os << "\\t";  break;
            default:
                if (c < 0x20) { char buf[8]; std::snprintf(buf, sizeof(buf), "\\u%04x", c); os << buf; }
                else os << c;
            }
        }
        return os.str();
    }
    static std::string isoTime(std::string t) {
        if (t.size() > 10 && t[10] == ' ') t[10] = 'T';
        return t;
    }
public:
    std::string format(const LogEvent& e) override {
        std::ostringstream os;
        os << "{\"timestamp\":\"" << isoTime(e.timestamp)
            << "\",\"level\":\"" << escape(e.level)
            << "\",\"source\":\"" << escape(e.source)
            << "\",\"message\":\"" << escape(e.message) << "\"}";
        return os.str();
    }
};

class CsvFormatter : public ILogFormatter {
    static std::string clean(std::string s) {
        for (char& c : s) if (c == ';' || c == '\n' || c == '\r') c = ' ';
        return s;
    }
public:
    std::string format(const LogEvent& e) override {
        std::ostringstream os;
        os << clean(e.timestamp) << ";" << clean(e.level) << ";" << clean(e.source) << ";" << clean(e.message);
        return os.str();
    }
};

inline std::shared_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") return std::make_shared<TextFormatter>();
    if (type == "json") return std::make_shared<JsonFormatter>();
    if (type == "csv")  return std::make_shared<CsvFormatter>();
    return nullptr;
}