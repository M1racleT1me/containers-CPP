#ifndef S21_RBTREE_H
#define S21_RBTREE_H

template <typename Key, typename Value>
class RedBlackTree {
  using size_type = size_t;

 public:
  enum Color { RED, BLACK };

  struct Node {
   public:
    std::pair<const Key, Value> data;
    size_t count;
    Node* parent;
    Node* left;
    Node* right;
    Color color;

    Node(const Key& key, const Value& value)
        : data(std::make_pair(key, value)),
          count(1),
          parent(nullptr),
          left(nullptr),
          right(nullptr),
          color(Color::RED) {}
  };

  class MapIterator {
   public:
    MapIterator(Node* node = nullptr) : current(node) {}

    std::pair<const Key, Value> operator*();
    MapIterator& operator++();
    bool operator!=(const MapIterator& other);

    Node* current;
    RedBlackTree* tree;
  };

  class SetIterator {
   public:
    SetIterator(Node* node = nullptr) : current(node) {}

    Key operator*();
    SetIterator& operator++();
    bool operator!=(const SetIterator& other);

    Node* current;
    RedBlackTree* tree;
  };

  class MultiSetIterator {
   public:
    MultiSetIterator(Node* node = nullptr) : current(node), currentCount(0) {}

    Key operator*();
    MultiSetIterator& operator++();
    bool operator!=(const MultiSetIterator& other);

    Node* current;
    size_t currentCount;
    RedBlackTree* tree;
  };

  class ConstMapIterator {
   public:
    ConstMapIterator(const Node* node = nullptr) : current(node) {}

    std::pair<Key, Value> operator*() const;
    ConstMapIterator& operator++();
    bool operator!=(const ConstMapIterator& other) const;

    const Node* current;
    const RedBlackTree* tree;
  };

  class ConstSetIterator {
   public:
    ConstSetIterator(const Node* node = nullptr) : current(node) {}

    Key operator*() const;
    ConstSetIterator& operator++();
    bool operator!=(const ConstSetIterator& other) const;

    const Node* current;
    const RedBlackTree* tree;
  };

  class ConstMultiSetIterator {
   public:
    ConstMultiSetIterator(const Node* node = nullptr) : current(node) {}

    Key operator*() const;
    ConstMultiSetIterator& operator++();
    bool operator!=(const ConstMultiSetIterator& other) const;

    const Node* current;
    const RedBlackTree* tree;
  };

 private:
  void rotateLeft(Node* node);
  void rotateRight(Node* node);
  void fixInsertion(Node* node);

 public:
  Node* root;
  void deleteTree(Node* node);
  RedBlackTree() : root(nullptr) {}
  ~RedBlackTree() { deleteTree(root); }
  std::pair<Node*, bool> insert(const Key& key, const Value& value);
  MultiSetIterator insert_multiset(const Key& key);
  std::pair<Node*, bool> insert_or_assign(const Key& key, const Value& value);
  void erase(Node* node);
  void transplant(Node* u, Node* v);
  void fixDeletion(Node* node);
  Node* find(const Key& key) const;
  Node* nextNode(Node* node);
  Node* getRoot() const { return root; }
  Node* getMin(Node* node);
  Node* getMin();
  Node* findNode(Node* root, const Key& key);
  size_type count(const Key& key);
  std::pair<MultiSetIterator, MultiSetIterator> equal_range(const Key& key);
  MultiSetIterator lower_bound(const Key& key);
  MultiSetIterator upper_bound(const Key& key);
  RedBlackTree& operator=(RedBlackTree&& t);
};

#include "../RBtree/rbtree.tpp"
#endif