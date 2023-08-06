#include <cstddef>
#include <stdexcept>
#include <vector>

template<typename T>
class Deque {
 public:
  // Внутренний класс iterator
  class iterator;

  // Внутренний класс const_iterator
  class const_iterator;

  // Внутренний класс reverse_iterator
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  // Конструкторы
  Deque();
  Deque(const Deque& other);
  Deque(size_t count);
  Deque(size_t count, const T& value);

  // Деструктор
  ~Deque();

  // Оператор присваивания
  Deque& operator=(const Deque& other);

  // Размер дека
  size_t size() const;

  // Проверка на пустоту
  bool empty() const;

  // Доступ к элементам
  T& operator[](size_t index);
  const T& operator[](size_t index) const;
  T& at(size_t index);
  const T& at(size_t index) const;

  // Методы для изменения дека
  void push_back(const T& value);
  void pop_back();
  void push_front(const T& value);
  void pop_front();

  // Итераторы
  iterator begin();
  iterator end();
  const_iterator cbegin() const;
  const_iterator cend() const;
  reverse_iterator rbegin();
  reverse_iterator rend();
  const_reverse_iterator crbegin() const;
  const_reverse_iterator crend() const;

  // Вставка и удаление элементов по итератору
  iterator insert(iterator pos, const T& value);
  iterator erase(iterator pos);

 private:
  std::vector<T*> front_data;
  std::vector<T*> back_data;
};

// Внутренний класс iterator
template<typename T>
class Deque<T>::iterator {
 public:
  using value_type = T;
  using pointer = T*;
  using reference = T&;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::random_access_iterator_tag;

  // Конструкторы
  iterator();
  iterator(const iterator& other);

  // Операторы
  iterator& operator=(const iterator& other);
  bool operator==(const iterator& other) const;
  bool operator!=(const iterator& other) const;
  bool operator<(const iterator& other) const;
  bool operator>(const iterator& other) const;
  bool operator<=(const iterator& other) const;
  bool operator>=(const iterator& other) const;
  iterator& operator++();
  iterator operator++(int);
  iterator& operator--();
  iterator operator--(int);
  iterator& operator+=(difference_type n);
  iterator& operator-=(difference_type n);
  iterator operator+(difference_type n) const;
  iterator operator-(difference_type n) const;
  difference_type operator-(const iterator& other) const;
  reference operator*() const;
  pointer operator->() const;

 private:
  // Внутренние поля
  Deque<T>* deque_ptr;
  size_t index;
  bool is_front;

  // Приватный конструктор для использования внутри класса Deque
  iterator(Deque<T>* deque_ptr, size_t index, bool is_front);

  // Дружественный объявления для доступа к приватному конструктору
  friend class Deque<T>;
};

// Внутренний класс const_iterator
template<typename T>
class Deque<T>::const_iterator {
 public:
  // Аналогично iterator, но все методы const
};

// Реализация методов класса Deque и внутренних классов iterator и const_iterator...

// Конструкторы

template<typename T>
Deque<T>::Deque() {
}

template<typename T>
Deque<T>::Deque(const Deque& other) : front_data(), back_data() {
  front_data.reserve(other.front_data.size());
  back_data.reserve(other.back_data.size());
  for (const auto& elem : other.front_data) {
    front_data.push_back(new T(*elem));
  }
  for (const auto& elem : other.back_data) {
    back_data.push_back(new T(*elem));
  }
}

template<typename T>
Deque<T>::Deque(size_t count) : front_data(count), back_data(count) {
  for (size_t i = 0; i < count; ++i) {
    front_data[i] = new T();
    back_data[i] = new T();
  }
}

template<typename T>
Deque<T>::Deque(size_t count, const T& value) : front_data(count), back_data(count) {
  for (size_t i = 0; i < count; ++i) {
    front_data[i] = new T(value);
    back_data[i] = new T(value);
  }
}

// Деструктор

template<typename T>
Deque<T>::~Deque() {
  for (auto ptr : front_data) {
    delete ptr;
  }
  for (auto ptr : back_data) {
    delete ptr;
  }
}

// Оператор присваивания

