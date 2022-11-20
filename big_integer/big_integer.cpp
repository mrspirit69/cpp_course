#include "big_integer.hpp"

BigInt::BigInt() { this->is_negative_ = false; }

BigInt::BigInt(std::string str) {
  if (str.length() == 0) {
    this->is_negative_ = false;
  } else {
    if (str[0] == '-') {
      str = str.substr(1);
      this->is_negative_ = true;
    } else {
      this->is_negative_ = false;
    }

    for (long long i = str.length(); i > 0; i -= kMagicNumb) {
      if (i < kMagicNumb) {
        this->digits_.push_back(atoi(str.substr(0, i).c_str()));
      } else {
        this->digits_.push_back(
            atoi(str.substr(i - kMagicNumb, kMagicNumb).c_str()));
      }
    }

    this->RemoveLeadingZeroes();
  }
}

void BigInt::RemoveLeadingZeroes() {
  while (this->digits_.size() > 1 && this->digits_.back() == 0) {
    this->digits_.pop_back();
  }
  if (this->digits_.size() == 1 && this->digits_[0] == 0) {
    this->is_negative_ = false;
  }
}

bool operator==(const BigInt& left, const BigInt& right) {
  if (left.is_negative_ != right.is_negative_) {
    return false;
  }
  if (left.digits_.empty()) {
    return (right.digits_.empty() ||
            (right.digits_.size() == 1 && right.digits_[0] == 0));
  }

  if (right.digits_.empty()) {
    return left.digits_.size() == 1 && left.digits_[0] == 0;
  }

  if (left.digits_.size() != right.digits_.size()) {
    return false;
  }
  for (size_t i = 0; i < left.digits_.size(); ++i) {
    if (left.digits_[i] != right.digits_[i]) {
      return false;
    }
  }
  return true;
}

BigInt BigInt::operator+() const { return BigInt(*this); }

BigInt BigInt::operator-() const {
  BigInt copy(*this);
  copy.is_negative_ = !copy.is_negative_;
  return copy;
}

bool operator<(const BigInt& left, const BigInt& right) {
  if (left == right) {
    return false;
  }
  if (left.is_negative_) {
    if (right.is_negative_) {
      return ((-right) < (-left));
    }
    return true;
  }
  if (right.is_negative_) {
    return false;
  }
  if (left.digits_.size() != right.digits_.size()) {
    return left.digits_.size() < right.digits_.size();
  }
  for (long long i = left.digits_.size() - 1; i >= 0; --i) {
    if (left.digits_[i] != right.digits_[i]) {
      return left.digits_[i] < right.digits_[i];
    }
  }
  return false;
}

bool operator!=(const BigInt& left, const BigInt& right) {
  return !(left == right);
}

bool operator<=(const BigInt& left, const BigInt& right) {
  return (left < right || left == right);
}

bool operator>(const BigInt& left, const BigInt& right) {
  return !(left <= right);
}

bool operator>=(const BigInt& left, const BigInt& right) {
  return !(left < right);
}

BigInt operator+(BigInt left, const BigInt& right) {
  if (left.is_negative_) {
    if (right.is_negative_) {
      return -(-left + (-right));
    }
    return right - (-left);
  }
  if (right.is_negative_) {
    return left - (-right);
  }
  int carry = 0;
  for (size_t i = 0;
       i < std::max(left.digits_.size(), right.digits_.size()) || carry != 0;
       ++i) {
    if (i == left.digits_.size()) {
      left.digits_.push_back(0);
    }
    left.digits_[i] +=
        carry + (i < right.digits_.size() ? right.digits_[i] : 0);
    carry = static_cast<int>(left.digits_[i] >= BigInt::kBase);
    if (carry != 0) {
      left.digits_[i] -= BigInt::kBase;
    }
  }

  return left;
}

BigInt& BigInt::operator+=(const BigInt& value) {
  return *this = (*this + value);
}

BigInt BigInt::operator++() { return (*this += 1); }

BigInt::operator std::string() const {
  std::stringstream ss;
  ss << *this;
  return ss.str();
}

BigInt::BigInt(signed char c) {
  this->is_negative_ = c < 0;
  this->digits_.push_back(std::abs(c));
}

BigInt::BigInt(unsigned char c) {
  this->is_negative_ = false;
  this->digits_.push_back(c);
}

BigInt::BigInt(signed short s) {
  this->is_negative_ = s < 0;
  this->digits_.push_back(std::abs(s));
}

BigInt::BigInt(unsigned short s) {
  this->is_negative_ = false;
  this->digits_.push_back(s);
}

BigInt::BigInt(signed int i) {
  this->is_negative_ = i < 0;
  this->digits_.push_back(std::abs(i) % BigInt::kBase);
  i /= BigInt::kBase;
  if (i != 0) {
    this->digits_.push_back(std::abs(i));
  }
}

BigInt::BigInt(unsigned int i) {
  this->digits_.push_back(i % BigInt::kBase);
  i /= BigInt::kBase;
  if (i != 0) {
    this->digits_.push_back(i);
  }
}

BigInt::BigInt(signed long l) {
  this->is_negative_ = l < 0;
  this->digits_.push_back(std::abs(l) % BigInt::kBase);
  l /= BigInt::kBase;
  if (l != 0) {
    this->digits_.push_back(std::abs(l));
  }
}

