#include "file_sink.h"
#include "exceptions.h"

FileSink::FileSink(const std::string& path)
    : file(path, std::ios::app) {
  if (!file) {
    throw ConfigException("Cannot open log file: " + path);
  }
}

void FileSink::write(const std::string& line) {
  file << line << '\n';
  file.flush();
}
