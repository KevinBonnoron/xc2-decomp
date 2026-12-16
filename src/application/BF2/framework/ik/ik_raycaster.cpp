#include "framework/ik/ik_raycaster.h"

#include <float.h>
#include <math.h>

#include "fw/fw_coli_check.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace fw {

bool Raycaster::castRay(const mm::Vec3 &start, const mm::Vec3 &end, mm::Vec3 *position, mm::Vec3 *normal) {
  ColiCheckConfig config;
  config.unknown08 = 0.0f;
  config.unknown0c = 0.0f;
  config.unknown14 = false;
  config.unknown15 = false;
  config.unknown10 = 1;
  config.unknown04 = 0xfffffffa;
  config.unknown00 = 9;
  TColiCheckResult<256> result;
  ColiCheck::testLine(result, start, end, config);
  if (result.getCount() != 0) {
    *position = result.getPosition(0);
    *normal = result.getNormal(0);
  }

  return result.isHit;
}

PlaneRayCaster::PlaneRayCaster() : m_iKFootGroundInterface(nullptr) {}

void PlaneRayCaster::bind(IKFootGroundInterface &ground) { m_iKFootGroundInterface = &ground; }

bool PlaneRayCaster::castRay(const mm::Vec3 &start, const mm::Vec3 &end, mm::Vec3 *position, mm::Vec3 *normal) {
  if (m_iKFootGroundInterface == nullptr) {
    return false;
  }
  const mm::Plane *plane = m_iKFootGroundInterface->getPlane();
  if (plane == nullptr) {
    return false;
  }
  f32 startDistance = start.unknown005(plane->normal) + plane->distance;
  f32 endDistance = plane->normal.unknown005(end) + plane->distance;
  if (startDistance >= 0.0f && endDistance <= 0.0f) {
    mm::Vec3 direction = end - start;
    f32 slope = fabsf(plane->normal.x * direction.x + plane->normal.y * direction.y + plane->normal.z * direction.z);
    f32 ratio = 0.0f;
    if (slope > FLT_EPSILON) {
      ratio = fabsf(startDistance) / slope;
    }
    *position = start + direction * ratio;
    *normal = plane->normal;
    return true;
  }
  return false;
}

} // namespace fw
