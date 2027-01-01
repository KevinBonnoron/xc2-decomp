#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "ptlib/math/particle_keyframe_ip.h"
#include "ptlib/particle_math.h"
#include "types.h"

namespace ptlib {
namespace emitter {

class EmitterObj;

// Active extension flags of an ExtObj. Evidence: the enum name from the constructor symbol _ZN5ptlib7emitter6ExtObjC1ENS0_10ACTIVE_EXTE; the enumerator name is inferred.
enum ACTIVE_EXT {
  ACTIVE_EXT_ALL = 0x7e, // Inferred role: stored by the default constructor; original name unknown.
};

// Inferred role: first part of ExtObj; original name unknown.
// Evidence: EmitterManager::emitter_create_local_core (0x7100920cd0) copies an ExtObj with three separate runs of trivial members: the 4 bytes at 0xb0 are not merged with the
// 0x68 bytes at 0xc0, and the 0x14 bytes at 0x170 are not merged with the 0xa4 bytes at 0x190. One class gives one memcpy from 0xb0 (implicit copy assignment).
// The constructors (0x7100923b8c, 0x7100923c6c) match with the three parts, each with its own constructor; a single class matched in no tried form without a helper.
struct unknown050 {
  // Measured: with plain assignments only, none of the tried splits between this list and the body matched either ExtObj constructor; the temporary of unknown80 is needed. The
  // bytes are cleared in a loop: with four assignments or a memset EmitterManager::init_sub, which inlines the default constructor, has 542 instructions against 545.
  unknown050() : unknown10(mm::Vec3::zero) {
    unknown20 = 1.0f;
    unknown30 = mm::Vec3::zero;
    unknown40 = mm::Vec3::zero;
    unknown50 = mm::Vec3::zero;
    unknown60 = mm::Vec3::zero;
    unknown70 = mm::Vec3::zero;
    unknown80 = mm::Vec3(mm::Vec3::zero);
    unknown90 = mm::Vec3::zero;
    unknowna0 = mm::Vec3::zero;
    for (int i = 0; i < 4; i++) {
      unknownb0[i] = 0;
    }
  }

  EmitterObj *getEmParent() { return m_emParent; }

  ACTIVE_EXT unknown00; // Inferred role: active extension flags; original member name unknown.
  u8 _04[0x08 - 0x04];
  // Evidence: name from the accessor getEmParent in the assertion string "et->getExtParam().getEmParent()" of particleAlloc.
  EmitterObj *m_emParent;
  mm::Vec3 unknown10; // Inferred role: accumulated force; original member name unknown.
  f32 unknown20;      // Inferred role: force rate; original member name unknown.
  mm::Vec3 unknown30; // Inferred role: cleared when a force field hits the particle; original member name unknown.
  mm::Vec3 unknown40; // Inferred role: third force, cleared by the emitter creation; original member name unknown.
  mm::Vec3 unknown50; // Inferred role: cleared when a force field hits the particle; original member name unknown.
  mm::Vec3 unknown60; // Inferred role: copied with the particle by EmitterManager::emitter_create_local_core; original member name unknown.
  mm::Vec3 unknown70; // Inferred role: cleared when a force field hits the particle; original member name unknown.
  mm::Vec3 unknown80; // Inferred role: cleared by the emitter creation (EmitterManager::create_local01); original member name unknown.
  mm::Vec3 unknown90; // Inferred role: accumulated newton force; original member name unknown.
  mm::Vec3 unknowna0; // Inferred role: copied with the particle by EmitterManager::emitter_create_local_core; original member name unknown.
  u8 unknownb0[4]; // Inferred role: bytes cleared by the emitter creation (EmitterManager::create_local01); [2] is the force field timer counted down by FfManager::moveForce and [3] is set with it;
                   // original member name unknown.
};

// Inferred role: animation state of one uv layer of a particle; original name unknown.
// Evidence: EmitterManager::emitter_create_local_core (0x7100920cd0) copies 0x24 bytes at 0xc0 and at 0xe4 of ExtObj with two memcpy calls.
struct unknown052 {
  vec2f unknown00; // Inferred role: draw parameter passed to the shader; original member name unknown.
  vec2f unknown08; // Inferred role: draw parameter passed to the shader; original member name unknown.
  f32 unknown10;   // Inferred role: draw parameter passed to the shader; original member name unknown.
  f32 unknown14;   // Inferred role: draw parameter of the draw type 14; original member name unknown.
  f32 unknown18;   // Inferred role: draw parameter of the draw type 14; original member name unknown.
  f32 unknown1c;   // Inferred role: draw parameter of the draw type 14; original member name unknown.
  f32 unknown20;   // Inferred role: draw parameter of the draw type 14; original member name unknown.
};

static_assert(sizeof(unknown052) == 0x24, "");

// Inferred role: second part of ExtObj; original name unknown.
struct unknown051 : unknown050 {
  // Measured: the two layers are value-initialised as a whole; with one assignment per member or an explicit memset the constructors do not match.
  unknown051() {
    unknownc0 = unknown052();
    unknowne4 = unknown052();
    unknown130 = mm::Vec3::zero;
    unknown140 = mm::Vec3::zero;
    unknown150 = mm::Vec3::zero;
    unknown160 = mm::Vec3::zero;
    unknown170 = 0.0f;
    unknown174 = 0.0f;
    unknown178 = 0.0f;
    unknown17c = 0.0f;
    unknown180 = 0.0f;
  }

