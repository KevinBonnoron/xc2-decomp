#pragma once
#include <stddef.h>

#include "mm/mm_std_base.h"
#include "mm_mtl/allocator.h"
#include "types.h"

namespace anm {

struct SerialiseArg {}; // Inferred: deserialising constructors take it and read nothing; the real members are unknown.

class ReferenceObject {
public:
  // The game's assertions in this header sit at fixed lines (0x710096e06c and 0x71009638d8); the directives keep
  // those lines stable whatever the header's layout above them becomes. A line inserted between a directive and its
  // assert would still un-pin it.
#line 34
  explicit ReferenceObject(mm::mtl::IAllocator *pAllocator) : unknown08(0), unknown0a(0xffff), m_pAllocator(pAllocator) { MM_ASSERT(pAllocator); }
#line 15 // Restore the physical numbering for the lines that follow.
  explicit ReferenceObject(const SerialiseArg &arg) {}
  virtual ~ReferenceObject() {}

  s16 getRefCount() const { return unknown08; }

  void addRef() const {
    if (unknown0a) {
      unknown08++;
    }
  }

  void release() const {
    if (unknown0a) {
      if (--unknown08 <= 0) {
#line 82
        MM_ASSERT(m_pAllocator);
#line 30 // Restore the physical numbering for the lines that follow.
        this->~ReferenceObject();
        m_pAllocator->deallocate(const_cast<ReferenceObject *>(this));
      }
    }
  }

  mutable s16 unknown08; // Inferred role: ref count; original member name unknown.
  u16 unknown0a;         // Inferred role: shared; original member name unknown.
  mm::mtl::IAllocator *m_pAllocator;
};

static_assert(offsetof(ReferenceObject, unknown08) == 0x08, "");
static_assert(offsetof(ReferenceObject, unknown0a) == 0x0a, "");
static_assert(offsetof(ReferenceObject, m_pAllocator) == 0x10, "");

// Inferred helper: releases a reference and clears the pointer; original name unknown.
template <typename T> void unknown001(T *&object) {
  if (object != nullptr) {
    object->release();
    object = nullptr;
  }
}

} // namespace anm