template<typename T>
Deque<T>& Deque<T>::operator=(const Deque& other) {
  if (this == &other) {
    return *this;
  }

  for (auto ptr : front_data) {
    delete ptr;
  }
  for (auto ptr : back_data) {
    delete ptr;
  }
  front_data.clear();
  back_data.clear();

  front_data.reserve(other.front_data.size());
  back_data.reserve(other.back_data.size());
  for (const auto& elem : other.front_data) {
    front_data.push_back(new T(*elem));
  }
  for (const auto& elem : other.back_data) {
    back_data.push_back(new T(*elem));
  }

  return *this;
}

// Размер дека

template<typename T>
size_t Deque<T>::size() const {
  return front_data.size() + back_data.size();
}

// Проверка на пустоту

template<typename T>
bool Deque<T>::empty() const {
  return front_data.empty() && back_data.empty();
}

// Доступ к элементам

template<typename T>
T& Deque<T>::operator[](size_t index) {
  if (index < front_data.size()) {
    return *front_data[index];
  } else {
    return *back_data[index - front_data.size()];
  }
}

template<typename T>
const T& Deque<T>::operator[](size_t index) const {
  if (index < front_data.size()) {
    return *front_data[index];
  } else {
    return *back_data[index - front_data.size()];
  }
}

template<typename T>
T& Deque<T>::at(size_t index) {
  if (index >= size()) {
    throw std::out_of_range("Deque<T>::at() - Index out of range");
  }
  if (index < front_data.size()) {
    return *front_data[index];
  } else {
    return *back_data[index - front_data.size()];
  }
}

template<typename T>
const T& Deque<T>::at(size_t index) const {
  if (index >= size()) {
    throw std::out_of_range("Deque<T>::at() - Index out of range");
  }
  if (index < front_data.size()) {
    return *front_data[index];
  } else {
    return *back_data[index - front_data.size()];
  }
}

// Методы для изменения дека

template<typename T>
void Deque<T>::push_back(const T& value) {
  back_data.push_back(new T(value));
}

template<typename T>
void Deque<T>::pop_back() {
  if (!back_data.empty()) {
    delete back_data.back();
    back_data.pop_back();
  } else if (!front_data.empty()) {
    delete front_data.front();
    front_data.pop_back();
  } else {
    throw std::out_of_range("Deque<T>::pop_back() - Deque is empty");
  }
}

template<typename T>
void Deque<T>::push_front(const T& value) {
  front_data.push_back(new T(value));
}

template<typename T>
void Deque<T>::pop_front() {
  if (!front_data.empty()) {
    delete front_data.front();
    front_data.pop_back();
  } else if (!back_data.empty()) {
    delete back_data.back();
    back_data.pop_back();
  } else {
    throw std::out_of_range("Deque<T>::pop_front() - Deque is empty");
  }
}

// Итераторы

template<typename T>
typename Deque<T>::iterator Deque<T>::begin() {
  return iterator(this, 0, true);
}

template<typename T>
typename Deque<T>::iterator Deque<T>::end() {
  return iterator(this, size(), false);
}

template<typename T>
typename Deque<T>::const_iterator Deque<T>::cbegin() const {
  return const_iterator(this, 0, true);
}

template<typename T>
typename Deque<T>::const_iterator Deque<T>::cend() const {
  return const_iterator(this, size(), false);
}

template<typename T>
typename Deque<T>::reverse_iterator Deque<T>::rbegin() {
  return reverse_iterator(end());
}

template<typename T>
typename Deque<T>::reverse_iterator Deque<T>::rend() {
  return reverse_iterator(begin());
}

template<typename T>
typename Deque<T>::const_reverse_iterator Deque<T>::crbegin() const {
  return const_reverse_iterator(cend());
}

template<typename T>
typename Deque<T>::const_reverse_iterator Deque<T>::crend() const {
  return const_reverse_iterator(cbegin());
}

// Вставка и удаление элементов по итератору

template<typename T>
typename Deque<T>::iterator Deque<T>::insert(iterator pos, const T& value) {
  if (pos.deque_ptr != this) {
    throw std::invalid_argument("Deque<T>::insert() - Iterator does not belong to this deque");
  }

  if (pos.is_front) {
    front_data.insert(front_data.begin() + pos.index, new T(value));
  } else {
    back_data.insert(back_data.begin() + (pos.index - front_data.size()), new T(value));
  }

  return pos;
}

