#ifndef S21_ARRAY_H
#define S21_ARRAY_H

#include <exception>
#include <initializer_list>
#include <iostream>
#include <utility>  // For std::move

namespace s21 {

template <class T, std::size_t N>
class array {
 private:
  T *data_;           // Pointer to the stored values
  std::size_t size_;  // Number of elements in the array

 public:
  // Type aliases for array elements
  using value_type = T;   // Type of an element (T is template parameter)
  using reference = T &;  // Type of the reference to an element
  using const_reference = const T &;  // Type of the constant reference
  using iterator = T *;  // Type for iterating through the container
  using const_iterator =
      const T *;  // Constant type for iterating through the container
  using size_type =
      size_t;  // Type of the container size (standard type is size_t)

  // Constructors
  array();  // Default constructor, creates empty array
  array(std::initializer_list<T> const
            &items);  // Initializer list constructor, creates array

  array(const array &a);      // Copy constructor
  array(array &&a) noexcept;  // Move constructor

  ~array();  // Destructor

  // Assignment operators
  array &operator=(const array &a);  // Copy assignment
  array &operator=(array &&a);       // Move assignment

  // Element access
  reference at(size_type pos);  // Access specified element with bounds checking
  reference operator[](size_type pos);  // Access specified element
  const_reference front() const;        // First element
  const_reference back() const;         // Last element
  iterator data();                      // Direct access to the underlying array

  // Capacity
  bool empty();                // Check if the array is empty
  size_type size() const;      // Current size of the array
  size_type max_size() const;  // Maximum size of the array

  // Iterators
  iterator begin();  // Returns an iterator to the beginning
  iterator end();    // Returns an iterator to the end

  // Modifiers
  void swap(array &other);           // Swap contents with another array
  void fill(const_reference value);  // Fill array with specified value
};

}  // namespace s21

#include "s21_array.tpp"
#endif  // S21_ARRAY_H