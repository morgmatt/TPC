#ifndef TPC_LOGGER_HH
#define TPC_LOGGER_HH

#include <iostream>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>

/// @file Log.hh
/// @brief Sistema di logging avanzato per il framework TPC

// ===== COLORI ANSI =====
#define HEADER      "\033[95m"      // Magenta
#define OKBLUE      "\033[94m"      // Blu
#define OKBLUE2     "\033[1;34m"    // Blu bold
#define OKCYAN      "\033[96m"      // Ciano
#define OKGREEN     "\033[92m"      // Verde
#define OKGREEN2    "\033[1;32m"    // Verde bold
#define WARN        "\033[93m"      // Giallo
#define FAIL        "\033[91m"      // Rosso
#define FAIL2       "\033[1;31m"    // Rosso bold
#define ENDC        "\033[0m"       // Reset
#define BOLD        "\033[1m"       // Bold
#define DARK        "\033[1;30m"    // Grigio scuro
#define UNDERLINE   "\033[4m"       // Sottolineato

namespace TPCLogging {

enum class LogLevel { 
    QUIET = 0,    // Only critical errors
    ERROR = 1,    // Errors
    WARNING = 2,  // Warnings + errors
    INFO = 3,     // Info + warnings + errors (default)
    DEBUG = 4,    // Everything including debug
    VERBOSE = 5   // Everything + extra details
};

class Logger {
private:
    LogLevel _level;
    std::string _name;      // Name of the task/component
    bool _showTimestamp;    // Show timestamp
    bool _showColors;       // Enable colors (disable for file output)

public:
    Logger(LogLevel level = LogLevel::INFO, 
           const std::string& name = "", 
           bool showTimestamp = true,
           bool showColors = true) 
        : _level(level), _name(name), _showTimestamp(showTimestamp), _showColors(showColors) {}

    // Configuration setters
    void setLevel(LogLevel level) { _level = level; }
    void setName(const std::string& name) { _name = name; }
    void enableTimestamp(bool enable = true) { _showTimestamp = enable; }
    void enableColors(bool enable = true) { _showColors = enable; }
    
    LogLevel getLevel() const { return _level; }
    const std::string& getName() const { return _name; }

    // Methods for each level

    void error(const std::string& msg) const {
        if (_level >= LogLevel::ERROR) {
            logMessage("ERROR", msg, FAIL, std::cerr);
        }
    }
    
    void warning(const std::string& msg) const {
        if (_level >= LogLevel::WARNING) {
            logMessage("WARNING", msg, WARN, std::cout);
        }
    }
    
    void info(const std::string& msg) const {
        if (_level >= LogLevel::INFO) {
            logMessage("INFO", msg, OKBLUE, std::cout);
        }
    }
    
    void debug(const std::string& msg) const {
        if (_level >= LogLevel::DEBUG) {
            logMessage("DEBUG", msg, OKCYAN, std::cout);
        }
    }
    
    void verbose(const std::string& msg) const {
        if (_level >= LogLevel::VERBOSE) {
            logMessage("VERBOSE", msg, DARK, std::cout);
        }
    }
    
    void header(const std::string& msg) const {
        if (_level >= LogLevel::INFO) {
            std::string line = "====================================================================";
            logMessage("", line, HEADER, std::cout, false);
            logMessage("HEADER", msg, HEADER, std::cout);
            logMessage("", line, HEADER, std::cout, false);
        }
    }
    
    void success(const std::string& msg) const {
        if (_level >= LogLevel::INFO) {
            logMessage("SUCCESS", msg, OKGREEN2, std::cout);
        }
    }
    
    // Progress bar
    void progress(const std::string& task, int current, int total) const {
        if (_level >= LogLevel::INFO) {
            double percentage = (total > 0) ? (100.0 * current / total) : 0.0;
            std::stringstream ss;
            ss << task << " [" << current << "/" << total << "] " 
               << std::fixed << std::setprecision(1) << percentage << "%";
            logMessage("PROGRESS", ss.str(), OKGREEN, std::cout);
        }
    }

private:
    // Formatting and printing messages
    void logMessage(const std::string& level, const std::string& msg, 
                   const char* color, std::ostream& stream, bool showLevel = true) const {
        std::stringstream ss;
        
        // Timestamp
        if (_showTimestamp) {
            auto now = std::chrono::system_clock::now();
            auto time_t = std::chrono::system_clock::to_time_t(now);
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                now.time_since_epoch()) % 1000;
            
            ss << "[" << std::put_time(std::localtime(&time_t), "%H:%M:%S")
               << "." << std::setfill('0') << std::setw(3) << ms.count() << "] ";
        }

        // Name of the task/component
        if (!_name.empty()) {
            ss << "[" << _name << "] ";
        }

        // Level
        if (showLevel && !level.empty()) {
            ss << "[" << level << "] ";
        }

        // Message
        ss << msg;

        // Output with colors
        if (_showColors) {
            stream << color << ss.str() << ENDC << std::endl;
        } else {
            stream << ss.str() << std::endl;
        }
    }
};


// GLOBAL LOGGER

extern Logger globalLogger;

// Functions that make use of the global logger, for convenience
inline void logError(const std::string& msg) { globalLogger.error(msg); }
inline void logWarning(const std::string& msg) { globalLogger.warning(msg); }
inline void logInfo(const std::string& msg) { globalLogger.info(msg); }
inline void logDebug(const std::string& msg) { globalLogger.debug(msg); }
inline void logHeader(const std::string& msg) { globalLogger.header(msg); }
inline void logSuccess(const std::string& msg) { globalLogger.success(msg); }
inline void logProgress(const std::string& task, int current, int total) {
    globalLogger.progress(task, current, total);
}

// Convert log level to string and viceversa
inline std::string logLevelToString(LogLevel level) {
    switch (level) {
        case LogLevel::QUIET:   return "QUIET";
        case LogLevel::ERROR:   return "ERROR";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::VERBOSE: return "VERBOSE";
        default:                return "UNKNOWN";
    }
}

inline LogLevel stringToLogLevel(const std::string& level) {
    if (level == "QUIET")   return LogLevel::QUIET;
    if (level == "ERROR")   return LogLevel::ERROR;
    if (level == "WARNING") return LogLevel::WARNING;
    if (level == "INFO")    return LogLevel::INFO;
    if (level == "DEBUG")   return LogLevel::DEBUG;
    if (level == "VERBOSE") return LogLevel::VERBOSE;
    return LogLevel::INFO; // Default
}

} // namespace TPCLogging

// Compatibility with old logger
using LogLevel = TPCLogging::LogLevel;
using Logger = TPCLogging::Logger;

#endif // TPC_LOGGER_HH
