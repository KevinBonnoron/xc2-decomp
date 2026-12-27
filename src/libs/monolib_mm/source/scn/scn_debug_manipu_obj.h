#pragma once
#include <stddef.h>

#include "ml/attr_transform.h"
#include "ml/cache_draw.h"
#include "ml/scn_util.h"
#include "ml/threadval.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "types.h"

namespace ml {

class EventView;
class Scn;

enum SCNMANIPU {
  SCNMANIPU_UNKNOWN_FFFFFFFF = -1, // Inferred role: none; original name unknown.
  SCNMANIPU_UNKNOWN_0,             // Inferred role: trans; original name unknown.
  SCNMANIPU_UNKNOWN_1,             // Inferred role: rot; original name unknown.
  SCNMANIPU_UNKNOWN_2,             // Inferred role: scale; original name unknown.
  SCNMANIPU_UNKNOWN_3,             // Inferred role: trans 2d; original name unknown.
  SCNMANIPU_UNKNOWN_4,             // Inferred role: scale 2d; original name unknown.
};

enum SCNAXIS {};

class ScnDebugManipuObj {
public:
  struct RENDER_INFO {
    AttrTransform m_attrTransform; // Inferred role: transform; original member name unknown.
  };

  void getGblMat(mm::Mat44 &matrix, bool isBack);
  // Inferred role: translation matrix of a position, written over an identity matrix; original name unknown.
  static mm::Mat44 unknown011(const mm::Vec3 &position) {
    mm::Mat44 result;
    result.unknown010(1.0f, 1.0f, 1.0f);
    result.unknown007(position);
    return result;
  }
  // Inferred role: point transformed by a matrix (the last row of the point's translation matrix multiplied by the matrix); original name unknown.
  // The whole row is returned: with a Vec3 the w column is dropped before the inlining and ScnDebugManipuRot::renderHalfCircle (1.0.0: 0x7100748f90) loads other matrix elements again
  // (580 of 618 instructions aligned).
  static mm::Vec4 unknown010(const mm::Mat44 &matrix, const mm::Vec3 &point) {
    mm::Mat44 world;
    world.unknown007(point);
    world.unknown002(world, matrix);
    return mm::Vec4(world.rows[3][0], world.rows[3][1], world.rows[3][2], world.rows[3][3]);
  }
  // Inferred role: the screen line from the origin to an axis end hits the pick rectangle and the axis is not locked; original name unknown.
  bool unknown006(const mm::Vec3 &axis, const mm::Vec3 &origin, const mm::Rect<int> &rect, int mask) const { return ScnUtil::checkLineRect(axis, origin, rect) && (unknown14 & mask) == 0; }
  // Inferred role: draws the outline of the screen square of the free move; original name unknown.
  // The colour choice before it stays in the callers: with it the helper is not inlined (991 instructions against 1037 in ScnDebugManipuScale::render).
  static void unknown012(DebDraw *debDraw, const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third, const mm::Vec3 &fourth) {
    debDraw->begin(3, 5);
    debDraw->add(first);
    debDraw->add(second);
    debDraw->add(third);
    debDraw->add(fourth);
    debDraw->add(first);
    debDraw->end();
  }
  ScnDebugManipuObj(SCNMANIPU type, Scn *scn, const mm::Mat44 *matrix, const mm::Vec3 *scale);
  virtual ~ScnDebugManipuObj() {}
  virtual bool checkMouseButtonDown(EventView *event) = 0;
  virtual bool checkMouseButtonUp(EventView *event) = 0;
  virtual bool checkMouseMove(EventView *event) = 0;
  virtual void setRadius(f32 radius) = 0;
  virtual void update() = 0;
  virtual void render(DebDraw *debDraw) = 0;

  Scn *m_scn;                       // Inferred role: scn; original member name unknown.
  SCNMANIPU unknown10;              // Inferred role: type; original member name unknown.
  SCNAXIS unknown14;                // Inferred role: axis lock; original member name unknown.
  int unknown18;                    // Inferred role: pick; original member name unknown.
  int unknown1c;                    // Inferred role: hovered pick, 7 set by the constructor; original member name unknown.
  bool unknown20;                   // Inferred role: disp; original member name unknown.
  mm::Mat44 unknown30;              // Inferred role: matrix; original member name unknown.
  mm::Mat44 unknown70;              // Inferred role: inverse of the matrix; original member name unknown.
  threadval<RENDER_INFO> unknownb0; // Inferred role: render info; original member name unknown.
};

static_assert(offsetof(ScnDebugManipuObj, unknown10) == 0x10, "");
static_assert(offsetof(ScnDebugManipuObj, unknown18) == 0x18, "");
static_assert(offsetof(ScnDebugManipuObj, unknown20) == 0x20, "");
static_assert(offsetof(ScnDebugManipuObj, unknown30) == 0x30, "");
static_assert(offsetof(ScnDebugManipuObj, unknownb0) == 0xb0, "");

} // namespace ml
