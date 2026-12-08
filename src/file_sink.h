#ifndef FILE_SINK_H
#define FILE_SINK_H

#include <fstream>
#include <string>
#include "sink.h"

class FileSink : public Sink {
 private:
  std::ofstream file;

 public:
  explicit FileSink(const std::string& path);
  void write(const std::string& line) override;
};

#endif
