#ifndef SINK_H
#define SINK_H

#include <string>

class Sink {
 public:
  virtual ~Sink() = default;
  virtual void write(const std::string& line) = 0;
};

#endif
