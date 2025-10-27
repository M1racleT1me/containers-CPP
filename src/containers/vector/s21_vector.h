#ifndef S21_VECTOR_H
#define S21_VECTOR_H

namespace s21 {
template <class T>
class vector {
  // private attributes
 private:
  size_t m_size;
  size_t m_capacity;
  T *arr;
  // public attribures
 public:
  // member types
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;
  // private method
 private:
  void reserve_more_capacity(size_type size);
  // public methods
 public:
  vector() : m_size(0U), m_capacity(0U), arr(nullptr) {}
  explicit vector(size_type n)
      : m_size(n), m_capacity(n), arr(n ? new T[n] : nullptr) {}
  vector(std::initializer_list<value_type> const &items);

  vector(const vector &v)
      : m_size(v.m_size), m_capacity(v.m_capacity), arr(new T[v.m_capacity]) {
    std::copy(v.arr, v.arr + v.m_size, arr);
  }
  vector(vector &&v) : m_size(v.m_size), m_capacity(v.m_capacity), arr(v.arr) {
    v.arr = nullptr;
    v.m_size = 0;
    v.m_capacity = 0;
  }

  // destructor
  ~vector() { delete[] arr; }

  // element access
  reference at(size_type pos);
  reference operator[](size_type pos);
  const_reference front() const;
  const_reference back() const;
  T *data();

  // iterators
  iterator begin();
  iterator end();

  // capacity
  bool empty() const;
  size_type size() const;
  size_type max_size();
  void reserve(size_type size);
  size_type capacity() const;
  void shrink_to_fit();

  // modifiers
  void clear();
  iterator insert(iterator pos, const_reference value);
  void erase(iterator pos);
  void push_back(value_type v);
  void pop_back();
  void swap(vector &other);

  // operators
  vector &operator=(vector &&v) noexcept;

  template <typename... Args>
  iterator insert_many(const_iterator pos, Args &&...args);

  template <typename... Args>
  void insert_many_back(Args &&...args);
};

};  // namespace s21

#include "s21_vector.tpp"
#endif  // S21_VECTOR_H