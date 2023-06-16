#include <iostream>
#include <vector>
#include <array>
#include <stdexcept>

template<typename T>
class Deque {
 private:
  std::vector<T> front_;
  std::vector<T> back_;

 public:
  Deque() = default;

  Deque(const Deque& other) {
    front_ = other.front_;
    back_ = other.back_;
  }

  Deque(size_t count, const T& value) {
    front_.resize(count, value);
    back_.resize(count);
  }

  ~Deque() = default;

  Deque& operator=(const Deque& other) {
    if (this != &other) {
      front_ = other.front_;
      back_ = other.back_;
    }
    return *this;
  }

  size_t size() const {
    return front_.size() + back_.size();
  }

  bool empty() const {
    return front_.empty() && back_.empty();
  }

  T& operator[](size_t index) {
    if (index < front_.size()) {
      return front_[front_.size() - index - 1];
    } else {
      return back_[index - front_.size()];
    }
  }

  const T& operator[](size_t index) const {
    if (index < front_.size()) {
      return front_[front_.size() - index - 1];
    } else {
      return back_[index - front_.size()];
    }
  }

  T& at(size_t index) {
    if (index >= size()) {
      throw std::out_of_range("Index out of range");
    }
    return (*this)[index];
  }

  const T& at(size_t index) const {
    if (index >= size()) {
      throw std::out_of_range("Index out of range");
    }
    return (*this)[index];
  }

  void push_back(const T& value) {
    back_.push_back(value);
  }

  void pop_back() {
    if (back_.empty()) {
      if (front_.empty()) {
        throw std::out_of_range("Deque is empty");
      }
      front_.pop_back();
    } else {
      back_.pop_back();
    }
  }

  void push_front(const T& value) {
    front_.push_back(value);
  }

  void pop_front() {
    if (front_.empty()) {
      if (back_.empty()) {
        throw std::out_of_range("Deque is empty");
      }
      back_.pop_back();
    } else {
      front_.pop_back();
    }
  }

  class Iterator {
   private:
    friend class Deque<T>;
    Deque* deque_;
    size_t index_;

    Iterator(Deque* deque, size_t index) : deque_(deque), index_(index) {}

   public:
    using value_type = T;
    using pointer = T*;
    using reference = T&;
    using iterator_category = std::random_access_iterator_tag;

    Iterator() : deque_(nullptr), index_(0) {}

    Iterator& operator++() {
      ++index_;
      return *this;
    }

    Iterator operator++(int) {
      iterator temp(*this);
      ++index_;
      return temp;
    }

    Iterator& operator--() {
      --index_;
      return *this;
    }

    Iterator operator--(int) {
      iterator temp(*this);
      --index_;
      return temp;
    }

    Iterator operator+(size_t n) const {
      return iterator(deque_, index_ + n);
    }

    Iterator operator-(size_t n) const {
      return iterator(deque_, index_ - n);
    }

    Iterator operator-(const Iterator& other) const {
      return (index_ - other.index_);
    }

    bool operator<(const Iterator& other) const {
      return index_ < other.index_;
    }

    bool operator>(const Iterator& other) const {
      return index_ > other.index_;
    }

    bool operator<=(const Iterator& other) const {
      return index_ <= other.index_;
    }

    bool operator>=(const Iterator& other) const {
      return index_ >= other.index_;
    }

    bool operator==(const Iterator& other) const {
      return index_ == other.index_;
    }

    bool operator!=(const Iterator& other) const {
      return index_ != other.index_;
    }

    T& operator*() const {
      return (*deque_)[index_];
    }

    T* operator->() const {
      return &(operator*());
    }
  };

  class ConstIterator {
   private:
    friend class Deque<T>;
    const Deque* deque_;
    size_t index_;

    const_iterator(const Deque* deque, size_t index) : deque_(deque), index_(index) {}

   public:
    using value_type = T;
    using pointer = const T*;
    using reference = const T&;
    using iterator_category = std::random_access_iterator_tag;

    const_iterator() : deque_(nullptr), index_(0) {}

    const_iterator(const Iterator& other) : deque_(other.deque_), index_(other.index_) {}

    const_iterator& operator++() {
      ++index_;
      return *this;
    }

    const_iterator operator++(int) {
      const_iterator temp(*this);
      ++index_;
      return temp;
    }

    const_iterator& operator--() {
      --index_;
      return *this;
    }

    const_iterator operator--(int) {
      const_iterator temp(*this);
      --index_;
      return temp;
    }

    const_iterator operator+(size_t n) const {
      return const_iterator(deque_, index_ + n);
    }

    const_iterator operator-(size_t n) const {
      return const_iterator(deque_, index_ - n);
    }

    Iterator operator-(const const_iterator& other) const {
      return (index_ - other.index_);
    }

    bool operator<(const const_iterator& other) const {
      return index_ < other.index_;
    }

    bool operator>(const const_iterator& other) const {
      return index_ > other.index_;
    }

    bool operator<=(const const_iterator& other) const {
      return index_ <= other.index_;
    }

    bool operator>=(const const_iterator& other) const {
      return index_ >= other.index_;
    }

    bool operator==(const const_iterator& other) const {
      return index_ == other.index_;
    }

    bool operator!=(const const_iterator& other) const {
      return index_ != other.index_;
    }

    const T& operator*() const {
      return (*deque_)[index_];
    }

    const T* operator->() const {
      return &(operator*());
    }
  };
  using iterator = Iterator;
  using const_iterator = Iterator;
  using reverse_iterator = std::reverse_iterator<Iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  iterator begin() {
    return iterator(this, 0);
  }

  const_iterator begin() const {
    return const_iterator(this, 0);
  }

  const_iterator cbegin() const {
    return const_iterator(this, 0);
  }

  iterator end() {
    return iterator(this, size());
  }

  const_iterator end() const {
    return const_iterator(this, size());
  }

  const_iterator cend() const {
    return const_iterator(this, size());
  }

  reverse_iterator rbegin() {
    return reverse_iterator(end());
  }

  const_reverse_iterator rbegin() const {
    return const_reverse_iterator(end());
  }

  const_reverse_iterator crbegin() const {
    return const_reverse_iterator(end());
  }

  reverse_iterator rend() {
    return reverse_iterator(begin());
  }

  const_reverse_iterator rend() const {
    return const_reverse_iterator(begin());
  }

  const_reverse_iterator crend() const {
    return const_reverse_iterator(begin());
  }

  Iterator insert(iterator pos, const T& value) {
    size_t index = pos - begin();

    if (index <= front_.size()) {
      front_.insert(front_.begin() + (front_.size() - index), value);
    } else {
      back_.insert(back_.begin() + (index - front_.size()), value);
    }

    return begin() + index;
  }

  Iterator erase(iterator pos) {
    size_t index = pos - begin();

    if (index < front_.size()) {
      front_.erase(front_.begin() + (front_.size() - index - 1));
    } else {
      back_.erase(back_.begin() + (index - front_.size()));
    }

    return begin() + index;
  }
};
