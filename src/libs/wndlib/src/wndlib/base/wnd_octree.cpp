// Original file name unknown: the octree has no assertion string naming its source file.
#include "mm_math/mm_vec3.h"
#include "types.h"
#include "wnd/wnd_area.h" // IWYU pragma: keep
#include "wnd/wnd_shape.h"

namespace wnd {

Octree::Octree() : unknown20(0) {}

void Octree::setAABB(const AABB &aabb, u32 level) {
  unknown00 = aabb;
  unknown20 = level;
}

u64 Octree::getBitFlag(const mm::Vec3 &position) const {
  if (!unknown00.contains(position, 0.1f)) {
    return -1;
  }
  u64 result = 0;
  mm::Vec3 minimum = unknown00.unknown00;
  mm::Vec3 maximum = unknown00.unknown10;
  for (u32 i = 1; i < unknown20; i++) {
    mm::Vec3 half = (maximum - minimum) * 0.5f;
    u32 j = 0;
    do {
      AABB child;
      child.unknown00 = minimum;
      if (j & 1) {
        child.unknown00.x += half.x;
      }
      if (j & 2) {
        child.unknown00.y += half.y;
      }
      if (j & 4) {
        child.unknown00.z += half.z;
      }
      child.unknown10 = child.unknown00 + half;
      if (child.contains(position, 0.1f)) {
        result |= j << (4 * (i - 1));
        minimum = child.unknown00;
        maximum = child.unknown10;
        break;
      }
    } while (++j < 8);
  }
  return result;
}

} // namespace wnd
