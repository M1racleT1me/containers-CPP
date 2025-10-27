namespace s21 {
template <typename T>
typename list<T>::ListIterator list<T>::begin() {
  return ListIterator(head);
}

template <typename T>
typename list<T>::ListIterator list<T>::end() {
  return ListIterator(nullptr);
}

template <typename T>
void list<T>::erase(list<T>::ListIterator pos) {
  if (pos.current != nullptr) {
    if (pos.current == head) {
      pop_front();
    } else if (pos.current == tail) {
      pop_back();
    } else {
      pos.current->prev->next = pos.current->next;
      pos.current->next->prev = pos.current->prev;
      delete pos.current;
      --list_size;
    }
  }
}

template <typename T>
bool list<T>::empty() {
  return list_size == 0;
}

template <typename T>
size_t list<T>::size() const {
  return list_size;
}

template <typename T>
size_t list<T>::max_size() const {
  return std::numeric_limits<size_t>::max();
}

template <typename T>
void list<T>::pop_front() {
  if (head != nullptr) {
    Node* tmp = head;
    head = head->next;
    if (head != nullptr) {
      head->prev = nullptr;
    } else {
      tail = nullptr;
    }
    delete tmp;
    --list_size;
  }
}

template <typename T>
void list<T>::pop_back() {
  if (tail != nullptr) {
    Node* tmp = tail;
    tail = tail->prev;
    if (tail != nullptr) {
      tail->next = nullptr;
    } else {
      head = nullptr;
    }
    delete tmp;
    --list_size;
  }
}

template <typename T>
void list<T>::clear() {
  while (head != nullptr) {
    pop_front();
  }
}

template <typename T>
void list<T>::push_back(const_reference value) {
  Node* n = new Node(value);
  if (tail) {
    tail->next = n;
    n->prev = tail;
    tail = n;
  } else {
    head = tail = n;
  }
  ++list_size;
}

template <typename T>
void list<T>::push_front(const_reference value) {
  Node* n = new Node(value);
  if (head) {
    n->next = head;
    head->prev = n;
    head = n;
  } else {
    head = tail = n;
  }
  ++list_size;
}

template <typename T>
void list<T>::swap(list<T>& other) {
  std::swap(head, other.head);
  std::swap(tail, other.tail);
  std::swap(list_size, other.list_size);
}

template <typename T>
void list<T>::reverse() {
  Node* curr = head;
  Node* temp = nullptr;

  while (curr != nullptr) {
    temp = curr->prev;
    curr->prev = curr->next;
    curr->next = temp;
    curr = curr->prev;
  }

  if (temp != nullptr) {
    tail = head;
    head = temp->prev;
  }
}

template <typename T>
typename list<T>::const_reference list<T>::front() {
  if (head != nullptr) {
    return head->data;
  } else {
    throw std::out_of_range("List is empty");
  }
}

template <typename T>
typename list<T>::const_reference list<T>::back() {
  if (tail != nullptr) {
    return tail->data;
  } else {
    throw std::out_of_range("List is empty");
  }
}

template <typename T>
void list<T>::sort() {
  if (list_size <= 1) return;

  bool swapped;
  do {
    swapped = false;
    ListIterator it = begin();
    for (size_t i = 0; i < list_size - 1; ++i) {
      ListIterator next_it = it;
      ++next_it;
      if (next_it.current != nullptr && *it > *next_it) {
        std::swap(*it, *next_it);
        swapped = true;
      }
      ++it;
    }
  } while (swapped);
}

template <typename T>
void list<T>::merge(list& other) {
  if (other.head == nullptr) return;

  if (head == nullptr) {
    head = other.head;
    tail = other.tail;
  } else {
    tail->next = other.head;
    other.head->prev = tail;
    tail = other.tail;
  }

  list_size += other.list_size;
  other.head = nullptr;
  other.tail = nullptr;
  other.list_size = 0;
}

template <typename T>
void list<T>::splice(ListConstIterator pos, list& other) {
  if (this != &other && !other.empty()) {
    Node* curr_node = pos.const_current;

    if (curr_node == nullptr) {
      tail->next = other.head;
      other.head->prev = tail;
      tail = other.tail;
    } else if (curr_node == head) {
      other.tail->next = head;
      head->prev = other.tail;
      head = other.head;
    } else {
      Node* prev_node = curr_node->prev;
      prev_node->next = other.head;
      other.head->prev = prev_node;
      other.tail->next = curr_node;
      curr_node->prev = other.tail;
    }

    list_size += other.list_size;
    other.head = nullptr;
    other.tail = nullptr;
    other.list_size = 0;
  }
}

template <typename T>
void list<T>::unique() {
  ListIterator it = begin();
  while (it.current != nullptr) {
    ListIterator next_it = it;
    ++next_it;
    while (next_it.current != nullptr && *it == *next_it) {
      erase(next_it);
      next_it = it;
      ++next_it;
    }
    ++it;
  }
}

template <typename T>
list<T>::list(size_type pos) : head(nullptr), tail(nullptr), list_size(0) {
  for (size_type i = 0; i < pos; ++i) {
    push_back(T());
  }
}

template <typename T>
list<T>::list(list&& l) noexcept {
  swap(l);
}

template <typename T>
list<T>& list<T>::operator=(list&& other) noexcept {
  if (this != &other) {
    clear();
    head = other.head;
    tail = other.tail;
    list_size = other.list_size;

    other.head = nullptr;
    other.tail = nullptr;
    other.list_size = 0;
  }
  return *this;
}

template <typename T>
list<T>::list() : list_size(0), head(nullptr), tail(nullptr) {}

template <typename T>
list<T>::~list() {
  clear();
}

template <typename T>
list<T>::list(const list& other) : list_size(0), head(nullptr), tail(nullptr) {
  Node* it = other.head;
  while (it != nullptr) {
    push_back(it->data);
    it = it->next;
  }
}

template <typename T>
typename list<T>::ListIterator list<T>::insert(ListIterator pos,
                                               const_reference value) {
  std::unique_ptr<Node> newNode = std::make_unique<Node>(value);

  if (pos.current == nullptr) {
    push_back(value);
    return ListIterator(tail);
  } else if (pos.current == head) {
    push_front(value);
    return ListIterator(head);
  } else {
    Node* nextNode = pos.current;
    Node* prevNode = nextNode->prev;

    newNode->next = nextNode;
    newNode->prev = prevNode;

    if (prevNode != nullptr) {
      prevNode->next = newNode.get();
    }
    nextNode->prev = newNode.get();

    ++list_size;

    return ListIterator(newNode.release());
  }
}

template <typename T>
template <typename... Args>
typename list<T>::ListIterator list<T>::insert_many(ListIterator pos,
                                                    Args&&... args) {
  list<T> args_list = {args...};
  ListIterator it_pos = pos.current ? ListIterator(pos.current) : end();

  for (auto it = args_list.begin(); it != args_list.end(); ++it) {
    it_pos = this->insert(it_pos, *it);
    ++it_pos;
  }
  return it_pos;
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_back(Args&&... args) {
  (push_back(std::forward<Args>(args)), ...);
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_front(Args&&... args) {
  (push_front(std::forward<Args>(args)), ...);
}
};  // namespace s21
