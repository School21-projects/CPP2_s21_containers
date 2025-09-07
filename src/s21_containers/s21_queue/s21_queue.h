#ifndef S21_QUEUE_H
#define S21_QUEUE_H

#include "../s21_list/s21_list.h"

namespace s21 {

template <typename T>
class queue {
 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using size_type = size_t;

  queue();
  queue(std::initializer_list<value_type> const& items);
  queue(const queue& q);
  queue(queue&& q) noexcept;
  ~queue();

  queue& operator=(queue&& q) noexcept;

  const_reference front() const;
  const_reference back() const;

  bool empty() const;
  size_type size() const;

  void push(const_reference value);
  void pop();
  void swap(queue& other);

  template <class... Args>
  void insert_many_back(Args&&... args);

 private:
  list<value_type> list_;
};

template <typename T>
queue<T>::queue() : list_() {}

template <typename T>
queue<T>::queue(std::initializer_list<value_type> const& items)
    : list_(items) {}

template <typename T>
queue<T>::queue(const queue& q) : list_(q.list_) {}

template <typename T>
queue<T>::queue(queue&& q) noexcept : list_(std::move(q.list_)) {}

template <typename T>
queue<T>::~queue() {}

template <typename T>
queue<T>& queue<T>::operator=(queue&& q) noexcept {
  if (this != &q) {
    list_ = std::move(q.list_);
  }
  return *this;
}

template <typename T>
typename queue<T>::const_reference queue<T>::front() const {
  return list_.front();
}

template <typename T>
typename queue<T>::const_reference queue<T>::back() const {
  return list_.back();
}

template <typename T>
bool queue<T>::empty() const {
  return list_.empty();
}

template <typename T>
typename queue<T>::size_type queue<T>::size() const {
  return list_.size();
}

template <typename T>
void queue<T>::push(const_reference value) {
  list_.push_back(value);
}

template <typename T>
void queue<T>::pop() {
  if (empty()) {
    throw std::out_of_range("Queue is empty");
  }
  list_.pop_front();
}

template <typename T>
void queue<T>::swap(queue& other) {
  list_.swap(other.list_);
}

template <typename T>
template <class... Args>
void queue<T>::insert_many_back(Args&&... args) {
  list_.insert_many_back(args...);
}

}  // namespace s21

#endif  // S21_QUEUE_H
