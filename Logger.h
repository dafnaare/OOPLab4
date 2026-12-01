#pragma once
#include "LoggingProxy.h"

class Logger {
public:
    static LoggingProxy& getInstance() {
        static LoggingProxy instance;
        return instance;
    }
};