#pragma once

#include "mtl/mem_manager.h" // IWYU pragma: keep

// The release idioms are macros: after the destructor or the deallocation the game loads again the pointers on the way to the released one
// (DrResMdoSeamWrkBase::release at 0x710087bdb8), which a template that takes the pointer by reference does not do.

// Inferred macro name; macros leave no trace in the binary.
#define MTL_SAFE_DELETE(object)                                                                                                                                                                        \
  do {                                                                                                                                                                                                 \
    if ((object) != nullptr) {                                                                                                                                                                         \
      delete (object);                                                                                                                                                                                 \
      (object) = nullptr;                                                                                                                                                                              \
    }                                                                                                                                                                                                  \
  } while (false)

// Inferred macro name; macros leave no trace in the binary.
#define MTL_SAFE_DELETE_ARRAY(array)                                                                                                                                                                   \
  do {                                                                                                                                                                                                 \
    if ((array) != nullptr) {                                                                                                                                                                          \
      delete[] (array);                                                                                                                                                                                \
      (array) = nullptr;                                                                                                                                                                               \
    }                                                                                                                                                                                                  \
  } while (false)

// Inferred macro name; macros leave no trace in the binary. The work is deleted through `type`, the base class of the member.
#define MTL_SAFE_RELEASE_WORK(type, object)                                                                                                                                                            \
  do {                                                                                                                                                                                                 \
    type *released = (object);                                                                                                                                                                         \
    if (released != nullptr) {                                                                                                                                                                         \
      released->releaseWork();                                                                                                                                                                         \
      delete released;                                                                                                                                                                                 \
      (object) = nullptr;                                                                                                                                                                              \
    }                                                                                                                                                                                                  \
  } while (false)

// Inferred macro name; macros leave no trace in the binary.
#define MTL_SAFE_FREE(block)                                                                                                                                                                           \
  do {                                                                                                                                                                                                 \
    if ((block) != nullptr) {                                                                                                                                                                          \
      mtl::MemManager::deallocate((block), 0, false);                                                                                                                                                  \
      (block) = nullptr;                                                                                                                                                                               \
    }                                                                                                                                                                                                  \
  } while (false)
