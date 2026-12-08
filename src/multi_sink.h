#ifndef MULTI_SINK_H
#define MULTI_SINK_H

#include <memory>
#include <string>
#include <vector>
#include "sink.h"

class MultiSink : public Sink {
 private:
  std::vector<std::shared_ptr<Sink>> sinks;

 public:
  void addSink(std::shared_ptr<Sink> sink);
  void write(const std::string& line) override;
};

#endif