template<typename T>
typename Deque<T>::iterator Deque<T>::erase(iterator pos) {
  if (pos.deque_ptr != this) {
    throw std::invalid_argument("Deque<T>::erase() - Iterator does not belong to this deque");
  }

  if (pos.is_front) {
    delete front_data[pos.index];
    front_data.erase(front_data.begin() + pos.index);
  } else {
    delete back_data[pos.index - front_data.size()];
    back_data.erase(back_data.begin() + (pos.index - front_data.size()));
  }

  return pos;
}

// Внутренний класс iterator

template<typename T>
Deque<T>::iterator::iterator() : deque_ptr(nullptr), index(0), is_front(true) {
}

template<typename T>
Deque<T>::iterator::iterator(Deque<T>* deque_ptr, size_t index, bool is_front)
    : deque_ptr(deque_ptr), index(index), is_front(is_front) {
}

template<typename T>
Deque<T>::iterator::iterator(const iterator& other)
    : deque_ptr(other.deque_ptr), index(other.index), is_front(other.is_front) {
}

template<typename T>
typename Deque<T>::iterator& Deque<T>::iterator::operator=(const iterator& other) {
  if (this == &other) {
    return *this;
  }

  deque_ptr = other.deque_ptr;
  index = other.index;
  is_front = other.is_front;
  return *this;
}

template<typename T>
bool Deque<T>::iterator::operator==(const iterator& other) const {
  return deque_ptr == other.deque_ptr && index == other.index && is_front == other.is_front;
}

template<typename T>
bool Deque<T>::iterator::operator!=(const iterator& other) const {
  return !(*this == other);
}

template<typename T>
bool Deque<T>::iterator::operator<(const iterator& other) const {
  if (deque_ptr != other.deque_ptr) {
    throw std::invalid_argument("Deque<T>::iterator::operator<() - Iterators do not belong to the same deque");
  }
  return is_front ? index < other.index : (index - deque_ptr->front_data.size()) < (other.index - other.deque_ptr->front_data.size());
}

template<typename T>
bool Deque<T>::iterator::operator>(const iterator& other) const {
  return other < *this;
}

template<typename T>
bool Deque<T>::iterator::operator<=(const iterator& other) const {
  return !(*this > other);
}

template<typename T>
bool Deque<T>::iterator::operator>=(const iterator& other) const {
  return !(*this < other);
}

template<typename T>
typename Deque<T>::iterator& Deque<T>::iterator::operator++() {
  if (is_front) {
    ++index;
    if (index == deque_ptr->front_data.size()) {
      index = 0;
      is_front = false;
    }
  } else {
    ++index;
  }
  return *this;
}

template<typename T>
typename Deque<T>::iterator Deque<T>::iterator::operator++(int) {
  iterator tmp(*this);
  operator++();
  return tmp;
}

template<typename T>
typename Deque<T>::iterator& Deque<T>::iterator::operator--() {
  if (!is_front) {
    --index;
    if (index == deque_ptr->front_data.size()) {
      index = deque_ptr->front_data.size() - 1;
      is_front = true;
    }
  } else {
    --index;
  }
  return *this;
}

template<typename T>
typename Deque<T>::iterator Deque<T>::iterator::operator--(int) {
  iterator tmp(*this);
  operator--();
  return tmp;
}

template<typename T>
typename Deque<T>::iterator& Deque<T>::iterator::operator+=(difference_type n) {
  if (n >= 0) {
    while (n > 0) {
      ++(*this);
      --n;
    }
  } else {
    while (n < 0) {
      --(*this);
      ++n;
    }
  }
  return *this;
}

template<typename T>
typename Deque<T>::iterator& Deque<T>::iterator::operator-=(difference_type n) {
  return (*this) += (-n);
}

template<typename T>
typename Deque<T>::iterator Deque<T>::iterator::operator+(difference_type n) const {
  iterator tmp(*this);
  tmp += n;
  return tmp;
}

template<typename T>
typename Deque<T>::iterator Deque<T>::iterator::operator-(difference_type n) const {
  return (*this) + (-n);
}

