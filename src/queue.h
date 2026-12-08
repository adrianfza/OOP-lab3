#ifndef QUEUE_H
#define QUEUE_H

template <typename T>
class Queue {
 public:
  virtual ~Queue() = default;
  virtual void enqueue(const T& item) = 0;
  virtual T dequeue() = 0;
  virtual int size() const = 0;
  virtual bool isEmpty() const = 0;
  virtual bool isFull() const { return false; }
};

#endif
