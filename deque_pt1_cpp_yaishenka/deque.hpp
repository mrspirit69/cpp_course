#include <cstddef>
#include <stdexcept>
#include <initializer_list>
#include <memory>
#include <iterator>

template<typename T, typename Allocator = std::allocator<T>>
class Deque {
 private:
  using allocator_traits = std::allocator_traits<Allocator>;

 public:
  using value_type = T;
  using reference = value_type&;
  using const_reference = const value_type&;
  using pointer = typename allocator_traits::pointer;
  using const_pointer = typename allocator_traits::const_pointer;
  using iterator = typename allocator_traits::pointer;
  using const_iterator = typename allocator_traits::const_pointer;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;
  using difference_type = typename allocator_traits::difference_type;
  using size_type = typename allocator_traits::size_type;

  // Constructors
  Deque();
  explicit Deque(const Allocator& alloc);
  Deque(const Deque& other);
  Deque(Deque&& other) noexcept;
  Deque(size_type count, const Allocator& alloc = Allocator());
  Deque(size_type count, const T& value, const Allocator& alloc = Allocator());
  Deque(std::initializer_list<T> init, const Allocator& alloc = Allocator());

  ~Deque();

  Deque& operator=(const Deque& other);
  Deque& operator=(Deque&& other) noexcept;

  reference operator[](size_type index);
  const_reference operator[](size_type index) const;
  reference at(size_type index);
  const_reference at(size_type index) const;
  reference front();
  const_reference front() const;
  reference back();
  const_reference back() const;

  bool empty() const;
  size_type size() const;

  void push_back(const T& value);
  void push_back(T&& value);
  void push_front(const T& value);
  void push_front(T&& value);
  template <typename... Args>
  reference emplace_back(Args&&... args);
  template <typename... Args>
  reference emplace_front(Args&&... args);
  void pop_back();
  void pop_front();
  void clear();

  iterator begin() noexcept;
  const_iterator begin() const noexcept;
  const_iterator cbegin() const noexcept;
  iterator end() noexcept;
  const_iterator end() const noexcept;
  const_iterator cend() const noexcept;
  reverse_iterator rbegin() noexcept;
  const_reverse_iterator rbegin() const noexcept;
  const_reverse_iterator crbegin() const noexcept;
  reverse_iterator rend() noexcept;
  const_reverse_iterator rend() const noexcept;
  const_reverse_iterator crend() const noexcept;

  iterator insert(iterator pos, const T& value);
  iterator insert(iterator pos, T&& value);
  template <typename... Args>
  iterator emplace(iterator pos, Args&&... args);
  iterator erase(iterator pos);
  iterator erase(iterator first, iterator last);

 private:
  static constexpr size_type default_capacity = 16;

  Allocator allocator_;
  pointer buffer_;
  size_type buffer_size_;
  size_type size_;
  size_type front_;
  size_type back_;

  void reallocate();
  size_type next_index(size_type index) const;
  size_type prev_index(size_type index) const;
  size_type get_new_capacity(size_type requested_size) const;
  void destroy_elements();
};


template<typename T, typename Allocator>
Deque<T, Allocator>::Deque()
    : Deque(Allocator())
{}

template<typename T, typename Allocator>
Deque<T, Allocator>::Deque(const Allocator& alloc)
    : allocator_(alloc),
      buffer_(nullptr),
      buffer_size_(0),
      size_(0),
      front_(0),
      back_(0)
{}

template<typename T, typename Allocator>
Deque<T, Allocator>::Deque(const Deque& other)
    : allocator_(allocator_traits::select_on_container_copy_construction(other.allocator_)),
      buffer_(nullptr),
      buffer_size_(other.buffer_size_),
      size_(other.size_),
      front_(0),
      back_(other.size_)
{
  buffer_ = allocator_traits::allocate(allocator_, buffer_size_);
  try {
    std::uninitialized_copy(other.begin(), other.end(), buffer_);
  } catch (...) {
    allocator_traits::deallocate(allocator_, buffer_, buffer_size_);
    throw;
  }
}

