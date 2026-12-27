#include "anm/anm_spine_ik_solver.h"

#include <math.h>

#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace anm {

void SpineIKSolver::solve(const Description &description, const Input &input, QsTransform *transform, QsTransform *endTransform, Output *output) {
  mm::Vec3 direction = input.unknown00;
  direction.y = 0.0f;
  if (!direction.unknown003()) {
    direction.unknown001();
  }
  f32 angle = fabsf(mm::acos(mm::clamp(direction.unknown005(input.unknown10), -1.0f, 1.0f)));
  mm::Vec3 axis;
  axis.unknown004(mm::Vec3::unitZ, direction);
  f32 sign = axis.unknown005(mm::Vec3::unitY) >= 0.0f ? 1.0f : -1.0f;
  f32 angle0 = 0.0f;
  f32 angle1 = 0.0f;
  if (description.unknown00 != Skeleton::INVALID_BONE) {
    angle0 = input.unknown20 * mm::min((angle - description.unknown04) * description.unknown0c, description.unknown14);
    angle1 = input.unknown24 * mm::min((angle - description.unknown08) * description.unknown10, description.unknown18);
  }
  *output = Output();
  if (angle0 > 0.0f && description.unknown00 != Skeleton::INVALID_BONE) {
    mm::Quat rotation;
    rotation.unknown014(mm::Vec3::unitY, sign * angle0);
    transform->unknown10.unknown007(rotation);
    output->unknown00 |= 1;
    output->unknown04 = angle0;
  }
  if (angle1 > 0.0f && description.unknown02 != Skeleton::INVALID_BONE) {
    mm::Quat rotation;
    rotation.unknown014(mm::Vec3::unitY, sign * angle1);
    endTransform->unknown10.unknown007(rotation);
    output->unknown00 |= 2;
    output->unknown08 = angle1;
  }
}

} // namespace anm
