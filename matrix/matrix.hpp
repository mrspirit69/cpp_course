#pragma once

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

template <size_t N, size_t M, typename T = int64_t>
class Matrix {
 public:
  Matrix() : rows_(N), cols_(M) {
    mat.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat[i].resize(M);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat[i][j] = T();
      }
    }
  }
  Matrix(const std::vector<std::vector<T> > kVMat) {
    mat.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat[i].resize(M);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat[i][j] = v_mat[i][j];
      }
    }
  }
  Matrix(T elem) {
    mat.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat[i].resize(M);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat[i][j] = elem;
      }
    }
  }
  Matrix<N, M, T> operator*(const T kElem) {
    Matrix<N, M, T> new_mtx;
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        new_mtx(i, j) = mat[i][j] * kElem;
      }
    }
    return new_mtx;
  }
  Matrix<N, M, T> operator+=(const Matrix<N, M, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat[i][j] += rhs.mat[i][j];
      }
    }
    return *this;
  }
  Matrix<N, M, T> operator-(const Matrix<N, M, T>& rhs) {
    Matrix dif(*this);
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        dif[i][j] -= rhs[i][j];
      }
    }
    return dif;
  }
  Matrix<N, M, T> operator-=(const Matrix<N, M, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat[i][j] -= rhs.mat[i][j];
      }
    }
    return *this;
  }
  Matrix<N, M, T> operator+(const Matrix<N, M, T>& rhs) {
    Matrix sum(*this);
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        sum[i][j] += rhs[i][j];
      }
    }
    return sum;
  }
  Matrix<N, M, T> operator==(const Matrix<N, M, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        if (mat[i][j] != rhs[i][j]) {
          return false;
        }
      }
    }
    return true;
  }
  T& operator()(const unsigned& row, const unsigned& col) {
    return mat[row][col];
  }
  const T& operator()(const unsigned& row, const unsigned& col) const {
    return mat[row][col];
  }
  T& operator[](const unsigned int kIndex) { return mat[kIndex]; }
  const T& operator[](const unsigned int kIndex) const { return mat[kIndex]; }
  Matrix<N, M, T> Transposed() {
    Matrix mtx;
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mtx[i][j] = mat[j][i];
      }
    }
    return mtx;
  }
 private:
  std::vector<std::vector<T>> mat;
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
    rows_ = N;
    cols_ = N;
    mat.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat[i].resize(N);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mat[i][j] = T();
      }
    }
  }
  Matrix(const std::vector<std::vector<T>>& v_mat) {
    mat.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat[i].resize(N);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mat[i][j] = v_mat[i][j];
      }
    }
  }
  Matrix(T elem) {
    mat.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat[i].resize(N);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mat[i][j] = elem;
      }
    }
  }
  Matrix<N, N, T> operator*(const T kElem) {
    Matrix new_mtx(0);
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        new_mtx[i][j] = mat[i][j] * kElem;
      }
    }
    return new_mtx;
  }
  Matrix<N, N, T> operator+=(const Matrix<N, N, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mat[i][j] += rhs.mat[i][j];
      }
    }
    return *this;
  }
  Matrix<N, N, T> operator-(const Matrix<N, N, T>& rhs) {
    Matrix dif(*this);
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        dif[i][j] -= rhs[i][j];
      }
    }
    return dif;
  }
  Matrix<N, N, T> operator-=(const Matrix<N, N, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mat[i][j] -= rhs.mat[i][j];
      }
    }
    return *this;
  }
  Matrix<N, N, T> operator+(const Matrix<N, N, T>& rhs) {
    Matrix sum(*this);
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        sum[i][j] += rhs[i][j];
      }
    }
    return sum;
  }
  Matrix<N, N, T> operator==(const Matrix<N, N, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        if (mat[i][j] != rhs[i][j]) {
          return false;
        }
      }
    }
    return true;
  }
  T& operator()(const unsigned& row, const unsigned& col) {
    return mat[row][col];
  }
  const T& operator()(const unsigned& row, const unsigned& col) const {
    return mat[row][col];
  }
  T& operator[](const unsigned int kIndex) { return mat[kIndex]; }
  const T& operator[](const unsigned int kIndex) const { return mat[kIndex]; }
  Matrix<N, N, T> Transposed() {
    Matrix mtx;
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < N; ++j) {
        mtx[i][j] = mat[j][i];
      }
    }
    return mtx;
  }
  std::vector<std::vector<T>> mat;
  size_t rows_;
  size_t cols_;
  T Trace() {
    T sum = 0;
    for (size_t i = 0; i < N; ++i) {
      sum += mat[i][i];
    }
  }
};
