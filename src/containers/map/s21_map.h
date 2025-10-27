#ifndef S21_MAP_H
#define S21_MAP_H

#include "../RBtree/rbtree.h"
#include "../vector/s21_vector.h"

namespace s21 {
template <class Key, class T>
class map : public RedBlackTree<Key, T> {
 public:
  using key_type = Key;
  using mapped_type = T;
  using value_type = std::pair<const key_type, mapped_type>;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = typename RedBlackTree<Key, T>::MapIterator;
  using const_iterator = typename RedBlackTree<Key, T>::ConstMapIterator;
  using size_type = size_t;

 private:
  size_t m_size;
  size_t m_capacity;
  RedBlackTree<Key, T> tree;

 public:
  map() : m_size(0U), m_capacity(0U), tree() {}
  map(std::initializer_list<value_type> const& items);
  map(const map& m) : m_size(m.m_size), m_capacity(m.m_capacity) {}
  map(map&& m) : m_size(m.m_size), m_capacity(m.m_capacity) {
    m.m_size = 0;
    m.m_capacity = 0;
  }

  ~map() {}

  map& operator=(map&& m);

  // element access
  T& at(const Key& key);
  T& operator[](const Key& key);

  // iterators
  iterator begin();
  iterator end();

  // capacity
  bool empty();
  size_type size();
  size_type max_size();

  // modifiers
  void clear();
  std::pair<iterator, bool> insert(const value_type& value);
  std::pair<iterator, bool> insert(const Key& key, const T& obj);
  std::pair<iterator, bool> insert_or_assign(const Key& key, const T& obj);
  void erase(iterator pos);
  void swap(map& other);
  void merge(map& other);
  template <typename... Args>
  s21::vector<std::pair<iterator, bool>> insert_many(Args&&... args);

  bool contains(const Key& key);
};
};  // namespace s21

#include "s21_map.tpp"
#endif
