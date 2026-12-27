#pragma once
#include <new>

#include "framework/memory/framework_memory.h"
#include "framework/object/component_object.h"
#include "framework/object/updatable_manager.h"
#include "framework/object/updatable_object_factory.h"
#include "framework/pointer_map.h"
#include "mm_mtl/allocator.h"
#include "types.h"

namespace fw {
class UpdatableObject;

// The game defines the component creation in this header (the line argument 23 and the file name of its operator new call, 1.0.0: users::MessageTestApplet::initialize 0x71006fb8d8).
#line 23
template <typename T> T *ComponentObject::unknown001() { return new (FrameworkMemory::getAllocator(5), alignof(T), __FILE__, __LINE__) T; }

template <typename T> T *UpdatableObjectFactory::unknown001(u32 group, u32 layer) {
  UpdatableObjectFactory *factory = get();
  void *memory = factory->unknown08->allocate(sizeof(T), 8);
  HandlePtr<UpdatableObject> handle = factory->m_updatableObjectManager->registPointer(group, memory);
  T *object = new (memory) T(group, handle, layer);
  factory->m_updatableObjectManager->registObject(group, object);
  object->initialize();
  return object;
}

} // namespace fw
