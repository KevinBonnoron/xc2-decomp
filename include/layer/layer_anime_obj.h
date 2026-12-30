#pragma once
#include <stddef.h>

#include "mtl/alloc_handle.h"
#include "types.h"

namespace layer {

struct LayerResParmInfo;

struct LayerAnimeInfo {
  u32 unknown00; // Inferred role: flags; original member name unknown.
  f32 unknown04; // Inferred role: duration; original member name unknown.
  f32 unknown08; // Inferred role: target pos x; original member name unknown.
  f32 unknown0c; // Inferred role: target pos y; original member name unknown.
  f32 unknown10; // Inferred role: target rot; original member name unknown.
  f32 unknown14; // Inferred role: target scl x; original member name unknown.
  f32 unknown18; // Inferred role: target scl y; original member name unknown.
  f32 unknown1c; // Inferred role: target anchor x; original member name unknown.
  f32 unknown20; // Inferred role: target anchor y; original member name unknown.
  f32 unknown24; // Inferred role: target mul col r; original member name unknown.
  f32 unknown28; // Inferred role: target mul col g; original member name unknown.
  f32 unknown2c; // Inferred role: target mul col b; original member name unknown.
  f32 unknown30; // Inferred role: target mul col a; original member name unknown.
  f32 unknown34; // Inferred role: target add col r; original member name unknown.
  f32 unknown38; // Inferred role: target add col g; original member name unknown.
  f32 unknown3c; // Inferred role: target add col b; original member name unknown.
};

static_assert(offsetof(LayerAnimeInfo, unknown04) == 0x04, "");
static_assert(offsetof(LayerAnimeInfo, unknown3c) == 0x3c, "");
static_assert(sizeof(LayerAnimeInfo) == 0x40, "");

class LayerAnimeObj {
public:
  LayerAnimeObj(int count);
  ~LayerAnimeObj();
  void release();
  void setAnimeLoop(bool loop);
  void setAnimeCorrection(bool correction);
  void setSelectNumber(bool selectNumber);
  void setSelectIdx(u32 idx);
  bool update(LayerResParmInfo &parm, f32 frame);
  void calcParm(LayerResParmInfo &parm, const LayerAnimeInfo &info, f32 rate);
  static LayerAnimeObj *createAnimObj(int id);

  f32 unknown00;    // Inferred role: elapsed time; original member name unknown.
  u16 unknown04;    // Inferred role: current anime index; original member name unknown.
  u16 unknown06;    // Inferred role: flags; original member name unknown.
  u16 unknown08[2]; // Inferred role: select idx; original member name unknown.
  // Inferred frame table; original type and member names unknown. update loads the pointer at +0x10 and count at +0x18
  // (0x710090d934, 0x710090d918). Flat members keep a separate table address live across calcParm (119 instructions instead of 115).
  struct unknown001 {
    LayerAnimeInfo *m_layerAnimeInfo;
    s32 unknown08; // Inferred role: count; original name unknown.
    s32 unknown0c; // Inferred role: capacity; original name unknown.
  } unknown10;
  mtl::ALLOC_HANDLE m_ALLOC_HANDLE; // Inferred role: memory handle; original member name unknown.
  u8 _24[0x28 - 0x24];
  u64 unknown28; // Inferred role: zero initialised by the constructor; original member name unknown.
  u32 unknown30; // Inferred role: zero initialised by the constructor; original member name unknown.
};

static_assert(offsetof(LayerAnimeObj, unknown04) == 0x04, "");
static_assert(offsetof(LayerAnimeObj, unknown06) == 0x06, "");
static_assert(offsetof(LayerAnimeObj, unknown08) == 0x08, "");
static_assert(offsetof(LayerAnimeObj, unknown10.m_layerAnimeInfo) == 0x10, "");
static_assert(offsetof(LayerAnimeObj, unknown10.unknown08) == 0x18, "");
static_assert(offsetof(LayerAnimeObj, unknown10.unknown0c) == 0x1c, "");
static_assert(offsetof(LayerAnimeObj, m_ALLOC_HANDLE) == 0x20, "");

} // namespace layer
