namespace s21 {
template <typename T>
queue<T>::queue() : List_() {}

template <typename T>
queue<T>::queue(std::initializer_list<T> const &items) : List_(items) {}

template <typename T>
queue<T>::queue(const queue &other) : List_(other.List_) {}

template <typename T>
queue<T>::queue(queue &&other) : List_(std::move(other.List_)) {}

template <typename T>
queue<T>::~queue() {}

template <typename T>
queue<T> &queue<T>::operator=(queue &&other) {
  if (this != &other) {
    List_ = std::move(other.List_);
  }
  return *this;
}

template <typename T>
typename queue<T>::const_reference queue<T>::front() {
  return List_.front();
}

template <typename T>
typename queue<T>::const_reference queue<T>::back() {
  return List_.back();
}

template <typename T>
bool queue<T>::empty() {
  return List_.empty();
}

template <typename T>
typename queue<T>::size_type queue<T>::size() {
  return List_.size();
}

template <typename T>
void queue<T>::push(const_reference value) {
  return List_.push_back(value);
}

template <typename T>
void queue<T>::pop() {
  return List_.pop_front();
}

template <typename T>
void queue<T>::swap(queue &other) {
  std::swap(List_, other.List_);
}

template <typename T>
template <typename... Args>
void queue<T>::insert_many_back(Args &&...args) {
  (push(std::forward<Args>(args)), ...);
}
};  // namespace s21