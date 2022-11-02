#pragma once
#include <iostream>

int* LowerBound(int* first, int* last, int value) {
  int l = 0;
  int r = last - first;
  while (l < r) {
    int mid = (l + r) / 2;
    if (*(first + mid) >= value) {
      r = mid;
    }
    else {
      l = mid + 1;
    }
  }
  return first + r;
}