#pragma once
#include <stddef.h>

#include "mm_math/mm_vec2.h"
#include "mm_mtl/vector.h"
#include "types.h"
#include "ui/shape/ui_particle_data.h"

namespace fw {
struct UpdateInfo;
}

namespace ui {

class UIParticleEmitter {
public:
  // Vector<Particle>::push_back and expand (0x71006e3ad8, 0x71006e3bd0) copy 0x30 bytes at once, then the two Vec2 component by component (the 8 bytes after each are skipped), then 0x10 bytes.
  struct Particle {
    f32 unknown00;      // Inferred role: size start; original member name unknown.
    f32 unknown04;      // Inferred role: size end, -1 when unused; original member name unknown.
    f32 unknown08;      // Inferred role: colour r start; original member name unknown.
    f32 unknown0c;      // Inferred role: colour g start; original member name unknown.
    f32 unknown10;      // Inferred role: colour b start; original member name unknown.
    f32 unknown14;      // Inferred role: colour a start; original member name unknown.
    f32 unknown18;      // Inferred role: colour r end; original member name unknown.
    f32 unknown1c;      // Inferred role: colour g end; original member name unknown.
    f32 unknown20;      // Inferred role: colour b end; original member name unknown.
    f32 unknown24;      // Inferred role: colour a end; original member name unknown.
    f32 unknown28;      // Inferred role: rotation start; original member name unknown.
    f32 unknown2c;      // Inferred role: rotation end; original member name unknown.
    mm::Vec2 unknown30; // Inferred role: position; original member name unknown.
    mm::Vec2 unknown40; // Inferred role: velocity; original member name unknown.
    u8 _50[0x58 - 0x50];
    f32 unknown58; // Inferred role: elapsed time; original member name unknown.
    f32 unknown5c; // Inferred role: lifetime; original member name unknown.
  };

  UIParticleEmitter();
  virtual ~UIParticleEmitter();
  static UIParticleEmitter *create(const UIParticleData &data);
  void update(const fw::UpdateInfo &info);

  f32 unknown08; // Inferred role: emission scale; original member name unknown.
  u8 _0c[4];
  f32 unknown10; // Inferred role: pos x; original member name unknown.
  f32 unknown14; // Inferred role: pos y; original member name unknown.
  u8 _18[0x08];
  f32 unknown20; // Inferred role: rot; original member name unknown.
  f32 unknown24; // Inferred role: cleared by the constructor; original member name unknown.
  u32 unknown28; // Inferred role: copy of UIParticleData::unknown68; cleared by the constructor; original member name unknown.
  f32 unknown2c; // Inferred role: cleared by the constructor; original member name unknown.
  u32 unknown30; // Inferred role: cleared by the constructor; original member name unknown.
  u8 _34[0x40 - 0x34];
  f32 unknown40; // Inferred role: data 0x90 scaled by 1/900; original member name unknown.
  f32 unknown44; // Inferred role: data 0x94 scaled by -1/900; original member name unknown.
  u8 _48[0x50 - 0x48];
  // Pairs copied from UIParticleData by create, in the order of the game's copies; cleared by the constructor.
  UIParticleData::unknown001 unknown50[18];
  mm::mtl::Vector<Particle> unknowne0; // Inferred role: particles; original member name unknown.
  bool unknown108;                     // Inferred role: active; original member name unknown.
};

static_assert(offsetof(UIParticleEmitter::Particle, unknown30) == 0x30, "");
static_assert(offsetof(UIParticleEmitter::Particle, unknown40) == 0x40, "");
static_assert(sizeof(UIParticleEmitter::Particle) == 0x60, "");
static_assert(offsetof(UIParticleEmitter::Particle, unknown18) == 0x18, "");
static_assert(offsetof(UIParticleEmitter::Particle, unknown2c) == 0x2c, "");
static_assert(offsetof(UIParticleEmitter::Particle, unknown58) == 0x58, "");
static_assert(offsetof(UIParticleEmitter::Particle, unknown5c) == 0x5c, "");
static_assert(offsetof(UIParticleEmitter, unknown40) == 0x40, "");
static_assert(offsetof(UIParticleEmitter, unknown50) == 0x50, "");
static_assert(sizeof(UIParticleEmitter::unknown50) == 0x90, "");
static_assert(offsetof(UIParticleEmitter, unknowne0) == 0xe0, "");
static_assert(offsetof(UIParticleEmitter, unknown108) == 0x108, "");

} // namespace ui
