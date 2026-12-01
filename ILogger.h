#pragma once
#include <iostream>
#include <fstream>
#include <string>

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const std::string& formattedMessage) = 0;
};

class ConsoleLogger : public ILogger {
public:
    void log(const std::string& msg) override {
        std::cout << msg << std::endl;
    }
};

class FileLogger : public ILogger {
private:
    std::ofstream file;
    std::string name;
public:
    explicit FileLogger(const std::string& filename) : file(filename, std::ios::app), name(filename) {
        if (!file.is_open()) {
            std::cerr << "Ошибка открытия файла лога: " << filename << std::endl;
        }
    }
    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    ~FileLogger() override {
        if (file.is_open()) file.close();
    }
    void log(const std::string& msg) override {
        if (!file.is_open()) return;
        file << msg << std::endl;
        if (!file) std::cerr << "Ошибка записи в файл лога: " << name << std::endl;
    }
};

class NullLogger : public ILogger {
public:
    void log(const std::string&) override {}
};