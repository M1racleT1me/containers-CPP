namespace s21 {
template <typename T>
stack<T>::stack() : Vector_() {}

template <typename T>
stack<T>::stack(std::initializer_list<T> const &items) : Vector_(items) {}

template <typename T>
stack<T>::stack(const stack &other) : Vector_(other.Vector_) {}

template <typename T>
stack<T>::stack(stack &&other) : Vector_(std::move(other.Vector_)) {}

template <typename T>
stack<T>::~stack() {}

template <typename T>
stack<T> &stack<T>::operator=(stack &&other) {
  if (this != &other) {
    this->Vector_ = std::move(other.Vector_);
  }
  return *this;
}

template <typename T>
typename stack<T>::const_reference stack<T>::top() {
  return Vector_.back();
}

template <typename T>
bool stack<T>::empty() {
  return Vector_.empty();
}

template <typename T>
typename stack<T>::size_type stack<T>::size() {
  return Vector_.size();
}

template <typename T>
void stack<T>::push(const_reference value) {
  return Vector_.push_back(value);
}

template <typename T>
void stack<T>::pop() {
  return Vector_.pop_back();
}

template <typename T>
void stack<T>::swap(stack &other) {
  std::swap(Vector_, other.Vector_);
}

template <typename T>
template <typename... Args>
void stack<T>::insert_many_back(Args &&...args) {
  (this->push(std::forward<Args>(args)), ...);
}
};  // namespace s21
