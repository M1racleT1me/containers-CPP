template <typename Key, typename Value>
std::pair<const Key, Value> RedBlackTree<Key, Value>::MapIterator::operator*() {
  return current->data;
}

template <typename Key, typename Value>
Key RedBlackTree<Key, Value>::SetIterator::operator*() {
  return current->data.first;
}

template <typename Key, typename Value>
Key RedBlackTree<Key, Value>::MultiSetIterator::operator*() {
  return current->data.first;
}

template <typename Key, typename Value>
std::pair<Key, Value> RedBlackTree<Key, Value>::ConstMapIterator::operator*()
    const {
  return current->data;
}

template <typename Key, typename Value>
Key RedBlackTree<Key, Value>::ConstSetIterator::operator*() const {
  return current->data.first;
}

template <typename Key, typename Value>
Key RedBlackTree<Key, Value>::ConstMultiSetIterator::operator*() const {
  return current->data.first;
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::MapIterator&
RedBlackTree<Key, Value>::MapIterator::operator++() {
  if (current) {
    current = tree->nextNode(current);
  }
  return *this;
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::SetIterator&
RedBlackTree<Key, Value>::SetIterator::operator++() {
  if (current) {
    current = tree->nextNode(current);
  }
  return *this;
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::MultiSetIterator&
RedBlackTree<Key, Value>::MultiSetIterator::operator++() {
  if (!current) return *this;
  currentCount++;

  if (currentCount >= current->count) {
    current = tree->nextNode(current);
    currentCount = 0;
  }

  return *this;
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::ConstMapIterator&
RedBlackTree<Key, Value>::ConstMapIterator::operator++() {
  if (current) {
    current = tree->nextNode(current);
  }
  return *this;
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::ConstSetIterator&
RedBlackTree<Key, Value>::ConstSetIterator::operator++() {
  if (current) {
    current = tree->nextNode(current);
  }
  return *this;
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::ConstMultiSetIterator&
RedBlackTree<Key, Value>::ConstMultiSetIterator::operator++() {
  if (current) {
    current = tree->nextNode(current);
  }
  return *this;
}

template <typename Key, typename Value>
bool RedBlackTree<Key, Value>::MapIterator::operator!=(
    const MapIterator& other) {
  return current != other.current;
}

template <typename Key, typename Value>
bool RedBlackTree<Key, Value>::SetIterator::operator!=(
    const SetIterator& other) {
  return current != other.current;
}

template <typename Key, typename Value>
bool RedBlackTree<Key, Value>::MultiSetIterator::operator!=(
    const MultiSetIterator& other) {
  return current != other.current || currentCount != other.currentCount;
}

template <typename Key, typename Value>
bool RedBlackTree<Key, Value>::ConstMapIterator::operator!=(
    const ConstMapIterator& other) const {
  return current != other.current;
}

template <typename Key, typename Value>
bool RedBlackTree<Key, Value>::ConstSetIterator::operator!=(
    const ConstSetIterator& other) const {
  return current != other.current;
}

template <typename Key, typename Value>
void RedBlackTree<Key, Value>::deleteTree(Node* node) {
  if (node) {
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
  }
}

template <typename Key, typename Value>
RedBlackTree<Key, Value>& RedBlackTree<Key, Value>::operator=(
    RedBlackTree&& other) {
  if (this != &other) {
    deleteTree(root);
    root = other.root;
    other.root = nullptr;
  }
  return *this;
}

template <typename Key, typename Value>
std::pair<typename RedBlackTree<Key, Value>::Node*, bool>
RedBlackTree<Key, Value>::insert(const Key& key, const Value& value) {
  Node* newNode = new Node(key, value);
  if (!root) {
    root = newNode;
    root->color = Color::BLACK;
    return {root, true};
  }

  Node* current = root;
  Node* parent = nullptr;

  while (current) {
    parent = current;
    if (key < current->data.first) {
      current = current->left;
    } else if (key > current->data.first) {
      current = current->right;
    } else {
      delete newNode;
      return {current, false};
    }
  }

  newNode->parent = parent;
  if (key < parent->data.first) {
    parent->left = newNode;
  } else {
    parent->right = newNode;
  }

  fixInsertion(newNode);
  return {newNode, true};
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::MultiSetIterator
RedBlackTree<Key, Value>::insert_multiset(const Key& key) {
  Node* current = root;
  Node* parent = nullptr;

  while (current) {
    parent = current;
    if (key < current->data.first) {
      current = current->left;
    } else if (key > current->data.first) {
      current = current->right;
    } else {
      current->count++;
      return MultiSetIterator(current);
    }
  }

  Node* newNode = new Node(key, Value());
  newNode->parent = parent;

  if (!parent) {
    root = newNode;
  } else if (key < parent->data.first) {
    parent->left = newNode;
  } else {
    parent->right = newNode;
  }

  fixInsertion(newNode);
  return MultiSetIterator(newNode);
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::Node* RedBlackTree<Key, Value>::find(
    const Key& key) const {
  Node* current = root;
  while (current) {
    if (key < current->data.first) {
      current = current->left;
    } else if (key > current->data.first) {
      current = current->right;
    } else {
      return current;
    }
  }
  return nullptr;
}

template <typename Key, typename Value>
void RedBlackTree<Key, Value>::fixInsertion(Node* node) {
  while (node != root && node->parent->color == Color::RED) {
    Node* grandparent = node->parent->parent;
    if (node->parent == grandparent->left) {
      Node* uncle = grandparent->right;
      if (uncle && uncle->color == Color::RED) {
        node->parent->color = Color::BLACK;
        uncle->color = Color::BLACK;
        grandparent->color = Color::RED;
        node = grandparent;
      } else {
        if (node == node->parent->right) {
          node = node->parent;
          rotateLeft(node);
        }
        node->parent->color = Color::BLACK;
        grandparent->color = Color::RED;
        rotateRight(grandparent);
      }
    } else {
      Node* uncle = grandparent->left;
      if (uncle && uncle->color == Color::RED) {
        node->parent->color = Color::BLACK;
        uncle->color = Color::BLACK;
        grandparent->color = Color::RED;
        node = grandparent;
      } else {
        if (node == node->parent->left) {
          node = node->parent;
          rotateRight(node);
        }
        node->parent->color = Color::BLACK;
        grandparent->color = Color::RED;
        rotateLeft(grandparent);
      }
    }
  }
  root->color = Color::BLACK;
}

template <typename Key, typename Value>
void RedBlackTree<Key, Value>::rotateLeft(Node* node) {
  Node* temp = node->right;
  node->right = temp->left;
  if (temp->left) temp->left->parent = node;
  temp->parent = node->parent;
  if (!node->parent) {
    root = temp;
  } else if (node == node->parent->left) {
    node->parent->left = temp;
  } else {
    node->parent->right = temp;
  }
  temp->left = node;
  node->parent = temp;
}

template <typename Key, typename Value>
void RedBlackTree<Key, Value>::rotateRight(Node* node) {
  Node* temp = node->left;
  node->left = temp->right;
  if (temp->right) temp->right->parent = node;
  temp->parent = node->parent;
  if (!node->parent) {
    root = temp;
  } else if (node == node->parent->right) {
    node->parent->right = temp;
  } else {
    node->parent->left = temp;
  }
  temp->right = node;
  node->parent = temp;
}

template <typename Key, typename Value>
std::pair<typename RedBlackTree<Key, Value>::Node*, bool>
RedBlackTree<Key, Value>::insert_or_assign(const Key& key, const Value& value) {
  Node* current = root;
  Node* parent = nullptr;

  while (current) {
    if (key < current->data.first) {
      parent = current;
      current = current->left;
    } else if (key > current->data.first) {
      parent = current;
      current = current->right;
    } else {
      current->data.second = value;
      return {current, false};
    }
  }

  Node* newNode = new Node(key, value);
  newNode->parent = parent;

  if (!parent)
    root = newNode;
  else if (key < parent->data.first)
    parent->left = newNode;
  else
    parent->right = newNode;

  fixInsertion(newNode);
  return {newNode, true};
}

template <typename Key, typename Value>
void RedBlackTree<Key, Value>::erase(Node* node) {
  if (!node) return;
  Node* child = nullptr;
  Node* temp = node;

  if (!node->left) {
    child = node->right;
    transplant(node, node->right);
  } else if (!node->right) {
    child = node->left;
    transplant(node, node->left);
  } else {
    temp = getMin(node->right);
    child = temp->right;

    if (temp->parent == node) {
      if (child) child->parent = temp;
    } else {
      transplant(temp, temp->right);
      temp->right = node->right;
      if (temp->right) temp->right->parent = temp;
    }

    transplant(node, temp);
    temp->left = node->left;
    if (temp->left) temp->left->parent = temp;
    temp->color = node->color;
  }

  delete node;
}

template <typename Key, typename Value>
void RedBlackTree<Key, Value>::transplant(Node* u, Node* v) {
  if (!u->parent) {
    root = v;
  } else if (u == u->parent->left) {
    u->parent->left = v;
  } else {
    u->parent->right = v;
  }

  if (v) {
    v->parent = u->parent;
  }
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::Node* RedBlackTree<Key, Value>::getMin(
    Node* node) {
  while (node && node->left) {
    node = node->left;
  }
  return node;
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::Node* RedBlackTree<Key, Value>::getMin() {
  Node* current = root;
  while (current && current->left) {
    current = current->left;
  }
  return current;
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::Node* RedBlackTree<Key, Value>::findNode(
    Node* root, const Key& key) {
  while (root) {
    if (key < root->data.first) {
      root = root->left;
    } else if (key > root->data.first) {
      root = root->right;
    } else {
      return root;
    }
  }
  return nullptr;
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::Node* RedBlackTree<Key, Value>::nextNode(
    Node* node) {
  if (!node) {
    return nullptr;
  }
  if (node->right) {
    node = node->right;
    while (node->left) {
      node = node->left;
    }
  } else {
    Node* parent = node->parent;
    while (parent && node == parent->right) {
      node = parent;
      parent = parent->parent;
    }
    node = parent;
  }
  return node;
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::size_type RedBlackTree<Key, Value>::count(
    const Key& key) {
  Node* node = findNode(root, key);
  return node ? node->count : 0;
}

template <typename Key, typename Value>
std::pair<typename RedBlackTree<Key, Value>::MultiSetIterator,
          typename RedBlackTree<Key, Value>::MultiSetIterator>
RedBlackTree<Key, Value>::equal_range(const Key& key) {
  MultiSetIterator lower = lower_bound(key);
  MultiSetIterator upper = upper_bound(key);
  return {lower, upper};
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::MultiSetIterator
RedBlackTree<Key, Value>::lower_bound(const Key& key) {
  Node* current = root;
  Node* result = nullptr;

  while (current) {
    if (key <= current->data.first) {
      result = current;
      current = current->left;
    } else {
      current = current->right;
    }
  }

  return MultiSetIterator(result);
}

template <typename Key, typename Value>
typename RedBlackTree<Key, Value>::MultiSetIterator
RedBlackTree<Key, Value>::upper_bound(const Key& key) {
  Node* current = root;
  Node* result = nullptr;

  while (current) {
    if (key < current->data.first) {
      result = current;
      current = current->left;
    } else {
      current = current->right;
    }
  }

  return MultiSetIterator(result);
}