template<typename T>
typename Deque<T>::iterator::difference_type Deque<T>::iterator::operator-(const iterator& other) const {
  if (deque_ptr != other.deque_ptr) {
    throw std::invalid_argument("Deque<T>::iterator::operator-() - Iterators do not belong to the same deque");
  }

  if (is_front && other.is_front) {
    return static_cast<difference_type>(index) - static_cast<difference_type>(other.index);
  } else if (!is_front && !other.is_front) {
    return static_cast<difference_type>(index - deque_ptr->front_data.size()) - static_cast<difference_type>(other.index - other.deque_ptr->front_data.size());
  } else if (is_front && !other.is_front) {
    return static_cast<difference_type>(index) - static_cast<difference_type>(other.index - other.deque_ptr->front_data.size());
  } else {
    return static_cast<difference_type>(index - deque_ptr->front_data.size()) - static_cast<difference_type>(other.index);
  }
}

template<typename T>
typename Deque<T>::iterator::reference Deque<T>::iterator::operator*() const {
  if (is_front) {
    return *(deque_ptr->front_data[index]);
  } else {
    return *(deque_ptr->back_data[index - deque_ptr->front_data.size()]);
  }
}

template<typename T>
typename Deque<T>::iterator::pointer Deque<T>::iterator::operator->() const {
  if (is_front) {
    return deque_ptr->front_data[index];
  } else {
    return deque_ptr->back_data[index - deque_ptr->front_data.size()];
  }
}

// Внутренний класс const_iterator

template<typename T>
Deque<T>::const_iterator::const_iterator() : deque_ptr(nullptr), index(0), is_front(true) {
}

template<typename T>
Deque<T>::const_iterator::const_iterator(const Deque<T>* deque_ptr, size_t index, bool is_front)
    : deque_ptr(deque_ptr), index(index), is_front(is_front) {
}

template<typename T>
Deque<T>::const_iterator::const_iterator(const const_iterator& other)
    : deque_ptr(other.deque_ptr), index(other.index), is_front(other.is_front) {
}

template<typename T>
typename Deque<T>::const_iterator::const_iterator(const typename Deque<T>::iterator& other)
    : deque_ptr(other.deque_ptr), index(other.index), is_front(other.is_front) {
}

template<typename T>
typename Deque<T>::const_iterator& Deque<T>::const_iterator::operator=(const const_iterator& other) {
  if (this == &other) {
    return *this;
  }

  deque_ptr = other.deque_ptr;
  index = other.index;
  is_front = other.is_front;
  return *this;
}

template<typename T>
bool Deque<T>::const_iterator::operator==(const const_iterator& other) const {
  return deque_ptr == other.deque_ptr && index == other.index && is_front == other.is_front;
}

template<typename T>
bool Deque<T>::const_iterator::operator!=(const const_iterator& other) const {
  return !(*this == other);
}

template<typename T>
bool Deque<T>::const_iterator::operator<(const const_iterator& other) const {
  if (deque_ptr != other.deque_ptr) {
    throw std::invalid_argument("Deque<T>::const_iterator::operator<() - Iterators do not belong to the same deque");
  }
  return is_front ? index < other.index : (index - deque_ptr->front_data.size()) < (other.index - other.deque_ptr->front_data.size());
}

template<typename T>
bool Deque<T>::const_iterator::operator>(const const_iterator& other) const {
  return other < *this;
}

template<typename T>
bool Deque<T>::const_iterator::operator<=(const const_iterator& other) const {
  return !(*this > other);
}

template<typename T>
bool Deque<T>::const_iterator::operator>=(const const_iterator& other) const {
  return !(*this < other);
}

template<typename T>
typename Deque<T>::const_iterator& Deque<T>::const_iterator::operator++() {
  if (is_front) {
    ++index;
    if (index == deque_ptr->front_data.size()) {
      index = 0;
      is_front = false;
    }
  } else {
    ++index;
  }
  return *this;
}

template<typename T>
typename Deque<T>::const_iterator Deque<T>::const_iterator::operator++(int) {
  const_iterator tmp(*this);
  operator++();
  return tmp;
}

template<typename T>
typename Deque<T>::const_iterator& Deque<T>::const_iterator::operator--() {
  if (!is_front) {
    --index;
    if (index == deque_ptr->front_data.size()) {
      index = deque_ptr->front_data.size() - 1;
      is_front = true;
    }
  } else {
    --index;
  }
  return *this;
}

