#pragma once
#include <iostream>

template <typename T, typename Allocator = std::allocator<T>>
class List {
 private:
  struct BaseNode {
    BaseNode* prev;
    BaseNode* next;

    BaseNode() : prev(this), next(this) {}
  };

  BaseNode minor_node_;

  struct Node : BaseNode {
    T value;
    Node() = default;

    Node(const T& value) : value(value) {}
  };

  size_t size_;
  void add_elements(const List& arg_list);
  void swap(List<T, Allocator>& arg_list) noexcept;
  void put_after(Node* ptr, const T& value) {
    Node* tmp = node_alloc_traits::allocate(alloc_n_, 1);
    node_alloc_traits::construct(alloc_n_, tmp, value, ptr, ptr->front);

    ptr->front = tmp;
    tmp->front->back = tmp;
    ++sz_;
  }
  void put_after(Node* ptr, T&& value) {
    Node* tmp = node_alloc_traits::allocate(alloc_n_, 1);
    node_alloc_traits::construct(alloc_n_, tmp, std::move(value), ptr,
                                 ptr->front);

    ptr->front = tmp;
    tmp->front->back = tmp;

    ++sz_;
  }

 public:
  using value_type = T;
  using allocator_type = Allocator;
  using kalloc_traits = std::allocator_traits<Allocator>;
  using inner_allocator_type =
      typename kalloc_traits::template rebind_alloc<Node>;
  template <bool IsConst>
  class CommonIterator;

  using alloc_traits = std::allocator_traits<inner_allocator_type>;
  List() noexcept;
  List(size_t size);
  List(size_t size, const T& value);
  List(const Allocator& allocator) noexcept;
  explicit List(size_t count, const Allocator& allocator);
  List(size_t size, const T& value, const Allocator& allocator);
  List(std::initializer_list<T> init, const Allocator& alloc = Allocator());
  List(const List& other_list);
  ~List() noexcept;
  List& operator=(const List& arg_list);

  const inner_allocator_type& get_allocator() const;

  bool empty() const noexcept;
  size_t size() const noexcept;

  using iterator = CommonIterator<false>;
  using const_iterator = CommonIterator<true>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  template <typename... Args>
  iterator emplace(const_iterator iter, const Args&... args);

  template <typename... Args>
  iterator insert(const_iterator iter, const Args&... args);
  iterator erase(const_iterator iter) noexcept;

  void push_back(const T& value);
  void push_back();
  void push_back(T&& value);
  void push_front(const T& value);
  void push_front(T&& value);
  void pop_back() noexcept;
  void pop_front() noexcept;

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

  T& front() { return minor_node_->prev; }
  const T& front() const { return *(minor_node_->prev); }
  T& back() { return minor_node_->next; }
  const T& back() const { return *(minor_node_->next); }

 private:
  iterator begin_, end_;
  inner_allocator_type allocator_;
};

template <typename T, typename Allocator>
List<T, Allocator>::List() noexcept
    : size_(0), begin_(&minor_node_), end_(&minor_node_) {}

template <typename T, typename Allocator>
List<T, Allocator>::List(size_t size) : List<T, Allocator>() {
  try {
    while (size-- > 0) {
      push_back();
    }
  } catch (...) {
    while (size_ > 0) {
      pop_back();
    }
    throw;
  }
}

template <typename T, typename Allocator>
List<T, Allocator>::List(size_t size, const T& value) : List<T, Allocator>() {
  try {
    while (size-- > 0) {
      push_back(value);
    }
  } catch (...) {
    while (size_ > 0) {
      pop_back();
    }
    throw;
  }
}

template <typename T, typename Allocator>
List<T, Allocator>::List(const Allocator& allocator) noexcept
    : allocator_(allocator),
      size_(0),
      begin_(&minor_node_),
      end_(&minor_node_) {}

