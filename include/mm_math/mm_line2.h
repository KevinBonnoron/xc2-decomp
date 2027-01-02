#pragma once
#include <math.h>

#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {

struct Line2 {
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: foot of the perpendicular from the start of other on the line through the start of line. Its user is getNearestLength(const Line2 &, const Line2 &) (0x7100197ed8, 168
  // instructions). Forms tried without it (measured, all 168 instructions without a match): the expression written in the parallel arm, with a local for the foot, with a local for the
  // projection length. Through a static member the parallel arm keeps the game's operand order and the tail with the inside arm merges.
  static Vec3 getFootOfStart(const Line2 &line, const Line2 &other) { return line.start + line.direction * (other.start - line.start).unknown005(line.direction); }

  // Nearest points of two lines (the segments' directions are unit vectors, the lines pass through `end`): the distance goes to length, the
  // points to position and otherPosition when they are not null. Returns 2 for parallel lines, 1 when a nearest point lies outside its
  // segment, else 0. Evidence: mm::Line2::getNearest (1.0.0: 0x71009b270c), emitted behind its caller mm::Cylinder::isCollideCylinder.
  static u32 getNearest(const Line2 &line, const Line2 &other, f32 &length, Vec3 *position, Vec3 *otherPosition) {
    f32 dot = line.direction.unknown005(other.direction);
    if (fabsf(dot * dot - 1.0f) < 0.000001f) {
      Vec3 nearest = getFootOfStart(line, other);
      if (position != nullptr) {
        position->x = nearest.x;
        position->y = nearest.y;
        position->z = nearest.z;
      }
      if (otherPosition != nullptr) {
        otherPosition->x = other.start.x;
        otherPosition->y = other.start.y;
        otherPosition->z = other.start.z;
      }
      Vec3 difference = other.start - nearest;
      length = difference.unknown007();
      return 2;
    }
    f32 scale = 1.0f / (1.0f - dot * dot);
    f32 along = line.direction.unknown005(other.end - line.end);
    f32 otherAlong = other.direction.unknown005(line.end - other.end);
    f32 first = scale * (along + dot * otherAlong);
    f32 second = scale * (otherAlong + dot * along);
    Vec3 nearest = line.end + line.direction * first;
    Vec3 otherNearest = other.end + other.direction * second;
    Vec3 difference = nearest - otherNearest;
    length = difference.unknown007();
    if (position != nullptr) {
      position->x = nearest.x;
      position->y = nearest.y;
      position->z = nearest.z;
    }
    if (otherPosition != nullptr) {
      otherPosition->x = otherNearest.x;
      otherPosition->y = otherNearest.y;
      otherPosition->z = otherNearest.z;
    }
    if ((nearest - line.start).unknown005(nearest - line.end) > 0.0f || (otherNearest - other.start).unknown005(otherNearest - other.end) > 0.0f) {
      return 1;
    }
    return 0;
  }
  // Nearest point of the segment to position, written to nearestPos; returns the distance. Defined in gmk_route.cpp. Evidence:
  // mm::Line2::getNearestPos (1.0.0: 0x7100606464).
  f32 getNearestPos(Vec3 &nearestPos, const Vec3 &position) const;
  // Distance between two segments (the projections on the lines through `end`; both feet inside the segments, else the nearest of the four end point
  // pairs). Evidence: mm::Line2::getNearestLength (1.0.0: 0x7100197ed8, 168 instructions), emitted in the unit of fw::PrimCapsule::isCollide. Each
  // return has its own sqrtf and the game's tail merge shares them; the end point distances are `min` of nested calls, not a loop of assignments
  // (a local passed to min by reference stays in memory).
  static f32 getNearestLength(const Line2 &line, const Line2 &other) {
    f32 dot = line.direction.unknown005(other.direction);
    if (fabsf(dot * dot - 1.0f) < 0.000001f) {
      Vec3 difference = other.start - getFootOfStart(line, other);
      return difference.unknown007();
    }
    f32 scale = 1.0f / (1.0f - dot * dot);
    f32 along = line.direction.unknown005(other.end - line.end);
    f32 otherAlong = other.direction.unknown005(line.end - other.end);
    f32 first = scale * (along + dot * otherAlong);
    Vec3 nearest = line.end + line.direction * first;
    f32 second = scale * (otherAlong + dot * along);
    Vec3 otherNearest = other.end + other.direction * second;
    if ((nearest - line.start).unknown005(nearest - line.end) > 0.0f || (otherNearest - other.start).unknown005(otherNearest - other.end) > 0.0f) {
      f32 startStart = (line.start - other.start).unknown005(line.start - other.start);
      f32 startEnd = (line.start - other.end).unknown005(line.start - other.end);
      f32 endStart = (line.end - other.start).unknown005(line.end - other.start);
      f32 endEnd = (line.end - other.end).unknown005(line.end - other.end);
      return sqrtf(min(min(min(startStart, startEnd), endStart), endEnd));
    }
    Vec3 difference = nearest - otherNearest;
    return difference.unknown007();
  }
  // Distance from position to the segment (the foot point of the projection on the line through start, else the nearer end point). Evidence:
  // mm::Line2::getNearestLength (1.0.0: 0x71001981b0, 72 instructions), emitted in the unit of fw::PrimCapsule::isCollide and called out of line.
  static f32 getNearestLength(const Line2 &line, const Vec3 &position) {
    f32 along = (position - line.start).unknown005(line.direction);
    Vec3 foot = line.start + line.direction * along;
    if ((line.start - foot).unknown005(line.end - foot) < 0.0f) {
      Vec3 offset = foot - position;
      return offset.unknown007();
    }
    f32 startDistance = (line.start - position).unknown005(line.start - position);
    f32 endDistance = (line.end - position).unknown005(line.end - position);
    return sqrtf(min(startDistance, endDistance));
  }

  // Inferred role: the segment from start to end with the unit direction from end to start; original name unknown.
  void set(const Vec3 &start, const Vec3 &end) {
    direction.x = start.x - end.x;
    direction.y = start.y - end.y;
    direction.z = start.z - end.z;
    unknown002(start, end, sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z));
  }

