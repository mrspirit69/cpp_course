#include "string.hpp"

String::String() : size_(0), capacity_(0) {
  str_ = new char[1];
  str_[0] = '\0';
}
String::String(std::size_t size, char character)
    : size_(size), capacity_(size) {
  str_ = new char[size_];
  for (size_t i = 0; i < size_; i++) {
    str_[i] = character;
  }
}
String::String(const char* c_string) {
  size_ = strlen(c_string);
  capacity_ = size_;
  str_ = new char[size_];
  for (size_t i = 0; i < size_; ++i) {
    str_[i] = c_string[i];
  }
}

String::String(const String& other) {
  str_ = new char[other.Capacity() + 1];
  for (size_t i = 0; i < other.Size(); ++i) {
    str_[i] = other.str_[i];
  }
  capacity_ = other.Capacity();
  size_ = other.Size();
}

String& String::operator=(const String& other) {
  if (this == &other) {
    return *this;
  }
  delete[] str_;
  size_ = other.Size();
  capacity_ = other.Capacity();
  str_ = new char[other.Capacity() + 1];
  for (size_t i = 0; i < other.Size(); ++i) {
    str_[i] = other.str_[i];
  }
  str_[size_] = '\0';
  return *this;
}
String::~String() { delete[] str_; }
void String::Clear() { size_ = 0; }
void String::PushBack(char character) {
  if (capacity_ == size_) {
    Reserve(capacity_ * 2 + 1);
  }
  str_[size_] = character;
  ++size_;
  str_[size_] = '\0';
}
void String::PopBack() {
  if (size_ != 0) {
    char* tmp = new char[capacity_ + 1];
    for (size_t i = 0; i < size_ - 1; ++i) {
      tmp[i] = str_[i];
    }
    delete[] str_;
    str_ = new char[capacity_ + 1];
    for (size_t j = 0; j < size_ - 1; ++j) {
      str_[j] = tmp[j];
    }
    size_ -= 1;
    delete[] tmp;
  }
}
void String::Resize(size_t new_size) {
  if (capacity_ < new_size) {
    capacity_ = new_size;
    char* tmp = new char[new_size + 1];
    for (size_t i = 0; i < size_; ++i) {
      tmp[i] = str_[i];
    }
    delete[] str_;
    str_ = new char[new_size + 1];
    for (size_t j = 0; j < size_; ++j) {
      str_[j] = tmp[j];
    }
    delete[] tmp;
  }
  size_ = new_size;
}

void String::Resize(size_t new_size, char character) {
  if (capacity_ < new_size) {
    char* tmp = new char[new_size];
    for (size_t i = 0; i < new_size; ++i) {
      if (i < size_) {
        tmp[i] = str_[i];
      } else {
        tmp[i] = character;
      }
    }
    delete[] str_;
    str_ = new char[new_size];
    size_ = new_size;
    for (size_t j = 0; j < size_; ++j) {
      str_[j] = tmp[j];
    }
    delete[] tmp;
    capacity_ = new_size;
  } else {
    size_ = new_size;
  }
}
void String::Reserve(size_t new_cap) {
  if (capacity_ < new_cap) {
    char* tmp = new char[new_cap + 1];
    if (str_ != nullptr) {
      memcpy(tmp, str_, size_);
    }
    tmp[size_] = '\0';
    delete[] str_;
    str_ = tmp;
    capacity_ = new_cap;
  }
}
void String::ShrinkToFit() {
  if (capacity_ > size_) {
    char* tmp = new char[size_];
    for (size_t i = 0; i < size_; ++i) {
      tmp[i] = str_[i];
    }
    delete[] str_;
    str_ = new char[size_];
    for (size_t j = 0; j < size_; ++j) {
      str_[j] = tmp[j];
    }
    capacity_ = size_;
    delete[] tmp;
  }
}
void String::Swap(String& other) {
  String tmp;
  tmp = other;
  other = *this;
  *this = tmp;
}
char& String::operator[](size_t index) { return str_[index]; }
const char& String::operator[](size_t index) const { return str_[index]; }
char& String::Front() { return str_[0]; }
const char& String::Front() const { return str_[0]; }
char& String::Back() { return str_[size_ - 1]; }
const char& String::Back() const { return str_[size_ - 1]; }
bool String::Empty() const { return (size_ == 0); }
size_t String::Size() const { return size_; }
size_t String::Capacity() const { return capacity_; }
const char* String::Data() const { return str_; }
bool String::operator<(const String& other) const {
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
bool String::operator==(const String& other) const {
  return !((this->operator>(other)) || (this->operator<(other)));
}
bool String::operator>(const String& other) const {
  if (size_ > other.size_) {
    return true;
  }
  if (size_ < other.size_) {
    return false;
  }
  for (size_t i = 0; i < size_; ++i) {
    if (int(str_[i]) > int(other.str_[i])) {
      return true;
    }
    if (int(str_[i]) < int(other.str_[i])) {
      return false;
    }
  }
  return false;
}
bool String::operator>=(const String& other) const {
  return ((this->operator==(other)) || (this->operator>(other)));
}
bool String::operator<=(const String& other) const {
  return ((this->operator==(other)) || (this->operator<(other)));
}
bool String::operator!=(const String& other) const {
  return !(this->operator==(other));
}
String operator+(const String& first, const String& second) {
  String sum = first;
  sum.Reserve(sum.Capacity() + second.Size());
  sum.str_[first.size_] = '\0';
  sum.Resize(sum.Size() + second.Size());
  for (size_t j = first.Size(); j < sum.Size(); ++j) {
    sum[j] = second[j - first.Size()];
  }
  return sum;

}
String& String::operator+=(const String& other) {
  *this = *this + other;
  return *this;
}
String String::operator*=(int n) {
  String tmp = String();
  for (int i = 0; i < n; ++i) {
    tmp = tmp + str_;
  }
  return tmp;
}

String String::operator*(int n) const {
  String tmp = String();
  for (int i = 0; i < n; ++i) {
    tmp = *this + tmp;
  }
  return tmp;
}

std::vector<String> String::Split(const String& delim) {
  std::vector<String> ans;
  char* stroka = str_;
  char* str = strstr(stroka, delim.Data());
  char* tmp = new char[Size()];
  while (str != nullptr) {
    strncpy(tmp, stroka, str - stroka);
    tmp[str - stroka] = '\0';
    ans.push_back(String(tmp));
    stroka = str + delim.Size();
    str = strstr(stroka, delim.Data());
  }
  ans.push_back(String(stroka));
  delete[] tmp;
  return ans;
}

String String::Join(const std::vector<String>& strings) const {
  if (strings.empty()) {
    return String();
  }
  String str = strings[0];
  for (size_t i = 1; i < strings.size(); ++i) {
    str += (*this + strings[i]);
  }
  return str;
}

std::istream& operator>>(std::istream& input, String& instance) {
  char symbol;
  while (input >> symbol) {
    if (symbol != ' ') {
      instance.PushBack(symbol);
    }
  }
  return input;
}

std::ostream& operator<<(std::ostream& output, const String& instance) {
  for (size_t j = 0; j < instance.Size(); ++j) {
    output << instance[j];
  }
  return output;
}

int main() {
  String s;
  const size_t num_iterations = 1 << 10;
  for (size_t i = 0; i < num_iterations; ++i) {
    String to_add = "a";
    s = s + to_add;
  }
  std::cout << s;
}