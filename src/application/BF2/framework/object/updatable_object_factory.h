#pragma once
#include <stddef.h>

#include "mm_mtl/singleton.h"
#include "types.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace fw {

class UpdatableObjectManager;

class UpdatableObjectFactory : public mm::mtl::PtrSingleton<UpdatableObjectFactory> {
public:
  UpdatableObjectFactory(mm::mtl::IAllocator *allocator, UpdatableObjectManager *manager) : unknown08(allocator), m_updatableObjectManager(manager) {}

  // Inferred role: creates, registers and initializes an updatable object of type T (defined in updatable_object_impl.h); original name unknown.
  template <typename T> static T *unknown001(u32 group, u32 layer);

  mm::mtl::IAllocator *unknown08;                   // Inferred role: allocator; original member name unknown.
  UpdatableObjectManager *m_updatableObjectManager; // Inferred role: manager; original member name unknown.
};

static_assert(offsetof(UpdatableObjectFactory, unknown08) == 0x08, "");
static_assert(offsetof(UpdatableObjectFactory, m_updatableObjectManager) == 0x10, "");
static_assert(sizeof(UpdatableObjectFactory) == 0x18, "");

} // namespace fw
