#pragma once
#include <iterator>
#include <type_traits>

#include "mm/mm_std_base.h"
#include "types.h"
#include <new>
#include <stddef.h>

namespace mm {
namespace mtl {

// Inferred role: index type selected by the list capacity; original type name unknown.
template <size_t N, bool IsSmall = (N < 256)> struct unknown068 {
  typedef u16 Type;
};

template <size_t N> struct unknown068<N, true> {
  typedef u8 Type;
};

template <typename T, size_t N> class FixedList {
  typedef typename unknown068<N>::Type Index;

public:
  struct ListNode {
    bool in_list() const { return mIndex != mNext; }

    T mValue;
    Index mIndex;
    Index mNext;
    Index mPrev;
  };

  template <typename V, typename NodePtr> class node_iterator {
  public:
    typedef std::bidirectional_iterator_tag iterator_category;
    typedef typename std::remove_const<V>::type value_type;
    typedef s64 difference_type;
    typedef V *pointer;
    typedef V &reference;

    node_iterator(NodePtr node, FixedList *list) : m_node(node), mList(list) {}

    V &operator*() const {
#line 84
      MM_ASSERT(m_node != 0);
#line 38
      return m_node->mValue;
    }
    V *operator->() const { return &m_node->mValue; }
    node_iterator &operator++() {
      m_node = mList->node(m_node->mNext);
      return *this;
    }
    node_iterator &operator--() {
      m_node = mList->node(m_node->mPrev);
      return *this;
    }

    bool operator==(const node_iterator &other) const { return m_node == other.m_node; }
    bool operator!=(const node_iterator &other) const { return m_node != other.m_node; }

    NodePtr node() const { return m_node; }
    FixedList *list() const { return mList; }

  private:
    NodePtr m_node;
    FixedList *mList;
  };

  typedef node_iterator<T, ListNode *> iterator;
  typedef node_iterator<const T, const ListNode *> const_iterator;

  FixedList() {
    m_num_nodes = 0;
    for (int i = 0; i < N + 1; i++) {
      mFreeIndices[i] = i;
    }
    m_free_index_top = N;
    head()->mPrev = 0;
    head()->mNext = 0;
    head()->mIndex = 0;
  }

  // MemManager::erase (0x7100780620) initializes only the sentinel before assign<const_iterator> (0x71007861bc).
  // assign calls clear, which needs the empty chain and rebuilds the free indices.
  FixedList(const FixedList &other) {
    head()->mPrev = 0;
    head()->mNext = 0;
    head()->mIndex = 0;
    assign(other.begin(), other.end());
  }

#line 74
  ~FixedList() { clear(); }

  iterator begin() { return iterator(node(head()->mNext), this); }
  const_iterator begin() const { return const_iterator(node(head()->mNext), const_cast<FixedList *>(this)); }
  iterator end() { return iterator(head(), this); }
  const_iterator end() const { return const_iterator(head(), const_cast<FixedList *>(this)); }

  int size() const { return m_num_nodes; }
  bool empty() const { return m_num_nodes == 0; }

  T &front() {
    MM_ASSERT(!empty());
    return node(head()->mNext)->mValue;
  }

  T &back() {
    MM_ASSERT(!empty());
    return node(head()->mPrev)->mValue;
  }

  void clear() {
    ListNode *current = node(head()->mNext);
    while (current != head()) {
      current->mValue.~T();
      current = node(current->mNext);
    }
    head()->mPrev = 0;
    head()->mNext = 0;
    head()->mIndex = 0;
    m_num_nodes = 0;
    for (int i = 0; i < N + 1; i++) {
      mFreeIndices[i] = i;
    }
    m_free_index_top = N;
  }

  template <typename Iterator> void assign(Iterator first, Iterator last) {
    clear();
    for (; first != last; ++first) {
      push_back(*first);
    }
  }

  // __LINE__ must be 220 and 224 as in the original header: they are the line arguments of the asserts.
  void push_front(const T &value) {
#line 220
    MM_ASSERT(m_free_index_top > 0);
    Index index = mFreeIndices[m_free_index_top--];
    ListNode *added = node(index);
    new (&added->mValue) T(value);
    added->mIndex = index;
    m_num_nodes++;
#line 224
    MM_ASSERT(m_num_nodes <= N);
    ListNode *first = node(head()->mNext);
    Index prev = first->mPrev;
    added->mPrev = prev;
    node(prev)->mNext = added->mIndex;
    first->mPrev = added->mIndex;
    added->mNext = first->mIndex;
  }

  // __LINE__ must be 241 and 246 as in the original header: they are the line arguments of the asserts.
  void push_back(const T &value) {
#line 241
    MM_ASSERT(m_free_index_top > 0);
    Index index = mFreeIndices[m_free_index_top--];
    // Not node(index): with it EffectManager::RegisterCreateEffect (0x710007b728) gives 233 instructions against 232, the address of mIndex takes a register
    // of its own. The same byte offset inside node() breaks the destructor of FixedList<REGISTER_PROC_DATA, 30> (0x710007c470).
    ListNode *added = reinterpret_cast<ListNode *>(reinterpret_cast<u8 *>(head()) + index * sizeof(ListNode));
    new (&added->mValue) T(value);
    added->mIndex = index;
    m_num_nodes++;
#line 246
    MM_ASSERT(m_num_nodes <= N + 1);
    Index last = head()->mPrev;
    added->mPrev = last;
    node(last)->mNext = added->mIndex;
    head()->mPrev = added->mIndex;
    added->mNext = head()->mIndex;
  }

  // __LINE__ must be 263 as in the original header: it is the line argument of the assert. The new node goes before it.
  void insert(iterator it, const T &value) {
#line 263
    MM_ASSERT(m_free_index_top > 0);
    Index index = mFreeIndices[m_free_index_top--];
    ListNode *added = node(index);
    new (&added->mValue) T(value);
    added->mIndex = index;
    Index prev = it.node()->mPrev;
    added->mPrev = prev;
    node(prev)->mNext = added->mIndex;
    it.node()->mPrev = added->mIndex;
    added->mNext = it.node()->mIndex;
    m_num_nodes++;
  }

  // __LINE__ must be 274, 275 and 276 as in the original header: they are the line arguments of the asserts.
  iterator erase(iterator it) {
#line 274
    MM_ASSERT(!empty());
    MM_ASSERT(it.node()->in_list());
    MM_ASSERT(it.list() == this);
    ListNode *removed = it.node();
    iterator next(it.list()->node(removed->mNext), it.list());
    mFreeIndices[++m_free_index_top] = removed->mIndex;
    node(removed->mPrev)->mNext = removed->mNext;
    node(removed->mNext)->mPrev = removed->mPrev;
    removed->mPrev = removed->mIndex;
    removed->mNext = removed->mIndex;
    m_num_nodes--;
    return next;
  }

  // __LINE__ must be 230 as in the original header: it is the line argument of the assert.
#line 229
  void pop_front() {
    MM_ASSERT(!empty());
    ListNode *removed = node(head()->mNext);
    mFreeIndices[++m_free_index_top] = removed->mIndex;
    node(removed->mPrev)->mNext = removed->mNext;
    node(removed->mNext)->mPrev = removed->mPrev;
    removed->mPrev = removed->mIndex;
    removed->mNext = removed->mIndex;
    m_num_nodes--;
  }

  // The game unlinks the last node without any assert (DrShdLgtGlobalIBL::updateView, 1.0.0: 0x710089451c to 0x710089456c).
  void pop_back() {
    ListNode *removed = node(head()->mPrev);
    mFreeIndices[++m_free_index_top] = removed->mIndex;
    node(removed->mPrev)->mNext = removed->mNext;
    node(removed->mNext)->mPrev = removed->mPrev;
    removed->mPrev = removed->mIndex;
    removed->mNext = removed->mIndex;
    m_num_nodes--;
  }

private:
  ListNode *node(int index) { return reinterpret_cast<ListNode *>(mBuffer) + index; }
  const ListNode *node(int index) const { return reinterpret_cast<const ListNode *>(mBuffer) + index; }
  ListNode *head() { return reinterpret_cast<ListNode *>(mBuffer); }
  const ListNode *head() const { return reinterpret_cast<const ListNode *>(mBuffer); }

  // Inferred role: storage unit selected by the node alignment; original type name unknown.
  // Evidence: the clear() loop of the FixedList<u32, 32> (8 byte nodes) in gf::GfAssetManager::~GfAssetManager only matches the game when the
  // buffer is not a byte array (with a byte array clang rotates that loop); the buffer has the element type of the node alignment.
  template <size_t Align, bool Unused = true> struct unknown069 {
    typedef u8 Unit;
  };

  template <bool Unused> struct unknown069<4, Unused> {
    typedef u32 Unit;
  };

  template <bool Unused> struct unknown069<8, Unused> {
    typedef u64 Unit;
  };

  typedef typename unknown069<alignof(ListNode)>::Unit Unit;

  alignas(ListNode) Unit mBuffer[sizeof(ListNode) * (N + 1) / sizeof(Unit)];
  Index mFreeIndices[N + 1];
  int m_free_index_top;
  int m_num_nodes;
};

static_assert(sizeof(FixedList<u32, 3>::ListNode) == 0x8, "");
static_assert(sizeof(FixedList<u32, 3>) == 0x2c, "");
static_assert(sizeof(FixedList<void *, 16>::ListNode) == 0x10, "");
static_assert(sizeof(FixedList<void *, 16>) == 0x130, "");
static_assert(sizeof(FixedList<u32, 512>::ListNode) == 0xc, "");
static_assert(sizeof(FixedList<u32, 512>) == 0x1c18, "");
static_assert(sizeof(FixedList<void *, 1024>) == 0x4820, "");

} // namespace mtl
} // namespace mm
