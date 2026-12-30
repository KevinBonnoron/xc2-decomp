#include "nn/init.h"

#include <errno.h>
#include <new>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "nn/mem.h"

namespace nn {
namespace init {
namespace detail {

// Inferred heap range, original name unknown. InitializeAllocator (0x71009a9c08) stores both arguments together; malloc tests the second word.
struct unknown001 {
  void *unknown00;  // Inferred role: heap address; original member name unknown.
  size_t unknown08; // Inferred role: heap size; original member name unknown.
};

// Inferred storage, original names unknown. GetAllocator returns 0x7101bd9e68 even before InitializeAllocator constructs the object there.
alignas(mem::StandardAllocator) static unsigned char g_unknown002[sizeof(mem::StandardAllocator)];
static unknown001 g_unknown003;

// Inferred role: report a failed allocation to the C runtime; original name unknown.
static void *unknown004(void *address) {
  if (address == nullptr) {
    errno = ENOMEM;
  }
  return address;
}

} // namespace detail

void InitializeAllocator(void *address, size_t size) {
  auto *allocator = new (detail::g_unknown002) mem::StandardAllocator;
  allocator->Initialize(address, size);
  detail::g_unknown003.unknown00 = address;
  detail::g_unknown003.unknown08 = size;
}

mem::StandardAllocator *GetAllocator() { return reinterpret_cast<mem::StandardAllocator *>(detail::g_unknown002); }

namespace detail {

void *DefaultAllocatorForThreadLocal(size_t size, size_t alignment) {
  if (g_unknown003.unknown08 != 0) {
    return GetAllocator()->Allocate(size, alignment);
  }
  return nullptr;
}

void DefaultDeallocatorForThreadLocal(void *address, size_t) {
  if (address != nullptr) {
    GetAllocator()->Free(address);
  }
}

} // namespace detail
} // namespace init
} // namespace nn

extern "C" void *malloc(size_t size) {
  if (nn::init::detail::g_unknown003.unknown08 == 0) {
    return nullptr;
  }
  return nn::init::detail::unknown004(nn::init::GetAllocator()->Allocate(size));
}

extern "C" void free(void *address) {
  if (address != nullptr) {
    nn::init::GetAllocator()->Free(address);
  }
}

extern "C" void *calloc(size_t num, size_t size) {
  size_t total = size * num;
  void *address = malloc(total);
  if (address != nullptr) {
    memset(address, 0, total);
  } else {
    errno = ENOMEM;
  }
  return address;
}

extern "C" void *realloc(void *address, size_t size) {
  if (nn::init::detail::g_unknown003.unknown08 == 0) {
    return nullptr;
  }
  return nn::init::detail::unknown004(nn::init::GetAllocator()->Reallocate(address, size));
}

extern "C" void *aligned_alloc(size_t alignment, size_t size) {
  if (nn::init::detail::g_unknown003.unknown08 == 0) {
    return nullptr;
  }
  return nn::init::detail::unknown004(nn::init::GetAllocator()->Allocate(size, alignment));
}

extern "C" size_t malloc_usable_size(void *address) {
  if (address == nullptr) {
    errno = ENOMEM;
    return 0;
  }
  return nn::init::GetAllocator()->GetSizeOf(address);
}
