#ifndef TWO_STACK_QUEUE_H
#define TWO_STACK_QUEUE_H

#include <utility>
#include <vector>
#include "exceptions.h"
#include "queue.h"

template <typename T>
class TwoStackQueue : public Queue<T> {
 private:
  std::vector<T> inStack;
  std::vector<T> outStack;

  void transferIfNeeded() {
    if (!outStack.empty()) {
      return;
    }
    while (!inStack.empty()) {
      outStack.push_back(std::move(inStack.back()));
      inStack.pop_back();
    }
  }

 public:
  void enqueue(const T& item) override {
    inStack.push_back(item);
  }

  T dequeue() override {
    transferIfNeeded();
    if (outStack.empty()) {
      throw EmptyQueueException("TwoStackQueue is empty");
    }
    T item = std::move(outStack.back());
    outStack.pop_back();
    return item;
  }

  int size() const override {
    return static_cast<int>(inStack.size() + outStack.size());
  }

  bool isEmpty() const override {
    return inStack.empty() && outStack.empty();
  }
};

#endif
