#pragma once
#include <math.h>
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {

// Name from the game symbol _ZNK2mm3Obb8getCrossERNS_4Vec3ES2_RKNS_4LineE.
// Layout evidence: mm::Obb::getCross(Vec3 &, Vec3 &, const Line &) (1.0.0: 0x71009b6f28) reads two vectors,
// and the Line2 overload (0x71009b7258) fills them with the normalized direction and the end point of the segment.
struct Line {
  Vec3 unknown00; // Inferred role: direction of the line; original member name unknown.
  Vec3 unknown10; // Inferred role: a point of the line; original member name unknown.
  // Inferred role: nearest points of two lines with unit directions, written to position and otherPosition; returns their distance; original name unknown.
  static f32 unknown001(const Line &line, const Line &other, Vec3 &position, Vec3 &otherPosition) {
    f32 dot = line.unknown00.unknown005(other.unknown00);
    f32 scale = 1.0f / (1.0f - dot * dot);
    f32 along = line.unknown00.unknown005(other.unknown10 - line.unknown10);
    f32 otherAlong = other.unknown00.unknown005(line.unknown10 - other.unknown10);
    f32 first = scale * (along + dot * otherAlong);
    f32 second = scale * (otherAlong + dot * along);
    position = line.unknown10 + line.unknown00 * first;
    otherPosition = other.unknown10 + other.unknown00 * second;
    Vec3 difference = position - otherPosition;
    return sqrtf(difference.unknown005(difference));
  }
};

static_assert(offsetof(Line, unknown10) == 0x10, "");
static_assert(sizeof(Line) == 0x20, "");

} // namespace mm
