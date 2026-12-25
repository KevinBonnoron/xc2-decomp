#pragma once
#include <math.h>

#include "mm_math/mm_line.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {

struct Plane {
  Plane() {}
  // Normalizes the normal: BlackBoardField::BlackBoardField (1.0.0: 0x7100542c94) normalizes Vec3::unitY in the
  // member initialization of its wall plane, before the stores of the following members.
  Plane(const Vec3 &direction, f32 offset) { unknown002(direction, offset); }

  // Inferred role: normalizes the normal, zero when it is too short; original name unknown.
  void unknown001() { normal.unknown001(); }

  // Inferred role: sets the plane from a normal, normalized, and a distance; original name unknown.
  void unknown002(const Vec3 &direction, f32 offset) {
    normal = direction;
    unknown001();
    distance = offset;
  }

  // Parameter order from the order of the bounds checks of the two inlined accessors at the call in GfComEnvSensor::flushGroundSingle (1.0.0: 0x710051c77c): the check of the position
  // (the pointer that the dot product uses, in x28) comes first, then the one of the normal (0x710051c8c0, 0x710051c900). The other users (GfInfo::initialize, the constructors of
  // GroundInfo and GfEnvProperty::unknown002) pass constants, which show no order; the game has no symbol for the function (always inlined).
  void set(const Vec3 &position, const Vec3 &direction) {
    normal = direction;
    unknown001();
    distance = -normal.unknown005(position);
  }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: plane through `position` whose normal is the normalised direction from `other` to `position`. Its users are the two cap tests of mm::Cylinder::isCollideSphere (1.0.0: 0x71009b4aec,
  // 824 instructions; the normalisations are at 0x71009b4f98/0x71009b5074 and 0x71009b52b4/0x71009b5324). The helper is optimised as a function of its own before it is inlined: its
  // normalised direction is then built from phis created in the order z, y, x (the Reassociate ranks of the three squares of the second normalisation), where a `Vec3` local of the
  // 824-instruction caller gets x, y, z. Forms tried without it, all 824 instructions with four operand swaps in the sums of squares (0x71009b504c, 0x71009b5054, 0x71009b5308,
  // 0x71009b5310): `Vec3 axis = top - bottom; axis.unknown001(); plane.set(top, axis);` in any declaration order of the plane and the axis, `unknown002()` instead of `unknown001()`,
  // `plane.normal = top - bottom; plane.unknown001(); plane.set(top, plane.normal);`, one plane and one axis reused for both caps.
  void setPerpendicular(const Vec3 &position, const Vec3 &other) {
    Vec3 direction = position - other;
    direction.unknown001();
    set(position, direction);
  }

  // Inferred role: the point where a line crosses the plane, false when they are parallel; original name unknown.
  bool unknown003(Vec3 &point, const Line &line) const {
    f32 dot = normal.unknown005(line.unknown00);
    if (fabsf(dot) < 0.000001f) {
      return false;
    }
    f32 along = -(line.unknown10.unknown005(normal) + distance) / dot;
    point = line.unknown10 + line.unknown00 * along;
    return true;
  }

  Vec3 normal;
  f32 distance;
};

static_assert(sizeof(Plane) == 0x20, "");

} // namespace mm
