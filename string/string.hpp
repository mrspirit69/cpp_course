#include<cstring>
#include<iostream>
#include<vector>

class String {
 private:
  char* str;
  size_t size;
  size_t capacity;

 public:
  String():size(0), str(nullptr), capacity(0) {}

  String(size_t size, char character): size(size), capacity(size) {
    str = new char[size];
    for(size_t i = 0; i < size; i++) {
      str[i] = character;
    }
  }

  explicit String(char* c_string):size(strlen(c_string)), capacity(strlen(c_string)) {
    str = new char[strlen(c_string)];
    for(int i = 0; i < strlen(c_string); ++i) {
      str[i] = c_string[i];
    }
  }

  String(const String& other):size(other.size), capacity(other.capacity) {
    str = new char[strlen(other.str)];
    for(int i = 0; i < strlen(other.str); ++i) {
      str[i] = other.str[i];
    }
  }

  String& operator=(const String& other) {
    if (this == &other) { return *this; };
    size = other.size;
    capacity = other.capacity;
    str = new char[strlen(other.str) + 1];
    for(int i = 0; i < strlen(other.str); ++i) {
      str[i] = other.str[i];
    }
    return *this;
  }

  ~String() { delete[] str; }

  void Clear() { size = 0; }

  void PushBack(char character) {
    if (capacity == size) {
      capacity *= 2;
    }
    char* tmp = new char[capacity];
    for (size_t i = 0; i < size; i++) {
      tmp[i] = str[i];
    }
    size += 1;
    tmp[size] = character;
    *this = String(tmp);
    delete[] tmp;
  }

  void PopBack() {
    if (size != 0) {
      char* tmp = new char[capacity];
      for (size_t i = 0; i < size - 1; i++) {
        tmp[i] = str[i];
      }
      size -= 1;
      *this = String(tmp);
      delete[] tmp;
    }
  }

  void Resize(size_t new_size) {
    if (capacity < new_size) {
      char* tmp = new char[new_size];
      for (size_t i = 0; i < size; i++) {
        tmp[i] = str[i];
      }
      *this = String(tmp);
      delete[] tmp;
    }
    else size = new_size;
  }

  void Resize(const size_t& new_size, const char& character) {
    if (capacity < new_size) {
      char *tmp = new char[new_size];
      for (size_t i = 0; i < new_size; i++) {
        if (i < size) {
          tmp[i] = str[i];
        }
        else {
          tmp[i] = character;
        }
      }
      *this = String(tmp);
      delete[] tmp;
    }
    else size = new_size;
  }

  void Reserve(const size_t& new_cap) {
    size_t old_size = size;
    if (capacity < new_cap) {
      capacity = new_cap;
      char* tmp = new char[capacity];
      for (size_t i = 0; i < size; i++) {
        if (i < size) {
          tmp[i] = str[i];
        }
      }
      *this = String(tmp);
      size = old_size;
      delete[] tmp;
    }
  }

  void ShrinkToFit() {
    if (capacity > size) {
      char* tmp = new char[size];
      for (int  i = 0; i < size; ++i) {
        tmp[i] = str[i];
      }
      capacity = size;
      *this = String(tmp);
      delete[] tmp;
    }
  }

  void Swap(char* other) {
    char* tmp = other;
    other = str;
    str = tmp;
    delete[] tmp;
  }

  char& operator[](size_t index) { return str[index]; }

  char& operator[](size_t index) const { return str[index]; }

  char& Front() { return str[0]; }

  char& Front() const { return str[0]; }

  char& Back() { return str[size]; }

  char& Back() const { return str[size]; }

  bool Empty() {
    if (size == 0)
      return true;
    else
      return false;
  }

  size_t Size() const { return size; }

  size_t Capacity() const { return capacity; }

  char* Data() { return str; }

  bool operator<(const String& other) {
    if (size < other.size) { return true; }
    else if (size > other.size) { return false; }
    else {
      for (size_t i = 0; i < size; i++) {
        if (int(str[i]) < int(other.str[i])) { return true; }
        else if (int(str[i]) > int(other.str[i])) { return false; }
      }
      return false;
    }
  }

  bool operator==(const String& other) {
    if (strcmp(str, other.str) == 0) { return true; }
    else { return false; }
  }

  bool operator>(const String& other) { return !((this->operator==(other)) or (this->operator<(other))); }

  bool operator>=(const String& other) { return ((this->operator==(other)) or (this->operator>(other))); }

  bool operator<=(const String& other) { return ((this->operator==(other)) or (this->operator<(other))); }

  bool operator!=(const String& other) { return !(this->operator==(other)); }

  String operator+(const String& other) {
    String sum(str.size + other.size, '');
    for(int i = 0; i < sum.size; ++i) {
      if (i < str.size) {
        sum[i] = str[i];
      }
      else {
        sum[i] = other[i];
      }
    }
    return sum;
  }

  String& operator+=(const String& other) {
    *this = *this + other;
    size += other.size;
    capacity += other.capacity;
    return *this;
  }

  String operator*(size_t n) {
    String tmp;
    for (size_t i = 0; i < n; i++) {
      tmp += str;
    }
    return tmp;
  }

  friend void operator<<(std::ostream& str_cout, String& instance) {
    str_cout << instance.str;
  }

  friend void operator>>(std::istream& str_cin, String& instance) {
    str_cin >> instance.str;
  }

};
