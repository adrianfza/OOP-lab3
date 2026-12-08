#ifndef CONFIG_H
#define CONFIG_H

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class Config {
 private:
  std::map<std::string, std::string> values;
  std::vector<std::pair<std::string, std::string>> orderedEntries;

  static std::string trim(const std::string& text);

 public:
  static Config load(const std::string& path);

  std::optional<std::string> get(const std::string& key) const;
  std::string getOr(const std::string& key, const std::string& defaultValue) const;
  std::optional<std::string> operator[](const std::string& key) const;

  std::vector<std::pair<std::string, std::string>> entriesWithPrefix(
      const std::string& prefix) const;
};

#endif