  // Inferred role: set() with the length summed through unknown005, which GmkRoute::getNearestPos needs for its operand order. PrimCapsule::add
  // and GmkSeLine::updateInActiveList need the written-out sum of set(). Original name unknown.
  void unknown001(const Vec3 &start, const Vec3 &end) {
    direction.x = start.x - end.x;
    direction.y = start.y - end.y;
    direction.z = start.z - end.z;
    unknown002(start, end, direction.unknown007());
  }

  // Inferred role: the part set() and unknown001() share; original name unknown.
  void unknown002(const Vec3 &start, const Vec3 &end, f32 length) {
    if (length <= 0.000001f) {
      direction = Vec3::zero;
    } else {
      f32 scale = 1.0f / length;
      direction.x = scale * direction.x;
      direction.y = scale * direction.y;
      direction.z = scale * direction.z;
    }

    this->start = start;
    this->end = end;
  }

  // Inferred role: true when the foot of position lies between the end points and position is within radius of the line; original name unknown.
  // Evidence: inlined in mm::Cylinder::chkCircleLine (1.0.0: 0x71009b29e4) and four times in mm::Cylinder::isCollideCylinder. The test of the foot is the
  // first operand, and the function has external linkage: with internal linkage the registers and spill slots of the caller differ.
  bool unknown003(const Vec3 &position, f32 radius) const {
    Vec3 toPosition = position - start;
    Vec3 cross;
    cross.unknown004(direction, toPosition);
    f32 distance = cross.unknown007();
    f32 along = toPosition.unknown005(direction);
    Vec3 foot = direction * along + start;
    return (start - foot).unknown005(end - foot) < 0.0f && distance <= radius;
  }

  // Inferred role: the segment from top to bottom, extended by radius at both ends along its unit direction axis; original name unknown.
  // Evidence: inlined twice in mm::Cylinder::isCollideCylinder. Written out for the line of the cylinder itself, one sum of squares has exchanged operands.
  void unknown004(const Vec3 &top, const Vec3 &bottom, const Vec3 &axis, f32 radius) { set(top + axis * radius, bottom - axis * radius); }

  Vec3 direction;
  Vec3 start;
  Vec3 end;
};

} // namespace mm
