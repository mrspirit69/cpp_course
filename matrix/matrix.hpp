#pragma once

#include <algorithm>
#include <vector>

template<size_t N, size_t M, typename T = int64_t>
class Matrix {
 public:
  Matrix();
  Matrix(size_t, size_t);
  Martix(<T> elem) {

  }
  ~Matrix() {
    delete[]
  }
  Matrix<T> operator+(const Matrix<T>& rhs);
  Matrix<T>& operator+=(const Matrix<T>& rhs);
  Matrix<T> operator-(const Matrix<T>& rhs);
  Matrix<T>& operator-=(const Matrix<T>& rhs);
  Matrix<T> operator*(const Matrix<T>& rhs);
  Matrix<T>& operator*=(const Matrix<T>& rhs);
  Matrix<T> operator*(const T& rhs);
  std::vector<T> operator*(const std::vector<T>& rhs);
  T& operator()(const unsigned& row, const unsigned& col);
  const T& operator()(const unsigned& row, const unsigned& col) const;
  Matrix<T> Transposed();
  Matrx<T> Trace();
 private:
  std::vector<std::vector<T> > mat;
  unsigned rows;
  unsigned cols;
};