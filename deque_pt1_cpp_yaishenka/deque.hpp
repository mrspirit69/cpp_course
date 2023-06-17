#include <iostream>
#include <stdexcept>
#include <vector>

template<typename T, bool IsConst = false>
class Iterator;

template<typename T>
class Deque {
 public:
  using iterator = Iterator<T>;
  using const_iterator = Iterator<T, true>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  Deque() = default;

  Deque(const Deque& other) : data_(other.data_), front_idx_(other.front_idx_) {}

  Deque(size_t count) { data_.resize(count); }

  Deque(size_t count, const T& value) { data_.resize(count, value); }

  ~Deque() = default;

  Deque& operator=(const Deque& other) {
    if (this != &other) {
      data_ = other.data_;
      front_idx_ = other.front_idx_;
    }
    return *this;
  }

  size_t size() const { return data_.size(); }

  bool empty() const { return data_.empty(); }

  T& operator[](size_t index_) { return data_[get_absolute_index(index_)]; }

  const T& operator[](size_t index_) const {
    return data_[get_absolute_index(index_)];
  }

  T& at(size_t index_) {
    if (index_ >= size()) {
      throw std::out_of_range("Index out of range");
    }
    return data_[get_absolute_index(index_)];
  }

  const T& at(size_t index_) const {
    if (index_ >= size()) {
      throw std::out_of_range("Index out of range");
    }
    return data_[get_absolute_index(index_)];
  }

  void push_back(const T& value) { data_.push_back(value); }

  void pop_back() {
    if (empty()) {
      throw std::out_of_range("Deque is empty");
    }
    data_.pop_back();
  }

  void push_front(const T& value) {
    data_.insert(data_.begin() + front_idx_, value);
    front_idx_++;
  }

  void pop_front() {
    if (empty()) {
      throw std::out_of_range("Deque is empty");
    }
    data_.erase(data_.begin() + front_idx_);
    front_idx_--;
  }

  iterator begin() { return iterator(this, 0); }

  const_iterator begin() const {
    return const_iterator(this, 0);
  }

  iterator end() {
    return iterator(this, size());
  }

  const_iterator end() const {
    return const_iterator(this, size());
  }

  const_iterator cbegin() const {
    return const_iterator(this, 0);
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

  reverse_iterator rend() {
    return reverse_iterator(begin());
  }

  const_reverse_iterator rend() const {
    return const_reverse_iterator(begin());
  }

  const_reverse_iterator crbegin() const {
    return const_reverse_iterator(end());
  }

  const_reverse_iterator crend() const {
    return const_reverse_iterator(begin());
  }

  iterator insert(iterator pos, const T& value) {
    size_t index_ = pos.index_;
    data_.insert(data_.begin() + get_absolute_index(index_), value);
    front_idx_++;
    return iterator(this, index_);
  }

  iterator erase(iterator pos) {
    size_t index_ = pos.index_;
    data_.erase(data_.begin() + get_absolute_index(index_));
    front_idx_--;
    return iterator(this, index_);
  }

 private:
  std::vector<T> data_;
  size_t front_idx_ = 0;

  size_t get_absolute_index(size_t relative_index) const {
    return (front_idx_ + relative_index) % data_.size();
  }
};

template<typename T, bool IsConst>
class Iterator {
 public:
  using value_type = typename std::conditional<IsConst, const T, T>::type;
  using pointer = value_type*;
  using reference = value_type&;
  using iterator_category = std::random_access_iterator_tag;

  friend class Deque<T>;

  Iterator() : deque_(nullptr), index_(0) {}

  Iterator(const Iterator& other) = default;

  Iterator& operator=(const Iterator& other) = default;

  reference operator*() const { return (*deque_)[index_]; }

  pointer operator->() const { return &(*deque_)[index_]; }

  Iterator& operator++() {
    ++index_;
    return *this;
  }

  Iterator operator++(int) {
    Iterator old = *this;
    ++(*this);
    return old;
  }

  Iterator& operator--() {
    --index_;
    return *this;
  }

  Iterator operator--(int) {
    Iterator old = *this;
    --(*this);
    return old;
  }

  Iterator& operator+=(ptrdiff_t n) {
    index_ += n;
    return *this;
  }

  Iterator operator+(ptrdiff_t n) const {
    Iterator temp = *this;
    temp += n;
    return temp;
  }

  friend Iterator operator+(ptrdiff_t n, const Iterator& it) { return it + n; }

  Iterator& operator-=(ptrdiff_t n) {
    index_ -= n;
    return *this;
  }

  Iterator operator-(ptrdiff_t n) const {
    Iterator temp = *this;
    temp -= n;
    return temp;
  }

  ptrdiff_t operator-(const Iterator& other) const { return index_ - other.index_; }

  bool operator==(const Iterator& other) const {
    return deque_ == other.deque_ && index_ == other.index_;
  }

  bool operator!=(const Iterator& other) const { return !(*this == other); }

  bool operator<(const Iterator& other) const { return index_ < other.index_; }

  bool operator>(const Iterator& other) const { return index_ > other.index_; }

  bool operator<=(const Iterator& other) const { return index_ <= other.index_; }

  bool operator>=(const Iterator& other) const { return index_ >= other.index_; }

 private:
  Iterator(Deque<T>* d, size_t i) : deque_(d), index_(i) {}

  Deque<T>* deque_;
  size_t index_;
};
