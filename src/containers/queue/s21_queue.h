#ifndef S21_QUEUE_H
#define S21_QUEUE_H

#include "../list/s21_list.h"

namespace s21 {
template <typename T>
class queue {
 private:
  s21::list<T> List_;  // Underlying container

 public:
  // Type aliases for convenience
  using value_type = T;               // Type of elements in the queue.
  using reference = T &;              // Reference type for an element.
  using const_reference = const T &;  // Constant reference type for an element.
  using size_type = size_t;           // Type used for size/distance.

  // Constructors
  queue();  // Default constructor
  queue(std::initializer_list<T> const
            &items);          // Constructor to initialize with a list
  queue(const queue &other);  // Copy constructor
  queue(queue &&other);       // Move constructor

  // Destructor
  ~queue();  // Destructor

  // Operator
  queue &operator=(queue &&other);  // Move assignment operator

  // Element access
  const_reference front();  // Access the first element
  const_reference back();   // Access the last element

  // Capacity
  bool empty();      // Check if the queue is empty
  size_type size();  // Get the number of elements in the queue

  // Modifiers
  void push(const_reference value);  // Add an element to the end of the queue
  void pop();                        // Remove the first element from the queue
  void swap(queue &other);           // Exchange contents with another queue
  template <typename... Args>
  void insert_many_back(
      Args &&...args);  // Insert multiple elements at the end.
};
};  // namespace s21

#include "s21_queue.tpp"
#endif  // S21_QUEUE_H