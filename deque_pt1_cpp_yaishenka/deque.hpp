#include <stdexcept>
#include <vector>
#include <array>

template<typename T>
class Deque {
 private:
  std::vector<std::array<T, 4>> data;
  size_t frontIndex;
  size_t backIndex;
  size_t numElements;

 public:
  Deque() : frontIndex(0), backIndex(0), numElements(0) {}

  Deque(const Deque& other)
      : data(other.data),
        frontIndex(other.frontIndex),
        backIndex(other.backIndex),
        numElements(other.numElements) {}

  Deque(size_t count) : Deque(count, T()) {}

  Deque(size_t count, const T& value) : Deque() {
    for (size_t i = 0; i < count; ++i) {
      push_back(value);
    }
  }

  ~Deque() = default;

  Deque& operator=(const Deque& other) {
    if (this != &other) {
      data = other.data;
      frontIndex = other.frontIndex;
      backIndex = other.backIndex;
      numElements = other.numElements;
    }
    return *this;
  }

  size_t size() const {
    return numElements;
  }

  bool empty() const {
    return numElements == 0;
  }

  T& operator[](size_t index) {
    if (index >= numElements) {
      throw std::out_of_range("Index out of range");
    }
    size_t dataIndex = (frontIndex + index) / 4;
    size_t elementIndex = (frontIndex + index) % 4;
    return data[dataIndex][elementIndex];
  }

  const T& operator[](size_t index) const {
    return const_cast<Deque*>(this)->operator[](index);
  }

  T& at(size_t index) {
    if (index >= numElements) {
      throw std::out_of_range("Index out of range");
    }
    return operator[](index);
  }

  const T& at(size_t index) const {
    return const_cast<Deque*>(this)->at(index);
  }

  void push_back(const T& value) {
    if (backIndex == data.size() * 4) {
      data.emplace_back();
    }
    data[backIndex / 4][backIndex % 4] = value;
    ++backIndex;
    ++numElements;
  }

  void pop_back() {
    if (empty()) {
      throw std::out_of_range("Deque is empty");
    }
    --backIndex;
    --numElements;
  }

  void push_front(const T& value) {
    if (frontIndex == 0) {
      if (backIndex == data.size() * 4) {
        data.emplace_back();
      }
      for (size_t i = backIndex; i > 0; --i) {
        data[i / 4][i % 4] = data[(i - 1) / 4][(i - 1) % 4];
      }
      ++backIndex;
    } else {
      --frontIndex;
    }
    data[frontIndex / 4][frontIndex % 4] = value;
    ++numElements;
  }

  void pop_front() {
    if (empty()) {
      throw std::out_of_range("Deque is empty");
    }
    ++frontIndex;
    --numElements;
  }

  // Iterator implementation
  class iterator {
   private:
    Deque* deque;
    size_t index;

   public:
    using value_type = T;
    using pointer = T*;
    using reference = T&;
    using iterator_category = std::random_access_iterator_tag;

    iterator(Deque* deque, size_t index) : deque(deque), index(index) {}

    iterator& operator++() {
      ++index;
      return *this;
    }

    iterator operator++(int) {
      iterator prev(deque, index);
      ++index;
      return prev;
    }

    iterator& operator--() {
      --index;
      return *this;
    }

    iterator operator--(int) {
      iterator prev(deque, index);
      --index;
      return prev;
    }

    iterator& operator+=(size_t n) {
      index += n;
      return *this;
    }

    iterator operator+(size_t n) const {
      return iterator(deque, index + n);
    }

    iterator& operator-=(size_t n) {
      index -= n;
      return *this;
    }

    iterator operator-(size_t n) const {
      return iterator(deque, index - n);
    }

    bool operator==(const iterator& other) const {
      return index == other.index;
    }

    bool operator!=(const iterator& other) const {
      return !(*this == other);
    }

    bool operator<(const iterator& other) const {
      return index < other.index;
    }

    bool operator<=(const iterator& other) const {
      return index <= other.index;
    }

    bool operator>(const iterator& other) const {
      return index > other.index;
    }

    bool operator>=(const iterator& other) const {
      return index >= other.index;
    }

    T& operator*() const {
      return deque->operator[](index);
    }

    T* operator->() const {
      return &(operator*());
    }

    difference_type operator-(const iterator& other) const {
      return static_cast<difference_type>(index - other.index);
    }
  };

  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_iterator = iterator;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  iterator begin() {
    return iterator(this, 0);
  }

  iterator end() {
    return iterator(this, numElements);
  }

  const_iterator begin() const {
    return const_iterator(const_cast<Deque*>(this), 0);
  }

  const_iterator end() const {
    return const_iterator(const_cast<Deque*>(this), numElements);
  }

  const_iterator cbegin() const {
    return begin();
  }

  const_iterator cend() const {
    return end();
  }

  reverse_iterator rbegin() {
    return reverse_iterator(end());
  }

  reverse_iterator rend() {
    return reverse_iterator(begin());
  }

  const_reverse_iterator rbegin() const {
    return const_reverse_iterator(end());
  }

  const_reverse_iterator rend() const {
    return const_reverse_iterator(begin());
  }

  const_reverse_iterator crbegin() const {
    return rbegin();
  }

  const_reverse_iterator crend() const {
    return rend();
  }

  iterator insert(iterator pos, const T& value) {
    size_t index = pos - begin();
    push_back(value);
    for (size_t i = numElements - 1; i > index; --i) {
      std::swap(data[(frontIndex + i) / 4][(frontIndex + i) % 4],
                data[(frontIndex + i - 1) / 4][(frontIndex + i - 1) % 4]);
    }
    return iterator(this, index);
  }

  iterator erase(iterator pos) {
    size_t index = pos - begin();
    for (size_t i = index; i < numElements - 1; ++i) {
      std::swap(data[(frontIndex + i) / 4][(frontIndex + i) % 4],
                data[(frontIndex + i + 1) / 4][(frontIndex + i + 1) % 4]);
    }
    pop_back();
    return iterator(this, index);
  }
};
