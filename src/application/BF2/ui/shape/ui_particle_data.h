#pragma once
#include <stddef.h>

#include "types.h"

namespace ui {

class UIParticleData {
public:
  // A pair of floats, copied as one 8-byte value by deserialize and read as two floats by UIParticleEmitter::update; original name unknown.
  struct unknown001 {
    f32 unknown00; // Role and original member name unknown.
    f32 unknown04; // Role and original member name unknown.
  };

  UIParticleData();
  virtual ~UIParticleData();
  void deserialize(const void *data, u32 size);

  unknown001 unknown08; // Role and original member name unknown.
  unknown001 unknown10; // Role and original member name unknown.
  unknown001 unknown18; // Role and original member name unknown.
  unknown001 unknown20; // Role and original member name unknown.
  unknown001 unknown28; // Role and original member name unknown.
  unknown001 unknown30; // Role and original member name unknown.
  unknown001 unknown38; // Role and original member name unknown.
  unknown001 unknown40; // Role and original member name unknown.
  unknown001 unknown48; // Role and original member name unknown.
  unknown001 unknown50; // Role and original member name unknown.
  unknown001 unknown58; // Role and original member name unknown.
  unknown001 unknown60; // Role and original member name unknown.
  u32 unknown68;        // Role and original member name unknown.
  unknown001 unknown6c; // Inferred role: particle count components; original member name unknown.
  f32 unknown74;        // Inferred role: particle count factor; original member name unknown.
  unknown001 unknown78; // Role and original member name unknown.
  unknown001 unknown80; // Role and original member name unknown.
  f32 unknown88;        // Role and original member name unknown.
  f32 unknown8c;        // Role and original member name unknown.
  f32 unknown90;        // Role and original member name unknown.
  f32 unknown94;        // Role and original member name unknown.
  unknown001 unknown98; // Role and original member name unknown.
  unknown001 unknowna0; // Role and original member name unknown.
};

static_assert(offsetof(UIParticleData, unknown08) == 0x08, "");
static_assert(offsetof(UIParticleData, unknown10) == 0x10, "");
static_assert(offsetof(UIParticleData, unknown18) == 0x18, "");
static_assert(offsetof(UIParticleData, unknown20) == 0x20, "");
static_assert(offsetof(UIParticleData, unknown28) == 0x28, "");
static_assert(offsetof(UIParticleData, unknown30) == 0x30, "");
static_assert(offsetof(UIParticleData, unknown38) == 0x38, "");
static_assert(offsetof(UIParticleData, unknown40) == 0x40, "");
static_assert(offsetof(UIParticleData, unknown48) == 0x48, "");
static_assert(offsetof(UIParticleData, unknown50) == 0x50, "");
static_assert(offsetof(UIParticleData, unknown58) == 0x58, "");
static_assert(offsetof(UIParticleData, unknown60) == 0x60, "");
static_assert(offsetof(UIParticleData, unknown68) == 0x68, "");
static_assert(offsetof(UIParticleData, unknown6c) == 0x6c, "");
static_assert(offsetof(UIParticleData, unknown74) == 0x74, "");
static_assert(offsetof(UIParticleData, unknown78) == 0x78, "");
static_assert(offsetof(UIParticleData, unknown80) == 0x80, "");
static_assert(offsetof(UIParticleData, unknown88) == 0x88, "");
static_assert(offsetof(UIParticleData, unknown8c) == 0x8c, "");
static_assert(offsetof(UIParticleData, unknown90) == 0x90, "");
static_assert(offsetof(UIParticleData, unknown94) == 0x94, "");
static_assert(offsetof(UIParticleData, unknown98) == 0x98, "");
static_assert(offsetof(UIParticleData, unknowna0) == 0xa0, "");
static_assert(sizeof(UIParticleData) == 0xa8, "");

} // namespace ui
