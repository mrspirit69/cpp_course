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
    for (int i = str.length(); i > 0; i -= kMagicNumb) {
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
    return (left.digits_.size() == 1 && left.digits_[0] == 0);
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
  std::stringstream stroka;
  stroka << *this;
  return stroka.str();
}

BigInt::BigInt(int64_t num) {
  if (num < 0) {
    this->is_negative_ = true;
    num = -num;
  } else {
    this->is_negative_ = false;
  }
  do {
    this->digits_.push_back(num % BigInt::kBase);
    num /= BigInt::kBase;
  } while (num != 0);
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
  BigInt result;
  BigInt current;
  BigInt val = right;
  val.is_negative_ = false;
  result.digits_.resize(left.digits_.size());
  for (int i = static_cast<long long>(left.digits_.size()) - 1; i >= 0; --i) {
    current.ShiftRight();
    current.digits_[0] = left.digits_[i];
    current.RemoveLeadingZeroes();
    int del = 0;
    int lend = 0;
    int rend = BigInt::kBase;
    while (lend <= rend) {
      long long mid = (lend + rend) / 2;
      BigInt bin = val * mid;
      if (bin <= current) {
        del = mid;
        lend = mid + 1;
      } else {
        rend = mid - 1;
      }
    }
    result.digits_[i] = del;
    current = current - val * del;
  }
  result.is_negative_ = (left.is_negative_ != right.is_negative_);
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

std::ostream& operator<<(std::ostream& output, const BigInt& big) {
  BigInt tmp(big);
  tmp.RemoveLeadingZeroes();
  if (tmp.digits_.empty()) {
    output << 0;
  } else {
    if (tmp.digits_.size() == 1 && tmp.digits_[0] == 0) {
      output << 0;
    } else {
      if (tmp.is_negative_) {
        for (size_t i = 0; i < tmp.digits_.size(); ++i) {

        }
        output << '-';
      }
      output << tmp.digits_.back();
      char old_fill = output.fill('0');
      for (int i = static_cast<int>(tmp.digits_.size()) - 2; i >= 0; --i) {
        output << std::setw(BigInt::kMagicNumb) << tmp.digits_[i];
      }
      output.fill(old_fill);
    }
  }
  return output;
}

std::istream& operator>>(std::istream& input, BigInt& big) {
  std::string tmp;
  input >> tmp;

  BigInt big_tmp(tmp);
  big = big_tmp;

  return input;
}
