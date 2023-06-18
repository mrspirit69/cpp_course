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
    size_t data_index = (frontIndex_ + index) / 4;
    size_t element_index = (frontIndex_ + index) % 4;
    return data_[data_index][element_index];
  }

  const T& operator[](size_t index) const {
    return const_cast<Deque*>(this)->operator[](index);
  }

  T& at(size_t index) {
    if (index >= numElements_) {
      throw std::out_of_range("out of range");
    }
    return operator[](index);
  }

  const T& at(size_t index) const {
    return const_cast<Deque*>(this)->at(index);
  }

  void push_back(const T& value) {
    if (backIndex_ == data_.size() * 4) {
      data_.push_back(std::vector<T>());
    }
    data_[backIndex_ / 4].push_back(value);
    ++backIndex_;
    ++numElements_;
  }

  void pop_back() {
    if (backIndex_ % 4 == 1) {
      data_[backIndex_ / 4].pop_back();
      --backIndex_;
      --numElements_;
      if (backIndex_ != 1) {
        data_.pop_back();
      }
    } else {
      data_[(backIndex_ - 1) / 4].pop_back();
      --backIndex_;
      --numElements_;
    }
  }

  void push_front(const T& value) {
    T tmp = value; /*
    if (frontIndex_ == 0) {
      if (backIndex_ == data_.size() * 4) {
        data_.push_back(std::vector<T>());
        for (size_t i = backIndex_; i > 0; --i) {
          data_[i / 4][i % 4] = data_[(i - 1) / 4][(i - 1) % 4];
        }
        ++backIndex_;
      } else {
        ++backIndex_;
        for (size_t i = backIndex_; i > 0; --i) {
          data_[i / 4][i % 4] = data_[(i - 1) / 4][(i - 1) % 4];
        }
      }
    } else {
      --frontIndex_;
    }
    if (frontIndex_ % 4 == 0 && frontIndex_ > 0) {
      data_[(frontIndex_ - 1) / 4][3] = value;
    } else {
      data_[frontIndex_ / 4][frontIndex_ % 4];
    }
    ++numElements_;*/
  }

  void pop_front() { /*
    ++frontIndex_;
    --numElements_; */
  }

  template <bool IsConst>
  class Iterator {
   private:
    Deque* deque_;
    size_t index_;

   public:
    using value_type = typename std::conditional<IsConst, const T, T>::type;
    using pointer = value_type*;
    using reference = value_type&;
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = std::ptrdiff_t;

    Iterator(Deque* deque, size_t index) : deque_(deque), index_(index) {}
    const Iterator& operator=(const Iterator& iter) {
      index_ = iter.index_;
      return *this;
    }

    Iterator(const Iterator& iter) = default;

    operator Iterator<true>() const { return Iterator<true>(index_); }

    Iterator& operator++() {
      ++index_;
      return *this;
    }

    Iterator operator++(int) {
      Iterator prev(deque_, index_);
      ++index_;
      return prev;
    }

    Iterator& operator--() {
      --index_;
      return *this;
    }

    Iterator operator--(int) {
      Iterator prev(deque_, index_);
      --index_;
      return prev;
    }

    Iterator& operator+=(size_t n) {
      index_ += n;
      return *this;
    }

    Iterator operator+(size_t n) const { return Iterator(deque_, index_ + n); }

    Iterator& operator-=(size_t n) {
      index_ -= n;
      return *this;
    }

    Iterator operator-(size_t n) const { return Iterator(deque_, index_ - n); }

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

    reference operator*() const { return deque_->operator[](index_); }

    pointer operator->() const { return &(operator*()); }

    difference_type operator-(const Iterator& other) const {
      return static_cast<difference_type>(index_ - other.index_);
    }
  };

  using iterator = Iterator<false>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_iterator = Iterator<true>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  iterator begin() { return iterator(this, 0); }

  iterator end() { return iterator(this, numElements_); }

  const_iterator begin() const {
    return const_iterator(const_cast<Deque*>(this), 0);
  }

  const_iterator end() const {
    return const_iterator(const_cast<Deque*>(this), numElements_);
  }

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

  iterator insert(iterator pos, const T& value) {
    size_t index = pos - begin();
    push_back(value);
    for (size_t i = numElements_ - 1; i > index; --i) {
      std::swap(data_[(frontIndex_ + i) / 4][(frontIndex_ + i) % 4],
                data_[(frontIndex_ + i - 1) / 4][(frontIndex_ + i - 1) % 4]);
    }
    return iterator(this, index);
  }

  iterator erase(iterator pos) {
    size_t index = pos - begin();
    for (size_t i = index; i < numElements_ - 1; ++i) {
      std::swap(data_[(frontIndex_ + i) / 4][(frontIndex_ + i) % 4],
                data_[(frontIndex_ + i + 1) / 4][(frontIndex_ + i + 1) % 4]);
    }
    pop_back();
    return iterator(this, index);
  }
};
