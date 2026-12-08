#include "logger.h"
#include <utility>

Logger::Logger(std::string name, LogLevel level,
               std::shared_ptr<Formatter> formatter,
               std::shared_ptr<Sink> sink)
    : name(std::move(name)),
      level(level),
      formatter(std::move(formatter)),
      sink(std::move(sink)) {}

void Logger::log(LogLevel messageLevel, const std::string& message) const {
  if (messageLevel < level) {
    return;
  }
  sink->write(formatter->format(messageLevel, name, message));
}

void Logger::trace(const std::string& message) const {
  log(LogLevel::TRACE, message);
}

void Logger::info(const std::string& message) const {
  log(LogLevel::INFO, message);
}

void Logger::warn(const std::string& message) const {
  log(LogLevel::WARN, message);
}

void Logger::error(const std::string& message) const {
  log(LogLevel::ERROR, message);
}
