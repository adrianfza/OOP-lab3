#include "json_formatter.h"

#include <ctime>
#include <iomanip>
#include <sstream>

std::string JsonFormatter::currentTime() const {
  const std::time_t now = std::time(nullptr);
  const std::tm* local = std::localtime(&now);
  if (!local) {
    return "00:00:00";
  }
  std::ostringstream out;
  out << std::put_time(local, "%H:%M:%S");
  return out.str();
}

std::string JsonFormatter::escapeJson(const std::string& text) const {
  std::ostringstream out;
  for (char ch : text) {
    switch (ch) {
      case '"':  out << "\\\""; break;
      case '\\': out << "\\\\"; break;
      case '\n': out << "\\n"; break;
      case '\r': out << "\\r"; break;
      case '\t': out << "\\t"; break;
      default:   out << ch; break;
    }
  }
  return out.str();
}

std::string JsonFormatter::format(LogLevel level, const std::string& name,
                                  const std::string& message) const {
  std::ostringstream out;
  out << "{\"time\": \"" << currentTime() << "\", "
      << "\"level\": \"" << logLevelToString(level) << "\", "
      << "\"logger\": \"" << escapeJson(name) << "\", "
      << "\"message\": \"" << escapeJson(message) << "\"}";
  return out.str();
}
