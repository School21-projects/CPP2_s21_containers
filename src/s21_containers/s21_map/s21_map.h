#ifndef S21_CONTAINERS_MAP_H
#define S21_CONTAINERS_MAP_H

#include "RBTree.h"

namespace s21 {

template <typename Key, typename T, typename Compare = std::less<Key>>
class map {
 public:
  using key_type = Key;
  using mapped_type = T;
  using value_type = std::pair<const key_type, mapped_type>;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = typename RBTree<key_type, value_type, Compare>::iterator;
  using const_iterator =
      typename RBTree<key_type, value_type, Compare>::iterator;
  using size_type = std::size_t;

  map() = default;

  map(std::initializer_list<value_type> items) {
    for (const auto& item : items) insert(item);
  }

  map(const map& other) = default;
  map(map&& other) noexcept = default;

  map& operator=(map&& other) noexcept {
    if (this != &other) {
      clear();
      tree_ = std::move(other.tree_);
      other.clear();
    }
    return *this;
  }

  map& operator=(const map& other) = default;

  ~map() = default;

  T& at(const Key& key) {
    auto it = tree_.find(key);
    if (it == tree_.end()) throw std::out_of_range("key not found");
    return (*it).second;
  }

  T& operator[](const Key& key) {
    auto it = tree_.find(key);
    if (it != tree_.end()) return (*it).second;
    auto inserted = tree_.insert({key, T{}});
    return (*inserted.first).second;
  }

  iterator begin() { return tree_.begin(); }
  iterator end() { return tree_.end(); }
  const_iterator begin() const { return tree_.begin(); }
  const_iterator end() const { return tree_.end(); }
  const_iterator cbegin() const { return tree_.begin(); }
  const_iterator cend() const { return tree_.end(); }

  bool empty() const noexcept { return tree_.empty(); }
  size_type size() const noexcept { return tree_.size(); }
  size_type max_size() const noexcept {
    return std::numeric_limits<size_type>::max() / sizeof(value_type);
  }

  void clear() { tree_.clear(); }

  std::pair<iterator, bool> insert(const value_type& value) {
    return tree_.insert(value);
  }

  std::pair<iterator, bool> insert(const Key& key, const T& obj) {
    return insert({key, obj});
  }

  std::pair<iterator, bool> insert_or_assign(const Key& key, const T& obj) {
    auto it = tree_.find(key);
    if (it != tree_.end()) {
      (*it).second = obj;
      return {it, false};
    }
    return insert({key, obj});
  }

  void erase(iterator pos) { tree_.erase(pos); }
  void swap(map& other) { std::swap(tree_, other.tree_); }

  void merge(map& other) {
    for (auto it = other.begin(); it != other.end(); ++it) insert(*it);
    other.clear();
  }

  bool contains(const Key& key) const { return tree_.contains(key); }

  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args&&... args) {
    return tree_.insert_many(std::forward<Args>(args)...);
  }

 private:
  RBTree<key_type, value_type, Compare> tree_;
};

}  // namespace s21

#endif  // S21_CONTAINERS_MAP_H
