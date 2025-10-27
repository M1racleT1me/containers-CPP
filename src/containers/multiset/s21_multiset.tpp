namespace s21 {
template <typename Key>
multiset<Key>::multiset(std::initializer_list<value_type> const& items)
    : multiset() {
  for (const auto& item : items) insert(item);
}

template <typename Key>
multiset<Key>& multiset<Key>::operator=(multiset<Key>&& s) {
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
bool multiset<Key>::empty() {
  return s_size == 0;
}

template <typename Key>
size_t multiset<Key>::size() {
  return s_size;
}

template <typename Key>
size_t multiset<Key>::max_size() {
  return std::numeric_limits<size_t>::max() / (sizeof(Key));
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::begin() {
  typename RedBlackTree<Key, Key>::Node* firstNode = tree.getMin();
  return iterator(firstNode);
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::end() {
  return iterator(nullptr);
}

template <typename Key>
void multiset<Key>::clear() {
  if (s_size > 0) {
    tree.deleteTree(tree.root);
    tree.root = nullptr;
    s_size = 0;
  }
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::insert(
    const value_type& value) {
  auto node = tree.insert_multiset(value);
  ++s_size;
  return iterator(node);
}

template <typename Key>
void multiset<Key>::erase(iterator pos) {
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
void multiset<Key>::swap(multiset& other) {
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
void multiset<Key>::merge(multiset<Key>& other) {
  auto it = other.begin();
  while (it != other.end()) {
    auto current = it;
    ++it;
    insert(*current);
    other.erase(current);
  }
}

template <typename Key>
bool multiset<Key>::contains(const Key& key) {
  if (size() == 0) {
    throw std::out_of_range("Container is empty");
  }
  return tree.find(key) != nullptr;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::find(const Key& key) {
  if (empty()) {
    throw std::out_of_range("Attempt to find in an empty container");
  }
  auto node = tree.find(key);
  if (node != nullptr) {
    return iterator(node);
  }
  return nullptr;
}

template <typename Key>
typename multiset<Key>::size_type multiset<Key>::count(const Key& key) {
  return tree.count(key);
}

template <typename Key>
std::pair<typename multiset<Key>::iterator, typename multiset<Key>::iterator>
multiset<Key>::equal_range(const Key& key) {
  auto range = tree.equal_range(key);
  return {iterator(range.first), iterator(range.second)};
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::lower_bound(const Key& key) {
  return iterator(tree.lower_bound(key));
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::upper_bound(const Key& key) {
  return iterator(tree.upper_bound(key));
}

template <typename Key>
template <typename... Args>
s21::vector<std::pair<typename multiset<Key>::iterator, bool>>
multiset<Key>::insert_many(Args&&... args) {
  s21::vector<std::pair<iterator, bool>> res;
  (res.push_back(
       std::pair<iterator, bool>{insert(std::forward<Args>(args)), true}),
   ...);
  return res;
}

};  // namespace s21