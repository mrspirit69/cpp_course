#include "string.hpp"
String::String() : size_(0), str_(nullptr), capacity_(0) {}
String::String(std::size_t size, char character)
    : size_(size), capacity_(size) {
  str_ = new char[size_];
  for (size_t i = 0; i < size_; i++) {
    str_[i] = character;
  }
}
String::String(const char* c_string)
    : size_(strlen(c_string)), capacity_(strlen(c_string)) {
  str_ = new char[strlen(c_string)];
  for (size_t i = 0; i < strlen(c_string); ++i) {
    str_[i] = c_string[i];
  }
}
String::String(const String& other)
    : size_(other.size_), capacity_(other.capacity_) {
  str_ = new char[strlen(other.str_)];
  for (size_t i = 0; i < strlen(other.str_); ++i) {
    str_[i] = other.str_[i];
  }
}
String& String::operator=(const String& other) {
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
String::~String() { delete[] str_; }
void String::Clear() { size_ = 0; }
void String::PushBack(char character) {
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
void String::PopBack() {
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
void String::Resize(size_t new_size) {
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
void String::Resize(const size_t& new_size, const char& character) {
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
void String::Reserve(const size_t& new_cap) {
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
void String::ShrinkToFit() {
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
void String::Swap(String& other) {

}
char& String::operator[](size_t index) { return str_[index]; }
char& String::operator[](size_t index) const { return str_[index]; }
char& String::Front() { return str_[0]; }
char& String::Front() const { return str_[0]; }
char& String::Back() { return str_[size_]; }
char& String::Back() const { return str_[size_]; }
bool String::Empty() const { return (size_ == 0); }
size_t String::Size() const { return size_; }
size_t String::Capacity() const { return capacity_; }
char* String::Data() { return str_; }
bool String::operator<(const String& other) {
  if (size_ < other.size_) {
    return true;
  }
  if (size_ > other.size_) {
    return false;
  }
  for (size_t i = 0; i < size_; ++i) {
    if (int(str_[i]) < int(other.str_[i])) {
      return true;
    }
    if (int(str_[i]) > int(other.str_[i])) {
      return false;
    }
  }
  return false;
}
bool String::operator==(const String& other) {
  return strcmp(str_, other.str_) == 0;
}
bool String::operator>(const String& other) {
  return !((this->operator==(other)) or (this->operator<(other)));
}
bool String::operator>=(const String& other) {
  return ((this->operator==(other)) or (this->operator>(other)));
}
bool String::operator<=(const String& other) {
  return ((this->operator==(other)) or (this->operator<(other)));
}
bool String::operator!=(const String& other) {
  return !(this->operator==(other));
}
String String::operator+(const String& other) {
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
String& String::operator+=(const String& other) {
  *this = *this + other;
  size_ += other.size_;
  capacity_ += other.capacity_;
  return *this;
}
String String::operator*(size_t n) {
  char* tmp = new char[capacity_ * n];
  capacity_ *= n;
  size_ *= n;
  String other = *this;
  for (size_t i = 0; i < n; ++i) {
    strcat(str_, other.str_);
  }
  return *this;
}
std::vector<String> Split(const String& delim = " ") {
  String tmp;
  for (int i = 0; i < str_.Size(); ++i) {
    int count = 0;
    for (int j = 0; j < delim.Size(); ++j) {
      if ((str_[i + j] == delim[j]) && (i + j < str_.Size()) {
        count++;
      }
    }
    if (count != delim.Size()) {
      tmp[i] = str[i];
    } else {
      Split.push_back(tmp);
      tmp.Clear();
    }
  }
}
std::vector<String> String::Split(const String& delim) {
  std::vector<String> answer;
  char* s = str_;
  char* str_ = strstr(s, delim.Data());
  char* tmp = new char[Size()];
  while (str_ != nullptr) {
    strncpy(tmp, s, str - s);
    tmp[str - s] = '\0';
    ans.push_back(String(tmp));
    s = str + delim.Size();
    str_ = strstr(s, delim.Data());
  }
  ans.push_back(String(s));
  delete[] tmp;
  return answer;
}

String String::Join(const std::vector<String>& strings) const {
  if (strings.empty()) {
    return String();
  }
  String str_ = strings[0];
  for (size_t j = 1; j < strings.size(); ++j) {
    str_ += (*this + strings[j]);
  }
  return str_;
}

void operator<<(std::ostream& str_cout, String& instance) {
  str_cout << instance.str_;
}
void operator>>(std::istream& str_cin, String& instance) {
  str_cin >> instance.str_;
}
