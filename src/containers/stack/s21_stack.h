#ifndef S21_STACK_H
#define S21_STACK_H

#include <utility>

#include "../vector/s21_vector.h"

namespace s21 {

template <typename T>
class stack {
 private:
  s21::vector<T> Vector_;  // Underlying container
 public:
  // Type aliases for stack elements
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = size_t;

  // Constructors
  stack();  // Default constructor
  stack(
      std::initializer_list<value_type> const &items);  // Init-list constructor
  stack(const stack &other);                            // Copy constructor
  stack(stack &&other);                                 // Move constructor

  // Destructor
  ~stack();

  // Move assignment
  stack &operator=(stack &&other);

  // Access top element
  const_reference top();

  // Capacity checks
  bool empty();      // Check if stack is empty
  size_type size();  // Get number of elements

  // Modifiers
  void push(const_reference value);  // Add element to stack
  void pop();                        // Remove top element
  void swap(stack &other);           // Swap contents with another stack
  template <typename... Args>
  void insert_many_back(Args &&...args);  // Insert multiple elements at the end
};

}  // namespace s21

#include "s21_stack.tpp"
#endif  // S21_STACK_H