BigInt::BigInt(unsigned long l) {
  this->digits_.push_back(l % BigInt::kBase);
  l /= BigInt::kBase;
  if (l != 0) {
    this->digits_.push_back(l);
  }
}

BigInt::BigInt(signed long long l) {
  if (l < 0) {
    this->is_negative_ = true;
    l = -l;
  } else {
    this->is_negative_ = false;
  }
  do {
    this->digits_.push_back(l % BigInt::kBase);
    l /= BigInt::kBase;
  } while (l != 0);
}

BigInt::BigInt(unsigned long long l) {
  this->is_negative_ = false;
  do {
    this->digits_.push_back(l % BigInt::kBase);
    l /= BigInt::kBase;
  } while (l != 0);
}

BigInt BigInt::operator++(int) {
  *this += 1;
  return *this - 1;
}

BigInt BigInt::operator--() { return *this -= 1; }

BigInt BigInt::operator--(int) {
  *this -= 1;
  return *this + 1;
}

BigInt operator-(BigInt left, const BigInt& right) {
  if (right.is_negative_) {
    return left + (-right);
  }
  if (left.is_negative_) {
    return -(-left + right);
  }
  if (left < right) {
    return -(right - left);
  }
  int carry = 0;
  for (size_t i = 0; i < right.digits_.size() || carry != 0; ++i) {
    left.digits_[i] -=
        carry + (i < right.digits_.size() ? right.digits_[i] : 0);
    carry = static_cast<int>(left.digits_[i] < 0);
    if (carry != 0) {
      left.digits_[i] += BigInt::kBase;
    }
  }

  left.RemoveLeadingZeroes();
  return left;
}

BigInt& BigInt::operator-=(const BigInt& value) {
  return *this = (*this - value);
}

BigInt operator*(const BigInt& left, const BigInt& right) {
  BigInt result;
  result.digits_.resize(left.digits_.size() + right.digits_.size());
  for (size_t i = 0; i < left.digits_.size(); ++i) {
    int carry = 0;
    for (size_t j = 0; j < right.digits_.size() || carry != 0; ++j) {
      long long cur = result.digits_[i + j] +
                      left.digits_[i] * 1LL *
                          (j < right.digits_.size() ? right.digits_[j] : 0) +
                      carry;
      result.digits_[i + j] = static_cast<int>(cur % BigInt::kBase);
      carry = static_cast<int>(cur / BigInt::kBase);
    }
  }

  result.is_negative_ = left.is_negative_ != right.is_negative_;
  result.RemoveLeadingZeroes();
  return result;
}

BigInt& BigInt::operator*=(const BigInt& value) {
  return *this = (*this * value);
}

void BigInt::ShiftRight() {
  if (this->digits_.empty()) {
    this->digits_.push_back(0);
    return;
  }
  this->digits_.push_back(this->digits_[this->digits_.size() - 1]);
  for (size_t i = this->digits_.size() - 2; i > 0; --i) {
    this->digits_[i] = this->digits_[i - 1];
  }
  this->digits_[0] = 0;
}

BigInt operator/(const BigInt& left, const BigInt& right) {
  BigInt b = right;
  b.is_negative_ = false;
  BigInt result;
  BigInt current;
  result.digits_.resize(left.digits_.size());
  for (long long i = static_cast<long long>(left.digits_.size()) - 1; i >= 0;
       --i) {
    current.ShiftRight();
    current.digits_[0] = left.digits_[i];
    current.RemoveLeadingZeroes();
    long long x = 0;
    long long l = 0;
    long long r = BigInt::kBase;
    while (l <= r) {
      long long m = (l + r) / 2;
      BigInt t = b * m;
      if (t <= current) {
        x = m;
        l = m + 1;
      } else {
        r = m - 1;
      }
    }
    result.digits_[i] = x;
    current = current - b * x;
  }
  result.is_negative_ = left.is_negative_ != right.is_negative_;
  result.RemoveLeadingZeroes();
  return result;
}

BigInt& BigInt::operator/=(const BigInt& value) {
  return *this = (*this / value);
}

BigInt operator%(const BigInt& left, const BigInt& right) {
  BigInt result = left - (left / right) * right;
  if (result.is_negative_) {
    result += right;
  }
  return result;
}

BigInt& BigInt::operator%=(const BigInt& value) {
  return *this = (*this % value);
}

std::ostream& operator<<(std::ostream& os, const BigInt& bi) {
  if (bi.digits_.empty()) {
    os << 0;
  } else {
    if (bi.is_negative_) {
      os << '-';
    }
    os << bi.digits_.back();
    char old_fill = os.fill('0');
    for (long long i = static_cast<long long>(bi.digits_.size()) - 2; i >= 0;
         --i) {
      os << std::setw(BigInt::kMagicNumb) << bi.digits_[i];
    }
    os.fill(old_fill);
  }

  return os;
}

std::istream& operator>>(std::istream& stream, BigInt& v) {
  std::string s;
  stream >> s;
  v.read(s);
  return stream;
}

void Read(const std::string& s) {
  sign = 1;
  a.clear();
  int pos = 0;
  while (pos < (int) s.size() && (s[pos] == '-' || s[pos] == '+')) {
    if (s[pos] == '-')
      sign = -sign;
    ++pos;
  }
  for (int i = s.size() - 1; i >= pos; i -= base_digits) {
    int x = 0;
    for (int j = max(pos, i - base_digits + 1); j <= i; j++)
      x = x * 10 + s[j] - '0';
    a.push_back(x);
  }
  trim();
}
