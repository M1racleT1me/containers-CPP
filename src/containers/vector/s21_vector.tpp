#include "s21_vector.h"

namespace s21 {
template <typename T>
void vector<T>::reserve_more_capacity(size_t size) {
  if (size > m_capacity) {
    value_type *buff = new value_type[size];
    for (size_t i = 0; i < m_size; ++i) buff[i] = std::move(arr[i]);
    delete[] arr;
    arr = buff;
    m_capacity = size;
  }
}

template <typename T>
vector<T>::vector(std::initializer_list<value_type> const &items) {
  arr = new value_type[items.size()];
  int i = 0;
  for (auto it = items.begin(); it != items.end(); it++) {
    arr[i] = *it;
    i++;
  }
  m_size = items.size();
  m_capacity = items.size();
}

// capacity -------------------------------------------------------------------
template <typename T>
bool vector<T>::empty() const {
  return m_size == 0;
}
template <typename T>
size_t vector<T>::size() const {
  return m_size;
}

template <typename T>
size_t vector<T>::max_size() {
  return std::numeric_limits<size_t>::max() / (2 * sizeof(T));
}

template <typename T>
size_t vector<T>::capacity() const {
  return m_capacity;
}
template <typename T>
void vector<T>::reserve(size_type size) {
  if (size > max_size()) {
    throw std::length_error("lengh_error");
  }
  reserve_more_capacity(size);
}
template <typename T>
void vector<T>::shrink_to_fit() {
  value_type *buff = new value_type[size()];
  for (size_t i = 0; i < m_size; ++i) buff[i] = std::move(arr[i]);
  delete[] arr;
  arr = buff;
  m_capacity = size();
}
// ----------------------------------------------------------------------------

// element access -------------------------------------------------------------
template <typename T>
typename vector<T>::reference vector<T>::at(size_type pos) {
  return arr[pos];
}
template <typename T>
typename vector<T>::reference vector<T>::operator[](size_type pos) {
  return arr[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::front() const {
  return arr[0];
}

template <typename T>
typename vector<T>::const_reference vector<T>::back() const {
  return arr[m_size - 1];
}

template <typename T>
T *vector<T>::data() {
  return arr;
}
// ----------------------------------------------------------------------------

// iterators ------------------------------------------------------------------
template <typename T>
typename vector<T>::iterator vector<T>::begin() {
  return arr;
}

template <typename T>
typename vector<T>::iterator vector<T>::end() {
  return arr + m_size;
}
// ----------------------------------------------------------------------------

// modifiers ------------------------------------------------------------------
template <typename T>
typename vector<T>::iterator vector<T>::insert(iterator pos,
                                               const_reference value) {
  size_type index = pos - arr;
  if (m_size == m_capacity) {
    reserve_more_capacity(m_size * 2);
  }
  for (size_type i = m_size; i > index; --i) {
    arr[i] = arr[i - 1];
  }
  arr[index] = value;
  m_size++;
  return arr + index;
}

template <typename T>
void vector<T>::push_back(T v) {
  if (m_size == m_capacity) {
    if (m_size == 0) {
      reserve_more_capacity(1);
    } else {
      reserve_more_capacity(m_size * 2);
    }
  }
  arr[m_size++] = v;
}

template <typename T>
void vector<T>::pop_back() {
  m_size--;
}

template <typename T>
void vector<T>::erase(iterator pos) {
  for (auto it = pos; it != end(); ++it) *it = *(it + 1);
  m_size--;
}

template <typename T>
void vector<T>::clear() {
  if constexpr (std::is_pointer_v<T>) {
    for (auto it = begin(); it != end(); ++it) {
      delete *it;
    }
  }
  m_size = 0;
}

template <typename T>
void vector<T>::swap(vector &other) {
  size_type t_size = m_size;
  size_type t_capacity = m_capacity;
  T *temp_arr = arr;

  m_size = other.m_size;
  m_capacity = other.m_capacity;
  arr = other.arr;

  other.m_size = t_size;
  other.m_capacity = t_capacity;
  other.arr = temp_arr;
}

// новый код
template <typename T>
vector<T> &vector<T>::operator=(vector<T> &&v) noexcept {
  if (this != &v) {
    std::swap(m_size, v.m_size);
    std::swap(m_capacity, v.m_capacity);
    std::swap(arr, v.arr);
  }
  return *this;
}

template <typename T>
template <typename... Args>
typename vector<T>::iterator vector<T>::insert_many(const_iterator pos,
                                                    Args &&...args) {
  iterator temp_begin = begin();
  if (m_capacity < m_size + sizeof...(args)) reserve(m_size + sizeof...(args));
  iterator position = begin() + (pos - temp_begin);
  vector<value_type> temp = {args...};
  for (size_t i = 0; i < temp.size(); ++i) {
    position = insert(position, temp[i]);
    position++;
  }
  return position;
}

template <typename T>
template <typename... Args>
void vector<T>::insert_many_back(Args &&...args) {
  insert_many(this->end(), args...);
}
};  // namespace s21
