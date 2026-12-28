#pragma once
#include <math.h>
#include <stddef.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_locomotion.h"
#include "anm/anm_reference_object.h"
#include "types.h"

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace anm {

class Binding;
struct QsTransform;

struct Annotetion {
  f32 unknown00; // Inferred role: frame; original member name unknown.
  u8 _04[0x8 - 0x4];
  const char *unknown08; // Inferred role: name; original member name unknown.
  const char *unknown10; // Inferred role: parameter; original member name unknown.
};

static_assert(sizeof(Annotetion) == 0x18, "");

// Inferred role: an empty second base of AnimationObject; original type name unknown.
// Evidence: the vtables of CubicAnimation, EmptyAnimation and FootPlacementIKSolver point to anm::AnimationObject::~AnimationObject (base
// destructor, 1.0.0: 0x710094d714), a single `ret`, whereas Clang aliases the destructor of a class to its base's when only one base has a
// non-trivial destructor. The body `{ ; }` keeps the destructor too, but it then stores the vtable pointer (5 instructions against 1).
class unknown019 {
public:
  ~unknown019() {}
};

class AnimationObject : public ReferenceObject, public unknown019 {
public:
  explicit AnimationObject(mm::mtl::IAllocator *pAllocator) : ReferenceObject(pAllocator) {}
  explicit AnimationObject(const SerialiseArg &arg) : ReferenceObject(arg) {}
  ~AnimationObject() override {}
};

class Animation : public AnimationObject {
public:
  explicit Animation(mm::mtl::IAllocator *pAllocator)
      : AnimationObject(pAllocator), unknown18(nullptr), unknown21(0), unknown22(0), unknown23(0), unknown24(0.0f), unknown28(0.0f), unknown2c(0), unknown30(SerialiseArg()), unknown40(nullptr) {}
  explicit Animation(const SerialiseArg &arg) : AnimationObject(arg), unknown30(arg) {}
  virtual s32 getImplType() const = 0;
  virtual void sampleTrucks(f32 time, const Binding &binding, QsTransform *transforms) const = 0;

  virtual bool getExtractMotion(f32 time, QsTransform *transform) const {
    if (unknown40 == nullptr) {
      return false;
    }
    unknown40->getReference(time, transform);
    return true;
  }

  virtual bool getDeltaExtractMotion(f32 previousTime, f32 time, bool looped, QsTransform *transform) const {
    if (unknown40 == nullptr) {
      return false;
    }
    unknown40->getDeltaReference(previousTime, time, 0.0f, unknown28 * (unknown2c - 1), looped, transform);
    return true;
  }

  // Inferred helper: converts a time to a frame, looped or clamped to the last frame; original name unknown.
  f32 unknown010(f32 time) const {
    f32 frame = unknown24 * time;
    u8 playMode = unknown22;
    f32 last = unknown2c - 1;
    if (playMode == 0) {
      return fmodf(frame, last);
    }
    if (frame < 0.0f) {
      return 0.0f;
    }
    if (frame > last) {
      return last;
    }
    return frame;
  }

  const char *unknown18;       // Inferred role: name; original member name unknown.
  s8 unknown20;                // Inferred role: impl type tag; original member name unknown.
  u8 unknown21;                // Inferred role: unknown; original member name unknown.
  u8 unknown22;                // Inferred role: play mode; original member name unknown.
  u8 unknown23;                // Inferred role: blend hint; original member name unknown.
  f32 unknown24;               // Inferred role: fps; original member name unknown.
  f32 unknown28;               // Inferred role: inv fps; original member name unknown.
  u32 unknown2c;               // Inferred role: frame count; original member name unknown.
  Array<Annotetion> unknown30; // Inferred role: annotations; original member name unknown.
  Locomotion *unknown40;       // Inferred role: p locomotion; original member name unknown.
};

static_assert(offsetof(Animation, unknown18) == 0x18, "");
static_assert(offsetof(Animation, unknown20) == 0x20, "");
static_assert(offsetof(Animation, unknown30) == 0x30, "");
static_assert(offsetof(Animation, unknown2c) == 0x2c, "");
static_assert(offsetof(Animation, unknown40) == 0x40, "");

} // namespace anm
