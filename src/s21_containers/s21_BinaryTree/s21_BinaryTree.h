#ifndef S21_BinaryTree
#define S21_BinaryTree

#include <math.h>

#include <iostream>
#include <type_traits>

// ###################### Структура класса BinaryTree ########################
namespace s21 {
template <typename Key, typename Value>
class BinaryTree {
 protected:
  struct TreeElem;

 public:
  class Iterator;
  class ConstIterator;

  using key_type = Key;
  using value_type = Value;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = Iterator;
  using const_iterator = ConstIterator;
  using size_type = size_t;

  // Определение структуры Iterator
  class Iterator {
   public:
    Iterator();
    Iterator(TreeElem *node, TreeElem *past_node = nullptr);
    reference operator*();
    iterator &operator++();
    iterator operator++(int);
    iterator &operator--();
    iterator operator--(int);
    bool operator==(const iterator &it);
    bool operator!=(const iterator &it);
    friend class BinaryTree<Key, Value>;

   protected:
    TreeElem *iter_node_;
    TreeElem *iter_past_node_;
  };

  // Определение структуры ConstIterator
  class ConstIterator : public Iterator {
   public:
    ConstIterator() : Iterator() {}
    const_reference operator*() const { return Iterator::operator*(); }
  };

  BinaryTree();
  BinaryTree(const BinaryTree &other);
  BinaryTree(BinaryTree &&other) noexcept;
  ~BinaryTree();
  BinaryTree &operator=(BinaryTree &&other) noexcept;
  BinaryTree &operator=(const BinaryTree &other);
  iterator begin();
  iterator end();
  bool empty();
  size_type size();
  size_type max_size();
  void clear();
  std::pair<iterator, bool> insert(const Key &key);
  void erase(iterator pos);
  void swap(BinaryTree &other);
  void merge(BinaryTree &other);
  bool contains(const Key &key);

 protected:
  iterator find(const Key &key);
  // Структура узла дерева
  struct TreeElem {
   public:
    Key m_key;
    Value m_value;
    size_type m_count_tree;
    TreeElem *m_left = nullptr;
    TreeElem *m_right = nullptr;
    TreeElem *m_parent = nullptr;
    TreeElem(Key key, Value value);
    TreeElem(Key key, Value value, TreeElem *m_root);
    friend class BinaryTree<Key, Value>;
  };

  TreeElem *m_root;
  size_type m_size;
  size_type m_total_count;
  // Вспомогательные методы для работы с деревом
  void clearTree(TreeElem *node);
  TreeElem *copyTree(TreeElem *node, TreeElem *m_parent);
  static TreeElem *getMin(TreeElem *node);
  static TreeElem *getMax(TreeElem *node);
  TreeElem *deleteTree(TreeElem *node, Key key);
  size_type sizeMultiset();
  void eraseMultiset(iterator pos);
};
}  // namespace s21

