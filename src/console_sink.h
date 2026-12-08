#ifndef CONSOLE_SINK_H
#define CONSOLE_SINK_H

#include <string>
#include "sink.h"

class ConsoleSink : public Sink {
 public:
  void write(const std::string& line) override;
};

#endif
