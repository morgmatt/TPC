#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <string>
#include "ConstantsTPC.hh"



using namespace std;

enum class LogLevel { QUIET = 0, ERROR = 1, WARNING = 2, INFO = 3, DEBUG = 4 };

class Logger {
    LogLevel _level;

public:
    Logger(LogLevel level = LogLevel::INFO) : _level(level) {}

    void setLevel(LogLevel lvl) { _level = lvl; }

    void error(const string& msg) const {
        if (_level >= LogLevel::ERROR) cerr << FAIL << "[ERROR] " << msg << ENDC << endl;
    }

    void warning(const string& msg) const {
        if (_level >= LogLevel::WARNING) cout << WARN << "[WARNING] " << msg << ENDC << endl;
    }

    void header(const string& msg) const {
        if (_level >= LogLevel::INFO){
            cout << HEADER << "====================================================================" << ENDC << endl;
            cout << HEADER << "[INFO] " << msg << ENDC << endl;
            cout << HEADER << "====================================================================" << ENDC << endl;
        } 
    }

    void info(const string& msg) const {
        if (_level >= LogLevel::INFO) cout << OKBLUE << "[INFO] " << msg << ENDC << endl;
    }

    void debug(const string& msg) const {
        if (_level >= LogLevel::DEBUG) cout << OKCYAN << "[DEBUG] " << msg << ENDC << endl;
    }
};

#endif
