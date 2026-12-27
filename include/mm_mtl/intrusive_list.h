#pragma once
#include <stddef.h>

#include <iterator>

#include "mm/mm_std_base.h"

namespace mm {
namespace mtl {

class IntrusiveListNodeBase {
public:
  IntrusiveListNodeBase() {
    unknown08 = this;
    unknown00 = this;
  }

  bool intoNode() const { return unknown00 != this; }

  IntrusiveListNodeBase *unknown00; // Inferred role: next; original member name unknown.
  IntrusiveListNodeBase *unknown08; // Inferred role: prev; original member name unknown.
};

template <typename T> class IntrusiveListNode : public IntrusiveListNodeBase {};

class IntrusiveListBase {
public:
  IntrusiveListBase();
  // User-provided (empty) in the original: the game emits GfGameDepopMeterManager::~GfGameDepopMeterManager (D2) as a
  // function of its own instead of reusing PtrSingleton's, which only happens with a member of non-trivial destructor.
  ~IntrusiveListBase() {}
  int sizeTraverse() const;
  static void linkNode(IntrusiveListNodeBase *node, IntrusiveListNodeBase *position);
  static void unlinkNode(IntrusiveListNodeBase *node);

protected:
  IntrusiveListNodeBase m_head;
  int m_size;
};

template <typename T> class IntrusiveList : public IntrusiveListBase {
public:
  class iterator {
  public:
    typedef std::bidirectional_iterator_tag iterator_category;
    typedef T value_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef T &reference;

    explicit iterator(T *node) : m_node(node) {}

    // The game's std::lower_bound in fw::CameraLayer::push asserts operator->'s line when it reads an element.
    T &operator*() const { return *operator->(); }

    // The assertion lines of the game change the register allocation of the loops over a list.
#line 70
    T *operator->() const {
      MM_ASSERT(m_node);
      return m_node;
    }

    iterator &operator++() {
      m_node = static_cast<T *>(m_node->unknown00);
      return *this;
    }

    iterator &operator--() {
      m_node = static_cast<T *>(m_node->unknown08);
      return *this;
    }

    bool operator==(const iterator &other) const { return m_node == other.m_node; }
    bool operator!=(const iterator &other) const { return m_node != other.m_node; }
    T *get() const { return m_node; }

  private:
    T *m_node;
  };

  iterator begin() { return iterator(static_cast<T *>(m_head.unknown00)); }
  iterator end() { return iterator(static_cast<T *>(&m_head)); }
  iterator begin() const { return iterator(static_cast<T *>(m_head.unknown00)); }
  iterator end() const { return iterator(static_cast<T *>(const_cast<IntrusiveListNodeBase *>(&m_head))); }

  int size() const { return m_size; }
  bool empty() const { return m_head.unknown00 == &m_head; }

  // __LINE__ must be 170 as in the original header: it is the line argument of the assert.
#line 167
  void erase(T *ptr) {
    unlinkNode(ptr);
    m_size--;
    MM_ASSERT(m_size >= 0);
  }

  // __LINE__ must be 170 as in the original header: it is the line argument of the assert.
#line 167
  void pop_front() {
    unlinkNode(m_head.unknown00);
    m_size--;
    MM_ASSERT(m_size >= 0);
  }

  // __LINE__ must be 231 as in the original header: it is the line argument of the assert.
#line 230
  void push_back(T *ptr) {
    MM_ASSERT(ptr);
    linkNode(unknown070(ptr), &m_head);
    m_size++;
  }

  // __LINE__ must be 243 as in the original header: it is the line argument of the assert.
#line 242
  void push_front(T *ptr) {
    MM_ASSERT(ptr);
    linkNode(ptr, m_head.unknown00);
    m_size++;
  }

  // __LINE__ must be 256 as in the original header: it is the line argument of the assert.
#line 255
  iterator insert(iterator position, T *ptr) {
    MM_ASSERT(ptr);
    linkNode(ptr, position.get());
    m_size++;
    return iterator(ptr);
  }

  // __LINE__ must be 268 and 269 as in the original header: they are the line arguments of the asserts.
#line 267
  iterator erase(iterator it) {
    MM_ASSERT(!empty());
    MM_ASSERT(it != end());
    iterator next = it;
    ++next;
    erase(it.get());
    return next;
  }

  // Inferred helper: erases the nodes from first to last with the asserts of erase on each one; clear only matches
  // through it (end() passed as an argument). Original name unknown.
  iterator unknown001(iterator first, iterator last) {
    while (first != last) {
      first = erase(first);
    }
    return last;
  }

  // Named after ptlib::IntrusiveList<T>::clear, a game symbol whose code is the same loop.
  void clear() { unknown001(begin(), end()); }

  // Inferred helper: iterator to ptr between first and last, last when the range does not hold it; original name
  // unknown. __LINE__ must be 317 as in the original header: it is the line argument of the assert
  // (GmkSquadManager::addGmkSquad evaluates begin() before it).
#line 316
  iterator unknown002(iterator first, iterator last, T *ptr) {
    MM_ASSERT(ptr);
    while (first != last) {
      if (first.get() == ptr) {
        return first;
      }
      ++first;
    }
    return last;
  }

private:
  // Inferred helpers: an element as the node it links, through its node class when it has one; original name unknown.
  template <typename U> static IntrusiveListNode<U> *unknown070(IntrusiveListNode<U> *node) { return node; }
  static IntrusiveListNodeBase *unknown070(IntrusiveListNodeBase *node) { return node; }
};

} // namespace mtl
} // namespace mm
