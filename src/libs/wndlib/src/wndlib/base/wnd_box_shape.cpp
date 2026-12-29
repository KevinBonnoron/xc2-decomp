// Original file name unknown: the shapes have no assertion string naming their source file.
#include <math.h>

#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "wnd/wnd_shape.h" // IWYU pragma: keep

namespace wnd {

BoxShape::BoxShape(const mm::Vec3 &extent) : Shape(SHAPE_TYPE_UNKNOWN_1), unknown10(extent) {}

// The half extent on each world axis is the dot product of the absolute rotated unit axis with the box extent.
void BoxShape::calcAABB(const Transform &transform, AABB *aabb) {
  mm::Vec3 axisX = transform.unknown10 * mm::Vec3::unitX;
  mm::Vec3 absX(fabsf(axisX.x), fabsf(axisX.y), fabsf(axisX.z));
  mm::Vec3 axisY = transform.unknown10 * mm::Vec3::unitY;
  mm::Vec3 absY(fabsf(axisY.x), fabsf(axisY.y), fabsf(axisY.z));
  mm::Vec3 axisZ = transform.unknown10 * mm::Vec3::unitZ;
  mm::Vec3 absZ(fabsf(axisZ.x), fabsf(axisZ.y), fabsf(axisZ.z));
  mm::Vec3 extent(absX.unknown005(unknown10), absY.unknown005(unknown10), absZ.unknown005(unknown10));
  AABB box;
  box.unknown00 = transform.unknown00 - extent;
  box.unknown10 = transform.unknown00 + extent;
  *aabb = box;
}

} // namespace wnd
