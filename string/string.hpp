#include <string.h>

#include <cstring>
#include <iostream>
#include <vector>

class String {
 public:
  String();

  String(std::size_t size, char character);

  String(const char* c_string);

  String(const String& other);

  String& operator=(const String& other);

  ~String();

  void Clear();

  void PushBack(char character);

  void PopBack();

  void Resize(size_t new_size);

  void Resize(size_t new_size, char character);

  void Reserve(size_t new_cap);

  void ShrinkToFit();

  void Swap(String& other);

  char& operator[](size_t index);

  const char& operator[](size_t index) const;

  char& Front();

  const char& Front() const;

  char& Back();

  const char& Back() const;

  bool Empty() const;

  size_t Size() const;

  size_t Capacity() const;

  const char* Data() const;

  char* Data();

  friend String operator+(const String& first, const String& second);

  String& operator+=(const String& other);

  String& operator*=(size_t n);

  friend String operator*(const String& stroka, size_t n);

  std::vector<String> Split(const String& delim = " ");

  String Join(const std::vector<String>& strings) const;

  friend std::ostream& operator<<(std::ostream& output, const String& instance);

  friend std::istream& operator>>(std::istream& input, String& instance);

 private:
  char* str_;
  size_t size_;
  size_t capacity_;
};

bool operator<(const String& str, const String& other);

bool operator==(const String& str, const String& other);

bool operator>(const String& str, const String& other);

bool operator>=(const String& str, const String& other);

bool operator<=(const String& str, const String& other);

bool operator!=(const String& str, const String& other);
