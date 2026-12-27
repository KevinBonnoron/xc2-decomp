#pragma once
#include "mm/mm_std_base.h"

namespace mm {
namespace mtl {

class ReferenceObject {
public:
  ReferenceObject() : m_RefCount(0) {}
  virtual ~ReferenceObject() {}

  void addRef() { m_RefCount++; }

  // __LINE__ must be 60 as in the original header: it is the line argument of the assert.
#line 59
  void release() {
    MM_ASSERT(m_RefCount > 0);
    if (--m_RefCount == 0) {
      delete this;
    }
  }

  int getRefCount() const { return m_RefCount; }

private:
  int m_RefCount;
};

template <typename T> void safeRelease(T *&object) {
  if (object != nullptr) {
    object->release();
    object = nullptr;
  }
}

// safeRelease as a macro, for members reached through a subscript: after release() the game reads the path to them again.
// Inferred macro name; macros leave no trace in the binary.
#define MM_SAFE_RELEASE(object)                                                                                                                                                                        \
  do {                                                                                                                                                                                                 \
    if ((object) != nullptr) {                                                                                                                                                                         \
      (object)->release();                                                                                                                                                                             \
      (object) = nullptr;                                                                                                                                                                              \
    }                                                                                                                                                                                                  \
  } while (false)

} // namespace mtl
} // namespace mm
