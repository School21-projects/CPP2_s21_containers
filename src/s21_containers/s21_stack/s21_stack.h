#ifndef S21_STACK_H
#define S21_STACK_H

#include "../s21_list/s21_list.h"

namespace s21 {

template <typename T>
class stack {
 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using size_type = size_t;

  stack();
  stack(std::initializer_list<value_type> const& items);
  stack(const stack& s);
  stack(stack&& s) noexcept;
  ~stack();

  stack& operator=(stack&& s) noexcept;

  const_reference top() const;

  bool empty() const;
  size_type size() const;

  void push(const_reference value);
  void pop();
  void swap(stack& other);

  template <class... Args>
  void insert_many_back(Args&&... args);

 private:
  list<value_type> list_;
};

template <typename T>
stack<T>::stack() : list_() {}

template <typename T>
stack<T>::stack(std::initializer_list<value_type> const& items)
    : list_(items) {}

template <typename T>
stack<T>::stack(const stack& s) : list_(s.list_) {}

template <typename T>
stack<T>::stack(stack&& s) noexcept : list_(std::move(s.list_)) {}

template <typename T>
stack<T>::~stack() {}

template <typename T>
stack<T>& stack<T>::operator=(stack&& s) noexcept {
  if (this != &s) {
    list_ = std::move(s.list_);
  }
  return *this;
}

template <typename T>
typename stack<T>::const_reference stack<T>::top() const {
  return list_.back();
}

template <typename T>
bool stack<T>::empty() const {
  return list_.empty();
}

template <typename T>
typename stack<T>::size_type stack<T>::size() const {
  return list_.size();
}

template <typename T>
void stack<T>::push(const_reference value) {
  list_.push_back(value);
}

template <typename T>
void stack<T>::pop() {
  list_.pop_back();
}

template <typename T>
void stack<T>::swap(stack& other) {
  list_.swap(other.list_);
}

template <typename T>
template <class... Args>
void stack<T>::insert_many_back(Args&&... args) {
  list_.insert_many_back(args...);
}

}  // namespace s21

#endif  // S21_STACK_H
