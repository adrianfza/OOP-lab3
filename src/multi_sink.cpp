#include "multi_sink.h"
#include <utility>

void MultiSink::addSink(std::shared_ptr<Sink> sink) {
  sinks.push_back(std::move(sink));
}

void MultiSink::write(const std::string& line) {
  for (const auto& sink : sinks) {
    sink->write(line);
  }
}
