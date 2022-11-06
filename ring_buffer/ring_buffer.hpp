//#pragma once
#include <iostream>
#include <vector>
#include <cstddef>

class RingBuffer {
 private:
  size_t size_ring;
  size_t max_capacity_;
  int begin_;
  int end_;
  std::vector<int> buff_;
 public:
  explicit RingBuffer(size_t capacity) : size_ring(capacity), buff_(capacity, 0) {
    begin_ = 0;
    end_ = 0;
    max_capacity_ = capacity;
  }

  size_t Size() const { return size_ring; }

  bool Empty() const {
    if (size_ring == 0) {
      return true;
    }
    return false;
  }

  bool TryPush(int element) {
    if (size_ring == max_capacity_) {
      return false;
    }
    size_ring++;
    buff_[end_] = element;
    end_++;
    if (end_ == max_capacity_) {
      end_ = 0;
    }
    return true;
  }

  bool TryPop(int* element) {
    if (Empty()) {
      return false;
    }
    size_ring--;
    *element = buff_[begin_];
    begin_++;
    if (begin_ == max_capacity_) {
      begin_ = 0;
    }
    return true;
  }
};