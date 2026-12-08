#ifndef LOGGER_H
#define LOGGER_H

#include <memory>
#include <string>
#include "formatter.h"
#include "log_level.h"
#include "sink.h"

class Logger {
 private:
  std::string name;
  LogLevel level;
  std::shared_ptr<Formatter> formatter;
  std::shared_ptr<Sink> sink;

 public:
  Logger(std::string name, LogLevel level,
         std::shared_ptr<Formatter> formatter,
         std::shared_ptr<Sink> sink);

  void log(LogLevel messageLevel, const std::string& message) const;
  void trace(const std::string& message) const;
  void info(const std::string& message) const;
  void warn(const std::string& message) const;
  void error(const std::string& message) const;
};

#endif
