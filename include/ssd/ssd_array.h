#pragma once
#include <stddef.h>

#include "ssd/ssd_allocator.h"

namespace ssd {

template <typename T> class Array {
public:
  Array() : unknown08(0), unknown0c(0), unknown10(nullptr) {}

  virtual ~Array() { unknown001(); }
  void SetArraySize(int size);
  void SetSize(int size);
  // Inferred role: release the element buffer and reset the counts; original name unknown.
  void unknown001() {
    if (unknown10 != nullptr) {
      SoundMemory::allocator_->unknown001(unknown10);
    }
    unknown08 = 0;
    unknown0c = 0;
    unknown10 = nullptr;
  }

  // Inferred role: index of the first element equal to value, or -1; original name unknown.
  int unknown002(T value) const {
    for (int i = 0; i < unknown08; i++) {
      if (unknown10[i] == value) {
        return i;
      }
    }
    return -1;
  }
  // Inferred role: append value, growing the buffer by 16 when it is full; original name unknown.
  void unknown003(T value) {
    int count = unknown08;
    if (unknown0c <= count) {
      SetArraySize(unknown0c + 16);
    }
    unknown10[unknown08] = value;
    unknown08++;
  }
  // Inferred role: append value like unknown003, growing through SetSize; original name unknown.
  void unknown004(const T &value) {
    int count = unknown08;
    if (unknown0c <= count) {
      SetSize(unknown0c + 16);
    }
    unknown10[unknown08] = value;
    unknown08++;
  }

  int unknown08; // Inferred role: element count; original member name unknown.
  int unknown0c; // Inferred role: capacity; original member name unknown.
  T *unknown10;  // Inferred role: elements; original member name unknown.
};

static_assert(offsetof(Array<int>, unknown10) == 0x10, "");

} // namespace ssd
