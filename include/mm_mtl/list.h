#pragma once
#include <new>
#include <stddef.h>

#include "mm/mm_std_base.h"
#include "mm_mtl/allocator.h"

namespace mm {
namespace mtl {

template <typename T> class _ReslistBase;

// Name from the game symbol _ZN2gf10GfComSound10eraseCacheEN2mm3mtl17_reslist_iteratorINS0_9SoundInfoERS4_PS4_EE, whose parameter is the iterator of List<SoundInfo>
// (_reslist_iterator<T, T &, T *>); the node type is the one of the list, as in ml::_reslist_iterator (include/ml/reslist.h).
template <typename T, typename Ref, typename Ptr> class _reslist_iterator {
public:
  typedef typename _ReslistBase<T>::Node Node;

  _reslist_iterator(Node *node, _ReslistBase<T> *list) : m_node(node) {}
  _reslist_iterator(const _reslist_iterator &other) : m_node(other.m_node) {}
  _reslist_iterator &operator=(const _reslist_iterator &other) {
    m_node = other.m_node;
    return *this;
  }

  Ref operator*() const { return m_node->m_value; }

  _reslist_iterator &operator++() {
    m_node = m_node->m_next;
    return *this;
  }

  bool operator==(const _reslist_iterator &other) const { return m_node == other.m_node; }
  bool operator!=(const _reslist_iterator &other) const { return m_node != other.m_node; }

  Node *m_node;
};

template <typename T> class _ReslistBase {
public:
  struct Node {
    Node *m_next;
    Node *m_prev;
    T m_value;
  };

  typedef _reslist_iterator<T, T &, T *> iterator;

  class const_iterator {
  public:
    const_iterator(Node *node, const _ReslistBase *list) : m_node(node), m_list(list) {}

    const T &operator*() const { return m_node->m_value; }

    const_iterator &operator++() {
      m_node = m_node->m_next;
      return *this;
    }

    bool operator==(const const_iterator &other) const { return m_node == other.m_node; }
    bool operator!=(const const_iterator &other) const { return m_node != other.m_node; }

    Node *m_node;
    const _ReslistBase *m_list;
  };

  explicit _ReslistBase(IAllocator *allocator = nullptr) : m_capacity(0), m_size(0), m_allocator(allocator) {
    m_head = &m_terminator;
    m_head->m_next = m_head;
    m_head->m_prev = m_head;
    m_alignment = alignof(Node);
  }
  virtual ~_ReslistBase() { clear(); }

  iterator begin() { return iterator(m_head->m_next, this); }
  iterator end() { return iterator(m_head, this); }
  const_iterator begin() const { return const_iterator(m_head->m_next, this); }
  const_iterator end() const { return const_iterator(m_head, this); }

  int size() const { return m_size; }
  bool empty() const { return m_size == 0; }

  // Inferred role: whether the list uses every reserved node; original name unknown.
  bool unknown002() const { return m_size == (m_capacity > m_size ? m_capacity : m_size); }

  // Inferred role: remove every element but keep the reserved capacity; original name unknown.
  void unknown001() {
    Node *node = begin().m_node;
    while (node != m_head) {
      Node *next = node->m_next;
      destroyNode(node);
      node = next;
    }
    m_head->m_next = m_head;
    m_head->m_prev = m_head;
    m_size = 0;
  }

  void clear() {
    unknown001();
    m_capacity = 0;
  }

  void setAllocator(IAllocator *allocator) {
    if (m_allocator != allocator) {
      clear();
      m_allocator = allocator;
    }
  }

  // __LINE__ must be 169 as in the original header: it is the line argument of the assert.
#line 167
  void reserve(int capacity) {
    MM_ASSERT(m_allocator && "yet setAllocator");
    if (m_capacity < capacity) {
      m_alignment = alignof(Node);
      m_capacity = capacity;
    }
  }

  void push_back(const T &value) {
    Node *position = m_head;
    Node *node = static_cast<Node *>(m_allocator->allocate(sizeof(Node), m_alignment));
    new (&node->m_value) T(value);
    node->m_next = position;
    node->m_prev = position->m_prev;
    position->m_prev->m_next = node;
    position->m_prev = node;
    m_size++;
    if (m_capacity < m_size) {
      m_capacity = m_size;
    }
  }

  // Links the new node before position. fw::ColiManager::Impl::addContactList (0x710015b234) stores the next link from end() and reads the
  // previous one through the argument, which push_back does not give.
  void insert(const iterator &position, const T &value) {
    Node *node = static_cast<Node *>(m_allocator->allocate(sizeof(Node), m_alignment));
    new (&node->m_value) T(value);
    node->m_next = position.m_node;
    node->m_prev = position.m_node->m_prev;
    position.m_node->m_prev->m_next = node;
    position.m_node->m_prev = node;
    m_size++;
    if (m_capacity < m_size) {
      m_capacity = m_size;
    }
  }

  // The iterator to the next element is taken from a copy of the position before the node is unlinked, as IntrusiveList::erase does:
  // fw::SoundSsdBank::removeSource (1.0.0: 0x71001a3c88) loads the next node through that copy and the previous one through the node.
  iterator erase(const iterator &it) {
    if (it == end()) {
      return end();
    }

    iterator result = it;
    ++result;
    Node *node = it.m_node;
    Node *next = node->m_next;
    Node *prev = node->m_prev;
    prev->m_next = next;
    next->m_prev = prev;
    destroyNode(node);
    m_size--;
    return result;
  }

private:
  void destroyNode(Node *node) {
    node->m_value.~T();
    freeNode(node);
  }

  void freeNode(Node *node) {
    if (node != nullptr && node != m_head) {
      m_allocator->deallocate(node);
    }
  }

  Node *m_head;
  Node m_terminator;
  int m_capacity;
  int m_size;
  size_t m_alignment;
  IAllocator *m_allocator;
};

template <typename T> class List : public _ReslistBase<T> {
public:
  explicit List(IAllocator *allocator = nullptr) : _ReslistBase<T>(allocator) {}
};

static_assert(sizeof(List<void *>) == 0x40, "");

} // namespace mtl
} // namespace mm
