#include <iomanip>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

class BigInt {
  static const int kBase = 1000000000;

  static const int kMagicNumb = 9;

  std::vector<int> digits_;

  bool is_negative_;

  void RemoveLeadingZeroes();
  void ShiftRight();

 public:

  BigInt();
  BigInt(std::string);
  BigInt(signed long long);

  friend std::ostream& operator<<(std::ostream&, const BigInt&);
  friend std::istream& operator>>(std::istream&, BigInt&);
  operator std::string() const;
  const BigInt operator+() const;
  const BigInt operator-() const;
  const BigInt operator++();
  const BigInt operator++(int);
  const BigInt operator--();
  const BigInt operator--(int);
  friend bool operator==(const BigInt&, const BigInt&);
  friend bool operator<(const BigInt&, const BigInt&);
  friend bool operator!=(const BigInt&, const BigInt&);
  friend bool operator<=(const BigInt&, const BigInt&);
  friend bool operator>(const BigInt&, const BigInt&);
  friend bool operator>=(const BigInt&, const BigInt&);
  friend const BigInt operator+(BigInt, const BigInt&);
  BigInt& operator+=(const BigInt&);
  friend const BigInt operator-(BigInt, const BigInt&);
  BigInt& operator-=(const BigInt&);
  friend const BigInt operator*(const BigInt&, const BigInt&);
  BigInt& operator*=(const BigInt&);
  friend const BigInt operator/(const BigInt&, const BigInt&);
  BigInt& operator/=(const BigInt&);
  friend const BigInt operator%(const BigInt&, const BigInt&);
  BigInt& operator%=(const BigInt&);
};
