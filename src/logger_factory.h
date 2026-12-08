#ifndef LOGGER_FACTORY_H
#define LOGGER_FACTORY_H

#include <memory>
#include <string>
#include <vector>
#include "config.h"
#include "formatter.h"
#include "log_level.h"
#include "logger.h"
#include "sink.h"

class LoggerFactory {
 private:
  LogLevel level;
  std::shared_ptr<Formatter> formatter;
  std::shared_ptr<Sink> sink;
  std::vector<std::string> warnings;

  static std::string trim(const std::string& text);

 public:
  explicit LoggerFactory(const Config& config);
  Logger create(const std::string& name) const;
  const std::vector<std::string>& startupWarnings() const;
};

#endif
