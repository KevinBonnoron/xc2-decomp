#pragma once
#include <stddef.h>

#include "mm_math/mm_mat44.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace fw {

class EffectPack;
class ModelObject;
struct UpdateInfo;

class EffectLodManager : public mm::mtl::PtrSingleton<EffectLodManager> {
public:
  // Inferred role: lod node, allocated with 0xd0 bytes by init (1.0.0: 0x710016a3e0); original type name unknown.
  struct unknown001 : public mm::mtl::IntrusiveListNode<unknown001> {
    u32 unknown10; // Inferred role: effect handle; original member name unknown.
    u8 _14[0x38 - 0x14];
    char unknown38[0x60 - 0x38]; // Inferred role: effect name; original member name unknown.
    mm::Mat44 unknown60;         // Inferred role: matrix; original member name unknown.
    u32 unknowna0;               // Inferred role: object index; original member name unknown.
    u32 unknowna4;               // Inferred role: parts index; original member name unknown.
    f32 unknowna8;               // Inferred role: range; original member name unknown.
    f32 unknownac[2];            // Inferred role: near clip; original member name unknown.
    f32 unknownb4[2];            // Inferred role: far clip; original member name unknown.
    f32 unknownbc;               // Inferred role: scale; original member name unknown.
    bool unknownc0;              // Inferred role: has near clip; original member name unknown.
    bool unknownc1;              // Inferred role: has far clip; original member name unknown.
    bool unknownc2;              // Inferred role: is created; original member name unknown.
    f32 unknownc4;               // Inferred role: alpha; original member name unknown.
  };

  EffectLodManager();
  ~EffectLodManager() override;
  void init(ModelObject *modelObject, EffectPack *pack);
  void term();
  void update(const UpdateInfo &info);

  EffectPack *unknown08;                        // Inferred role: effect pack; original member name unknown.
  ModelObject *unknown10;                       // Inferred role: model; original member name unknown.
  mm::mtl::IntrusiveList<unknown001> unknown18; // Inferred role: lod nodes; original member name unknown.
  f32 unknown30;                                // Inferred role: lod scale; original member name unknown.
};

static_assert(offsetof(EffectLodManager::unknown001, unknown10) == 0x10, "");
static_assert(sizeof(EffectLodManager::unknown001) == 0xd0, "");

static_assert(offsetof(EffectLodManager, unknown08) == 0x08, "");
static_assert(offsetof(EffectLodManager, unknown10) == 0x10, "");
static_assert(offsetof(EffectLodManager, unknown18) == 0x18, "");
static_assert(offsetof(EffectLodManager, unknown30) == 0x30, "");
static_assert(sizeof(EffectLodManager) == 0x38, "");

} // namespace fw
