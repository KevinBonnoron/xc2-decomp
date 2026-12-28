#pragma once
#include <stddef.h>

#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "scn/scn_debug_manipu_obj.h"
#include "types.h"

namespace mm {
struct Col3;
struct Mat44;
} // namespace mm

namespace ml {

class DebDraw;
class Scn;

class ScnDebugManipuRot : public ScnDebugManipuObj {
public:
  ScnDebugManipuRot(Scn *scn, const mm::Mat44 *matrix, const mm::Vec3 *scale);
  ~ScnDebugManipuRot() override;
  void setRadius(f32 radius) override;
  bool checkMouseButtonDown(EventView *event) override;
  bool checkMouseButtonUp(EventView *event) override;
  bool checkMouseMove(EventView *event) override;
  void update() override;
  void render(DebDraw *debDraw) override;
  void renderHalfCircle(DebDraw *debDraw, int axis, const mm::Col3 &color);

  mm::Vec3 unknown360[3][32]; // Inferred role: screen positions of the points of the three rotation circles; original member name unknown.
  mm::Quat unknown960;        // Inferred role: rotation at the button press; original member name unknown.
  f32 unknown970;             // Inferred role: angle of the pick at the button press; original member name unknown.
  mm::Vec3 unknown980;        // Inferred role: axis of the picked circle; original member name unknown.
  f32 unknown990;             // Inferred role: unknown, 70.0f set by the constructor; original member name unknown.
  f32 unknown994;             // Inferred role: unknown, 80.0f set by the constructor; original member name unknown.
  mm::Vec3 unknown9a0;        // Inferred role: last point of the pick sphere; original member name unknown.
};

static_assert(offsetof(ScnDebugManipuRot, unknown970) == 0x970, "");
static_assert(offsetof(ScnDebugManipuRot, unknown990) == 0x990, "");
static_assert(offsetof(ScnDebugManipuRot, unknown994) == 0x994, "");
static_assert(sizeof(ScnDebugManipuRot) == 0x9b0, "");

} // namespace ml
