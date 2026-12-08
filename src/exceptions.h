#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

class ConfigException : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class InvalidCarException : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class QueueFullException : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class EmptyQueueException : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class NoStationException : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

#endif
