#ifndef JSON_FORMATTER_H
#define JSON_FORMATTER_H

#include <string>
#include "formatter.h"

class JsonFormatter : public Formatter {
 private:
  std::string currentTime() const;
  std::string escapeJson(const std::string& text) const;

 public:
  std::string format(LogLevel level, const std::string& name,
                     const std::string& message) const override;
};

#endif
