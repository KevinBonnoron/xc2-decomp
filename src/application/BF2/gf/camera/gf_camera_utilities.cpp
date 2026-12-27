#include "gf/camera/gf_camera_utilities.h"

#include "fw/fw_coli_check.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/object/gf_obj_acc.h"
#include "ml/dev_graph.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace gf {

// Height added to the position of the object when it has no camera bone.
constexpr f32 unknown016 = 1.5f; // Inferred role: camera look height; original name unknown.

namespace {

// Inferred role: collision ray; original name unknown.
struct unknown017 {
  unknown017(const mm::Vec3 &start) : unknown00(start) {}

  mm::Vec3 unknown00; // Inferred role: start of the ray; original name unknown.
  mm::Vec3 unknown10; // Inferred role: end of the ray; original name unknown.
};

} // namespace

void CameraUtilities::getCameraLookBonePosition(GF_OBJ_HANDLE *handle, mm::Vec3 &position) {
  GfObjAcc acc(handle);
  position = acc.getWorldTransform().unknown00;
  position.y += unknown016;
  DataParamAcc dataParam(handle);
  const char *bone = dataParam.getCamBone();
  fw::Transform transform;
  if (bone != nullptr && acc.getBoneTransform(transform, bone)) {
    position = transform.unknown00;
  }
}

bool CameraUtilities::getRotateAxis(const mm::Vec3 &from, const mm::Vec3 &to, mm::Vec3 &axis) {
  axis.unknown004(to, from);
  if (!axis.unknown003()) {
    axis.unknown001();
  }
  return true;
}

bool CameraUtilities::updateCollision(const fw::ColiCheckConfig &config, mm::Vec3 &position, const mm::Vec3 &target, const f32 &fov, const f32 &collisionSize) {
  mm::Vec3 direction = position - target;
  f32 distance = direction.unknown007();
  direction.unknown001();
  f32 aspect = 1.0f;
  s32 width = ml::DevGraph::getRootWidth();
  s32 height = ml::DevGraph::getRootHeight();
  if (width >= 1 && height >= 1) {
    f32 rootHeight = static_cast<f32>(height);
    aspect = static_cast<f32>(width) / rootHeight;
  }
  f32 halfHeight = collisionSize * tanf(fov * mm::DEG_TO_RAD * 0.5f);
  mm::Vec3 right;
  getRotateAxis(mm::Vec3::unitY, direction, right);
  f32 halfWidth = aspect * halfHeight;
  mm::Vec3 up;
  getRotateAxis(direction, right, up);
  right *= halfWidth;
  up *= halfHeight;
  const mm::Vec3 offset = direction * (distance + 0.5f);
  unknown017 rays[4] = {target + up - right, target + up + right, target - up - right, target - up + right};
  rays[0].unknown10 = rays[0].unknown00 + offset;
  rays[1].unknown10 = rays[1].unknown00 + offset;
  rays[2].unknown10 = rays[2].unknown00 + offset;
  rays[3].unknown10 = rays[3].unknown00 + offset;
  fw::TColiCheckResult<256> result;
  bool isHit = false;
  f32 nearest = 0.0f;
  for (unknown017 &ray : rays) {
    result.clear();
    if (fw::ColiCheck::testLineChara(result, ray.unknown00, ray.unknown10, config)) {
      mm::Vec3 hit = result.getPosition(0);
      mm::Vec3 normal = result.getNormal(0);
      if (direction.unknown005(normal) < 0.0f) {
        mm::Vec3 delta = hit - ray.unknown00;
        f32 rayDistance = delta.unknown007();
        if (!isHit) {
          nearest = rayDistance;
        } else if (rayDistance < nearest) {
          nearest = rayDistance;
        }
        isHit = true;
      }
    }
  }
  if (isHit) {
    const mm::Vec3 origin = target;
    mm::Vec3 back = position - origin;
    back.unknown001();
    mm::Vec3 offset = back * 0.5f;
    offset += position;
    offset -= origin;
    f32 ratio = nearest / offset.unknown007();
    mm::Vec3 delta = direction;
    delta *= distance;
    delta *= ratio;
    position = target + delta;
  }
  return isHit;
}

} // namespace gf
