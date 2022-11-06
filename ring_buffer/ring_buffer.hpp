//#pragma once
#include <iostream>
#include <vector>
#include <cstddef>

class RingBuffer {
 private:
  size_t size_ring;
  size_t max_capacity;
  int begin;
  int end;
  std::vector<int> buff;
 public:
  explicit RingBuffer(size_t capacity) : size_ring(capacity), buff(capacity, 0) {
    begin = 0;
    end = 0;
    max_capacity = capacity;
  }

  size_t Size() const { return size_ring; }

  bool Empty() const {
    if (size_ring == 0) {
      return true;
    }
    return false;
  }

  bool TryPush(int element) {
    if (size_ring == max_capacity) {
      return false;
    }
    size_ring++;
    buff[end] = element;
    end++;
    if (end == max_capacity) {
      end = 0;
    }
    return true;
  }

  bool TryPop(int* element) {
    if (Empty()) {
      return false;
    }
    size_ring--;
    *element = buff[begin];
    begin++;
    if (begin == max_capacity) {
      begin = 0;
    }
    return true;
  }
};