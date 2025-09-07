#ifndef S21_LIST_H
#define S21_LIST_H

#include <algorithm>
#include <initializer_list>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace s21 {

template <typename T>
class list {
 private:
  struct Node {
    T value_;
    Node* prev_;
    Node* next_;
    Node(const T& value = T())
        : value_(value), prev_(nullptr), next_(nullptr) {}
  };

 public:
  class ListIterator;
  class ListConstIterator;

  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using size_type = size_t;
  using iterator = ListIterator;
  using const_iterator = ListConstIterator;

  list();
  list(size_type n);
  list(std::initializer_list<value_type> const& items);
  list(const list& l);
  list(list&& l) noexcept;
  ~list();

  list& operator=(list&& l) noexcept;

  iterator begin();
  iterator end();
  const_iterator begin() const;
  const_iterator end() const;

  const_reference front() const;
  const_reference back() const;

  bool empty() const;
  size_type size() const;
  size_type max_size() const;

  void clear();
  iterator insert(iterator pos, const_reference value);
  void erase(iterator pos);

  void push_back(const_reference value);
  void pop_back();
  void push_front(const_reference value);
  void pop_front();

  void swap(list& other) noexcept;
  void merge(list& other);
  void splice(const_iterator pos, list& other);
  void reverse();
  void unique();
  void sort();

  template <class... Args>
  iterator insert_many(const_iterator pos, Args&&... args);

  template <class... Args>
  void insert_many_back(Args&&... args);

  template <class... Args>
  void insert_many_front(Args&&... args);

 private:
  Node* head_;
  Node* tail_;
  Node* end_;
  size_type size_;
};

template <typename T>
list<T>::list() : head_(nullptr), tail_(nullptr), end_(nullptr), size_(0) {
  end_ = new Node(value_type());
  end_->next_ = end_->prev_ = nullptr;
}

template <typename T>
list<T>::list(size_type n) : list() {
  for (size_type i = 0; i < n; i++) {
    push_back(value_type());
  }
}

template <typename T>
list<T>::list(std::initializer_list<value_type> const& items) : list() {
  for (auto i = items.begin(); i != items.end(); i++) {
    push_back(*i);
  }
}

template <typename T>
list<T>::list(const list& l) : list() {
  Node* other = l.head_;
  for (size_type i = 0; i != l.size(); i++) {
    push_back(other->value_);
    other = other->next_;
  }
}

template <typename T>
list<T>::list(list&& l) noexcept
    : head_(l.head_), tail_(l.tail_), end_(l.end_), size_(l.size_) {
  l.head_ = nullptr;
  l.tail_ = nullptr;
  l.end_ = nullptr;
  l.size_ = 0;
}

template <typename T>
list<T>::~list() {
  clear();
  delete end_;
}

template <typename T>
list<T>& list<T>::operator=(list&& l) noexcept {
  if (this != &l) {
    clear();
    head_ = l.head_;
    tail_ = l.tail_;
    end_ = l.end_;
    size_ = l.size_;
    l.head_ = nullptr;
    l.tail_ = nullptr;
    l.end_ = nullptr;
    l.size_ = 0;
  }
  return *this;
}

template <typename T>
typename list<T>::iterator list<T>::begin() {
  return iterator(head_);
}

template <typename T>
typename list<T>::iterator list<T>::end() {
  return iterator(end_);
}

template <typename T>
typename list<T>::const_iterator list<T>::begin() const {
  return const_iterator(head_);
}

template <typename T>
typename list<T>::const_iterator list<T>::end() const {
  return const_iterator(end_);
}

template <typename T>
typename list<T>::const_reference list<T>::front() const {
  if (empty()) {
    throw std::out_of_range("List is empty");
  }
  return head_->value_;
}

template <typename T>
typename list<T>::const_reference list<T>::back() const {
  if (empty()) {
    throw std::out_of_range("List is empty");
  }
  return tail_->value_;
}

template <typename T>
bool list<T>::empty() const {
  return size_ == 0;
}

template <typename T>
typename list<T>::size_type list<T>::size() const {
  return size_;
}

template <typename T>
typename list<T>::size_type list<T>::max_size() const {
  return (std::numeric_limits<size_type>::max() / sizeof(Node) / 2);
}

