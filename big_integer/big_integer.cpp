#include "big_integer.hpp"

BigInt::BigInt() { this->is_negative = false; }

BigInt::BigInt(int64_t num) {
  if (num == 0) {
    is_negative = false;
    digits.push_back(0);
  }
  if (num < 0) {
    is_negative = true;
    ++num;
    num = -num;
  }
  while (num > 0) {
    digits.push_back(num % kMagicTen);
    num /= kMagicTen;
  }
  size_t count = 0;
  if (is_negative) {
    while (digits[count] == kMagicNine && count < digits.size()) {
      digits[count] = 0;
      ++count;
    }
    if (count == digits.size()) {
      digits.push_back(1);
    }
  }
  for (size_t i = 0; i < digits.size() / 2; ++i) {
    std::swap(digits[i], digits[digits.size() - i]);
  }
}

BigInt::BigInt(std::string str) {
  size_t pos = 0;
  if (str[0] == '-' && (str[1] == '0' || str.size() != 2)) {
    is_negative = true;
    ++pos;
  } else {
    is_negative = false;
  }
  for (size_t i = pos; i < str.size(); ++i) {
    digits.push_back(str[i] - '0');
  }
}

void BigInt::RemoveLeadingZeroes() {
  while (this->digits.size() > 1 && this->digits.back() == 0) {
    this->digits.pop_back();
  }
  if (this->digits.size() == 1 && this->digits[0] == 0) {
    this->is_negative = false;
  }
}

bool operator==(const BigInt& left, const BigInt& right) {
  if (left.is_negative != right.is_negative) {
    return false;
  }
  if (left.digits.empty()) {
    return (right.digits.empty() ||
            (right.digits.size() == 1 && right.digits[0] == 0));
  }

  if (right.digits.empty()) {
    return (left.digits.size() == 1 && left.digits[0] == 0);
  }

  if (left.digits.size() != right.digits.size()) {
    return false;
  }
  for (size_t i = 0; i < left.digits.size(); ++i) {
    if (left.digits[i] != right.digits[i]) {
      return false;
    }
  }
  return true;
}

BigInt& BigInt::operator-() {
  if (*this != 0) {
    this->is_negative = this->is_negative ^ true;
  }
  return *this;
}

bool operator<(const BigInt& val1, const BigInt& val2) {
  BigInt left = val1;
  BigInt right = val2;
  if (left == right) {
    return false;
  }
  if (left.is_negative) {
    if (right.is_negative) {
      return ((-right) < (-left));
    }
    return true;
  }
  if (right.is_negative) {
    return false;
  }
  if (left.digits.size() != right.digits.size()) {
    return left.digits.size() < right.digits.size();
  }
  for (long long i = left.digits.size() - 1; i >= 0; --i) {
    if (left.digits[i] != right.digits[i]) {
      return left.digits[i] < right.digits[i];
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

BigInt operator+(BigInt left, const BigInt& val) {
  BigInt right = val;
  if (left.is_negative) {
    if (right.is_negative) {
      return -(-left + (-right));
    }
    return right - (-left);
  }
  if (right.is_negative) {
    return left - (-right);
  }
  int carry = 0;
  for (size_t i = 0;
       i < std::max(left.digits.size(), right.digits.size()) || carry != 0;
       ++i) {
    if (i == left.digits.size()) {
      left.digits.push_back(0);
    }
    left.digits[i] += carry + (i < right.digits.size() ? right.digits[i] : 0);
    carry = static_cast<int>(left.digits[i] >= BigInt::kBase);
    if (carry != 0) {
      left.digits[i] -= BigInt::kBase;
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

BigInt BigInt::operator++(int) {
  *this += 1;
  return *this - 1;
}

BigInt BigInt::operator--() { return *this -= 1; }

BigInt BigInt::operator--(int) {
  *this -= 1;
  return *this + 1;
}

BigInt operator-(BigInt left, const BigInt& val) {
  BigInt right = val;
  if (right.is_negative) {
    return left + (-right);
  }
  if (left.is_negative) {
    return -(-left + right);
  }
  if (left < right) {
    return -(right - left);
  }
  int carry = 0;
  for (size_t i = 0; i < right.digits.size() || carry != 0; ++i) {
    left.digits[i] -= carry + (i < right.digits.size() ? right.digits[i] : 0);
    carry = static_cast<int>(left.digits[i] < 0);
    if (carry != 0) {
      left.digits[i] += BigInt::kBase;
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
  result.digits.resize(left.digits.size() + right.digits.size());
  for (size_t i = 0; i < left.digits.size(); ++i) {
    int carry = 0;
    for (size_t j = 0; j < right.digits.size() || carry != 0; ++j) {
      long long cur = result.digits[i + j] +
                      left.digits[i] * 1LL *
                          (j < right.digits.size() ? right.digits[j] : 0) +
                      carry;
      result.digits[i + j] = static_cast<int>(cur % BigInt::kBase);
      carry = static_cast<int>(cur / BigInt::kBase);
    }
  }

  result.is_negative = left.is_negative != right.is_negative;
  result.RemoveLeadingZeroes();
  return result;
}

BigInt& BigInt::operator*=(const BigInt& value) {
  return *this = (*this * value);
}

void BigInt::ShiftRight() {
  if (this->digits.empty()) {
    this->digits.push_back(0);
    return;
  }
  this->digits.push_back(this->digits[this->digits.size() - 1]);
  for (size_t i = this->digits.size() - 2; i > 0; --i) {
    this->digits[i] = this->digits[i - 1];
  }
  this->digits[0] = 0;
}

BigInt operator/(const BigInt& left, const BigInt& right) {
  BigInt result;
  BigInt current;
  BigInt val = right;
  val.is_negative = false;
  result.digits.resize(left.digits.size());
  for (int i = static_cast<long long>(left.digits.size()) - 1; i >= 0; --i) {
    current.ShiftRight();
    current.digits[0] = left.digits[i];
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
    result.digits[i] = del;
    current = current - val * del;
  }
  result.is_negative = (left.is_negative != right.is_negative);
  result.RemoveLeadingZeroes();
  return result;
}

BigInt& BigInt::operator/=(const BigInt& value) {
  return *this = (*this / value);
}

BigInt operator%(const BigInt& left, const BigInt& right) {
  BigInt result = left - (left / right) * right;
  if (result.is_negative) {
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
  if (tmp.digits.empty()) {
    output << 0;
  } else {
    if (tmp.digits.size() == 1 && tmp.digits[0] == 0) {
      output << 0;
    } else {
      if (tmp.is_negative) {
        output << '-';
      }
      output << tmp.digits.back();
      char old_fill = output.fill('0');
      for (int i = static_cast<int>(tmp.digits.size()) - 2; i >= 0; --i) {
        output << std::setw(BigInt::kMagicNine) << tmp.digits[i];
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