template<typename T, typename Allocator>
Deque<T, Allocator>::Deque(Deque&& other) noexcept
    : allocator_(std::move(other.allocator_)),
      buffer_(other.buffer_),
      buffer_size_(other.buffer_size_),
      size_(other.size_),
      front_(other.front_),
      back_(other.back_)
{
  other.buffer_ = nullptr;
  other.buffer_size_ = 0;
  other.size_ = 0;
  other.front_ = 0;
  other.back_ = 0;
}

template<typename T, typename Allocator>
Deque<T, Allocator>::Deque(size_type count, const Allocator& alloc)
    : allocator_(alloc),
      buffer_(nullptr),
      buffer_size_(get_new_capacity(count)),
      size_(count),
      front_(0),
      back_(count)
{
  buffer_ = allocator_traits::allocate(allocator_, buffer_size_);
  std::uninitialized_value_construct_n(buffer_, size_);
}

template<typename T, typename Allocator>
Deque<T, Allocator>::Deque(size_type count, const T& value, const Allocator& alloc)
    : allocator_(alloc),
      buffer_(nullptr),
      buffer_size_(get_new_capacity(count)),
      size_(count),
      front_(0),
      back_(count)
{
  buffer_ = allocator_traits::allocate(allocator_, buffer_size_);
  std::uninitialized_fill_n(buffer_, size_, value);
}

template<typename T, typename Allocator>
Deque<T, Allocator>::Deque(std::initializer_list<T> init, const Allocator& alloc)
    : allocator_(alloc),
      buffer_(nullptr),
      buffer_size_(get_new_capacity(init.size())),
      size_(init.size()),
      front_(0),
      back_(init.size())
{
  buffer_ = allocator_traits::allocate(allocator_, buffer_size_);
  std::uninitialized_copy(init.begin(), init.end(), buffer_);
}


template<typename T, typename Allocator>
Deque<T, Allocator>::~Deque()
{
  destroy_elements();
  allocator_traits::deallocate(allocator_, buffer_, buffer_size_);
}


template<typename T, typename Allocator>
Deque<T, Allocator>& Deque<T, Allocator>::operator=(const Deque& other)
{
  if (this == &other) {
    return *this;
  }

  if (allocator_traits::propagate_on_container_copy_assignment::value &&
      allocator_ != other.allocator_)
  {
    destroy_elements();
    allocator_traits::deallocate(allocator_, buffer_, buffer_size_);
    allocator_ = other.allocator_;
    buffer_size_ = other.buffer_size_;
    buffer_ = allocator_traits::allocate(allocator_, buffer_size_);
  }

  if (buffer_size_ < other.size_) {
    destroy_elements();
    allocator_traits::deallocate(allocator_, buffer_, buffer_size_);
    buffer_size_ = other.buffer_size_;
    buffer_ = allocator_traits::allocate(allocator_, buffer_size_);
  }

  size_ = other.size_;
  front_ = 0;
  back_ = other.size_;
  std::uninitialized_copy(other.begin(), other.end(), buffer_);

  return *this;
}

template<typename T, typename Allocator>
Deque<T, Allocator>& Deque<T, Allocator>::operator=(Deque&& other) noexcept
{
  if (this == &other) {
    return *this;
  }
  destroy_elements();
  allocator_traits::deallocate(allocator_, buffer_, buffer_size_);

  allocator_ = std::move(other.allocator_);
  buffer_ = other.buffer_;
  buffer_size_ = other.buffer_size_;
  size_ = other.size_;
  front_ = other.front_;
  back_ = other.back_;

  other.buffer_ = nullptr;
  other.buffer_size_ = 0;
  other.size_ = 0;
  other.front_ = 0;
  other.back_ = 0;

  return *this;
}


