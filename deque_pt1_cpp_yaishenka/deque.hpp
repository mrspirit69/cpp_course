#include <array>
#include <stdexcept>
#include <vector>

template <typename T>
class Deque {
 private:
  std::vector<std::vector<T>> data_;
  size_t frontIndex_;
  size_t backIndex_;
  size_t numElements_;

 public:
  Deque() : frontIndex_(0), backIndex_(0), numElements_(0) {}

  Deque(const Deque& other)
      : data_(other.data_),
        frontIndex_(other.frontIndex_),
        backIndex_(other.backIndex_),
        numElements_(other.numElements_) {}

  Deque(size_t count) : Deque(count, T()) {}

  Deque(size_t count, const T& value) {
    frontIndex_ = 0;
    backIndex_ = 0;
    numElements_ = 0;
    for (size_t i = 0; i < count; ++i) {
      push_back(value);
    }
  }

  ~Deque() = default;

  Deque& operator=(const Deque& other) {
    if (this != &other) {
      data_ = other.data_;
      frontIndex_ = other.frontIndex_;
      backIndex_ = other.backIndex_;
      numElements_ = other.numElements_;
    }
    return *this;
  }

  size_t size() const { return numElements_; }

  bool empty() const { return numElements_ == 0; }

  T& operator[](size_t index) {
    if (index >= numElements_) {
      throw std::out_of_range("Index out of range");
    }
    size_t data_index = (frontIndex_ + index) / 4;
    size_t element_index = (frontIndex_ + index) % 4;
    return data_[data_index][element_index];
  }

  const T& operator[](size_t index) const {
    return const_cast<Deque*>(this)->operator[](index);
  }

  T& at(size_t index) {
    if (index >= numElements_) {
      throw std::out_of_range("Index out of range");
    }
    return operator[](index);
  }

  const T& at(size_t index) const {
    return const_cast<Deque*>(this)->at(index);
  }

  void push_back(const T& value) {
    if (backIndex_ % 4 == 0 && backIndex_ != 0) {
      data_.push_back(std::vector<T>());
    }
    data_[backIndex_ / 4].push_back(value);
    ++backIndex_;
    ++numElements_;
  }

  void pop_back() {
    if (numElements_ == 0) {
      throw std::out_of_range("Cannot pop from an empty deque");
    }

    data_[backIndex_ / 4].pop_back();
    --backIndex_;
    --numElements_;

    if (backIndex_ % 4 == 0 && backIndex_ != 0) {
      data_.pop_back();
    }
  }

  void push_front(const T& value) {
    if (frontIndex_ == 0) {
      if (backIndex_ == data_.size() * 4) {
        data_.push_back(std::vector<T>());
      }
      ++backIndex_;
      data_.back().push_back(value);
    } else {
      --frontIndex_;
      data_[frontIndex_ / 4][frontIndex_ % 4] = value;
    }

    ++numElements_;
  }

  void pop_front() {
    if (numElements_ == 0) {
      throw std::out_of_range("Cannot pop from an empty deque");
    }

    if (frontIndex_ % 4 == 3) {
      data_.erase(data_.begin());
      --backIndex_;
    } else {
      ++frontIndex_;
    }

    --numElements_;
  }

  class Iterator {
   private:
    Deque* deque_;
    size_t index_;

   public:
    using value_type = T;
    using pointer = T*;
    using reference = T&;
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = std::ptrdiff_t;

    Iterator(Deque* deque, size_t index) : deque_(deque), index_(index) {}

    Iterator(const Iterator& iter) = default;

    Iterator& operator=(const Iterator& iter) {
      index_ = iter.index_;
      return *this;
    }

    Iterator& operator++() {
      ++index_;
      return *this;
    }

    Iterator operator++(int) {
      Iterator prev(*this);
      ++index_;
      return prev;
    }

    Iterator& operator--() {
      --index_;
      return *this;
    }

    Iterator operator--(int) {
      Iterator prev(*this);
      --index_;
      return prev;
    }

    Iterator& operator+=(size_t n) {
      index_ += n;
      return *this;
    }

    Iterator operator+(size_t n) const { return Iterator(*this) += n; }

    Iterator& operator-=(size_t n) {
      index_ -= n;
      return *this;
    }

    Iterator operator-(size_t n) const { return Iterator(*this) -= n; }

    bool operator==(const Iterator& other) const {
      return index_ == other.index_;
    }

    bool operator!=(const Iterator& other) const { return !(*this == other); }

    bool operator<(const Iterator& other) const {
      return index_ < other.index_;
    }

    bool operator<=(const Iterator& other) const {
      return index_ <= other.index_;
    }

    bool operator>(const Iterator& other) const {
      return index_ > other.index_;
    }

    bool operator>=(const Iterator& other) const {
      return index_ >= other.index_;
    }

    T& operator*() const { return deque_->operator[](index_); }

    T* operator->() const { return &(operator*()); }

    difference_type operator-(const Iterator& other) const {
      return static_cast<difference_type>(index_ - other.index_);
    }
  };

  using iterator = Iterator;
  using const_iterator = Iterator;
  using reverse_iterator = std::reverse_iterator<Iterator>;
  using const_reverse_iterator = std::reverse_iterator<Iterator>;

  iterator begin() { return Iterator(this, frontIndex_); }

  iterator end() { return Iterator(this, backIndex_); }

  const_iterator begin() const { return const_iterator(this, frontIndex_); }

  const_iterator end() const { return const_iterator(this, backIndex_); }

  const_iterator cbegin() const { return begin(); }

  const_iterator cend() const { return end(); }

  reverse_iterator rbegin() { return reverse_iterator(end()); }

  reverse_iterator rend() { return reverse_iterator(begin()); }

  const_reverse_iterator rbegin() const {
    return const_reverse_iterator(end());
  }

  const_reverse_iterator rend() const {
    return const_reverse_iterator(begin());
  }

  const_reverse_iterator crbegin() const { return rbegin(); }

  const_reverse_iterator crend() const { return rend(); }
};
