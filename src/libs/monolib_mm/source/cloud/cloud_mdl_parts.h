#pragma once
#include <stddef.h>

#include "cloud/cloud_uniform.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace cloud {

class CloudMdlDataObj;

class CloudMdlParts {
public:
  CloudMdlParts();
  ~CloudMdlParts();
  void setMdl(CloudMdlDataObj *mdlData, u32 index);
  void createUniform(const mm::Vec3 &pos);
  void bindVertex();
  void render();
  // u32 rather than bool: all three callers test it with cbz, which clang 3.9 emits only for a non-bool return.
  u32 isDisp() const;
  const char *getName() const;

  f32 unknown00; // Inferred role: original member name unknown.
  f32 unknown04; // Inferred role: original member name unknown.
  f32 unknown08; // Inferred role: original member name unknown.
  u8 _0c[0x10 - 0x0c];
  mm::Vec3 unknown10;         // Inferred role: position vector modified by createUniform; original member name unknown.
  mm::Vec3 unknown20;         // Inferred role: position vector modified by createUniform; original member name unknown.
  CloudUniform unknown30;     // Inferred role: part uniform; original member name unknown.
  CloudMdlDataObj *unknown68; // Inferred role: model data; original member name unknown.
  u16 unknown70;              // Inferred role: part index; original member name unknown.
  u16 unknown72;              // Inferred role: z sort key; original member name unknown.
  u16 unknown74;              // Inferred role: culling group; original member name unknown.
  u8 _76[0x78 - 0x76];
  f32 unknown78; // Inferred role: original member name unknown.
  f32 unknown7c; // Inferred role: original member name unknown.
  f32 unknown80; // Inferred role: scale applied to the model position by createUniform; original member name unknown.
  f32 unknown84; // Inferred role: original member name unknown.
  f32 unknown88; // Inferred role: original member name unknown.
  f32 unknown8c; // Inferred role: original member name unknown.
  f32 unknown90; // Inferred role: original member name unknown.
  f32 unknown94; // Inferred role: original member name unknown.
  f32 unknown98; // Inferred role: original member name unknown.
  f32 unknown9c; // Inferred role: original member name unknown.
  f32 unknowna0; // Inferred role: original member name unknown.
  f32 unknowna4; // Inferred role: original member name unknown.
  f32 unknowna8; // Inferred role: x/z position factor used by createUniform; original member name unknown.
  f32 unknownac; // Inferred role: y position factor used by createUniform; original member name unknown.
  f32 unknownb0; // Inferred role: original member name unknown.
  u32 unknownb4; // Inferred role: original member name unknown.
  u32 unknownb8; // Inferred role: original member name unknown.
  u8 _bc[0xc0 - 0xbc];
  CloudMdlParts *unknownc0; // Inferred role: next part; original member name unknown.
  CloudMdlParts *unknownc8; // Inferred role: previous part; original member name unknown.
};

static_assert(offsetof(CloudMdlParts, unknown30) == 0x30, "");
static_assert(offsetof(CloudMdlParts, unknown04) == 0x04, "");
static_assert(offsetof(CloudMdlParts, unknown08) == 0x08, "");
static_assert(offsetof(CloudMdlParts, unknown10) == 0x10, "");
static_assert(offsetof(CloudMdlParts, unknown20) == 0x20, "");
static_assert(offsetof(CloudMdlParts, unknown68) == 0x68, "");
static_assert(offsetof(CloudMdlParts, unknown70) == 0x70, "");
static_assert(offsetof(CloudMdlParts, unknown72) == 0x72, "");
static_assert(offsetof(CloudMdlParts, unknown74) == 0x74, "");
static_assert(offsetof(CloudMdlParts, unknown78) == 0x78, "");
static_assert(offsetof(CloudMdlParts, unknownb8) == 0xb8, "");
static_assert(offsetof(CloudMdlParts, unknownc0) == 0xc0, "");
static_assert(offsetof(CloudMdlParts, unknownc8) == 0xc8, "");
static_assert(sizeof(CloudMdlParts) == 0xd0, "");

} // namespace cloud
