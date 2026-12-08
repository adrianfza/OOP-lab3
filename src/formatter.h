#ifndef FORMATTER_H
#define FORMATTER_H

#include <string>
#include "log_level.h"

class Formatter {
 public:
  virtual ~Formatter() = default;
  virtual std::string format(LogLevel level, const std::string& name,
                             const std::string& message) const = 0;
};

#endif
