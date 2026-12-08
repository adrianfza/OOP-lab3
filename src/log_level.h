#ifndef LOG_LEVEL_H
#define LOG_LEVEL_H

#include <string>

enum class LogLevel {
  TRACE,
  INFO,
  WARN,
  ERROR
};

std::string logLevelToString(LogLevel level);
LogLevel parseLogLevel(const std::string& text);

#endif
