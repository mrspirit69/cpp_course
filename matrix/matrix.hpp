#pragma once

#include <algorithm>
#include <vector>

template<size_t N, size_t M, typename T = int64_t>
class Matrix {
 public:
  Matrix() : rows(N), cols(M) {
    mat.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat[l].resize(M);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat[i][j] = T();
      }
    }
  }
  Matrix(const std::vector<std::vector<T>>& v_mat) {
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
  Matrix(const T elem) {
    mat.resize(N);
    for (size_t i = 0; i < N; ++i) {
      mat[l].resize(M);
    }
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat[i][j] = elem;
      }
    }
  }
  Matrix operator+=(const Matrix<N, M, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat[i][j] += rhs.mat[i][j];
      }
    }
    return *this;
  }
  Matrix operator-=(const Matrix<N, M, T>& rhs) {
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mat[i][j] -= rhs.mat[i][j];
      }
    }
    return *this;
  }
  T& operator()(const unsigned& row, const unsigned& col) {
    return mat[row][col];
  }
  const T& operator()(const unsigned& row, const unsigned& col) const {
    return mat[row][col];
  }
  Matrix Transposed() {
    Matrix mtx;
    for (size_t i = 0; i < N; ++i) {
      for (size_t j = 0; j < M; ++j) {
        mtx[i][j] = mat[j][i];
      }
    }
    return mtx;
  }
  Matrix Trace() {
    if (N == M) {
      T sum = 0;
      for (size_t i = 0; i < N; ++i) {
        sum += mat[i][i];
      }
      return sum;
    }
  }
  std::vector<std::vector<T> > mat;
  size_t rows;
  size_t cols;
};
template<size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator==(const Matrix)
template<size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator+(const Matrix<N, M, T>& lhs, const Matrix<N, M, T>& rhs) {
  Matrix sum(lhs);
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      sum[i][j] += rhs[i][j];
    }
  }
  return sum;
}
template<size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator-(const Matrix<N, M, T>& lhs, const Matrix<N, M, T>& rhs) {
  Matrix dif(lhs);
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      dif[i][j] += rhs[i][j];
    }
  }
  return dif;
}
template<size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator*(const Matrix<N, K, T>& lhs, const Matrix<K, M, T>& rhs) {
  Matrix mul;
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      for (size_t l = 0; l < K; ++l) {
        mul[i][j] += lhs[i][l] * rhs[l][j];
      }
    }
  }
  return mul;
}
template<size_t N, size_t M, typename T = int64_t>
Matrix<N, M, T> operator*(const Matrix<N, M, T> mtx, const T elem) {
  Matrix new_mtx;
  for (size_t i = 0; i < N; ++i) {
    for (size_t j = 0; j < M; ++j) {
      new_mtx[i][j] = mtx[i][j] * elem;
    }
  }
  return new_mtx;
}