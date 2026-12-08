#include "log_level.h"
#include "exceptions.h"

std::string logLevelToString(LogLevel level) {
  switch (level) {
    case LogLevel::TRACE: return "TRACE";
    case LogLevel::INFO:  return "INFO";
    case LogLevel::WARN:  return "WARN";
    case LogLevel::ERROR: return "ERROR";
  }
  return "INFO";
}

LogLevel parseLogLevel(const std::string& text) {
  if (text == "TRACE") return LogLevel::TRACE;
  if (text == "INFO")  return LogLevel::INFO;
  if (text == "WARN")  return LogLevel::WARN;
  if (text == "ERROR") return LogLevel::ERROR;
  throw ConfigException("Unknown log level: " + text);
}
