#include "ml/scn_util.h"
#include <math.h>

#include "mm_math/mm_plane.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace ml {

namespace {

// Inferred role: lifts a screen point to the z = 0 plane; original name unknown.
mm::Vec3 unknown001(const mm::Pnt<int> &point) { return mm::Vec3(point.x, point.y, 0.0f); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: point where the line through `point` along `direction` crosses the plane, false when they are parallel. Its user is getLine2Point(const mm::Vec3 &, ...) (1.0.0:
// 0x7100746f40, 233 instructions; the add of the x component is at 0x7100747254). Forms tried without it, all 233 instructions: the block written in the caller (1 row, the
// operand order of that add), with `lineCD *= ratio` before the copy to result (9 rows), and this helper without its own copy of `direction` or taking it by value (1 row each).
bool getPlaneCross(const mm::Plane &plane, const mm::Vec3 &point, const mm::Vec3 &direction, mm::Vec3 &result) {
  mm::Vec3 line = direction;
  f32 denominator = plane.normal.unknown005(line);
  if (fabsf(denominator) < 0.000001f) {
    return false;
  }
  f32 ratio = -(plane.normal.unknown005(point) + plane.distance) / denominator;
  result = line;
  result *= ratio;
  result += point;
  return true;
}

} // namespace

bool ScnUtil::getLine2Point(const mm::Vec3 &a, const mm::Vec3 &b, const mm::Vec3 &c, const mm::Vec3 &d, mm::Vec3 &result) {
  mm::Vec3 toStart = a - c;
  f32 distance = sqrtf(toStart.unknown005(toStart));
  mm::Vec3 directionAB = b - a;
  mm::Vec3 directionAC = c - a;
  directionAB.unknown001();
  directionAC.unknown001();
  f32 cosine = directionAB.unknown005(directionAC);
  mm::Vec3 foot = a + directionAB * cosine * distance;
  mm::Plane plane;
  plane.set(a, c - foot);
  if (!getPlaneCross(plane, c, d - c, result)) {
    return false;
  }
  return (a - result).unknown005(b - result) < 0.0f;
}

bool ScnUtil::isCrossLine(const mm::Pnt<int> &a, const mm::Pnt<int> &b, const mm::Pnt<int> &c, const mm::Pnt<int> &d) {
  mm::Vec3 directionAB = unknown001(a) - unknown001(b);
  directionAB.unknown001();
  mm::Vec3 pointA = unknown001(a);
  mm::Vec3 directionCD = unknown001(c) - unknown001(d);
  directionCD.unknown001();
  mm::Vec3 pointC = unknown001(c);
  mm::Vec3 deltaC = pointC - pointA;
  f32 projectionC = directionAB.x * deltaC.x + directionAB.y * deltaC.y + directionAB.z * deltaC.z;
  mm::Vec3 sideC = pointC - (pointA + directionAB * projectionC);
  mm::Vec3 pointD = unknown001(d);
  mm::Vec3 deltaD = pointD - pointA;
  f32 projectionD = directionAB.x * deltaD.x + directionAB.y * deltaD.y + directionAB.z * deltaD.z;
  mm::Vec3 sideD = pointD - (pointA + directionAB * projectionD);
  if (sideC.x * sideD.x + sideC.y * sideD.y + sideC.z * sideD.z < 0.0f) {
    mm::Vec3 deltaA = unknown001(a) - pointC;
    f32 projectionA = directionCD.x * deltaA.x + directionCD.y * deltaA.y + directionCD.z * deltaA.z;
    mm::Vec3 sideA = unknown001(a) - (pointC + directionCD * projectionA);
    mm::Vec3 deltaB = unknown001(b) - pointC;
    f32 projectionB = directionCD.x * deltaB.x + directionCD.y * deltaB.y + directionCD.z * deltaB.z;
    mm::Vec3 sideB = unknown001(b) - (pointC + directionCD * projectionB);
    return sideA.x * sideB.x + sideA.y * sideB.y + sideA.z * sideB.z < 0.0f;
  }
  return false;
}

// The four edge planes are written out (ruling 8): a file-local helper returning the plane of an edge gives 319 instructions with 62 differing rows, a loop
// over the four corners 152 instructions.
bool ScnUtil::checkPointPos4(const mm::Vec3 &first, const mm::Vec3 &second, const mm::Vec3 &third, const mm::Vec3 &fourth, const mm::Pnt<int> &point) {
  mm::Plane firstEdge;
  firstEdge.normal.unknown004(second - first, mm::Vec3(0.0f, 0.0f, 1.0f));
  firstEdge.set(first, firstEdge.normal);
  mm::Plane secondEdge;
  secondEdge.normal.unknown004(third - second, mm::Vec3(0.0f, 0.0f, 1.0f));
  secondEdge.set(second, secondEdge.normal);
  mm::Plane thirdEdge;
  thirdEdge.normal.unknown004(fourth - third, mm::Vec3(0.0f, 0.0f, 1.0f));
  thirdEdge.set(third, thirdEdge.normal);
  mm::Plane fourthEdge;
  fourthEdge.normal.unknown004(first - fourth, mm::Vec3(0.0f, 0.0f, 1.0f));
  fourthEdge.set(fourth, fourthEdge.normal);
  mm::Vec3 position = unknown001(point);
  f32 side = firstEdge.normal.unknown005(position) + firstEdge.distance;
  if (side * (secondEdge.normal.unknown005(position) + secondEdge.distance) < 0.0f) {
    return false;
  }
  if (side * (thirdEdge.normal.unknown005(position) + thirdEdge.distance) < 0.0f) {
    return false;
  }
  return side * (fourthEdge.normal.unknown005(position) + fourthEdge.distance) >= 0.0f;
}

bool ScnUtil::checkLineRect(const mm::Vec3 &start, const mm::Vec3 &end, const mm::Rect<int> &rect) {
  mm::Pnt<int> startPos(start.x, start.y);
  mm::Pnt<int> endPos(end.x, end.y);
  if (startPos.x >= rect.x && startPos.x < rect.x + rect.width && startPos.y >= rect.y && startPos.y < rect.y + rect.height) {
    return true;
  }
  if (endPos.x >= rect.x && endPos.x < rect.x + rect.width && endPos.y >= rect.y && endPos.y < rect.y + rect.height) {
    return true;
  }
  if (isCrossLine(startPos, endPos, mm::Pnt<int>(rect.x, rect.y), mm::Pnt<int>(rect.x + rect.width, rect.y))) {
    return true;
  }
  if (isCrossLine(startPos, endPos, mm::Pnt<int>(rect.x + rect.width, rect.y), mm::Pnt<int>(rect.x + rect.width, rect.y + rect.height))) {
    return true;
  }
  if (isCrossLine(startPos, endPos, mm::Pnt<int>(rect.x, rect.y + rect.height), mm::Pnt<int>(rect.x + rect.width, rect.y + rect.height))) {
    return true;
  }
  return isCrossLine(startPos, endPos, mm::Pnt<int>(rect.x, rect.y), mm::Pnt<int>(rect.x, rect.y + rect.height));
}

} // namespace ml
