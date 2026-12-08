#include "pattern_formatter.h"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <utility>

PatternFormatter::PatternFormatter(std::string pattern)
    : pattern(std::move(pattern)) {}

std::string PatternFormatter::currentTime() const {
  const std::time_t now = std::time(nullptr);
  const std::tm* local = std::localtime(&now);
  if (!local) {
    return "00:00:00";
  }
  std::ostringstream out;
  out << std::put_time(local, "%H:%M:%S");
  return out.str();
}

std::string PatternFormatter::format(LogLevel level, const std::string& name,
                                     const std::string& message) const {
  std::ostringstream out;
  for (std::size_t i = 0; i < pattern.size(); ++i) {
    if (pattern[i] != '%' || i + 1 == pattern.size()) {
      out << pattern[i];
      continue;
    }
    switch (pattern[++i]) {
      case 't': out << currentTime(); break;
      case 'l': out << logLevelToString(level); break;
      case 'n': out << name; break;
      case 'm': out << message; break;
      case '%': out << '%'; break;
      default:  out << '%' << pattern[i]; break;
    }
  }
  return out.str();
}
