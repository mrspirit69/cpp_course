#include <initializer_list>
#include <memory>

template <typename T, typename Allocator = std::allocator<T>>
class List {
 private:
  struct Node {
    T data;
    Node* prev;
    Node* next;

    Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    Node(T&& value) : data(std::move(value)), prev(nullptr), next(nullptr) {}
  };

 public:
  using value_type = T;
  using allocator_type = Allocator;
  using iterator =
      typename std::allocator_traits<Allocator>::template rebind_alloc<Node>;

  List() : head_(nullptr), tail_(nullptr) {}

  List(size_t count, const T& value = T(), const Allocator& alloc = Allocator())
      : List(alloc) {
    insert_default_initialized(count, value);
  }

  explicit List(size_t count, const Allocator& alloc = Allocator())
      : List(alloc) {
    insert_default_initialized(count);
  }

  List(const List& other)
      : List(std::allocator_traits<Allocator>::
                 select_on_container_copy_construction(other.allocator)) {
    insert_copy(other);
  }

  List(std::initializer_list<T> init, const Allocator& alloc = Allocator())
      : List(alloc) {
    insert_range(init.begin(), init.end());
  }

  ~List() { clear(); }

  List& operator=(const List& other) {
    if (this != &other) {
      if (std::allocator_traits<
              Allocator>::propagate_on_container_copy_assignment::value) {
        allocator_ = other.allocator;
      }
      clear();
      insert_copy(other);
    }
    return *this;
  }

  T& front() { return head_->data; }

  const T& front() const { return head_->data; }

  T& back() { return tail_->data; }

  const T& back() const { return tail_->data; }

  bool empty() const { return head_ == nullptr; }

  size_t size() const {
    size_t count = 0;
    Node* current = head_;
    while (current) {
      ++count;
      current = current->next;
    }
    return count;
  }

  void push_back(const T& value) { insert_back(value); }

  void push_back(T&& value) { insert_back(std::move(value)); }

  void push_front(const T& value) { insert_front(value); }

  void push_front(T&& value) { insert_front(std::move(value)); }

  void pop_back() {
    if (!empty()) {
      Node* node = tail_;
      tail_ = tail_->prev;
      if (tail_) {
        tail_->next = nullptr;
      } else {
        head_ = nullptr;
      }
      destroy_node(node);
    }
  }

  void pop_front() {
    if (!empty()) {
      Node* node = head_;
      head_ = head_->next;
      if (head_) {
        head_->prev = nullptr;
      } else {
        tail_ = nullptr;
      }
      destroy_node(node);
    }
  }

  iterator begin() { return iterator(head_); }

  iterator end() { return iterator(nullptr); }

  iterator cbegin() const { return iterator(head_); }

  iterator cend() const { return iterator(nullptr); }

  iterator rbegin() { return end(); }

  iterator rend() { return begin(); }

 private:
  Node* head_;
  Node* tail_;
  Allocator allocator_;

  void insert_back(const T& value) {
    Node* new_node = create_node(value);
    if (empty()) {
      head_ = new_node;
    } else {
      tail_->next = new_node;
      new_node->prev = tail_;
    }
    tail_ = new_node;
  }

  void insert_back(T&& value) {
    Node* new_node = create_node(std::move(value));
    if (empty()) {
      head_ = new_node;
    } else {
      tail_->next = new_node;
      new_node->prev = tail_;
    }
    tail_ = new_node;
  }

  void insert_front(const T& value) {
    Node* new_node = create_node(value);
    if (empty()) {
      tail_ = new_node;
    } else {
      head_->prev = new_node;
      new_node->next = head_;
    }
    head_ = new_node;
  }

  void insert_front(T&& value) {
    Node* new_node = create_node(std::move(value));
    if (empty()) {
      tail_ = new_node;
    } else {
      head_->prev = new_node;
      new_node->next = head_;
    }
    head_ = new_node;
  }

  template <typename... Args>
  Node* create_node(Args&&... args) {
    Node* new_node = std::allocator_traits<Allocator>::allocate(allocator_, 1);
    std::allocator_traits<Allocator>::construct(allocator_, new_node,
                                                std::forward<Args>(args)...);
    return new_node;
  }

  void destroy_node(Node* node) {
    std::allocator_traits<Allocator>::destroy(allocator_, node);
    std::allocator_traits<Allocator>::deallocate(allocator_, node, 1);
  }

  void insert_default_initialized(size_t count, const T& value = T()) {
    for (size_t i = 0; i < count; ++i) {
      insert_back(value);
    }
  }

  void insert_copy(const List& other) {
    Node* current = other.head_;
    while (current) {
      insert_back(current->data);
      current = current->next;
    }
  }

  template <typename InputIt>
  void insert_range(InputIt first, InputIt last) {
    while (first != last) {
      insert_back(*first);
      ++first;
    }
  }

  void clear() {
    Node* current = head_;
    while (current) {
      Node* next = current->next;
      destroy_node(current);
      current = next;
    }
    head_ = nullptr;
    tail_ = nullptr;
  }
};
