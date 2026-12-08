#ifndef PATTERN_FORMATTER_H
#define PATTERN_FORMATTER_H

#include <string>
#include "formatter.h"

class PatternFormatter : public Formatter {
 private:
  std::string pattern;
  std::string currentTime() const;

 public:
  explicit PatternFormatter(std::string pattern = "[%t] [%l] %n: %m");
  std::string format(LogLevel level, const std::string& name,
                     const std::string& message) const override;
};

#endif
