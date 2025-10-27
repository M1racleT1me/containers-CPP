#ifndef S21_SET_H
#define S21_SET_H

#include "../RBtree/rbtree.h"
#include "../vector/s21_vector.h"

namespace s21 {
template <class Key>
class set : public RedBlackTree<Key, Key> {
 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = typename RedBlackTree<Key, Key>::SetIterator;
  using const_iterator = typename RedBlackTree<Key, Key>::ConstSetIterator;
  using size_type = size_t;

 private:
  size_t s_size;
  size_t s_capacity;
  RedBlackTree<Key, Key> tree;

 public:
  set() : s_size(0U), s_capacity(0U), tree() {}
  set(std::initializer_list<value_type> const& items);
  set(const set& s)
      : s_size(s.s_size), s_capacity(s.s_capacity), tree(s.tree) {}
  set(set&& s)
      : s_size(s.s_size), s_capacity(s.s_capacity), tree(std::move(s.tree)) {
    s.s_size = 0;
    s.s_capacity = 0;
  }

  ~set() {}

  set& operator=(set&& s);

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
  void erase(iterator pos);
  void swap(set& other);
  void merge(set& other);

  // lookup
  iterator find(const Key& key);
  bool contains(const Key& key) const;

  template <typename... Args>
  s21::vector<std::pair<iterator, bool>> insert_many(Args&&... args);
};
};  // namespace s21

#include "s21_set.tpp"
#endif