template<typename T>
typename Deque<T>::const_iterator Deque<T>::const_iterator::operator--(int) {
  const_iterator tmp(*this);
  operator--();
  return tmp;
}

template<typename T>
typename Deque<T>::const_iterator& Deque<T>::const_iterator::
operator+=(difference_type n) {
  if (n >= 0) {
    while (n > 0) {
      ++(*this);
      --n;
    }
  } else {
    while (n < 0) {
      --(*this);
      ++n;
    }
  }
  return *this;
}

template<typename T>
typename Deque<T>::const_iterator& Deque<T>::const_iterator::
operator-=(difference_type n) {
  return (*this) += (-n);
}

template<typename T>
typename Deque<T>::const_iterator Deque<T>::const_iterator::
operator+(difference_type n) const {
  const_iterator tmp(*this);
  tmp += n;
  return tmp;
}

template<typename T>
typename Deque<T>::const_iterator Deque<T>::const_iterator::
operator-(difference_type n) const {
  return (*this) + (-n);
}

template<typename T>
typename Deque<T>::const_iterator::difference_type Deque<T>::const_iterator::
operator-(const const_iterator& other) const {
  if (deque_ptr != other.deque_ptr) {
    throw std::invalid_argument("Deque<T>::const_iterator::operator-() - Iterators do not belong to the same deque");
  }

  if (is_front && other.is_front) {
    return static_cast<difference_type>(index) - static_cast<difference_type>(other.index);
  } else if (!is_front && !other.is_front) {
    return static_cast<difference_type>(index - deque_ptr->front_data.size()) - static_cast<difference_type>(other.index - other.deque_ptr->front_data.size());
  } else if (is_front && !other.is_front) {
    return static_cast<difference_type>(index) - static_cast<difference_type>(other.index - other.deque_ptr->front_data.size());
  } else {
    return static_cast<difference_type>(index - deque_ptr->front_data.size()) - static_cast<difference_type>(other.index);
  }
}

template<typename T>
typename Deque<T>::const_iterator::reference Deque<T>::const_iterator::operator*() const {
  if (is_front) {
    return *(deque_ptr->front_data[index]);
  } else {
    return *(deque_ptr->back_data[index - deque_ptr->front_data.size()]);
  }
}

template<typename T>
typename Deque<T>::const_iterator::pointer Deque<T>::const_iterator::operator->() const {
  if (is_front) {
    return deque_ptr->front_data[index];
  } else {
    return deque_ptr->back_data[index - deque_ptr->front_data.size()];
  }
}

// Методы класса Deque

template<typename T>
Deque<T>::Deque() : front_data(), back_data() {
}

template<typename T>
Deque<T>::Deque(const Deque& other) : front_data(), back_data() {
  front_data.reserve(other.front_data.size());
  back_data.reserve(other.back_data.size());
  for (const auto& elem : other.front_data) {
    front_data.push_back(new T(*elem));
  }
  for (const auto& elem : other.back_data) {
    back_data.push_back(new T(*elem));
  }
}

template<typename T>
Deque<T>::Deque(size_t count) : front_data(count), back_data(count) {
  for (size_t i = 0; i < count; ++i) {
    front_data[i] = new T();
    back_data[i] = new T();
  }
}

template<typename T>
Deque<T>::Deque(size_t count, const T& value) : front_data(count), back_data(count) {
  for (size_t i = 0; i < count; ++i) {
    front_data[i] = new T(value);
    back_data[i] = new T(value);
  }
}

template<typename T>
Deque<T>::~Deque() {
  for (auto ptr : front_data) {
    delete ptr;
  }
  for (auto ptr : back_data) {
    delete ptr;
  }
}

template<typename T>
Deque<T>& Deque<T>::operator=(const Deque& other) {
  if (this == &other) {
    return *this;
  }

  for (auto ptr : front_data) {
    delete ptr;
  }
  for (auto ptr : back_data) {
    delete ptr;
  }
  front_data.clear();
  back_data.clear();

  front_data.reserve(other.front_data.size());
  back_data.reserve(other.back_data.size());
  for (const auto& elem : other.front_data) {
    front_data.push_back(new T(*elem));
  }
  for (const auto& elem : other.back_data) {
    back_data.push_back(new T(*elem));
  }

  return *this;
}

