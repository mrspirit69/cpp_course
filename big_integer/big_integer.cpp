#include "big_integer.hpp"

BigInt::BigInt() {
  this->is_negative = false;
  digits.resize(0);
}

BigInt::BigInt(int64_t num) {
  if (num < 0) {
    is_negative = true;
    ++num;
    num = -num;
  }
  if (num == 0) {
    digits.push_back(0);
  }
  while (num > 0) {
    digits.push_back(num % kMagicTen);
    num /= kMagicTen;
  }
  size_t count = 0;
  if (is_negative) {
    while (digits[count] == kMagicNine && count < digits.size()) {
      digits[count++] = 0;
      if (count == digits.size()) {
        digits.push_back(1);
        break;
      }
    }
    if (count < digits.size()) {
      ++digits[count];
    }
  }
}

BigInt::BigInt(std::string str) {
  int pos = 0;
  if (str[0] == '-') {
    is_negative = true;
    if (str[1] == '0') {
      is_negative = false;
    }
    ++pos;
  } else {
    is_negative = false;
  }
  for (int i = str.size() - 1; i >= pos; --i) {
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
  return !((left < right) || (left > right));
}

BigInt& BigInt::operator-() {
  if (*this != 0) {
    this->is_negative = !this->is_negative;
  }
  return *this;
}

bool operator<(const BigInt& left, const BigInt& right) {
  if (left.is_negative != right.is_negative) {
    return left.is_negative;
  }
  if (left.digits.size() < right.digits.size()) {
    return !left.is_negative;
  }
  if (left.digits.size() > right.digits.size()) {
    return left.is_negative;
  }
  for (int i = left.digits.size() - 1; i >= 0; --i) {
    if (left.digits[i] != right.digits[i]) {
      return (left.digits[i] > right.digits[i]) == left.is_negative;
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
  return (right < left);
}

bool operator>=(const BigInt& left, const BigInt& right) {
  return !(left < right);
}

BigInt operator+(BigInt left, const BigInt& val) { return left += val; }

BigInt& BigInt::operator+=(const BigInt& summand) {
  BigInt value = summand;
  if (this->is_negative == value.is_negative) {
    if (this->digits.size() < value.digits.size()) {
      for (size_t i = 0; i < value.digits.size() - this->digits.size(); ++i) {
        this->digits.push_back(0);
      }
    } else {
      for (size_t i = 0; i < this->digits.size() - value.digits.size(); ++i) {
        value.digits.push_back(0);
      }
    }
    int carry = 0;
    for (size_t i = 0; i < this->digits.size(); ++i) {
      this->digits[i] += value.digits[i] + carry;
      carry = this->digits[i] / kMagicTen;
      this->digits[i] %= kMagicTen;
    }
    if (carry == 1) {
      this->digits.push_back(1);
    }
  } else {
    value.is_negative = this->is_negative;
    *this -= -(value);
  }
  return *this;
}

BigInt BigInt::operator++() { return (*this += 1); }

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
  left -= val;
  return left;
}

BigInt& BigInt::operator-=(const BigInt& value) {
  BigInt dif = value;
  if (this->is_negative == value.is_negative) {
    if ((*this < value && !this->is_negative) ||
        (*this > value && this->is_negative)) {
      dif = *this;
      *this = value;
      this->is_negative = !this->is_negative;
    }
    for (size_t i = 0; i < dif.digits.size(); ++i) {
      if (this->digits[i] < dif.digits[i]) {
        --this->digits[i + 1];
        this->digits[i] -= (dif.digits[i] - kMagicTen);
      } else {
        this->digits[i] -= dif.digits[i];
      }
    }
  } else {
    dif.is_negative = this->is_negative;
    *this += -dif;
  }
  RemoveLeadingZeroes();
  return *this;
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
  if (big.is_negative) {
    output << "-";
  }
  for (int i = big.digits.size() - 1; i >= 0; --i) {
    output << big.digits[i];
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