template <typename T, typename Allocator>
List<T, Allocator>::List(size_t count, const Allocator& allocator)
    : List<T, Allocator>(allocator) {
  try {
    while (count > 0) {
      push_back();
      --count;
    }
  } catch (...) {
    while (size_ > 0) {
      pop_back();
    }
    throw;
  }
}

template <typename T, typename Allocator>
List<T, Allocator>::List(size_t size, const T& value,
                         const Allocator& allocator)
    : List<T, Allocator>(size, allocator) {
  for (auto it = begin_; it != end_; ++it) {
    try {
      *it = value;
    } catch (...) {
      while (size_ > 0) {
        pop_back();
      }
      throw;
    }
  }
}

template <typename T, typename Allocator>
void List<T, Allocator>::add_elements(const List<T, Allocator>& arg_list) {
  for (auto it = arg_list.begin(); it != arg_list.end(); ++it) {
    try {
      push_back(*it);
    } catch (...) {
      while (size_ > 0) {
        pop_back();
      }
      throw;
    }
  }
}

template <typename T, typename Allocator>
List<T, Allocator>::List(const List& other_list)
    : List(alloc_traits ::select_on_container_copy_construction(
          other_list.allocator_)) {
  add_elements(other_list);
}

template <typename T, typename Allocator>
List<T, Allocator>::List(std::initializer_list<T> init, const Allocator& alloc)
    : allocator_(alloc) {
  try {
    for (auto iter = init.begin(); iter != init.end(); ++iter) {
      push_back(*iter);
    }
  } catch (...) {
    while (size_ > 0) {
      pop_back();
    }
    throw;
  }
}

template <typename T, typename Allocator>
List<T, Allocator>::~List() noexcept {
  while (size_ > 0) {
    pop_back();
  }
}

template <typename T, typename Allocator>
void List<T, Allocator>::swap(List<T, Allocator>& arg_list) noexcept {
  std::swap(minor_node_, arg_list.minor_node_);
  std::swap(minor_node_.prev->next, arg_list.minor_node_.prev->next);
  std::swap(minor_node_.next->prev, arg_list.minor_node_.next->prev);
  std::swap(size_, arg_list.size_);
  std::swap(begin_, arg_list.begin_);
  std::swap(allocator_, arg_list.allocator_);
}

template <typename T, typename Allocator>
List<T, Allocator>& List<T, Allocator>::operator=(const List& arg_list) {
  List<T, Allocator> tmp_list(arg_list);
  if (alloc_traits::propagate_on_container_copy_assignment::value) {
    tmp_list.allocator_ = arg_list.allocator_;
  }
  tmp_list.add_elements(arg_list);
  swap(tmp_list);
  return *this;
}

template <typename T, typename Allocator>
const typename List<T, Allocator>::inner_allocator_type&
List<T, Allocator>::get_allocator() const {
  return allocator_;
}

template <typename T, typename Allocator>
size_t List<T, Allocator>::size() const noexcept {
  return size_;
}

template <typename T, typename Allocator>
bool List<T, Allocator>::empty() const noexcept {
  return size_ == 0;
}

template <typename T, typename Allocator>
template <typename... Args>
typename List<T, Allocator>::iterator List<T, Allocator>::emplace(
    List::const_iterator iter, const Args&... args) {
  auto ptr = reinterpret_cast<BaseNode*>(alloc_traits::allocate(allocator_, 1));
  try {
    alloc_traits::construct(allocator_, reinterpret_cast<Node*>(ptr), args...);
  } catch (...) {
    alloc_traits::deallocate(allocator_, reinterpret_cast<Node*>(ptr), 1);
    throw;
  }
  ++size_;
  auto cur = ptr;
  auto prev = (iter.get_node())->prev;
  auto next = reinterpret_cast<BaseNode*>(iter.get_node());
  cur->prev = prev;
  cur->next = next;
  prev->next = cur;
  next->prev = cur;
  if (iter == begin_) {
    begin_ = iterator(cur);
  }
  return iterator(cur);
}

template <typename T, typename Allocator>
void List<T, Allocator>::push_back(const T& value) {
  put_after(minor_node_, value);
}

