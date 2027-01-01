#pragma once
#include "mtl/alloc_handle.h"
#include "mtl/mem_release.h"

namespace ml {

template <typename T> class _reslist_base;

// Name and template shape from the symbols of the sibling build Xenoblade Chronicles: Definitive Edition
// (ml::_reslist_iterator<xefb::TrailPoint, xefb::TrailPoint&, xefb::TrailPoint*>, _ZN4xefb13CTrailHermite6createEPKN2ml17_reslist_iteratorINS_10TrailPointERS3_PS3_EE);
// the members are inferred from DevGraph::removeCb (0x7100713dd4), whose loop only matches when the next node is
// copied through an iterator: the erase then reloads the links of the node instead of reusing that copy.
template <typename T, typename Ref, typename Ptr> class _reslist_iterator {
public:
  typedef typename _reslist_base<T>::Node Node;

  _reslist_iterator(Node *node) : unknown00(node) {}

  Ref operator*() const { return unknown00->value; }

  _reslist_iterator &operator++() {
    unknown00 = unknown00->getNext();
    return *this;
  }

  _reslist_iterator &operator--() {
    unknown00 = unknown00->getPrev();
    return *this;
  }

  _reslist_iterator operator++(int) {
    _reslist_iterator previous = *this;
    unknown00 = unknown00->getNext();
    return previous;
  }

  bool operator==(const _reslist_iterator &other) const { return unknown00 == other.unknown00; }
  bool operator!=(const _reslist_iterator &other) const { return unknown00 != other.unknown00; }

  Node *unknown00; // Inferred role: current node; original member name unknown.
};

template <typename T> class _reslist_base {
public:
  // Inferred role: node base; original type name unknown.
  struct unknown001 {
    unknown001 *next;
    unknown001 *prev;
  };

  struct Node : unknown001 {
    Node *getNext() const { return static_cast<Node *>(this->next); }
    Node *getPrev() const { return static_cast<Node *>(this->prev); }

    T value;
  };

  _reslist_base() : m_pool(nullptr), m_capacity(0), m_size(0), m_isExternal(false) {
    m_end = &m_root;
    m_root.next = &m_root;
    m_root.prev = &m_root;
  }

  virtual ~_reslist_base() {
    clear();
    if (!m_isExternal) {
      MTL_SAFE_DELETE_ARRAY(m_pool);
    }
  }

  Node *begin() const { return static_cast<Node *>(m_end->next); }
  Node *end() const { return static_cast<Node *>(m_end); }
  int size() const { return m_size; }

  typedef _reslist_iterator<T, T &, T *> iterator;

  void release() {
    clear();
    if (!m_isExternal) {
      MTL_SAFE_DELETE_ARRAY(m_pool);
    }
    m_capacity = 0;
  }

  void create(int capacity, mtl::ALLOC_HANDLE handle) {
    m_pool = new (handle) Node[capacity];
    for (int i = 0; i < capacity; i++) {
      m_pool[i].next = nullptr;
    }
    m_capacity = capacity;
  }

  void push_back(const T &value) {
    unknown001 *last = end();
    int index = 0;
    while (index < m_capacity && m_pool[index].next != nullptr) {
      index++;
    }
    Node *node = &m_pool[index];
    node->value = value;
    node->next = last;
    node->prev = last->prev;
    last->prev->next = node;
    last->prev = node;
    m_size++;
  }

  // Inferred: no game symbol (inlined). ScnPoolObj::release(ScnObj *) (0x7100740acc) and release(u16) (0x7100754a3c) link the new node
  // before the position their search returned: the links of that node are read through the iterator, which push_back (links read through
  // the end node) does not give.
  void insert(iterator position, const T &value) {
    int index = 0;
    while (index < m_capacity && m_pool[index].next != nullptr) {
      index++;
    }
    Node *node = &m_pool[index];
    node->value = value;
    node->next = position.unknown00;
    node->prev = position.unknown00->prev;
    position.unknown00->prev->next = node;
    position.unknown00->prev = node;
    m_size++;
  }

  // WorkCpu::entryJobThread (0x7100772efc) matches only with a node position passed through this overload: with the conversion to an
  // iterator at the call it has 220 instructions against 231.
  void insert(Node *position, const T &value) { insert(iterator(position), value); }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match
  // proves; rename if a sibling build gives a symbol. User: WorkObj::wkEntryChild (0x710076cc5c). Both arms link before the node after
  // `position`: the game tests for the end node and keeps both. Forms tried without the match, all 140 instructions against 147: the
  // same test written in wkEntryChild, and push_back(value) or insert(end(), value) in the first arm.
  void insertAfter(iterator position, const T &value) {
    Node *next = position.unknown00->getNext();
    if (next == m_end) {
      insert(static_cast<Node *>(m_end), value);
    } else {
      insert(next, value);
    }
  }

  void erase(iterator position) {
    Node *next = position.unknown00->getNext();
    Node *prev = position.unknown00->getPrev();
    prev->next = next;
    next->prev = prev;
    position.unknown00->next = nullptr;
    m_size--;
  }

  // The value is taken by value: WinView::detachRenderWork (0x71007661c8) loads the wid of its argument once before the loop; with a
  // reference the load stays in the loop and the loop is rotated differently. Its type is its own parameter because
  // WinView::detachWorkEvent (0x7100766550) compares a `const IWorkEvent *` with the `IWorkEvent *` entries, no cast needed.
  template <typename U> void remove(U value) {
    iterator first = begin();
    iterator last = end();
    while (first != last) {
      iterator next = first;
      ++next;
      if (*first == value) {
        erase(first);
      }
      first = next;
    }
  }

  void clear() {
    Node *node = begin();
    while (node != end()) {
      Node *next = node->getNext();
      node->next = nullptr;
      node = next;
    }
    node->next = node;
    m_end->prev = m_end;
    m_size = 0;
  }

  unknown001 *m_end;
  Node m_root;
  Node *m_pool;
  int m_capacity;
  int m_size;
  bool m_isExternal;
};

template <typename T> class reslist : public _reslist_base<T> {};

} // namespace ml
