#pragma once
#include <cstddef>
#include <iostream>
#include <vector>

class RingBuffer {
 private:
  size_t size_ring_;
  size_t max_capacity_;
  int begin_;
  int end_;
  std::vector<int> buff_;

 public:
  explicit RingBuffer(size_t capacity)
      : size_ring_(capacity), buff_(capacity, 0) {
    begin_ = 0;
    end_ = 0;
    max_capacity_ = capacity;
  }

  size_t Size() const { return size_ring_; }

  bool Empty() const { return size_ring_ == 0; }

  bool TryPush(int element) {
    if (size_ring_ == max_capacity_) {
      return false;
    }
    size_ring_++;
    buff_[end_] = element;
    end_++;
    if (end_ == int(max_capacity_)) {
      end_ = 0;
    }
    return true;
  }

  bool TryPop(int* element) {
    if (Empty()) {
      return false;
    }
    size_ring_--;
    *element = buff_[begin_];
    begin_++;
    if (begin_ == int(max_capacity_)) {
      begin_ = 0;
    }
    return true;
  }
};