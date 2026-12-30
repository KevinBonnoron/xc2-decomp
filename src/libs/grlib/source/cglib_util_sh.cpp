#include "grlib/cglib_util_sh.h"

#include <math.h>

#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_dbl.h"

namespace grlib {

// Layout evidence: grlib::sgFace2DMapping (0x71011b1050, 0x120 bytes) is read by TexelCoordToVect (0x71007ac120) as
// three 16-byte vectors per cube map face (offsets 0x0, 0x10 and 0x20, stride 0x30).
mm::Vec3 sgFace2DMapping[6][3] = {
    {mm::Vec3(0.0f, 0.0f, -1.0f), mm::Vec3(0.0f, -1.0f, 0.0f), mm::Vec3(1.0f, 0.0f, 0.0f)},
    {mm::Vec3(0.0f, 0.0f, 1.0f), mm::Vec3(0.0f, -1.0f, 0.0f), mm::Vec3(-1.0f, 0.0f, 0.0f)},
    {mm::Vec3(1.0f, 0.0f, 0.0f), mm::Vec3(0.0f, 0.0f, 1.0f), mm::Vec3(0.0f, 1.0f, 0.0f)},
    {mm::Vec3(1.0f, 0.0f, 0.0f), mm::Vec3(0.0f, 0.0f, -1.0f), mm::Vec3(0.0f, -1.0f, 0.0f)},
    {mm::Vec3(1.0f, 0.0f, 0.0f), mm::Vec3(0.0f, -1.0f, 0.0f), mm::Vec3(0.0f, 0.0f, 1.0f)},
    {mm::Vec3(-1.0f, 0.0f, 0.0f), mm::Vec3(0.0f, -1.0f, 0.0f), mm::Vec3(0.0f, 0.0f, -1.0f)},
};

void CGLibUtilSH::TexelCoordToVect(mm::Vec3 &vector, int face, f32 u, f32 v, int size) {
  f32 s = (u + 0.5f) * 2.0f / size - 1.0f;
  f32 t = (v + 0.5f) * 2.0f / size - 1.0f;
  const mm::Vec3 *mapping = sgFace2DMapping[face];
  vector.x = s * mapping[0].x;
  vector.y = s * mapping[0].y;
  vector.z = s * mapping[0].z;
  vector += mapping[1] * t;
  vector.x = mapping[2].x + vector.x;
  vector.y = mapping[2].y + vector.y;
  vector.z = mapping[2].z + vector.z;
  f32 length = sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
  if (length <= 0.000001f) {
    vector = mm::Vec3::zero;
  } else {
    f32 scale = 1.0f / length;
    vector.x = scale * vector.x;
    vector.y = scale * vector.y;
    vector.z = scale * vector.z;
  }
}

f32 CGLibUtilSH::TexelCoordSolidAngle(int face, f32 u, f32 v, int size) {
  mm::Vec3 corners[4];
  TexelCoordToVect(corners[0], face, u - 0.5f, v - 0.5f, size);
  TexelCoordToVect(corners[1], face, u - 0.5f, v + 0.5f, size);
  TexelCoordToVect(corners[2], face, u + 0.5f, v - 0.5f, size);
  TexelCoordToVect(corners[3], face, u + 0.5f, v + 0.5f, size);

  mm::Vec3d points[4];
  // Ruling 8: the corner normalization loop gives 454/459 instructions, a shared output-reference helper 429/459.
  const f64 scale0 = 1.0 / corners[0].unknown007();
  points[0].x = corners[0].x * scale0;
  points[0].y = corners[0].y * scale0;
  points[0].z = corners[0].z * scale0;

  const f64 scale1 = 1.0 / corners[1].unknown007();
  points[1].x = corners[1].x * scale1;
  points[1].y = corners[1].y * scale1;
  points[1].z = corners[1].z * scale1;

  const f64 scale2 = 1.0 / corners[2].unknown007();
  points[2].x = corners[2].x * scale2;
  points[2].y = corners[2].y * scale2;
  points[2].z = corners[2].z * scale2;

  const f64 scale3 = 1.0 / corners[3].unknown007();
  points[3].x = corners[3].x * scale3;
  points[3].y = corners[3].y * scale3;
  points[3].z = corners[3].z * scale3;

  auto area = [](const mm::Vec3d &ab, const mm::Vec3d &ac) {
    const mm::Vec3d normal = mm::Vec3d::unknown002(ab, ac);
    return sqrt(normal.unknown005(normal)) * 0.5;
  };
  return area(points[1] - points[0], points[2] - points[0]) + area(points[2] - points[1], points[3] - points[1]);
}

} // namespace grlib
