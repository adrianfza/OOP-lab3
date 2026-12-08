#ifndef LINKED_QUEUE_H
#define LINKED_QUEUE_H

#include <utility>
#include "exceptions.h"
#include "queue.h"

template <typename T>
class LinkedQueue : public Queue<T> {
 private:
  struct Node {
    T data;
    Node* next;
    explicit Node(T value) : data(std::move(value)), next(nullptr) {}
  };

  Node* head = nullptr;
  Node* tail = nullptr;
  int count = 0;

 public:
  LinkedQueue() = default;
  LinkedQueue(const LinkedQueue&) = delete;
  LinkedQueue& operator=(const LinkedQueue&) = delete;

  ~LinkedQueue() override {
    while (head != nullptr) {
      Node* nextNode = head->next;
      delete head;
      head = nextNode;
    }
  }

  void enqueue(const T& item) override {
    Node* node = new Node(item);
    if (tail == nullptr) {
      head = node;
      tail = node;
    } else {
      tail->next = node;
      tail = node;
    }
    ++count;
  }

  T dequeue() override {
    if (isEmpty()) {
      throw EmptyQueueException("LinkedQueue is empty");
    }
    Node* front = head;
    T item = std::move(front->data);
    head = head->next;
    if (head == nullptr) {
      tail = nullptr;
    }
    delete front;
    --count;
    return item;
  }

  int size() const override {
    return count;
  }

  bool isEmpty() const override {
    return count == 0;
  }
};

#endif
