#ifndef TPC_TASK_HH
#define TPC_TASK_HH

#include <string>
#include <iostream>
#include <map>
#include "Log.hh"

// Forward declarations
class DataManager;
class Config;

// Abstract base class for TPC analysis tasks
class TPCTask {
protected:
    // task specific logger
    mutable TPCLogging::Logger _logger;
    
public:
    TPCTask() : _logger(TPCLogging::LogLevel::INFO, "") {}
    
    virtual ~TPCTask() = default;

    // Name of the task (for debug and logging)
    virtual std::string getName() const = 0;

    // Task configuration (optional)
    // @param config Configuration object (from JSON file or parameters)
    virtual void configure(const Config& config) {
        // Configure the logger with the task name
        _logger.setName(getName());
        _logger.info("Task configured");
    }

    // Initialization of the task (optional)
    // Called once before processing data
    virtual void initialize() {
        _logger.debug("Task initialized");
    }

    // Data processing - MAIN METHOD
    // Each task implements its logic here
    // @param data Manager containing all tables (hits, clusters, tracks, etc.)
    virtual void process(DataManager& data) = 0;

    // Finalization of the task (optional)
    // Called once after processing all data
    // Useful for saving results, closing files, etc.
    virtual void finalize() {
        _logger.success("Task finalized");
    }

    // Convenience method to print task info
    virtual void printInfo() const {
        _logger.info("Task: " + getName());
    }

    // ===== LOGGING CONVENIENCE METHODS =====
    TPCLogging::Logger& getLogger() { return _logger; }
    const TPCLogging::Logger& getLogger() const { return _logger; }
    
    // Quick logging methods
    void logError(const std::string& msg) const { _logger.error(msg); }
    void logWarning(const std::string& msg) const { _logger.warning(msg); }
    void logInfo(const std::string& msg) const { _logger.info(msg); }
    void logDebug(const std::string& msg) const { _logger.debug(msg); }
    void logSuccess(const std::string& msg) const { _logger.success(msg); }
    void logProgress(const std::string& task, int current, int total) const { 
        _logger.progress(task, current, total); 
    }
};

// Configuration class for tasks
class Config {
private:
    std::map<std::string, float> _floatParams;
    std::map<std::string, int> _intParams;
    std::map<std::string, std::string> _stringParams;

public:
    // Set float parameter
    void setFloat(const std::string& name, float value) { _floatParams[name] = value; }
    
    // Get float parameter
    float getFloat(const std::string& name, float defaultValue = 0.0f) const {
        auto it = _floatParams.find(name);
        return (it != _floatParams.end()) ? it->second : defaultValue;
    }

    // Set int parameter
    void setInt(const std::string& name, int value) { _intParams[name] = value; }
    
    // Get int parameter
    int getInt(const std::string& name, int defaultValue = 0) const {
        auto it = _intParams.find(name);
        return (it != _intParams.end()) ? it->second : defaultValue;
    }

    // Set string parameter
    void setString(const std::string& name, const std::string& value) { _stringParams[name] = value; }
    
    // Get string parameter
    std::string getString(const std::string& name, const std::string& defaultValue = "") const {
        auto it = _stringParams.find(name);
        return (it != _stringParams.end()) ? it->second : defaultValue;
    }
    
    // Convenient methods for common types
    void set(const std::string& name, double value) { setFloat(name, static_cast<float>(value)); }
    void set(const std::string& name, float value) { setFloat(name, value); }
    void set(const std::string& name, int value) { setInt(name, value); }
    void set(const std::string& name, const std::string& value) { setString(name, value); }
    
    double get(const std::string& name, double defaultValue = 0.0) const { 
        return static_cast<double>(getFloat(name, static_cast<float>(defaultValue))); 
    }
};

#endif // TPC_TASK_HH
