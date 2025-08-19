#include "Log.hh"

namespace TPCLogging {

/// @brief global instance of the log system
Logger globalLogger(LogLevel::INFO, "TPC");

} // namespace TPCLogging
