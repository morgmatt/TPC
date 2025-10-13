#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <string>

#define	   HEADER 	"\033[95m"
#define    OKBLUE 	"\033[94m"
#define    OKBLUE2 	"\033[1;34m"
#define    OKCYAN 	"\033[96m"
#define    OKGREEN 	"\033[92m"
#define    OKGREEN2 	"\033[1;32m"
#define    WARN 	"\033[93m"
#define    FAIL 		"\033[91m"
#define    FAIL2 		"\033[1;31m"
#define    ENDC 		"\033[0m"
#define    BOLD 		"\033[1m"
#define    DARK 		"\033[1;30m"
#define    UNDERLINE "\033[4m"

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

// Global logger instance
static Logger globalLogger(LogLevel::INFO);

#define SET_LOG_LEVEL(lvl) globalLogger.setLevel(lvl)
#define LOG_ERROR(msg)   globalLogger.error(msg)
#define LOG_WARNING(msg) globalLogger.warning(msg)
#define LOG_INFO(msg)    globalLogger.info(msg)
#define LOG_DEBUG(msg)   globalLogger.debug(msg)
#define LOG_HEADER(msg)  globalLogger.header(msg)

#endif