template <typename T, typename Allocator>
void List<T, Allocator>::push_back(T&& value) {
  put_after(minor_node_, std::move(value));
}

template <typename T, typename Allocator>
void List<T, Allocator>::push_back() {
  put_after(minor_node_, T());
}

template <typename T, typename Allocator>
void List<T, Allocator>::push_front(const T& value) {
  emplace(begin_, value);
}

template <typename T, typename Allocator>
void List<T, Allocator>::push_front(T&& value) {
  emplace(begin_, std::move(value));
}

template <typename T, typename Allocator>
void List<T, Allocator>::pop_back() noexcept {
  erase(std::prev(end_));
}

template <typename T, typename Allocator>
void List<T, Allocator>::pop_front() noexcept {
  erase(begin_);
}

template <typename T, typename Allocator>
template <typename... Args>
typename List<T, Allocator>::iterator List<T, Allocator>::insert(
    List::const_iterator iter, const Args&... args) {
  return emplace(iter, args...);
}

template <typename T, typename Allocator>
typename List<T, Allocator>::iterator List<T, Allocator>::erase(
    List::const_iterator iter) noexcept {
  BaseNode* node_to_delete = iter.get_node();
  BaseNode* prev = node_to_delete->prev;
  BaseNode* next = node_to_delete->next;
  prev->next = next;
  next->prev = prev;
  alloc_traits::destroy(allocator_, reinterpret_cast<Node*>(node_to_delete));
  alloc_traits::deallocate(allocator_, reinterpret_cast<Node*>(node_to_delete),
                           1);
  --size_;
  if (iter == begin_) {
    begin_ = iterator(next);
  }
  return iterator(next);
}

template <typename T, typename Allocator>
typename List<T, Allocator>::iterator List<T, Allocator>::begin() noexcept {
  return begin_;
}

template <typename T, typename Allocator>
typename List<T, Allocator>::const_iterator List<T, Allocator>::begin()
    const noexcept {
  return cbegin();
}

template <typename T, typename Allocator>
typename List<T, Allocator>::const_iterator List<T, Allocator>::cbegin()
    const noexcept {
  return static_cast<const_iterator>(begin_);
}

template <typename T, typename Allocator>
typename List<T, Allocator>::iterator List<T, Allocator>::end() noexcept {
  return end_;
}

template <typename T, typename Allocator>
typename List<T, Allocator>::const_iterator List<T, Allocator>::end()
    const noexcept {
  return cend();
}

template <typename T, typename Allocator>
typename List<T, Allocator>::const_iterator List<T, Allocator>::cend()
    const noexcept {
  return static_cast<const_iterator>(end_);
}

template <typename T, typename Allocator>
typename List<T, Allocator>::reverse_iterator
List<T, Allocator>::rbegin() noexcept {
  return reverse_iterator(end_);
}

template <typename T, typename Allocator>
typename List<T, Allocator>::const_reverse_iterator List<T, Allocator>::rbegin()
    const noexcept {
  return crbegin();
}

template <typename T, typename Allocator>
typename List<T, Allocator>::const_reverse_iterator
List<T, Allocator>::crbegin() const noexcept {
  return const_reverse_iterator(end_);
}

template <typename T, typename Allocator>
typename List<T, Allocator>::reverse_iterator
List<T, Allocator>::rend() noexcept {
  return reverse_iterator(begin_);
}

template <typename T, typename Allocator>
typename List<T, Allocator>::const_reverse_iterator List<T, Allocator>::rend()
    const noexcept {
  return crend();
}

template <typename T, typename Allocator>
typename List<T, Allocator>::const_reverse_iterator List<T, Allocator>::crend()
    const noexcept {
  return const_reverse_iterator(begin_);
}

template <typename T, typename Allocator>
template <bool IsConst>
class List<T, Allocator>::CommonIterator {
 private:
  BaseNode* node_;

 public:
  CommonIterator() noexcept;
  CommonIterator(BaseNode* node) noexcept;