// ###################### Реализация методов ########################
namespace s21 {
template <typename Key, typename Value>
BinaryTree<Key, Value>::BinaryTree()
    : m_root(nullptr), m_size(0), m_total_count(0) {}

template <typename Key, typename Value>
BinaryTree<Key, Value>::BinaryTree(const BinaryTree &other) {
  m_root = copyTree(other.m_root, nullptr);
  m_size = other.m_size;
  m_total_count = other.m_total_count;
}

template <typename Key, typename Value>
BinaryTree<Key, Value>::BinaryTree(BinaryTree &&other) noexcept {
  m_root = other.m_root;
  m_size = other.m_size;
  m_total_count = other.m_total_count;
  other.m_size = 0;
  other.m_total_count = 0;
  other.m_root = nullptr;
}

template <typename Key, typename Value>
BinaryTree<Key, Value>::~BinaryTree() {
  clear();
}

template <typename Key, typename Value>
BinaryTree<Key, Value> &BinaryTree<Key, Value>::operator=(
    BinaryTree<Key, Value> &&other) noexcept {
  if (this != &other) {
    m_root = other.m_root;
    other.m_root = nullptr;
    m_size = other.m_size;
    other.m_size = 0;
    m_total_count = other.m_total_count;
    other.m_total_count = 0;
  }
  return *this;
}

template <typename Key, typename Value>
BinaryTree<Key, Value> &BinaryTree<Key, Value>::operator=(
    const BinaryTree<Key, Value> &other) {
  if (this != &other) {
    BinaryTree temp(other);
    clearTree(m_root);
    *this = std::move(temp);
  }
  return *this;
}

template <typename Key, typename Value>
typename BinaryTree<Key, Value>::Iterator BinaryTree<Key, Value>::begin() {
  return BinaryTree::Iterator(getMin(m_root));
}

template <typename Key, typename Value>
typename BinaryTree<Key, Value>::iterator BinaryTree<Key, Value>::end() {
  if (m_root == nullptr) {
    return begin();
  }
  TreeElem *last_tree = getMax(m_root);
  Iterator temp(nullptr, last_tree);
  return temp;
}

template <typename Key, typename Value>
bool BinaryTree<Key, Value>::empty() {
  return m_root == nullptr;
}

template <typename Key, typename Value>
size_t BinaryTree<Key, Value>::size() {
  return m_size;
}

template <typename Key, typename Value>
size_t BinaryTree<Key, Value>::sizeMultiset() {
  return m_total_count;
}

template <typename Key, typename Value>
size_t BinaryTree<Key, Value>::max_size() {
  if constexpr (std::is_same<Key, double>::value) {
    return std::numeric_limits<size_type>::max() / (5 * sizeof(Key));
  } else if constexpr (std::is_same<Key, int>::value) {
    return std::numeric_limits<size_type>::max() / (10 * sizeof(Key));
  } else if constexpr (std::is_same<Key, char>::value) {
    return std::numeric_limits<size_type>::max() / (40 * sizeof(Key));
  } else if constexpr (std::is_same<Key, std::string>::value) {
    return std::numeric_limits<size_type>::max() / (2 * sizeof(Key));
  } else {
    return std::numeric_limits<size_type>::max();
  }
}

template <typename Key, typename Value>
void BinaryTree<Key, Value>::clear() {
  if (m_root != nullptr) {
    clearTree(m_root);
    m_root = nullptr;
    m_size = 0;
    m_total_count = 0;
  }
}

template <typename Key, typename Value>
std::pair<typename BinaryTree<Key, Value>::iterator, bool>
BinaryTree<Key, Value>::insert(const Key &key) {
  TreeElem *new_node = nullptr;
  bool inserted = false;
  // Если дерево пустое — создаем корень
  if (!m_root) {
    m_root = new TreeElem(key, Value());
    m_root->m_count_tree = 1;
    ++m_size;
    ++m_total_count;
    new_node = m_root;
    inserted = true;
  } else {
    TreeElem *current = m_root;
    TreeElem *parent = nullptr;

    while (current) {
      parent = current;
      if (key < current->m_key) {
        current = current->m_left;
      } else if (key > current->m_key) {
        current = current->m_right;
      } else {
        // Ключ уже существует — увеличиваем счетчик повторений
        ++(current->m_count_tree);
        ++m_total_count;
        new_node = current;
        inserted = false;
        break;
      }
    }
    if (!new_node) {  // Если новый узел еще не создан
      new_node = new TreeElem(key, Value());
      new_node->m_parent = parent;
      new_node->m_count_tree = 1;

      if (key < parent->m_key) {
        parent->m_left = new_node;
      } else {
        parent->m_right = new_node;
      }
      ++m_size;
      ++m_total_count;
      inserted = true;
    }
  }
  return {iterator(new_node), inserted};
}

template <typename Key, typename Value>
void BinaryTree<Key, Value>::erase(iterator pos) {
  if (m_root == nullptr || pos.iter_node_ == nullptr) return;
  m_root = deleteTree(m_root, *pos);
}

template <typename Key, typename Value>
void BinaryTree<Key, Value>::eraseMultiset(iterator pos) {
  if (m_root == nullptr || pos.iter_node_ == nullptr) return;
  if (pos.iter_node_->m_count_tree > 1) {
    pos.iter_node_->m_count_tree--;
    m_total_count--;
  } else {
    m_root = deleteTree(m_root, *pos);
  }
}

template <typename Key, typename Value>
void BinaryTree<Key, Value>::swap(BinaryTree &other) {
  std::swap(m_root, other.m_root);
  std::swap(m_size, other.m_size);
  std::swap(m_total_count, other.m_total_count);
}

template <typename Key, typename Value>
void BinaryTree<Key, Value>::merge(BinaryTree &other) {
  BinaryTree temp_tree(other);
  Iterator temp_it = temp_tree.begin();

  for (; temp_it != temp_tree.end(); ++temp_it) {
    std::pair<Iterator, bool> pr = insert(*temp_it);
    other.erase(pr.first);
  }
}

template <typename Key, typename Value>
typename BinaryTree<Key, Value>::iterator BinaryTree<Key, Value>::find(
    const Key &key) {
  TreeElem *current = m_root;
  Iterator result(nullptr);

  while (current) {
    if (key < current->m_key) {
      current = current->m_left;
    } else if (key > current->m_key) {
      current = current->m_right;
    } else {
      result = iterator(current);
      break;
    }
  }
  return result;
}

template <typename Key, typename Value>
bool BinaryTree<Key, Value>::contains(const Key &key) {
  return find(key) != iterator(nullptr);
}

template <typename Key, typename Value>
BinaryTree<Key, Value>::Iterator::Iterator()
    : iter_node_(nullptr), iter_past_node_(nullptr) {}

template <typename Key, typename Value>
BinaryTree<Key, Value>::Iterator::Iterator(BinaryTree::TreeElem *node,
                                           BinaryTree::TreeElem *past_node)
    : iter_node_(node), iter_past_node_(past_node) {}

template <typename Key, typename Value>
Value &BinaryTree<Key, Value>::Iterator::operator*() {
  static Value temp_value{};
  return (iter_node_ != nullptr) ? iter_node_->m_key : temp_value;
}

template <typename Key, typename Value>
typename BinaryTree<Key, Value>::iterator &
BinaryTree<Key, Value>::Iterator::operator++() {
  if (iter_node_ != nullptr) {
    // Если у текущего узла есть правое поддерево, переходим к минимальному узлу
    // в правом поддереве
    if (iter_node_->m_right != nullptr) {
      iter_node_ = getMin(iter_node_->m_right);
    } else {
      // Иначе поднимаемся по дереву до тех пор, пока не найдем родителя,
      // который является левым ребенком своего родителя
      TreeElem *parent = iter_node_->m_parent;
      while (parent != nullptr && iter_node_ == parent->m_right) {
        iter_node_ = parent;  // Поднимаемся вверх по дереву
        parent = parent->m_parent;
      }
      // Устанавливаем текущий узел на найденный родительский узел
      iter_node_ = parent;
    }
  }
  return *this;
}

template <typename Key, typename Value>
typename BinaryTree<Key, Value>::iterator
BinaryTree<Key, Value>::Iterator::operator++(int) {
  Iterator temp = *this;
  operator++();
  return temp;
}

template <typename Key, typename Value>
typename BinaryTree<Key, Value>::iterator &
BinaryTree<Key, Value>::Iterator::operator--() {
  // Сохраняем текущее состояние итератора
  // TreeElem *original_node = iter_node_;

  if (iter_node_ == nullptr && iter_past_node_ != nullptr) {
    // Если текущий узел равен nullptr и есть узел, на который указывает
    // iter_past_node_, присваиваем его текущему итератору
    iter_node_ = iter_past_node_;
  } else if (iter_node_ != nullptr) {
    // Если у текущего узла есть левое поддерево, переходим к максимальному узлу
    // в левом поддереве
    if (iter_node_->m_left != nullptr) {
      iter_node_ = getMax(iter_node_->m_left);
    } else {
      // Иначе поднимаемся по дереву до тех пор, пока не найдем родителя,
      // который является правым ребенком своего родителя
      TreeElem *parent = iter_node_->m_parent;
      while (parent != nullptr && iter_node_ == parent->m_left) {
        iter_node_ = parent;  // Поднимаемся вверх по дереву
        parent = parent->m_parent;
      }
      // Устанавливаем текущий узел на найденный родительский узел
      iter_node_ = parent;
    }
  }

  return *this;  // Возвращаем текущий итератор
}

template <typename Key, typename Value>
typename BinaryTree<Key, Value>::iterator
BinaryTree<Key, Value>::Iterator::operator--(int) {
  Iterator temp = *this;
  operator--();
  return temp;
}

template <typename Key, typename Value>
bool BinaryTree<Key, Value>::Iterator::operator==(const iterator &it) {
  return iter_node_ == it.iter_node_;
}

template <typename Key, typename Value>
bool BinaryTree<Key, Value>::Iterator::operator!=(const iterator &it) {
  return iter_node_ != it.iter_node_;
}

template <typename Key, typename Value>
BinaryTree<Key, Value>::TreeElem::TreeElem(Key key, value_type value)
    : m_key(key), m_value(value) {}

template <typename Key, typename Value>
BinaryTree<Key, Value>::TreeElem::TreeElem(Key key, value_type value,
                                           TreeElem *node)
    : m_key(key), m_value(value), m_parent(node) {}

template <typename Key, typename Value>
typename s21::BinaryTree<Key, Value>::TreeElem *
BinaryTree<Key, Value>::copyTree(TreeElem *node, TreeElem *parent) {
  if (!node) return nullptr;
  TreeElem *new_node = new TreeElem(node->m_key, node->m_value, parent);
  new_node->m_left = copyTree(node->m_left, new_node);
  new_node->m_right = copyTree(node->m_right, new_node);
  return new_node;
}

template <typename Key, typename Value>
void BinaryTree<Key, Value>::clearTree(TreeElem *node) {
  if (node) {
    clearTree(node->m_left);
    clearTree(node->m_right);
    delete node;
  }
}

template <typename Key, typename Value>
typename BinaryTree<Key, Value>::TreeElem *BinaryTree<Key, Value>::getMin(
    BinaryTree::TreeElem *node) {
  while (node && node->m_left) {
    node = node->m_left;
  }
  return node;
}

template <typename Key, typename Value>
typename BinaryTree<Key, Value>::TreeElem *BinaryTree<Key, Value>::getMax(
    BinaryTree::TreeElem *node) {
  while (node && node->m_right) {
    node = node->m_right;
  }
  return node;
}

template <typename Key, typename Value>
typename BinaryTree<Key, Value>::TreeElem *BinaryTree<Key, Value>::deleteTree(
    TreeElem *node, Key key) {
  if (!node) return nullptr;
  if (key < node->m_key) {
    node->m_left = deleteTree(node->m_left, key);
  } else if (key > node->m_key) {
    node->m_right = deleteTree(node->m_right, key);
  } else {
    if (node->m_left == nullptr || node->m_right == nullptr) {
      TreeElem *node_right = node->m_right;
      TreeElem *node_left = node->m_left;
      TreeElem *node_parent = node->m_parent;
      delete node;
      m_size--;
      m_total_count--;
      if (node_left == nullptr) {
        node = node_right;
      } else {
        node = node_left;
      }
      if (node != nullptr) node->m_parent = node_parent;
    } else {
      TreeElem *min_in_right = getMin(node->m_right);
      node->m_key = min_in_right->m_key;
      node->m_value = min_in_right->m_value;
      node->m_right = deleteTree(node->m_right, min_in_right->m_key);
    }
  }
  return node;
}
}  // namespace s21

#endif  // S21_BinaryTree