template <typename T>
void list<T>::clear() {
  while (head_ && head_ != end_) {
    Node* next = head_->next_;
    delete head_;
    head_ = next;
  }
  head_ = nullptr;
  tail_ = nullptr;
  size_ = 0;
  if (end_) end_->prev_ = nullptr;
}

template <typename T>
typename list<T>::iterator list<T>::insert(iterator pos,
                                           const_reference value) {
  Node* current = pos.ptr_;
  Node* new_node = new Node(value);
  if (current == head_) {
    new_node->next_ = head_;
    if (head_) head_->prev_ = new_node;
    head_ = new_node;
    if (!tail_) tail_ = new_node;
  } else if (current == end_) {
    new_node->prev_ = tail_;
    new_node->next_ = end_;
    if (tail_)
      tail_->next_ = new_node;
    else
      head_ = new_node;
    tail_ = new_node;
    end_->prev_ = new_node;
  } else {
    new_node->next_ = current;
    new_node->prev_ = current->prev_;
    if (current->prev_) current->prev_->next_ = new_node;
    current->prev_ = new_node;
    if (current == head_) head_ = new_node;
  }
  size_++;
  return iterator(new_node);
}

template <typename T>
void list<T>::erase(iterator pos) {
  Node* current = pos.ptr_;
  if (!current || current == end_) {
    throw std::out_of_range("Invalid iterator for erase");
  }
  Node* prev = current->prev_;
  Node* next = current->next_;
  if (current == head_) {
    head_ = next;
    if (head_) {
      head_->prev_ = nullptr;
    }
  } else {
    prev->next_ = next;
  }
  if (current == tail_) {
    tail_ = prev;
    if (tail_) {
      tail_->next_ = end_;
      end_->prev_ = tail_;
    }
  } else {
    next->prev_ = prev;
  }
  delete current;
  size_--;
  if (size_ == 0) {
    head_ = nullptr;
    tail_ = nullptr;
    end_->prev_ = nullptr;
  }
}

template <typename T>
void list<T>::push_back(const_reference value) {
  insert(iterator(end_), value);
}

template <typename T>
void list<T>::pop_back() {
  if (empty()) throw std::out_of_range("List is empty");
  erase(iterator(tail_));
}

template <typename T>
void list<T>::push_front(const_reference value) {
  insert(iterator(head_), value);
}

template <typename T>
void list<T>::pop_front() {
  if (empty()) throw std::out_of_range("List is empty");
  erase(iterator(head_));
}

template <typename T>
void list<T>::swap(list& other) noexcept {
  std::swap(head_, other.head_);
  std::swap(tail_, other.tail_);
  std::swap(end_, other.end_);
  std::swap(size_, other.size_);
}

template <typename T>
void list<T>::merge(list& other) {
  if (other.empty()) return;
  if (this->empty()) {
    this->swap(other);
    return;
  }
  Node* current_this = head_;
  Node* current_other = other.head_;
  list result;
  while (current_this != end_ && current_other != other.end_) {
    if (current_this->value_ <= current_other->value_) {
      result.push_back(current_this->value_);
      current_this = current_this->next_;
    } else {
      result.push_back(current_other->value_);
      current_other = current_other->next_;
    }
  }
  while (current_this != end_) {
    result.push_back(current_this->value_);
    current_this = current_this->next_;
  }
  while (current_other != other.end_) {
    result.push_back(current_other->value_);
    current_other = current_other->next_;
  }
  this->swap(result);
  other.clear();
}

template <typename T>
void list<T>::splice(const_iterator pos, list& other) {
  if (other.empty()) return;
  Node* insert_pos = pos.get_node();
  Node* first = other.head_;
  Node* last = other.tail_;
  if (insert_pos == head_) {
    other.tail_->next_ = head_;
    if (head_) head_->prev_ = other.tail_;
    head_ = other.head_;
  } else if (insert_pos == end_) {
    other.head_->prev_ = tail_;
    if (tail_) tail_->next_ = other.head_;
    tail_ = other.tail_;
    tail_->next_ = end_;
    end_->prev_ = tail_;
  } else {
    Node* before = insert_pos->prev_;
    before->next_ = other.head_;
    other.head_->prev_ = before;
    other.tail_->next_ = insert_pos;
    insert_pos->prev_ = other.tail_;
  }
  size_ += other.size_;
  other.head_ = nullptr;
  other.tail_ = nullptr;
  other.size_ = 0;
  other.end_->prev_ = nullptr;
}