  using value_type = T;
  using iterator_category = std::bidirectional_iterator_tag;
  using difference_type = ssize_t;
  using reference = typename std::conditional<IsConst, const T&, T&>::type;
  using pointer = typename std::conditional<IsConst, const T*, T*>::type;

  operator CommonIterator<true>() const noexcept;

  CommonIterator<IsConst> operator--(int) noexcept;
  CommonIterator<IsConst> operator++(int) noexcept;
  CommonIterator<IsConst>& operator--() noexcept;
  CommonIterator<IsConst>& operator++() noexcept;

  reference operator*() const noexcept;
  pointer operator->() const noexcept;

  bool operator==(const CommonIterator<IsConst>& other_iter) const noexcept;
  bool operator!=(const CommonIterator<IsConst>& other_iter) const noexcept;

  BaseNode* get_node() const noexcept;
};

template <typename T, typename Allocator>
template <bool IsConst>
List<T, Allocator>::CommonIterator<IsConst>::CommonIterator() noexcept =
    default;

template <typename T, typename Allocator>
template <bool IsConst>
List<T, Allocator>::CommonIterator<IsConst>::CommonIterator(
    BaseNode* node) noexcept
    : node_(node) {}

template <typename T, typename Allocator>
template <bool IsConst>
List<T, Allocator>::CommonIterator<IsConst>::operator CommonIterator<true>()
    const noexcept {
  return CommonIterator<true>(node_);
}

template <typename T, typename Allocator>
template <bool IsConst>
typename List<T, Allocator>::template CommonIterator<IsConst>&
List<T, Allocator>::CommonIterator<IsConst>::operator--() noexcept {
  node_ = node_->prev;
  return *this;
}

template <typename T, typename Allocator>
template <bool IsConst>
typename List<T, Allocator>::template CommonIterator<IsConst>&
List<T, Allocator>::CommonIterator<IsConst>::operator++() noexcept {
  node_ = node_->next;
  return *this;
}

template <typename T, typename Allocator>
template <bool IsConst>
typename List<T, Allocator>::template CommonIterator<IsConst>
List<T, Allocator>::CommonIterator<IsConst>::operator--(int) noexcept {
  CommonIterator<IsConst> tmp(*this);
  --(*this);
  return tmp;
}

template <typename T, typename Allocator>
template <bool IsConst>
typename List<T, Allocator>::template CommonIterator<IsConst>
List<T, Allocator>::CommonIterator<IsConst>::operator++(int) noexcept {
  CommonIterator<IsConst> tmp(*this);
  ++(*this);
  return tmp;
}

template <typename T, typename Allocator>
template <bool IsConst>
typename List<T, Allocator>::template CommonIterator<IsConst>::reference
List<T, Allocator>::CommonIterator<IsConst>::operator*() const noexcept {
  return reinterpret_cast<Node*>(node_)->value;
}

template <typename T, typename Allocator>
template <bool IsConst>
typename List<T, Allocator>::template CommonIterator<IsConst>::pointer
List<T, Allocator>::CommonIterator<IsConst>::operator->() const noexcept {
  return &(operator*());
};

template <typename T, typename Allocator>
template <bool IsConst>
bool List<T, Allocator>::CommonIterator<IsConst>::operator==(
    const List<T, Allocator>::CommonIterator<IsConst>& other_iter)
    const noexcept {
  return (node_ == other_iter.node_);
}

template <typename T, typename Allocator>
template <bool IsConst>
bool List<T, Allocator>::CommonIterator<IsConst>::operator!=(
    const List<T, Allocator>::CommonIterator<IsConst>& other_iter)
    const noexcept {
  return !(*this == other_iter);
}

template <typename T, typename Allocator>
template <bool IsConst>
typename List<T, Allocator>::BaseNode*
List<T, Allocator>::CommonIterator<IsConst>::get_node() const noexcept {
  return reinterpret_cast<BaseNode*>(node_);
}