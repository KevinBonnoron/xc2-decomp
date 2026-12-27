#pragma once
#include <new>
#include <stddef.h>

#include "anm/anm_animation.h"
#include "anm/anm_array-inl.h"
#include "anm/anm_reference_object.h"
#include "mm_mtl/allocator.h"
#include "types.h"

namespace anm {

class unknown002;

struct ExtraBinding {
  ExtraBinding() : unknown00(nullptr) {}
  explicit ExtraBinding(const SerialiseArg &arg);

  unknown002 *unknown00; // Inferred role: p extra truck; original member name unknown.
  Array<s16> unknown08;  // Inferred role: truck index table; original member name unknown.
};

static_assert(offsetof(ExtraBinding, unknown08) == 0x08, "");
static_assert(sizeof(ExtraBinding) == 0x18, "");

class Binding : public ReferenceObject {
public:
  explicit Binding(mm::mtl::IAllocator *pAllocator);
  explicit Binding(const SerialiseArg &arg);
  ~Binding() override;

  const Animation *m_pAnimation;
  Array<s16> m_indexTable;
  Array<ExtraBinding> unknown30; // Inferred role: extra bindings; original member name unknown.
};

static_assert(offsetof(Binding, m_pAnimation) == 0x18, "");
static_assert(offsetof(Binding, m_indexTable) == 0x20, "");
static_assert(offsetof(Binding, unknown30) == 0x30, "");

// Inferred helper: a binding of the animation with its index table in the same block; original name unknown.
inline Binding *unknown014(Animation *animation, mm::mtl::IAllocator *pAllocator, u32 boneCount) {
  u32 size = boneCount * sizeof(s16) + sizeof(Binding);
  Binding *binding = new (pAllocator->allocate(size, 8)) Binding(pAllocator);
  binding->m_pAnimation = animation;
  animation->addRef();
  // Integer sum: a pointer known non-null would drop asserts which the game keeps where the table is filled.
  binding->m_indexTable.m_pElements = reinterpret_cast<s16 *>(reinterpret_cast<size_t>(binding) + sizeof(Binding));
  binding->m_indexTable.m_size = boneCount;
  return binding;
}

} // namespace anm
