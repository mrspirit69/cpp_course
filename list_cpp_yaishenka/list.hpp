#include <memory>
#include <initializer_list>

template<typename T, typename Allocator = std::allocator<T>>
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
  using iterator = typename std::allocator_traits<Allocator>::template rebind_alloc<Node>;

  List() : head(nullptr), tail(nullptr) {}

  List(size_t count, const T& value = T(), const Allocator& alloc = Allocator())
      : List(alloc)
  {
    insert_default_initialized(count, value);
  }

  explicit List(size_t count, const Allocator& alloc = Allocator())
      : List(alloc)
  {
    insert_default_initialized(count);
  }

  List(const List& other)
      : List(std::allocator_traits<Allocator>::select_on_container_copy_construction(other.allocator))
  {
    insert_copy(other);
  }

  List(std::initializer_list<T> init, const Allocator& alloc = Allocator())
      : List(alloc)
  {
    insert_range(init.begin(), init.end());
  }

  ~List()
  {
    clear();
  }

  List& operator=(const List& other)
  {
    if (this != &other) {
      if (std::allocator_traits<Allocator>::propagate_on_container_copy_assignment::value) {
        allocator = other.allocator;
      }
      clear();
      insert_copy(other);
    }
    return *this;
  }

  T& front()
  {
    return head->data;
  }

  const T& front() const
  {
    return head->data;
  }

  T& back()
  {
    return tail->data;
  }

  const T& back() const
  {
    return tail->data;
  }

  bool empty() const
  {
    return head == nullptr;
  }

  size_t size() const
  {
    size_t count = 0;
    Node* current = head;
    while (current) {
      ++count;
      current = current->next;
    }
    return count;
  }

  void push_back(const T& value)
  {
    insert_back(value);
  }

  void push_back(T&& value)
  {
    insert_back(std::move(value));
  }

  void push_front(const T& value)
  {
    insert_front(value);
  }

  void push_front(T&& value)
  {
    insert_front(std::move(value));
  }

  void pop_back()
  {
    if (!empty()) {
      Node* node = tail;
      tail = tail->prev;
      if (tail) {
        tail->next = nullptr;
      } else {
        head = nullptr;
      }
      destroy_node(node);
    }
  }

  void pop_front()
  {
    if (!empty()) {
      Node* node = head;
      head = head->next;
      if (head) {
        head->prev = nullptr;
      } else {
        tail = nullptr;
      }
      destroy_node(node);
    }
  }

  iterator begin()
  {
    return iterator(head);
  }

  iterator end()
  {
    return iterator(nullptr);
  }

  iterator cbegin() const
  {
    return iterator(head);
  }

  iterator cend() const
  {
    return iterator(nullptr);
  }

 private:
  Node* head;
  Node* tail;
  Allocator allocator;

  void insert_back(const T& value)
  {
    Node* newNode = create_node(value);
    if (empty()) {
      head = newNode;
    } else {
      tail->next = newNode;
      newNode->prev = tail;
    }
    tail = newNode;
  }

  void insert_back(T&& value)
  {
    Node* newNode = create_node(std::move(value));
    if (empty()) {
      head = newNode;
    } else {
      tail->next = newNode;
      newNode->prev = tail;
    }
    tail = newNode;
  }

  void insert_front(const T& value)
  {
    Node* newNode = create_node(value);
    if (empty()) {
      tail = newNode;
    } else {
      head->prev = newNode;
      newNode->next = head;
    }
    head = newNode;
  }

  void insert_front(T&& value)
  {
    Node* newNode = create_node(std::move(value));
    if (empty()) {
      tail = newNode;
    } else {
      head->prev = newNode;
      newNode->next = head;
    }
    head = newNode;
  }

  template<typename... Args>
  Node* create_node(Args&&... args)
  {
    Node* newNode = std::allocator_traits<Allocator>::allocate(allocator, 1);
    std::allocator_traits<Allocator>::construct(allocator, newNode, std::forward<Args>(args)...);
    return newNode;
  }

  void destroy_node(Node* node)
  {
    std::allocator_traits<Allocator>::destroy(allocator, node);
    std::allocator_traits<Allocator>::deallocate(allocator, node, 1);
  }

  void insert_default_initialized(size_t count, const T& value = T())
  {
    for (size_t i = 0; i < count; ++i) {
      insert_back(value);
    }
  }

  void insert_copy(const List& other)
  {
    Node* current = other.head;
    while (current) {
      insert_back(current->data);
      current = current->next;
    }
  }

  template<typename InputIt>
  void insert_range(InputIt first, InputIt last)
  {
    while (first != last) {
      insert_back(*first);
      ++first;
    }
  }

  void clear()
  {
    Node* current = head;
    while (current) {
      Node* next = current->next;
      destroy_node(current);
      current = next;
    }
    head = nullptr;
    tail = nullptr;
  }
};
