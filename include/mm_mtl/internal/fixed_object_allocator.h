#pragma once
#include <new>
#include <stddef.h>

#include "mm/mm_std_base.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/construct.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"

namespace mm {
namespace mtl {

template <typename T, size_t N> class FixedObjectAllocator {
public:
  // The game clears the used-slot bits after storing the counters (MemManager::initialize 0x710077ef28): a separate 64-byte clear instead of a memset merged with m_allocated.
  FixedObjectAllocator() : m_allocated(0), m_capacity(N) { unknown001.clear(); }

  ~FixedObjectAllocator() {
    for (u32 i = 0; i < m_capacity; i++) {
      destroySlot(i);
    }
    m_allocated = 0;
  }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a
  // sibling build gives a symbol. User: DevFileTh::Impl::~Impl (0x7100730bbc). Tried without it: the same statements in the loop of the destructor,
  // where clang inlines ~T and then leaves the whole destructor out of line in the user.
  void destroySlot(u32 i) {
    if (unknown001.unknown005(i)) {
      unknown002(i)->~T();
      unknown001.set(i, false);
    }
  }

  void clear() {
    for (u32 i = 0; i < m_capacity; i++) {
      if (unknown001.unknown005(i)) {
        destruct(unknown002(i));
        unknown001.set(i, false);
      }
    }
    m_allocated = 0;
  }

  // Compared as unit pointers: byte pointers swap the operands of both compares in deallocate (0x71007329d8).
  // The assert lines of the game: their constants change the instruction encoding.
#line 82
  bool valid_pointer(const T *p) const { return reinterpret_cast<const Unit *>(p) <= unknown00 + ARRAY_COUNT(unknown00) && unknown00 <= reinterpret_cast<const Unit *>(p); }

  // Inferred role: slot index of an object; original name unknown.
  u32 unknown003(const T *p) const {
    MM_ASSERT(valid_pointer(p));
    u32 offset = reinterpret_cast<const u8 *>(p) - reinterpret_cast<const u8 *>(unknown00);
    return offset / static_cast<u32>(sizeof(T));
  }

  // Inferred role: address of a slot in the object storage; original name unknown.
  T *unknown002(u32 i) { return reinterpret_cast<T *>(&unknown00[i * static_cast<u32>(sizeof(T)) / sizeof(Unit)]); }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // FixedObjectAllocator<FileHandleTh, 640>::allocate (0x7100732c5c) reads m_capacity by register offset for the assert and computes its address again for the loop.
  // With the assert in allocate, direct access, a capacity getter and a word-limit helper all share the address (107 instructions instead of 109).
#line 117
  bool full() const {
    MM_ASSERT(m_allocated <= m_capacity);
    return m_allocated == N;
  }

  T *allocate() {
    if (!full()) {
      for (u32 word = 0; word < (N + 31) / 32; word++) {
        if (unknown001.unknown001(word) != 0xffffffff) {
          u32 last = word * 32 + 32;
          if (last > m_capacity) {
            last = m_capacity;
          }
          for (u32 i = word * 32; i < last; i++) {
            if (!unknown001.test(i)) {
              T *object = unknown002(i);
              if (object != nullptr) {
                new (object) T;
                unknown001.set(i);
                m_allocated++;
#line 193
                MM_ASSERT(m_allocated <= m_capacity);
                return object;
              }
            }
          }
        }
      }
    }
    return nullptr;
  }

#line 209
  void deallocate(T *p) {
    if (p != nullptr) {
      MM_ASSERT(m_allocated > 0);
      u32 index = unknown003(p);
      destruct(p);
      unknown001.set(index, false);
      m_allocated--;
    }
  }

  // Storage unit of the alignment of T: the game addresses the slot it destroys in these units (`uxtw #4` at 0x7100731120).
  typedef typename FixedVectorUnit<alignof(T)>::type Unit;

  alignas(T) Unit unknown00[sizeof(T) * N / sizeof(Unit)]; // Inferred role: object storage; original member name unknown.
  unknown027<N> unknown001;                                // Inferred role: used-slot bitflag; original member name unknown (offset depends on N).
  u32 m_allocated;
  u32 m_capacity;
};

// __builtin_offsetof: the comma of the template arguments would split the arguments of the offsetof macro.
static_assert(__builtin_offsetof(FixedObjectAllocator<u32, 16>, unknown001) == 0x40, "");
static_assert(__builtin_offsetof(FixedObjectAllocator<u32, 16>, m_allocated) == 0x44, "");
static_assert(__builtin_offsetof(FixedObjectAllocator<u32, 16>, m_capacity) == 0x48, "");
static_assert(sizeof(FixedObjectAllocator<u32, 16>) == 0x4c, "");

} // namespace mtl
} // namespace mm