template<typename T>
size_t Deque<T>::size() const {
  return front_data.size() + back_data.size();
}

template<typename T>
bool Deque<T>::empty() const {
  return front_data.empty() && back_data.empty();
}

template<typename T>
T& Deque<T>::operator[](size_t index) {
  if (index < front_data.size()) {
    return *front_data[index];
  } else {
    return *back_data[index - front_data.size()];
  }
}

template<typename T>
const T& Deque<T>::operator[](size_t index) const {
  if (index < front_data.size()) {
    return *front_data[index];
  } else {
    return *back_data[index - front_data.size()];
  }
}

template<typename T>
T& Deque<T>::at(size_t index) {
  if (index >= size()) {
    throw std::out_of_range("Deque<T>::at() - Index out of range");
  }
  if (index < front_data.size()) {
    return *front_data[index];
  } else {
    return *back_data[index - front_data.size()];
  }
}

template<typename T>
const T& Deque<T>::at(size_t index) const {
  if (index >= size()) {
    throw std::out_of_range("Deque<T>::at() - Index out of range");
  }
  if (index < front_data.size()) {
    return *front_data[index];
  } else {
    return *back_data[index - front_data.size()];
  }
}

template<typename T>
void Deque<T>::push_back(const T& value) {
  back_data.push_back(new T(value));
}

template<typename T>
void Deque<T>::pop_back() {
  if (!back_data.empty()) {
    delete back_data.back();
    back_data.pop_back();
  } else if (!front_data.empty()) {
    delete front_data.front();
    front_data.pop_back();
  } else {
    throw std::out_of_range("Deque<T>::pop_back() - Deque is empty");
  }
}

template<typename T>
void Deque<T>::push_front(const T& value) {
  front_data.push_back(new T(value));
}

template<typename T>
void Deque<T>::pop_front() {
  if (!front_data.empty()) {
    delete front_data.front();
    front_data.pop_back();
  } else if (!back_data.empty()) {
    delete back_data.back();
    back_data.pop_back();
  } else {
    throw std::out_of_range("Deque<T>::pop_front() - Deque is empty");
  }
}

template<typename T>
typename Deque<T>::iterator Deque<T>::begin() {
  return iterator(this, 0, true);
}

template<typename T>
typename Deque<T>::iterator Deque<T>::end() {
  return iterator(this, size(), false);
}

template<typename T>
typename Deque<T>::const_iterator Deque<T>::cbegin() const {
  return const_iterator(this, 0, true);
}

template<typename T>
typename Deque<T>::const_iterator Deque<T>::cend() const {
  return const_iterator(this, size(), false);
}

template<typename T>
typename Deque<T>::reverse_iterator Deque<T>::rbegin() {
  return reverse_iterator(end());
}

template<typename T>
typename Deque<T>::reverse_iterator Deque<T>::rend() {
  return reverse_iterator(begin());
}

template<typename T>
typename Deque<T>::const_reverse_iterator Deque<T>::crbegin() const {
  return const_reverse_iterator(cend());
}

template<typename T>
typename Deque<T>::const_reverse_iterator Deque<T>::crend() const {
  return const_reverse_iterator(cbegin());
}

template<typename T>
typename Deque<T>::iterator Deque<T>::insert(iterator pos, const T& value) {
  if (pos.deque_ptr != this) {
    throw std::invalid_argument("Deque<T>::insert() - Iterator does not belong to this deque");
  }

  if (pos.is_front) {
    front_data.insert(front_data.begin() + pos.index, new T(value));
  } else {
    back_data.insert(back_data.begin() + (pos.index - front_data.size()), new T(value));
  }

  return pos;
}

template<typename T>
typename Deque<T>::iterator Deque<T>::erase(iterator pos) {
  if (pos.deque_ptr != this) {
    throw std::invalid_argument("Deque<T>::erase() - Iterator does not belong to this deque");
  }

  if (pos.is_front) {
    delete front_data[pos.index];
    front_data.erase(front_data.begin() + pos.index);
  } else {
    delete back_data[pos.index - front_data.size()];
    back_data.erase(back_data.begin() + (pos.index - front_data.size()));
  }

  return pos;
}
