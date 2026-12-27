#pragma once
#include <stddef.h>

#include "anm/anm_animation.h"
#include "anm/anm_binding.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace anm {

class DynamicBinding : public Binding {
public:
  explicit DynamicBinding(mm::mtl::IAllocator *pAllocator) : Binding(pAllocator), unknown40(pAllocator) { unknown40.reserve(1); }
  ~DynamicBinding() override {
    mm::mtl::IAllocator *allocator = m_pAllocator;
    for (u32 i = 0; i < unknown40.size(); i++) {
      allocator->deallocate(unknown40[i]);
    }
  }

  mm::mtl::Vector<void *> unknown40; // Inferred role: allocations released with the allocator; original member name unknown.
};

static_assert(offsetof(DynamicBinding, unknown40) == 0x40, "");
static_assert(sizeof(DynamicBinding) == 0x68, "");

class DynamicAnimation : public Animation {
public:
  explicit DynamicAnimation(mm::mtl::IAllocator *pAllocator) : Animation(pAllocator), unknown48(nullptr), unknown50(pAllocator) { unknown50.reserve(128); }
  ~DynamicAnimation() override {
    mm::mtl::IAllocator *allocator = m_pAllocator;
    for (u32 i = 0; i < unknown50.size(); i++) {
      allocator->deallocate(unknown50[i]);
    }
  }
  s32 getImplType() const override;
  void sampleTrucks(f32 time, const Binding &binding, QsTransform *transforms) const override;
  bool getExtractMotion(f32 time, QsTransform *transform) const override;
  bool getDeltaExtractMotion(f32 previousTime, f32 time, bool looped, QsTransform *transform) const override;

  Animation *unknown48;              // Inferred role: p animation the calls are forwarded to; original member name unknown.
  mm::mtl::Vector<void *> unknown50; // Inferred role: allocations released with the allocator; original member name unknown.
};

static_assert(offsetof(DynamicAnimation, unknown48) == 0x48, "");
static_assert(offsetof(DynamicAnimation, unknown50) == 0x50, "");
static_assert(sizeof(DynamicAnimation) == 0x78, "");

} // namespace anm
