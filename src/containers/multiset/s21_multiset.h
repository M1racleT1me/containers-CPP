#ifndef S21_MULTISET_H
#define S21_MULTISET_H

#include "../RBtree/rbtree.h"
#include "../vector/s21_vector.h"

namespace s21 {
template <class Key>
class multiset : public RedBlackTree<Key, Key> {
 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = typename RedBlackTree<Key, Key>::MultiSetIterator;
  using const_iterator = typename RedBlackTree<Key, Key>::ConstMultiSetIterator;
  using size_type = size_t;

 private:
  size_t s_size;
  size_t s_capacity;
  RedBlackTree<Key, Key> tree;

 public:
  multiset() : s_size(0U), s_capacity(0U), tree() {}
  multiset(std::initializer_list<value_type> const& items);
  multiset(const multiset& s)
      : s_size(s.s_size), s_capacity(s.s_capacity), tree(s.tree) {}
  multiset(multiset&& s)
      : s_size(s.s_size), s_capacity(s.s_capacity), tree(std::move(s.tree)) {
    s.s_size = 0;
    s.s_capacity = 0;
  }

  ~multiset() {}

  multiset& operator=(multiset&& s);

  // iterators
  iterator begin();
  iterator end();

  // capacity
  bool empty();
  size_type size();
  size_type max_size();

  // modifiers
  void clear();
  iterator insert(const value_type& value);
  void erase(iterator pos);
  void swap(multiset& other);
  void merge(multiset& other);

  // lookup
  size_type count(const Key& key);
  iterator find(const Key& key);
  bool contains(const Key& key);
  std::pair<iterator, iterator> equal_range(const Key& key);
  iterator lower_bound(const Key& key);
  iterator upper_bound(const Key& key);

  template <typename... Args>
  s21::vector<std::pair<iterator, bool>> insert_many(Args&&... args);
};
};  // namespace s21

#include "s21_multiset.tpp"
#endif
