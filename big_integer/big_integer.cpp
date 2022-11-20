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

std::ostream &operator<<(std::ostream &os, const BigInt &bi) {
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
      os << std::setw(kMagicNumb) << bi.digits_[i];
    }
    os.fill(old_fill);
  }

  return os;
}

bool operator==(const BigInt &left, const BigInt &right) {
  if (left.is_negative_ != right.is_negative_)
    return false;
  if (left.digits_.empty()) {
    if (right.digits_.empty() ||
        (right.digits_.size() == 1 && right.digits_[0] == 0)) {
      return true;
    } else {
      return false;
    }
  }

  if (right.digits_.empty()) {
    if (left.digits_.size() == 1 && left.digits_[0] == 0) {
      return true;
    } else {
      return false;
    }
  }

  if (left.digits_.size() != right.digits_.size()) {
    return false;
  }
  for (size_t i = 0; i < left.digits_.size(); ++i)
    if (left.digits_[i] != right.digits_[i]) {
      return false;
    }

  return true;
}

const BigInt BigInt::operator+() const { return BigInt(*this); }

const BigInt BigInt::operator-() const {
  BigInt copy(*this);
  copy.is_negative_ = !copy.is_negative_;
  return copy;
}

bool operator<(const BigInt &left, const BigInt &right) {
  if (left == right) {
    return false;
  }
  if (left.is_negative_) {
    if (right.is_negative_) {
      return ((-right) < (-left));
    } else {
      return true;
    }
  } else if (right.is_negative_) {
    return false;
  } else {
    if (left.digits_.size() != right.digits_.size()) {
      return left.digits_.size() < right.digits_.size();
    } else {
      for (long long i = left.digits_.size() - 1; i >= 0; --i) {
        if (left.digits_[i] != right.digits_[i]) {
          return left.digits_[i] < right.digits_[i];
        }
      }

      return false;
    }
  }
}

bool operator!=(const BigInt &left, const BigInt &right) {
  return !(left == right);
}

bool operator<=(const BigInt &left, const BigInt &right) {
  return (left < right || left == right);
}

bool operator>(const BigInt &left, const BigInt &right) {
  return !(left <= right);
}

bool operator>=(const BigInt &left, const BigInt &right) {
  return !(left < right);
}

const BigInt operator+(BigInt left, const BigInt &right) {
  if (left.is_negative_) {
    if (right.is_negative_) {
      return -(-left + (-right));
    } else {
      return right - (-left);
    }
  } else if (right.is_negative_) {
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
    carry = left.digits_[i] >= BigInt::kBase;
    if (carry != 0) {
      left.digits_[i] -= BigInt::kBase;
    }
  }

  return left;
}

BigInt &BigInt::operator+=(const BigInt &value) {
  return *this = (*this + value);
}

const BigInt BigInt::operator++() { return (*this += 1); }

BigInt::operator std::string() const {
  std::stringstream ss;
  ss << *this;
  return ss.str();
}

BigInt::BigInt(signed char c) {
  if (c < 0) {
    this->is_negative_ = true;
  } else {
    this->is_negative_ = false;
  }
  this->digits_.push_back(std::abs(c));
}

BigInt::BigInt(unsigned char c) {
  this->is_negative_ = false;
  this->digits_.push_back(c);
}

BigInt::BigInt(signed short s) {
  if (s < 0) {
    this->is_negative_ = true;
  } else {
    this->is_negative_ = false;
  }
  this->digits_.push_back(std::abs(s));
}

BigInt::BigInt(unsigned short s) {
  this->is_negative_ = false;
  this->digits_.push_back(s);
}

BigInt::BigInt(signed int i) {
  if (i < 0) {
    this->is_negative_ = true;
  } else {
    this->is_negative_ = false;
  }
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
  if (l < 0) {
    this->is_negative_ = true;
  } else {
    this->is_negative_ = false;
  }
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

const BigInt BigInt::operator++(int) {
  *this += 1;
  return *this - 1;
}

const BigInt BigInt::operator--() { return *this -= 1; }

const BigInt BigInt::operator--(int) {
  *this -= 1;
  return *this + 1;
}

const BigInt operator-(BigInt left, const BigInt &right) {
  if (right.is_negative_) {
    return left + (-right);
  } else if (left.is_negative_) {
    return -(-left + right);
  } else if (left < right) {
    return -(right - left);
  }
  int carry = 0;
  for (size_t i = 0; i < right.digits_.size() || carry != 0; ++i) {
    left.digits_[i] -=
        carry + (i < right.digits_.size() ? right.digits_[i] : 0);
    carry = left.digits_[i] < 0;
    if (carry != 0) {
      left.digits_[i] += BigInt::kBase;
    }
  }

  left.RemoveLeadingZeroes();
  return left;
}

BigInt &BigInt::operator-=(const BigInt &value) {
  return *this = (*this - value);
}

const BigInt operator*(const BigInt &left, const BigInt &right) {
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

BigInt &BigInt::operator*=(const BigInt &value) {
  return *this = (*this * value);
}

void BigInt::ShiftRight() {
  if (this->digits_.size() == 0) {
    this->digits_.push_back(0);
    return;
  }
  this->digits_.push_back(this->digits_[this->digits_.size() - 1]);
  for (size_t i = this->digits_.size() - 2; i > 0; --i) {
    this->digits_[i] = this->digits_[i - 1];
  }
  this->digits_[0] = 0;
}

const BigInt operator/(const BigInt &left, const BigInt &right) {
  if (right == 0) {
    throw BigInt::DivideByZero();
  }
  BigInt b = right;
  b.is_negative_ = false;
  BigInt result, current;
  result.digits_.resize(left.digits_.size());
  for (long long i = static_cast<long long>(left.digits_.size()) - 1; i >= 0;
       --i) {
    current.ShiftRight();
    current.digits_[0] = left.digits_[i];
    current.RemoveLeadingZeroes();
    int x = 0, l = 0, r = BigInt::kBase;
    while (l <= r) {
      int m = (l + r) / 2;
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

BigInt &BigInt::operator/=(const BigInt &value) {
  return *this = (*this / value);
}

const BigInt operator%(const BigInt &left, const BigInt &right) {
  BigInt result = left - (left / right) * right;
  if (result.is_negative_) {
    result += right;
  }
  return result;
}

BigInt &BigInt::operator%=(const BigInt &value) {
  return *this = (*this % value);
}
