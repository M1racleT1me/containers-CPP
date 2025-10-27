namespace s21 {
template <typename Key, typename Type>
map<Key, Type>::map(std::initializer_list<value_type> const& items) : map() {
  for (const auto& item : items) insert(item);
}
template <typename Key, typename T>
bool map<Key, T>::empty() {
  return m_size == 0;
}

template <typename Key, typename T>
size_t map<Key, T>::size() {
  return m_size;
}

template <typename Key, typename T>
size_t map<Key, T>::max_size() {
  return std::numeric_limits<size_t>::max() / (2 * sizeof(T));
}

template <typename Key, typename T>
void map<Key, T>::clear() {
  if (m_size > 0) {
    tree.deleteTree(tree.root);
    tree.root = nullptr;
    m_size = 0;
  }
}

template <typename Key, typename T>
map<Key, T>& map<Key, T>::operator=(map<Key, T>&& m) {
  if (this != &m) {
    delete tree;
    tree = std::move(m.tree);
    m.tree = nullptr;
    m_size = m.m_size;
    m_capacity = m.m_capacity;
    m_size = 0;
    m_capacity = 0;
  }
  return *this;
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert(
    const Key& key, const T& obj) {
  auto [node, inserted] = tree.insert(key, obj);
  if (inserted) ++m_size;
  return {iterator(node), inserted};
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert(
    const value_type& value) {
  return insert(value.first, value.second);
}

template <typename Key, typename T>
typename map<Key, T>::iterator map<Key, T>::begin() {
  typename RedBlackTree<Key, T>::Node* firstNode = tree.getMin();
  return iterator(firstNode);
}

template <typename Key, typename T>
typename map<Key, T>::iterator map<Key, T>::end() {
  return iterator(nullptr);
}

template <typename Key, typename T>
T& map<Key, T>::at(const Key& key) {
  auto node = tree.find(key);
  if (!node) {
    throw std::out_of_range("Key not found in container");
  }
  return node->data.second;
}

template <typename Key, typename T>
T& map<Key, T>::operator[](const Key& key) {
  auto [node, inserted] = tree.insert(key, T{});
  if (inserted) {
    ++m_size;
  }
  return node->data.second;
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert_or_assign(
    const Key& key, const T& obj) {
  auto [node, inserted] = tree.insert_or_assign(key, obj);
  if (inserted) ++m_size;
  return {iterator(node), inserted};
}

template <typename Key, typename Value>
void map<Key, Value>::erase(iterator pos) {
  if (pos != end()) {
    typename RedBlackTree<Key, Value>::Node* node = pos.current;
    ++pos;
    tree.erase(node);
    --m_size;
  }
}

template <typename Key, typename T>
void map<Key, T>::swap(map& other) {
  RedBlackTree<Key, T> tempTree;
  tempTree = std::move(tree);
  tree = std::move(other.tree);
  other.tree = std::move(tempTree);
  size_t tempSize = m_size;
  size_t tempCapacity = m_capacity;

  m_size = other.m_size;
  m_capacity = other.m_capacity;

  other.m_size = tempSize;
  other.m_capacity = tempCapacity;
}

template <typename Key, typename T>
void map<Key, T>::merge(map& other) {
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

template <typename Key, typename T>
template <typename... Args>
s21::vector<std::pair<typename map<Key, T>::iterator, bool>>
map<Key, T>::insert_many(Args&&... args) {
  s21::vector<std::pair<iterator, bool>> res;
  (res.push_back(insert(std::forward<Args>(args))), ...);
  return res;
}

template <typename Key, typename Value>
bool map<Key, Value>::contains(const Key& key) {
  return tree.find(key) != nullptr;
}
};  // namespace s21