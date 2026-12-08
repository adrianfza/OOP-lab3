#include "config.h"
#include <fstream>
#include "exceptions.h"

std::string Config::trim(const std::string& text) {
  const auto start = text.find_first_not_of(" \t\r\n");
  if (start == std::string::npos) {
    return "";
  }
  const auto end = text.find_last_not_of(" \t\r\n");
  return text.substr(start, end - start + 1);
}

Config Config::load(const std::string& path) {
  std::ifstream file(path);
  if (!file) {
    throw ConfigException("Cannot open config file: " + path);
  }

  Config config;
  std::string line;
  while (std::getline(file, line)) {
    line = trim(line);
    if (line.empty() || line[0] == '#') {
      continue;
    }
    const auto eq = line.find('=');
    if (eq == std::string::npos) {
      continue;
    }
    const std::string key = trim(line.substr(0, eq));
    const std::string value = trim(line.substr(eq + 1));
    if (!key.empty()) {
      config.values[key] = value;
      config.orderedEntries.push_back({key, value});
    }
  }
  return config;
}

std::optional<std::string> Config::get(const std::string& key) const {
  const auto it = values.find(key);
  if (it == values.end()) {
    return std::nullopt;
  }
  return it->second;
}

std::string Config::getOr(const std::string& key,
                          const std::string& defaultValue) const {
  const auto value = get(key);
  return value ? *value : defaultValue;
}

std::optional<std::string> Config::operator[](const std::string& key) const {
  return get(key);
}

std::vector<std::pair<std::string, std::string>> Config::entriesWithPrefix(
    const std::string& prefix) const {
  std::vector<std::pair<std::string, std::string>> result;
  for (const auto& entry : orderedEntries) {
    if (entry.first.compare(0, prefix.size(), prefix) == 0) {
      result.push_back(entry);
    }
  }
  return result;
}