template <typename T>
void list<T>::reverse() {
  if (!empty()) {
    list result;
    Node* current = tail_;
    while (current != nullptr) {
      result.push_back(current->value_);
      current = current->prev_;
    }
    this->swap(result);
  }
}

template <typename T>
void list<T>::unique() {
  if (empty() || size_ == 1) return;
  Node* current = head_;
  while (current && current->next_ != end_) {
    if (current->value_ == current->next_->value_) {
      Node* duplicate = current->next_;
      current->next_ = duplicate->next_;
      if (duplicate->next_ != end_) {
        duplicate->next_->prev_ = current;
      } else {
        tail_ = current;
        end_->prev_ = tail_;
      }
      delete duplicate;
      size_--;
    } else {
      current = current->next_;
    }
  }
}

template <typename T>
void list<T>::sort() {
  if (size_ <= 1) return;
  std::vector<value_type> temp_values;
  for (Node* current = head_; current != end_; current = current->next_) {
    temp_values.push_back(current->value_);
  }
  std::sort(temp_values.begin(), temp_values.end());
  Node* current = head_;
  for (const auto& value : temp_values) {
    current->value_ = value;
    current = current->next_;
  }
}

template <typename T>
template <class... Args>
typename list<T>::iterator list<T>::insert_many(
    typename list<T>::const_iterator pos, Args&&... args) {
  for (const auto& i : {args...}) {
    insert(pos, i);
  }
  return pos;
}

template <typename T>
template <class... Args>
void list<T>::insert_many_back(Args&&... args) {
  for (const auto& i : {args...}) {
    push_back(i);
  }
}

template <typename T>
template <class... Args>
void list<T>::insert_many_front(Args&&... args) {
  for (const auto& i : {args...}) {
    push_front(i);
  }
}

template <typename T>
class list<T>::ListIterator {
 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = T;
  using difference_type = std::ptrdiff_t;
  using pointer = T*;
  using reference = T&;

  ListIterator(Node* ptr = nullptr) : ptr_(ptr) {}

  reference operator*() const { return ptr_->value_; }
  pointer operator->() const { return &ptr_->value_; }

  ListIterator& operator++() {
    if (ptr_) ptr_ = ptr_->next_;
    return *this;
  }

  ListIterator operator++(int) {
    ListIterator temp = *this;
    ++(*this);
    return temp;
  }

  ListIterator& operator--() {
    if (ptr_) ptr_ = ptr_->prev_;
    return *this;
  }

  ListIterator operator--(int) {
    ListIterator temp = *this;
    --(*this);
    return temp;
  }

  bool operator==(const ListIterator& other) const {
    return ptr_ == other.ptr_;
  }

  bool operator!=(const ListIterator& other) const {
    return ptr_ != other.ptr_;
  }

  ListIterator(const ListConstIterator& other) : ptr_(other.ptr_) {}

 private:
  Node* ptr_;
  friend class list<T>;
};

template <typename T>
class list<T>::ListConstIterator {
 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = T;
  using difference_type = std::ptrdiff_t;
  using pointer = const T*;
  using reference = const T&;

  ListConstIterator(Node* ptr = nullptr) : ptr_(ptr) {}

  reference operator*() const { return ptr_->value_; }
  pointer operator->() const { return &ptr_->value_; }

  ListConstIterator& operator++() {
    if (ptr_) ptr_ = ptr_->next_;
    return *this;
  }

  ListConstIterator operator++(int) {
    ListConstIterator temp = *this;
    ++(*this);
    return temp;
  }

  ListConstIterator& operator--() {
    if (ptr_) ptr_ = ptr_->prev_;
    return *this;
  }

  ListConstIterator operator--(int) {
    ListConstIterator temp = *this;
    --(*this);
    return temp;
  }

  bool operator==(const ListConstIterator& other) const {
    return ptr_ == other.ptr_;
  }

  bool operator!=(const ListConstIterator& other) const {
    return ptr_ != other.ptr_;
  }

  Node* get_node() const { return ptr_; }

  ListConstIterator(const ListIterator& other) : ptr_(other.ptr_) {}

 private:
  Node* ptr_;
  friend class list<T>;
};

}  // namespace s21

#endif  // S21_LIST_H