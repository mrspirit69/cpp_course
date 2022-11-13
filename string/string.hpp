#include <cstring>
#include <iostream>
#include <vector>

class String {
 private:
  char* str_;
  size_t size_;
  size_t capacity_;

 public:
  String() : size_(0), str_(nullptr), capacity_(0) {}

  String(size_t size, char character) : size_(size), capacity_(size) {
    str_ = new char[size_];
    for (size_t i = 0; i < size_; i++) {
      str_[i] = character;
    }
  }

  explicit String(char* c_string)
      : size_(strlen(c_string)), capacity_(strlen(c_string)) {
    str_ = new char[strlen(c_string)];
    for (size_t i = 0; i < strlen(c_string); ++i) {
      str_[i] = c_string[i];
    }
  }

  String(const String& other) : size_(other.size_), capacity_(other.capacity_) {
    str_ = new char[strlen(other.str_)];
    for (size_t i = 0; i < strlen(other.str_); ++i) {
      str_[i] = other.str_[i];
    }
  }

  String& operator=(const String& other) {
    if (this == &other) {
      return *this;
    };
    size_ = other.size_;
    capacity_ = other.capacity_;
    str_ = new char[strlen(other.str_) + 1];
    for (size_t i = 0; i < strlen(other.str_); ++i) {
      str_[i] = other.str_[i];
    }
    return *this;
  }

  ~String() { delete[] str_; }

  void Clear() { size_ = 0; }

  void PushBack(char character) {
    if (capacity_ == size_) {
      capacity_ *= 2;
    }
    char* tmp = new char[capacity_];
    for (size_t i = 0; i < size_; i++) {
      tmp[i] = str_[i];
    }
    size_ += 1;
    tmp[size_] = character;
    *this = String(tmp);
    delete[] tmp;
  }

  void PopBack() {
    if (size_ != 0) {
      char* tmp = new char[capacity_];
      for (size_t i = 0; i < size_ - 1; i++) {
        tmp[i] = str_[i];
      }
      size_ -= 1;
      *this = String(tmp);
      delete[] tmp;
    }
  }

  void Resize(size_t new_size) {
    if (capacity_ < new_size) {
      char* tmp = new char[new_size];
      for (size_t i = 0; i < size_; i++) {
        tmp[i] = str_[i];
      }
      *this = String(tmp);
      delete[] tmp;
    } else {
      size_ = new_size;
    }
  }

  void Resize(const size_t& new_size, const char& character) {
    if (capacity_ < new_size) {
      char* tmp = new char[new_size];
      for (size_t i = 0; i < new_size; i++) {
        if (i < size_) {
          tmp[i] = str_[i];
        } else {
          tmp[i] = character;
        }
      }
      *this = String(tmp);
      delete[] tmp;
    } else {
      size_ = new_size;
    }
  }

  void Reserve(const size_t& new_cap) {
    size_t old_size = size_;
    if (capacity_ < new_cap) {
      capacity_ = new_cap;
      char* tmp = new char[capacity_];
      for (size_t i = 0; i < size_; i++) {
        if (i < size_) {
          tmp[i] = str_[i];
        }
      }
      *this = String(tmp);
      size_ = old_size;
      delete[] tmp;
    }
  }

  void ShrinkToFit() {
    if (capacity_ > size_) {
      char* tmp = new char[size_];
      for (size_t i = 0; i < size_; ++i) {
        tmp[i] = str_[i];
      }
      capacity_ = size_;
      *this = String(tmp);
      delete[] tmp;
    }
  }

  void Swap(char* other) {
    char* tmp = other;
    other = str_;
    str_ = tmp;
    delete[] tmp;
  }

  char& operator[](size_t index) { return str_[index]; }

  char& operator[](size_t index) const { return str_[index]; }

  char& Front() { return str_[0]; }

  char& Front() const { return str_[0]; }

  char& Back() { return str_[size_]; }

  char& Back() const { return str_[size_]; }

  bool Empty() const { return (size_ == 0); }

  size_t Size() const { return size_; }

  size_t Capacity() const { return capacity_; }

  char* Data() { return str_; }

  bool operator<(const String& other) {
    if (size_ < other.size_) {
      return true;
    }
    if (size_ > other.size_) {
      return false;
    }
    if (size_ == other.size_) {
      for (size_t i = 0; i < size_; i++) {
        if (int(str_[i]) < int(other.str_[i])) {
          return true;
        }
        if (int(str_[i]) > int(other.str_[i])) {
          return false;
        }
      }
      return false;
    }
  }

  bool operator==(const String& other) { return strcmp(str_, other.str_) == 0; }

  bool operator>(const String& other) {
    return !((this->operator==(other)) or (this->operator<(other)));
  }

  bool operator>=(const String& other) {
    return ((this->operator==(other)) or (this->operator>(other)));
  }

  bool operator<=(const String& other) {
    return ((this->operator==(other)) or (this->operator<(other)));
  }

  bool operator!=(const String& other) { return !(this->operator==(other)); }

  String operator+(const String& other) {
    String sum(size_ + other.size_, ' ');
    for (size_t i = 0; i < sum.size_; ++i) {
      if (i < size_) {
        sum[i] = str_[i];
      } else {
        sum[i] = other[i];
      }
    }
    return sum;
  }

  String& operator+=(const String& other) {
    *this = *this + other;
    size_ += other.size_;
    capacity_ += other.capacity_;
    return *this;
  }

  String operator*(size_t n) {
    char* tmp = new char[capacity_ * n];
    capacity_ *= n;
    size_ *= n;
    String other = *this;
    for (size_t i = 0; i < n; ++i) {
      strcat(str_, other.str_);
    }
    return *this;
  }

  friend void operator<<(std::ostream& str_cout, String& instance) {
    str_cout << instance.str_;
  }

  friend void operator>>(std::istream& str_cin, String& instance) {
    str_cin >> instance.str_;
  }
};
