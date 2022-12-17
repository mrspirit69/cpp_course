#pragma once

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

template <size_t N, size_t M, typename T = int64_t>
class Matrix {
 public:
  Matrix() : rows_(N), cols_(M) {
    mat_.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat_[i].resize(M);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat_[i][j] = T();
      }
    }
  }
  Matrix(const std::vector<std::vector<T> > kVMat) {
    mat_.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat_[i].resize(M);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat_[i][j] = kVMat[i][j];
      }
    }
  }
  Matrix(T elem) {
    mat_.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat_[i].resize(M);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat_[i][j] = elem;
      }
    }
  }
  Matrix<N, M, T> operator*(const T kElem) {
    Matrix<N, M, T> new_mtx;
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        new_mtx(i, j) = mat_[i][j] * kElem;
      }
    }
    return new_mtx;
  }
  Matrix<N, M, T> operator+=(const Matrix<N, M, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat_[i][j] += rhs(i, j);
      }
    }
    return *this;
  }
  Matrix<N, M, T> operator-(const Matrix<N, M, T>& rhs) {
    Matrix dif(*this);
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        dif(i, j) -= rhs(i, j);
      }
    }
    return dif;
  }
  Matrix<N, M, T> operator-=(const Matrix<N, M, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat_[i][j] -= rhs(i, j);
      }
    }
    return *this;
  }
  Matrix<N, M, T> operator+(const Matrix<N, M, T>& rhs) {
    Matrix sum(*this);
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        sum(i, j) += rhs(i, j);
      }
    }
    return sum;
  }
  Matrix<N, M, T> operator==(const Matrix<N, M, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        if (mat_[i][j] != rhs(i, j)) {
          return false;
        }
      }
    }
    return true;
  }
  T& operator()(const unsigned& row, const unsigned& col) {
    return mat_[row][col];
  }
  const T& operator()(const unsigned& row, const unsigned& col) const {
    return mat_[row][col];
  }
  T& operator[](const unsigned int kIndex) { return mat_[kIndex]; }
  const T& operator[](const unsigned int kIndex) const { return mat_[kIndex]; }
  Matrix<N, M, T> Transposed() {
    Matrix mtx;
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mtx[i][j] = mat_[j][i];
      }
    }
    return mtx;
  }
 private:
  std::vector<std::vector<T>> mat_;
  size_t rows_;
  size_t cols_;
};
template <size_t N, size_t M, size_t K, typename T = int64_t>
Matrix<N, K, T> operator*(const Matrix<N, M, T> kLhs,
                          const Matrix<M, K, T>& rhs) {
  Matrix<N, K, T> mul;
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < K; ++j) {
      for (size_t iterator = 0; iterator < M; ++iterator) {
        mul[i][j] += kLhs[i][iterator] * rhs[iterator][j];
      }
    }
  }
  return mul;
}
template <size_t N, typename T>
class Matrix<N, N, T> {
 public:
  Matrix() {
    rows = N;
    cols = N;
    mat_.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat_[i].resize(N);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mat_[i][j] = T();
      }
    }
  }
  Matrix(const std::vector<std::vector<T>>& v_mat) {
    mat_.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat_[i].resize(N);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mat_[i][j] = v_mat[i][j];
      }
    }
  }
  Matrix(T elem) {
    mat_.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat_[i].resize(N);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mat_[i][j] = elem;
      }
    }
  }
  Matrix<N, N, T> operator*(const T kElem) {
    Matrix<N, N, T> new_mtx;
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        new_mtx(i, j) = mat_[i][j] * kElem;
      }
    }
    return new_mtx;
  }
  Matrix<N, N, T> operator+=(const Matrix<N, N, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mat_[i][j] += rhs(i, j);
      }
    }
    return *this;
  }
  Matrix<N, N, T> operator-(const Matrix<N, N, T>& rhs) {
    Matrix dif(*this);
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        dif(i, j) -= rhs(i, j);
      }
    }
    return dif;
  }
  Matrix<N, N, T> operator-=(const Matrix<N, N, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mat_[i][j] -= rhs(i, j);
      }
    }
    return *this;
  }
  Matrix<N, N, T> operator+(const Matrix<N, N, T>& rhs) {
    Matrix sum(*this);
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        sum(i, j) += rhs(i, j);
      }
    }
    return sum;
  }
  Matrix<N, N, T> operator==(const Matrix<N, N, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        if (mat_[i][j] != rhs(i, j)) {
          return false;
        }
      }
    }
    return true;
  }
  T& operator()(const unsigned& row, const unsigned& col) {
    return mat_[row][col];
  }
  const T& operator()(const unsigned& row, const unsigned& col) const {
    return mat_[row][col];
  }
  T& operator[](const unsigned int kIndex) { return mat_[kIndex]; }
  const T& operator[](const unsigned int kIndex) const { return mat_[kIndex]; }
  Matrix<N, N, T> Transposed() {
    Matrix mtx;
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mtx(i, j) = mat_[j][i];
      }
    }
    return mtx;
  }
  std::vector<std::vector<T>> mat_;
  size_t rows;
  size_t cols;
  T Trace() {
    T sum = 0;
    for (size_t i = 0; i < N; ++i) {
      sum += mat_[i][i];
    }
  }
};
