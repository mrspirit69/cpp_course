#include <iomanip>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

class BigInt {
 public:
  BigInt();
  BigInt(std::string);
  BigInt(int64_t);

  friend std::ostream& operator<<(std::ostream&, const BigInt&);
  friend std::istream& operator>>(std::istream&, BigInt&);
  BigInt& operator-();
  BigInt operator++();
  BigInt operator++(int64_t);
  BigInt operator--();
  BigInt operator--(int64_t);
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

  static const int kBase = 1000000000;

  static const int kMagicNine = 9;

  static const int kMagicTen = 10;

  std::vector<int> digits;

  bool is_negative = false;

  void RemoveLeadingZeroes();
  void ShiftRight();
};
