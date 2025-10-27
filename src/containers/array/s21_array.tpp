#include "s21_array.h"

namespace s21 {
template <typename T, std::size_t N>
array<T, N>::array() : size_(N) {
  data_ = new T[N];
}

template <typename T, std::size_t N>
array<T, N>::array(std::initializer_list<T> const &items) : size_(N) {
  data_ = new T[N]{};
  size_t i = 0;
  for (const auto &value : items) {
    data_[i++] = value;
  }
}

template <typename T, std::size_t N>
array<T, N>::array(const array &a) : size_(N) {
  data_ = new T[N];
  for (size_t i = 0; i < size_; i++) {
    data_[i] = a.data_[i];
  }
}

template <typename T, std::size_t N>
array<T, N>::array(array &&a) noexcept : data_(a.data_), size_(N) {
  a.data_ = nullptr;
}

template <typename T, std::size_t N>
array<T, N>::~array() {
  delete[] data_;
}

template <typename T, std::size_t N>
auto array<T, N>::operator=(const array &a) -> array & {
  if (this != &a) {
    delete[] data_;
    data_ = new T[N];
    size_ = a.size_;
    for (size_t i = 0; i < size_; i++) {
      data_[i] = a.data_[i];
    }
  }
  return *this;
}

template <typename T, std::size_t N>
auto array<T, N>::operator=(array &&a) -> array & {
  if (this != &a) {
    delete[] data_;
    data_ = a.data_;
    size_ = a.size_;
    a.data_ = nullptr;
    a.size_ = 0;
  }
  return *this;
}

template <typename T, std::size_t N>
typename array<T, N>::reference array<T, N>::at(size_t pos) {
  if (pos >= N) {
    throw std::out_of_range("Error: index out of range. Provide a valid index");
  }
  return data_[pos];
}

template <typename T, std::size_t N>
typename array<T, N>::reference array<T, N>::operator[](size_t pos) {
  return data_[pos];
}

template <typename T, std::size_t N>
typename array<T, N>::const_reference array<T, N>::front() const {
  static_assert(N > 0, "Error: array size must be greater than zero.");
  return data_[0];
}

template <typename T, std::size_t N>
typename array<T, N>::const_reference array<T, N>::back() const {
  static_assert(N > 0, "Error: array size must be greater than zero.");
  return data_[N - 1];
}

template <typename T, std::size_t N>
typename array<T, N>::iterator array<T, N>::data() {
  return data_;
}

template <typename T, std::size_t N>
bool array<T, N>::empty() {
  return size_ == 0;
}

template <typename T, std::size_t N>
typename array<T, N>::size_type array<T, N>::size() const {
  return size_;
}

template <typename T, std::size_t N>
typename array<T, N>::size_type array<T, N>::max_size() const {
  return size_;
}

template <typename T, std::size_t N>
typename array<T, N>::iterator array<T, N>::begin() {
  return &data_[0];
}

template <typename T, std::size_t N>
typename array<T, N>::iterator array<T, N>::end() {
  return &data_[size_];
}

template <typename T, std::size_t N>
void array<T, N>::swap(array &other) {
  if (this != &other) {
    for (size_t i = 0; i < size_; i++) {
      std::swap(data_[i], other.data_[i]);
    }
  }
}

template <typename T, std::size_t N>
void array<T, N>::fill(const_reference value) {
  for (size_t i = 0; i < size_; i++) {
    data_[i] = value;
  }
}

}  // namespace s21