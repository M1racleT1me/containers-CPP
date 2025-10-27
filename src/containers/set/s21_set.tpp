namespace s21 {
template <typename Key>
set<Key>::set(std::initializer_list<value_type> const& items) : set() {
  for (const auto& item : items) insert(item);
}

template <typename Key>
set<Key>& set<Key>::operator=(set<Key>&& s) {
  if (this != &s) {
    delete tree;
    tree = std::move(s.tree);
    s.tree = nullptr;
    s_size = s.s_size;
    s_capacity = s.s_capacity;
    s_size = 0;
    s_capacity = 0;
  }
  return *this;
}

template <typename Key>
bool set<Key>::empty() {
  return s_size == 0;
}

template <typename Key>
size_t set<Key>::size() {
  return s_size;
}

template <typename Key>
size_t set<Key>::max_size() {
  return std::numeric_limits<size_t>::max() / (sizeof(Key));
}

template <typename Key>
void set<Key>::clear() {
  if (s_size > 0) {
    tree.deleteTree(tree.root);
    tree.root = nullptr;
    s_size = 0;
  }
}

template <typename Key>
typename set<Key>::iterator set<Key>::begin() {
  typename RedBlackTree<Key, Key>::Node* firstNode = tree.getMin();
  return iterator(firstNode);
}

template <typename Key>
typename set<Key>::iterator set<Key>::end() {
  return iterator(nullptr);
}

template <typename Key>
std::pair<typename set<Key>::iterator, bool> set<Key>::insert(
    const value_type& value) {
  auto [node, inserted] = tree.insert(value, value);
  if (inserted) ++s_size;
  return {iterator(node), inserted};
}

template <typename Key>
void set<Key>::erase(iterator pos) {
  if (pos != end()) {
    typename RedBlackTree<Key, Key>::Node* node = pos.current;
    ++pos;
    tree.erase(node);
    --s_size;

  } else {
    throw std::out_of_range("Iterator out of range or container is empty.");
  }
}
template <typename Key>
void set<Key>::swap(set& other) {
  RedBlackTree<Key, Key> tempTree;
  tempTree = std::move(tree);
  tree = std::move(other.tree);
  other.tree = std::move(tempTree);
  size_t tempSize = s_size;
  size_t tempCapacity = s_capacity;

  s_size = other.s_size;
  s_capacity = other.s_capacity;

  other.s_size = tempSize;
  other.s_capacity = tempCapacity;
}

template <typename Key>
void set<Key>::merge(set<Key>& other) {
  auto it = other.begin();
  while (it != other.end()) {
    auto current = it;
    ++it;

    auto [_, inserted] = insert(*current);
    if (inserted) {
      other.erase(current);
    }
  }
}

template <typename Key>
typename set<Key>::iterator set<Key>::find(const Key& key) {
  return RedBlackTree<Key, Key>::find(key);
}

template <typename Key>
bool set<Key>::contains(const Key& key) const {
  return tree.find(key) != nullptr;
}

template <typename Key>
template <typename... Args>
s21::vector<std::pair<typename set<Key>::iterator, bool>> set<Key>::insert_many(
    Args&&... args) {
  s21::vector<std::pair<iterator, bool>> res;
  (res.push_back(insert(std::forward<Args>(args))), ...);
  return res;
}

};  // namespace s21
