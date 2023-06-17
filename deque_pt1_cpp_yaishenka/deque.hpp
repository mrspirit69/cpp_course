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

  Deque(const Deque& other) : data(other.data), front_idx(other.front_idx) {}

  Deque(size_t count) {
    data.resize(count);
  }

  Deque(size_t count, const T& value) {
    data.resize(count, value);
  }

  ~Deque() = default;

  Deque& operator=(const Deque& other) {
    if (this != &other) {
      data = other.data;
      front_idx = other.front_idx;
    }
    return *this;
  }

  size_t size() const {
    return data.size();
  }

  bool empty() const {
    return data.empty();
  }

  T& operator[](size_t index) {
    return data[getAbsoluteIndex(index)];
  }

  const T& operator[](size_t index) const {
    return data[getAbsoluteIndex(index)];
  }

  T& at(size_t index) {
    if (index >= size())
      throw std::out_of_range("Index out of range");
    return data[getAbsoluteIndex(index)];
  }

  const T& at(size_t index) const {
    if (index >= size())
      throw std::out_of_range("Index out of range");
    return data[getAbsoluteIndex(index)];
  }

  void push_back(const T& value) {
    data.push_back(value);
  }

  void pop_back() {
    if (empty())
      throw std::out_of_range("Deque is empty");
    data.pop_back();
  }

  void push_front(const T& value) {
    data.insert(data.begin() + front_idx, value);
    front_idx++;
  }

  void pop_front() {
    if (empty())
      throw std::out_of_range("Deque is empty");
    data.erase(data.begin() + front_idx);
    front_idx--;
  }

  iterator begin() {
    return iterator(this, 0);
  }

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
    size_t index = pos.index;
    data.insert(data.begin() + getAbsoluteIndex(index), value);
    front_idx++;
    return iterator(this, index);
  }

  iterator erase(iterator pos) {
    size_t index = pos.index;
    data.erase(data.begin() + getAbsoluteIndex(index));
    front_idx--;
    return iterator(this, index);
  }

 private:
  std::vector<T> data;
  size_t front_idx = 0;

  size_t getAbsoluteIndex(size_t relativeIndex) const {
    return (front_idx + relativeIndex) % data.size();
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

  Iterator() : deque(nullptr), index(0) {}

  Iterator(const Iterator& other) = default;

  Iterator& operator=(const Iterator& other) = default;

  reference operator*() const {
    return (*deque)[index];
  }

  pointer operator->() const {
    return &(*deque)[index];
  }

  Iterator& operator++() {
    ++index;
    return *this;
  }

  Iterator operator++(int) {
    Iterator old = *this;
    ++(*this);
    return old;
  }

  Iterator& operator--() {
    --index;
    return *this;
  }

  Iterator operator--(int) {
    Iterator old = *this;
    --(*this);
    return old;
  }

  Iterator& operator+=(ptrdiff_t n) {
    index += n;
    return *this;
  }

  Iterator operator+(ptrdiff_t n) const {
    Iterator temp = *this;
    temp += n;
    return temp;
  }

  friend Iterator operator+(ptrdiff_t n, const Iterator& it) {
    return it + n;
  }

  Iterator& operator-=(ptrdiff_t n) {
    index -= n;
    return *this;
  }

  Iterator operator-(ptrdiff_t n) const {
    Iterator temp = *this;
    temp -= n;
    return temp;
  }

  ptrdiff_t operator-(const Iterator& other) const {
    return index - other.index;
  }

  bool operator==(const Iterator& other) const {
    return deque == other.deque && index == other.index;
  }

  bool operator!=(const Iterator& other) const {
    return !(*this == other);
  }

  bool operator<(const Iterator& other) const {
    return index < other.index;
  }

  bool operator>(const Iterator& other) const {
    return index > other.index;
  }

  bool operator<=(const Iterator& other) const {
    return index <= other.index;
  }

  bool operator>=(const Iterator& other) const {
    return index >= other.index;
  }

 private:
  Iterator(Deque<T>* d, size_t i) : deque(d), index(i) {}

  Deque<T>* deque;
  size_t index;
};
