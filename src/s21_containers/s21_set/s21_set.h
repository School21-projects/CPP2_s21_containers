#ifndef S21_SET
#define S21_SET

#include <vector>
// #include "../s21_vector/s21_vector.h"
#include "../s21_BinaryTree/s21_BinaryTree.h"

// ###################### Структура класса set ########################
namespace s21 {
template <typename Key>
class set : public BinaryTree<Key, Key> {
 public:
  // Типы переопредления
  using key_type = Key;
  using value_type = Key;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = typename BinaryTree<Key, Key>::iterator;
  using const_iterator = typename BinaryTree<Key, Key>::const_iterator;
  using size_type = size_t;

  // Основные методы
  set();
  set(std::initializer_list<value_type> const &items);
  set(const set &other);
  set(set &&other) noexcept;
  set &operator=(set &&other) noexcept;
  set &operator=(const set &other);
  ~set();

  // Методы итерирования
  iterator begin();
  iterator end();

  // Методы доступа
  bool empty();
  size_type size();
  size_type max_size();

  // Методы изменения
  void clear();
  std::pair<iterator, bool> insert(const value_type &value);
  void erase(iterator pos);
  void swap(set &other);
  void merge(set &other);
  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args &&...args);

  // Методы просмотра
  iterator find(const Key &key);
  bool contains(const Key &key);
};
}  // namespace s21

// ###################### Реализация методов ########################
namespace s21 {
template <typename Key>
set<Key>::set() : BinaryTree<Key, Key>() {}

template <typename Key>
set<Key>::set(std::initializer_list<value_type> const &items)
    : BinaryTree<Key, Key>() {
  for (const auto &item : items) {
    insert(item);
  }
}

template <typename Key>
set<Key>::set(const set &other) : BinaryTree<Key, Key>(other) {}

template <typename Key>
set<Key>::set(set &&other) noexcept : BinaryTree<Key, Key>(std::move(other)) {}

template <typename Key>
set<Key> &set<Key>::operator=(set &&other) noexcept {
  if (this != &other) {
    BinaryTree<Key, Key>::operator=(std::move(other));
  }
  return *this;
}

template <typename Key>
set<Key> &set<Key>::operator=(const set &other) {
  if (this != &other) {
    BinaryTree<Key, Key>::operator=(other);
  }
  return *this;
}

template <typename Key>
set<Key>::~set() {}

template <typename Key>
typename set<Key>::iterator set<Key>::begin() {
  return BinaryTree<Key, Key>::begin();
}

template <typename Key>
typename set<Key>::iterator set<Key>::end() {
  return BinaryTree<Key, Key>::end();
}

template <typename Key>
bool set<Key>::empty() {
  return BinaryTree<Key, Key>::empty();
}

template <typename Key>
typename set<Key>::size_type set<Key>::size() {
  return BinaryTree<Key, Key>::size();
}

template <typename Key>
typename set<Key>::size_type set<Key>::max_size() {
  return BinaryTree<Key, Key>::max_size();
}

template <typename Key>
void set<Key>::clear() {
  BinaryTree<Key, Key>::clear();
}

template <typename Key>
std::pair<typename set<Key>::iterator, bool> set<Key>::insert(
    const value_type &value) {
  return BinaryTree<Key, Key>::insert(value);
}

template <typename Key>
void set<Key>::erase(iterator pos) {
  BinaryTree<Key, Key>::erase(pos);
}

template <typename Key>
void set<Key>::swap(set &other) {
  BinaryTree<Key, Key>::swap(other);
}

template <typename Key>
void set<Key>::merge(set &other) {
  BinaryTree<Key, Key>::merge(other);
}

template <typename Key>
typename set<Key>::iterator set<Key>::find(const key_type &key) {
  return BinaryTree<Key, Key>::find(key);
}

template <typename Key>
bool set<Key>::contains(const key_type &key) {
  return BinaryTree<Key, Key>::contains(key);
}

template <typename Key>
template <typename... Args>
std::vector<std::pair<typename set<Key>::iterator, bool>> set<Key>::insert_many(
    Args &&...args) {
  std::vector<std::pair<iterator, bool>> results;
  (results.push_back(this->insert(args)), ...);
  return results;
}

}  // namespace s21

#endif  // S21_SET