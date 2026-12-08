#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H

#include <optional>
#include <utility>
#include <vector>
#include "exceptions.h"
#include "queue.h"

template <typename T>
class CircularQueue : public Queue<T> {
 private:
  std::vector<std::optional<T>> buffer;
  int capacity;
  int head = 0;
  int tail = 0;
  int count = 0;

 public:
  explicit CircularQueue(int capacity) : buffer(capacity), capacity(capacity) {
    if (capacity <= 0) {
      throw ConfigException("CircularQueue capacity must be positive");
    }
  }

  void enqueue(const T& item) override {
    if (isFull()) {
      throw QueueFullException("CircularQueue is full");
    }
    buffer[tail] = item;
    tail = (tail + 1) % capacity;
    ++count;
  }

  T dequeue() override {
    if (isEmpty()) {
      throw EmptyQueueException("CircularQueue is empty");
    }
    T item = std::move(*buffer[head]);
    buffer[head].reset();
    head = (head + 1) % capacity;
    --count;
    return item;
  }

  int size() const override {
    return count;
  }

  bool isEmpty() const override {
    return count == 0;
  }

  bool isFull() const override {
    return count == capacity;
  }
};

#endif
