#ifndef S21_MULTISET_H
#define S21_MULTISET_H

#include <iostream>
#include <vector>
// #include "../s21_vector/s21_vector.h"

#include "../../s21_containers/s21_BinaryTree/s21_BinaryTree.h"

namespace s21 {
template <typename Key>
class multiset : public BinaryTree<Key, Key> {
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
  multiset();
  multiset(std::initializer_list<value_type> const &items);
  multiset(const multiset &ms);
  multiset(multiset &&ms) noexcept;
  ~multiset();
  multiset &operator=(const multiset &ms);
  multiset &operator=(multiset &&ms) noexcept;

  // Методы итерирования
  iterator begin();
  iterator end();

  // Методы доступа
  bool empty();
  size_type size();
  size_type max_size();

  // Методы изменения
  void clear();
  iterator insert(const value_type &value);
  void erase(iterator pos);
  void swap(multiset &other);
  void merge(multiset &other);
  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args &&...args);

  // Методы просмотра
  size_type count(const Key &key);
  iterator find(const Key &key);
  bool contains(const Key &key);
  std::pair<iterator, iterator> equal_range(const Key &key);
  iterator lower_bound(const Key &key);
  iterator upper_bound(const Key &key);
};
}  // namespace s21

// ###################### Реализация методов ########################

namespace s21 {
template <typename Key>
multiset<Key>::multiset() : BinaryTree<Key, Key>() {}

template <typename Key>
multiset<Key>::multiset(std::initializer_list<value_type> const &items)
    : BinaryTree<Key, Key>() {
  for (const auto &item : items) {
    insert(item);
  }
}

template <typename Key>
multiset<Key>::multiset(const multiset &other) : BinaryTree<Key, Key>(other) {}

template <typename Key>
multiset<Key>::multiset(multiset &&other) noexcept
    : BinaryTree<Key, Key>(std::move(other)) {
  //
}

template <typename Key>
multiset<Key> &multiset<Key>::operator=(const multiset &ms) {
  BinaryTree<Key, Key>::operator=(ms);
  return *this;
}

template <typename Key>
multiset<Key> &multiset<Key>::operator=(multiset &&ms) noexcept {
  if (this != &ms) {
    BinaryTree<Key, Key>::operator=(std::move(ms));
  }
  return *this;
}

template <typename Key>
multiset<Key>::~multiset() {}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::begin() {
  return BinaryTree<Key, Key>::begin();
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::end() {
  return BinaryTree<Key, Key>::end();
}

template <typename Key>
bool multiset<Key>::empty() {
  return BinaryTree<Key, Key>::empty();
}

template <typename Key>
typename multiset<Key>::size_type multiset<Key>::size() {
  return BinaryTree<Key, Key>::sizeMultiset();
}

template <typename Key>
typename multiset<Key>::size_type multiset<Key>::max_size() {
  return BinaryTree<Key, Key>::max_size();
}

template <typename Key>
void multiset<Key>::clear() {
  BinaryTree<Key, Key>::clear();
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::insert(
    const value_type &value) {
  auto result = BinaryTree<Key, Key>::insert(value);
  return result.first;
}

template <typename Key>
void multiset<Key>::erase(iterator pos) {
  BinaryTree<Key, Key>::eraseMultiset(pos);
}

template <typename Key>
void multiset<Key>::swap(multiset &other) {
  BinaryTree<Key, Key>::swap(other);
}

template <typename Key>
void multiset<Key>::merge(multiset &other) {
  BinaryTree<Key, Key>::merge(other);
}

template <typename Key>
template <typename... Args>
std::vector<std::pair<typename multiset<Key>::iterator, bool>>
multiset<Key>::insert_many(Args &&...args) {
  std::vector<std::pair<iterator, bool>> results;
  (void)std::initializer_list<int>{(
      [&] {
        auto result = BinaryTree<Key, Key>::insert(std::forward<Args>(args));
        if (!result.second) {
          result.second = true;
        }
        results.push_back(result);
      }(),
      0)...};
  return results;
}

template <typename Key>
typename multiset<Key>::size_type multiset<Key>::count(const Key &key) {
  iterator it = lower_bound(key);
  size_type count = 0;
  while (it != end() && *it == key) {
    ++count;
    ++it;
  }
  return count;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::find(const key_type &key) {
  iterator it = lower_bound(key);
  return (it != end() && *it == key ? it : end());
}

template <typename Key>
bool multiset<Key>::contains(const key_type &key) {
  return BinaryTree<Key, Key>::contains(key);
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::lower_bound(const Key &key) {
  iterator it = begin();
  iterator ret = end();
  while (it != end()) {
    if (*it >= key) {
      ret = it;
    }
    ++it;
  }
  return ret;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::upper_bound(const Key &key) {
  iterator it = begin();
  iterator ret = end();
  while (it != end()) {
    if (*it > key) {
      ret = it;
    }
    ++it;
  }
  return ret;
}

template <typename Key>
std::pair<typename multiset<Key>::iterator, typename multiset<Key>::iterator>
multiset<Key>::equal_range(const Key &key) {
  return {lower_bound(key), upper_bound(key)};  // Возвращаем пару итераторов
}

}  // namespace s21

#endif  // S21_MULTISET_H