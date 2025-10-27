#ifndef S21_LIST_H
#define S21_LIST_H

#include <iostream>
#include <limits>
#include <memory>

namespace s21 {

template <typename T>
class list {
 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using size_type = size_t;

 private:
  struct Node {
    value_type data;
    Node* next;
    Node* prev;

    Node(value_type dat = value_type(), Node* next_node = nullptr,
         Node* prev_node = nullptr)
        : data(dat), next(next_node), prev(prev_node) {}
  };

 public:
  size_type list_size;
  Node* head{nullptr};
  Node* tail{nullptr};

  class ListIterator {
   public:
    Node* current;
    ListIterator(Node* node) : current(node) {};

    value_type& operator*() const { return current->data; }

    ListIterator operator++() {
      current = current->next;
      return *this;
    }

    ListIterator operator--() {
      current = current->prev;
      return *this;
    }

    bool operator==(const ListIterator& other) const {
      return current == other.current;
    }

    bool operator!=(const ListIterator& other) const {
      return current != other.current;
    }
  };

  class ListConstIterator {
   public:
    Node* const_current;
    ListConstIterator(const Node* node) : const_current(node) {};

    const value_type& operator*() const { return const_current->data; }

    ListConstIterator& operator++() {
      const_current = const_current->next;
      return *this;
    }

    ListConstIterator& operator--() {
      const_current = const_current->prev;
      return *this;
    }

    bool operator==(const ListConstIterator& other) const {
      return const_current == other.const_current;
    }

    bool operator!=(const ListConstIterator& other) const {
      return const_current != other.const_current;
    }
  };

  list();
  list(size_type pos);

  list(std::initializer_list<value_type> ilist)
      : list_size(0), head(nullptr), tail(nullptr) {
    for (const value_type& value : ilist) {
      push_back(value);
    }
  }

  list(const list& other);
  list(list&& l) noexcept;
  list& operator=(list&& l) noexcept;

  ~list();

  bool empty();
  size_type size() const;
  size_type max_size() const;
  void pop_front();
  void pop_back();
  void clear();
  void push_front(const_reference value);
  void push_back(const_reference value);
  void swap(list<value_type>& other);
  const_reference front();
  void sort();
  void erase(ListIterator pos);
  const_reference back();
  void merge(list& other);
  void splice(ListConstIterator pos, list& other);
  void reverse();
  void unique();
  ListIterator begin();
  ListIterator end();

  ListIterator insert(ListIterator pos, const_reference value);
  const_reference operator[](size_t pos) const;

 public:
  using iterator = list<T>::ListIterator;
  using const_iterator = list<T>::ListConstIterator;

  template <typename... Args>
  ListIterator insert_many(ListIterator pos, Args&&... args);

  template <typename... Args>
  void insert_many_back(Args&&... args);

  template <typename... Args>
  void insert_many_front(Args&&... args);
};

};  // namespace s21

#include "s21_list.tpp"
#endif
