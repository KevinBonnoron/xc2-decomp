#pragma once
#include <stddef.h>

#include "dr/dr_calc_clip_work_cone.h"
#include "dr/dr_pixl_shadow_obj.h"
#include "types.h"

namespace ml {
class DrMan;

class DrPixlShadowObjSpt : public DrPixlShadowObj {
public:
  DrPixlShadowObjSpt(DrMan *man);
  ~DrPixlShadowObjSpt() override;
  void update() override;
  void afterUpdate() override;
  bool dispChk() override;
  bool clipChk(const mm::Vec3 &position, f32 value, bool flag) override;
  int clipTypeChk(const mm::Vec3 &position, f32 value) override;
  bool setSptCalcPos(const mm::Vec3 &position, f32 value) override;
  void renderLight() override;
  void stockTile() override;
  const f32 *getParmTbl() const override;

  DrCalcClipWorkCone m_drCalcClipWorkCone; // Inferred role: clip cone; original member name unknown.
  f32 m_parmTbl[8];
  // update writes the four bounds as pairs at 0x220 and 0x228; clipChk compares the separate distance at 0x230.
  f32 unknown220; // Inferred role: shadow screen range maximum x; original member name unknown.
  f32 unknown224; // Inferred role: shadow screen range maximum y; original member name unknown.
  f32 unknown228; // Inferred role: shadow screen range minimum x; original member name unknown.
  f32 unknown22c; // Inferred role: shadow screen range minimum y; original member name unknown.
  f32 unknown230; // Inferred role: clip distance; original member name unknown.
};

static_assert(offsetof(DrPixlShadowObjSpt, m_drCalcClipWorkCone) == 0x1a0, "");
static_assert(offsetof(DrPixlShadowObjSpt, m_parmTbl) == 0x200, "");
static_assert(offsetof(DrPixlShadowObjSpt, unknown220) == 0x220, "");
static_assert(offsetof(DrPixlShadowObjSpt, unknown22c) == 0x22c, "");
static_assert(offsetof(DrPixlShadowObjSpt, unknown230) == 0x230, "");

} // namespace ml
