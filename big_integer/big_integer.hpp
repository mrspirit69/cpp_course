#include <vector>
#include <string>
#include <ostream>
#include <iomanip>
#include <sstream>

class BigInt {
  static const int kBase = 1000000000;

  static const int kMagicNumb = 9;

  std::vector<int> digits_;

  bool is_negative_;

  void RemoveLeadingZeroes();
  void ShiftRight();

 public:
  class DivideByZero: public std::exception {  };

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

  friend std::ostream& operator <<(std::ostream&, const BigInt&);
  operator std::string() const;
  const BigInt operator +() const;
  const BigInt operator -() const;
  const BigInt operator ++();
  const BigInt operator ++(int);
  const BigInt operator --();
  const BigInt operator --(int);
  friend bool operator ==(const BigInt&, const BigInt&);
  friend bool operator <(const BigInt&, const BigInt&);
  friend bool operator !=(const BigInt&, const BigInt&);
  friend bool operator <=(const BigInt&, const BigInt&);
  friend bool operator >(const BigInt&, const BigInt&);
  friend bool operator >=(const BigInt&, const BigInt&);
  friend const BigInt operator +(BigInt, const BigInt&);
  BigInt& operator +=(const BigInt&);
  friend const BigInt operator -(BigInt, const BigInt&);
  BigInt& operator -=(const BigInt&);
  friend const BigInt operator *(const BigInt&, const BigInt&);
  BigInt& operator *=(const BigInt&);
  friend const BigInt operator /(const BigInt&, const BigInt&);
  BigInt& operator /=(const BigInt&);
  friend const BigInt operator %(const BigInt&, const BigInt&);
  BigInt& operator %=(const BigInt&);

};