template<typename T, typename Allocator>
typename Deque<T, Allocator>::reference Deque<T, Allocator>::operator[](size_type index)
{
  return buffer_[next_index(front_ + index)];
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_reference Deque<T, Allocator>::operator[](size_type index) const
{
  return buffer_[next_index(front_ + index)];
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::reference Deque<T, Allocator>::at(size_type index)
{
  if (index >= size_) {
    throw std::out_of_range("Deque<T>::at: index out of range");
  }
  return buffer_[next_index(front_ + index)];
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_reference Deque<T, Allocator>::at(size_type index) const
{
  if (index >= size_) {
    throw std::out_of_range("Deque<T>::at: index out of range");
  }
  return buffer_[next_index(front_ + index)];
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::reference Deque<T, Allocator>::front()
{
  return buffer_[front_];
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_reference Deque<T, Allocator>::front() const
{
  return buffer_[front_];
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::reference Deque<T, Allocator>::back()
{
  return buffer_[prev_index(back_)];
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_reference Deque<T, Allocator>::back() const
{
  return buffer_[prev_index(back_)];
}


template<typename T, typename Allocator>
bool Deque<T, Allocator>::empty() const
{
  return size_ == 0;
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::size_type Deque<T, Allocator>::size() const
{
  return size_;
}


template<typename T, typename Allocator>
void Deque<T, Allocator>::push_back(const T& value)
{
  if (size_ == buffer_size_) {
    reallocate();
  }
  allocator_traits::construct(allocator_, std::addressof(buffer_[back_]), value);
  back_ = next_index(back_ + 1);
  ++size_;
}

template<typename T, typename Allocator>
void Deque<T, Allocator>::push_back(T&& value) {
  if (size_ == buffer_size_) {
  }
  reallocate();
}
  allocator_traits::construct(allocator_, std::addressof(buffer_[back_]), std::move(value));
  back_ = next_index(back_ + 1);
  ++size_;
}

template<typename T, typename Allocator>
void Deque<T, Allocator>::push_front(const T& value)
{
  if (size_ == buffer_size_) {
    reallocate();
  }
  front_ = prev_index(front_);
  allocator_traits::construct(allocator_, std::addressof(buffer_[front_]), value);
  ++size_;
}

template<typename T, typename Allocator>
void Deque<T, Allocator>::push_front(T&& value)
{
  if (size_ == buffer_size_) {
    reallocate();
  }
  front_ = prev_index(front_);
  allocator_traits::construct(allocator_, std::addressof(buffer_[front_]), std::move(value));
  ++size_;
}

template<typename T, typename Allocator>
template <typename... Args>
typename Deque<T, Allocator>::reference Deque<T, Allocator>::emplace_back(Args&&... args)
{
  if (size_ == buffer_size_) {
    reallocate();
  }
  allocator_traits::construct(allocator_, std::addressof(buffer_[back_]), std::forward<Args>(args)...);
  back_ = next_index(back_ + 1);
  ++size_;

  return buffer_[prev_index(back_)];
}

template<typename T, typename Allocator>
template <typename... Args>
typename Deque<T, Allocator>::reference Deque<T, Allocator>::emplace_front(Args&&... args)
{
  if (size_ == buffer_size_) {
    reallocate();
  }
  front_ = prev_index(front_);
  allocator_traits::construct(allocator_, std::addressof(buffer_[front_]), std::forward<Args>(args)...);
  ++size_;

  return buffer_[front_];
}

template<typename T, typename Allocator>
void Deque<T, Allocator>::pop_back()
{
  if (size_ == 0) {
    return;
  }
  allocator_traits::destroy(allocator_, std::addressof(buffer_[prev_index(back_)]));
  back_ = prev_index(back_);
  --size_;
}

template<typename T, typename Allocator>
void Deque<T, Allocator>::pop_front()
{
  if (size_ == 0) {
    return;
  }
  allocator_traits::destroy(allocator_, std::addressof(buffer_[front_]));
  front_ = next_index(front_);
  --size_;
}

template<typename T, typename Allocator>
void Deque<T, Allocator>::clear()
{
  destroy_elements();
  front_ = 0;
  back_ = 0;
  size_ = 0;
}


template<typename T, typename Allocator>
typename Deque<T, Allocator>::iterator Deque<T, Allocator>::begin() noexcept
{
  return buffer_ + front_;
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_iterator Deque<T, Allocator>::begin() const noexcept
{
  return buffer_ + front_;
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_iterator Deque<T, Allocator>::cbegin() const noexcept
{
  return buffer_ + front_;
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::iterator Deque<T, Allocator>::end() noexcept
{
  return buffer_ + back_;
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_iterator Deque<T, Allocator>::end() const noexcept
{
  return buffer_ + back_;
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_iterator Deque<T, Allocator>::cend() const noexcept
{
  return buffer_ + back_;
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::reverse_iterator Deque<T, Allocator>::rbegin() noexcept
{
  return reverse_iterator(end());
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_reverse_iterator Deque<T, Allocator>::rbegin() const noexcept
{
  return const_reverse_iterator(end());
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_reverse_iterator Deque<T, Allocator>::crbegin() const noexcept
{
  return const_reverse_iterator(end());
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::reverse_iterator Deque<T, Allocator>::rend() noexcept
{
  return reverse_iterator(begin());
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_reverse_iterator Deque<T, Allocator>::rend() const noexcept
{
  return const_reverse_iterator(begin());
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::const_reverse_iterator Deque<T, Allocator>::crend() const noexcept
{
  return const_reverse_iterator(begin());
}


template<typename T, typename Allocator>
typename Deque<T, Allocator>::size_type Deque<T, Allocator>::next_index(size_type index) const noexcept
{
  return index >= buffer_size_ ? index - buffer_size_ : index;
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::size_type Deque<T, Allocator>::prev_index(size_type index) const noexcept
{
  return index == 0 ? buffer_size_ - 1 : index - 1;
}

template<typename T, typename Allocator>
typename Deque<T, Allocator>::size_type Deque<T, Allocator>::get_new_capacity(size_type required_capacity) const
{
  size_type new_capacity = buffer_size_;
  while (new_capacity < required_capacity) {
    new_capacity <<= 1;
  }
  return new_capacity;
}

template<typename T, typename Allocator>
void Deque<T, Allocator>::reallocate()
{
  size_type new_capacity = get_new_capacity(size_ + 1);
  pointer new_buffer = allocator_traits::allocate(allocator_, new_capacity);

  size_type i = 0;
  try {
    for (; i < size_; ++i) {
      allocator_traits::construct(allocator_, std::addressof(new_buffer[i]), std::move(buffer_[next_index(front_ + i)]));
      allocator_traits::destroy(allocator_, std::addressof(buffer_[next_index(front_ + i)]));
    }
  } catch (...) {
    for (size_type j = 0; j < i; ++j) {
      allocator_traits::destroy(allocator_, std::addressof(new_buffer[j]));
    }
    allocator_traits::deallocate(allocator_, new_buffer, new_capacity);
    throw;
  }

  pointer old_buffer = buffer_;
  size_type old_size = size_;
  size_type old_front = front_;
  size_type old_back = back_;

  buffer_ = new_buffer;
  buffer_size_ = new_capacity;
  size_ = old_size;
  front_ = 0;
  back_ = old_size;

  allocator_traits::deallocate(allocator_, old_buffer, old_size);
}

template<typename T, typename Allocator>
void Deque<T, Allocator>::destroy_elements() noexcept
{
  for (size_type i = 0; i < size_; ++i) {
    allocator_traits::destroy(allocator_,
                              std::addressof(
                                  buffer_[next_index(front_ + i)]));
  }
}
