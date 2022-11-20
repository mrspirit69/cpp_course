#include <iomanip>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

class BigInt {
  static const long long kBase = 1000000000000000000;

  static const int kMagicNumb = 9;

  std::vector<long long> digits_;

  bool is_negative_;

  void RemoveLeadingZeroes();
  void ShiftRight();
  void Read(const std::string&);

 public:
  class DivideByZero : public std::exception {};

  BigInt();
  BigInt(std::string);
  BigInt(signed char);
  BigInt(unsigned char);
  BigInt(signed short);
  BigInt(unsigned short);
  BigInt(signed int);
  BigInt(unsigned int);
  BigInt(signed long);
  BigInt(unsigned long);
  BigInt(signed long long);
  BigInt(unsigned long long);

  friend std::ostream& operator<<(std::ostream&, const BigInt&);
  friend std::istream& operator>>(std::istream&, const BigInt&);
  operator std::string() const;
  BigInt operator+() const;
  BigInt operator-() const;
  BigInt operator++();
  BigInt operator++(int);
  BigInt operator--();
  BigInt operator--(int);
  friend bool operator==(const BigInt&, const BigInt&);
  friend bool operator<(const BigInt&, const BigInt&);
  friend bool operator!=(const BigInt&, const BigInt&);
  friend bool operator<=(const BigInt&, const BigInt&);
  friend bool operator>(const BigInt&, const BigInt&);
  friend bool operator>=(const BigInt&, const BigInt&);
  friend BigInt operator+(BigInt, const BigInt&);
  BigInt& operator+=(const BigInt&);
  friend BigInt operator-(BigInt, const BigInt&);
  BigInt& operator-=(const BigInt&);
  friend BigInt operator*(const BigInt&, const BigInt&);
  BigInt& operator*=(const BigInt&);
  friend BigInt operator/(const BigInt&, const BigInt&);
  BigInt& operator/=(const BigInt&);
  friend BigInt operator%(const BigInt&, const BigInt&);
  BigInt& operator%=(const BigInt&);
};