  alignas(16) unknown052 unknownc0; // Inferred role: first layer; original member name unknown.
  unknown052 unknowne4;             // Inferred role: second layer; original member name unknown.
  union {
    struct {
      union {
        void *unknown108; // Inferred role: light; original member name unknown.
        u8 unknown108_u8; // Inferred role: excludes the particle from the links, tested by EmitterObj::move01_type9 (ldrb +0x108 at 0x7100923164); original member name unknown.
      };
      union {
        void *unknown110; // Inferred role: model; original member name unknown.
        u8 unknown110_u8; // Inferred role: light type, shares its storage with the model; original member name unknown.
      };
      void *unknown118; // Inferred role: cleared with the model; original member name unknown.
      void *unknown120; // Inferred role: cleared with the model; original member name unknown.
    };
    // Inferred role: draw parameters of the draw types 10 and 15, sharing the storage of the light and the model (cleared by ParticleObj::particle_clear_union); original member name unknown.
    f32 unknown108_f32[8];
  };
  mm::Vec3 unknown130; // Inferred role: first external color, red green blue; original member name unknown.
  mm::Vec3 unknown140; // Inferred role: second external color, red green blue; original member name unknown.
  mm::Vec3 unknown150; // Inferred role: first keyframe color, written when the color key offset is set; original member name unknown.
  mm::Vec3 unknown160; // Inferred role: second keyframe color, written when the color key offset is set; original member name unknown.
  f32 unknown170;      // Inferred role: color scale; original member name unknown.
  f32 unknown174;      // Inferred role: external color alpha; original member name unknown.
  f32 unknown178;      // Inferred role: factor of the second scale keyframe channel, written when its offset is set; original member name unknown.
  union {
    f32 unknown17c;     // Inferred role: draw parameter passed to the shader; original member name unknown.
    u32 unknown17c_u32; // Inferred role: packed first external color; original member name unknown.
  };
  union {
    f32 unknown180;     // Inferred role: draw parameter passed to the shader, cleared by the constructor; original member name unknown.
    u32 unknown180_u32; // Inferred role: packed second external color; original member name unknown.
  };
};

class ExtObj : public unknown051 {
public:
  ExtObj();
  ExtObj(ACTIVE_EXT active);
  ~ExtObj();

  alignas(16) math::EPkey unknown190[11]; // Inferred role: random keys of each keyframe channel; original member name unknown.
  s16 unknown214[12];                     // Inferred role: loop frame of each keyframe channel; original member name unknown.
  f32 unknown22c;                         // Inferred role: flow map position; original member name unknown.
  u32 unknown230;                         // Inferred role: flow map active; original member name unknown.
};

static_assert(offsetof(ExtObj, unknown00) == 0x00, "");
static_assert(offsetof(ExtObj, m_emParent) == 0x08, "");
static_assert(offsetof(ExtObj, unknown10) == 0x10, "");
static_assert(offsetof(ExtObj, unknown20) == 0x20, "");
static_assert(offsetof(ExtObj, unknown30) == 0x30, "");
static_assert(offsetof(ExtObj, unknown40) == 0x40, "");
static_assert(offsetof(ExtObj, unknown50) == 0x50, "");
static_assert(offsetof(ExtObj, unknown70) == 0x70, "");
static_assert(offsetof(ExtObj, unknown80) == 0x80, "");
static_assert(offsetof(ExtObj, unknownb0) == 0xb0, "");
static_assert(offsetof(ExtObj, unknown90) == 0x90, "");
static_assert(offsetof(ExtObj, unknownc0) == 0xc0, "");
static_assert(offsetof(ExtObj, unknowne4) == 0xe4, "");
static_assert(offsetof(ExtObj, unknown108) == 0x108, "");
static_assert(offsetof(ExtObj, unknown108_u8) == 0x108, "");
static_assert(offsetof(ExtObj, unknown60) == 0x60, "");
static_assert(offsetof(ExtObj, unknowna0) == 0xa0, "");
static_assert(offsetof(ExtObj, unknown110) == 0x110, "");
static_assert(offsetof(ExtObj, unknown118) == 0x118, "");
static_assert(offsetof(ExtObj, unknown120) == 0x120, "");
static_assert(offsetof(ExtObj, unknown108_f32) == 0x108, "");
static_assert(offsetof(ExtObj, unknown170) == 0x170, "");
static_assert(offsetof(ExtObj, unknown130) == 0x130, "");
static_assert(offsetof(ExtObj, unknown140) == 0x140, "");
static_assert(offsetof(ExtObj, unknown174) == 0x174, "");
static_assert(offsetof(ExtObj, unknown17c) == 0x17c, "");
static_assert(offsetof(ExtObj, unknown180) == 0x180, "");
static_assert(offsetof(ExtObj, unknown190) == 0x190, "");
static_assert(offsetof(ExtObj, unknown214) == 0x214, "");
static_assert(offsetof(ExtObj, unknown22c) == 0x22c, "");
static_assert(offsetof(ExtObj, unknown230) == 0x230, "");
static_assert(offsetof(ExtObj, unknown150) == 0x150, "");
static_assert(offsetof(ExtObj, unknown160) == 0x160, "");
static_assert(offsetof(ExtObj, unknown178) == 0x178, "");
static_assert(sizeof(ExtObj) == 0x240, "");

} // namespace emitter
} // namespace ptlib
