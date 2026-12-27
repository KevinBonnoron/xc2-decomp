#include "ml/cam_util.h"

#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"

namespace ml {

void CamUtil::getViewLocalToDeviceCoord(mm::Vec3 &device, const mm::Mat44 &matrix, const mm::Vec3 &viewLocal) {
  device.x = matrix.rows[0][0] * (viewLocal.x / viewLocal.z) - matrix.rows[2][0];
  device.y = matrix.rows[1][1] * (viewLocal.y / viewLocal.z) - matrix.rows[2][1];
  device.z = -matrix.rows[3][2] / viewLocal.z - matrix.rows[2][2];
}

void CamUtil::getDeviceCoordToViewLocal(mm::Vec3 &viewLocal, const mm::Mat44 &matrix, const mm::Vec3 &device) {
  viewLocal.z = -matrix.rows[3][2] / (device.z + matrix.rows[2][2]);
  viewLocal.x = viewLocal.z * ((device.x + matrix.rows[2][0]) / matrix.rows[0][0]);
  viewLocal.y = ((device.y + matrix.rows[2][1]) / matrix.rows[1][1]) * viewLocal.z;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// It returns the rotation matrix of CamUtil::getXYZ2ZXY (0x710075b03c, 106 instructions) by value. With the matrix declared in the function and set there, or copied into a
// second one, the function has 4 register rows and one misplaced instruction.
static inline mm::Mat44 rotationMatrix(const mm::Vec3 &rotation) {
  mm::Mat44 matrix;
  matrix.unknown011(rotation);
  return matrix;
}

void CamUtil::getXYZ2ZXY(mm::Vec3 &zxy, const mm::Vec3 &xyz) { mm::matrixToEuler(rotationMatrix(xyz), zxy); }

} // namespace ml
