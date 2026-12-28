#include "gf/field/gf_field_local_steer.h"

#include <math.h>
#include <string.h>

#include "framework/coli/coli_object.h"
#include "framework/object/component_object.h"
#include "fw/fw_coli_check.h"
#include "fw/fw_transform.h"
#include "gf/asset/gf_asset_manager.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/behavior/gf_com_behavior_mob.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/gf_com_collider.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_acc.h"
#include "gmk/gmk_route_navi.h"
#include "gmk/gmk_squad.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/rtti.h"
#include "navi/nvmsh_ac_obj.h"

namespace gf {

constexpr f32 unknown040 = 5.0f; // Inferred role: collide time out; original name unknown.

GfFieldLocalSteer::GfFieldLocalSteer(const CreateInfo *info) : unknown20(false), unknown24(0.0f) {
  if (info != nullptr) {
    create(*info);
  }
}

void GfFieldLocalSteer::create(const CreateInfo &info) {
  dispose();
  if (isUseLocalSteer(info.m_GF_OBJ_HANDLE)) {
    m_createInfo = info;
    unknown28.unknown08 = 0.0f;
    unknown28.unknown0c = 0.0f;
    unknown28.unknown10 = 0.0f;
    unknown28.unknown14 = 0.0f;
  }
}

bool GfFieldLocalSteer::isTimeOutCollide() const {
  if (m_createInfo.m_GF_OBJ_HANDLE != unknown020) {
    return unknown040 < unknown24;
  }
  return false;
}

f32 GfFieldLocalSteer::getCurAngle() const {
  f32 angle;
  if (unknown28.unknown10 == 0.0f) {
    angle = unknown28.unknown0c;
  } else {
    f32 rate = mm::max(mm::min(1.0f, unknown28.unknown14 / unknown28.unknown10), 0.0f);
    angle = unknown28.unknown08 + (unknown28.unknown0c - unknown28.unknown08) * rate;
  }
  return angle;
}

// Inferred role: the vector rotated by the quaternion, returned by value; original name unknown. Repeats the statements of mm::Quat::unknown006 on purpose (ruling 8):
// in gf::GfFieldLocalSteer::update (1.0.0: 0x710033f9a8, 319 instructions) mm::Quat::rotate, unknown006() into a local, in place or behind an inline helper all give
// 319 instructions with 4 rows of other float registers, a static function 312 aligned, and mm::Quat::rotate with this body breaks eight functions which match.
inline mm::Vec3 unknown003(const mm::Quat &rotation, const mm::Vec3 &vector) {
  f32 tx = rotation.y * vector.z - rotation.z * vector.y + rotation.w * vector.x;
  f32 ty = rotation.z * vector.x - vector.z * rotation.x + vector.y * rotation.w;
  f32 tz = vector.y * rotation.x - rotation.y * vector.x + vector.z * rotation.w;
  f32 tw = -vector.x * rotation.x - rotation.y * vector.y - vector.z * rotation.z;
  return mm::Vec3(-(rotation.z * ty) + rotation.y * tz - rotation.x * tw + rotation.w * tx,
                  -(rotation.x * tz) + rotation.z * tx - rotation.y * tw + rotation.w * ty,
                  -(rotation.y * tx) + rotation.x * ty - rotation.z * tw + rotation.w * tz);
}

void GfFieldLocalSteer::update(const UpdateInfo &info) {
  if (m_createInfo.m_GF_OBJ_HANDLE == unknown020) {
    return;
  }
  GfObjAcc acc(m_createInfo.m_GF_OBJ_HANDLE);
  if (!acc.isValid()) {
    return;
  }
  const fw::TColiCheckResult<256> &result = unknown40;
  u32 count = result.getCount();
  unknown20 = false;
  mm::Vec3 direction;
  for (u32 i = 0; i < count; i++) {
    const fw::ContactInfo &hit = result.hits[i];
    if (hit.object->m_coliUserData == nullptr) {
      continue;
    }
    GfComCollider::UserData *userData = mm::mtl::dynamicCast<GfComCollider::UserData>(hit.object->m_coliUserData);
    if (userData == nullptr) {
      continue;
    }
    GF_OBJ_HANDLE *handle = static_cast<GfObj *>(userData->m_comCollider->unknown08)->unknownf8;
    if (m_createInfo.m_GF_OBJ_HANDLE == handle) {
      continue;
    }
    if (m_createInfo.unknown18 != nullptr && !(*m_createInfo.unknown18)(*this, handle)) {
      continue;
    }
    GfObjAcc other(handle);
    if (!other.isValidTransform()) {
      continue;
    }
    direction = result.getPosition(i) - other.getWorldTransform().unknown00;
    direction.y = 0.0f;
    if (direction.unknown003()) {
      continue;
    }
    direction.unknown002();
    unknown20 = true;
    break;
  }
  f32 angle;
  if (unknown20) {
    unknown24 += info.unknown10;
    mm::Quat rotation = mm::Quat::unknown002(acc.getWorldTransform().unknown10);
    mm::Vec3 rotated = unknown003(rotation, direction);
    angle = atan2f(rotated.x, rotated.z);
    unknown28.start(getCurAngle(), angle, m_createInfo.unknown10);
  } else {
    unknown24 = 0.0f;
    unknown28.start(getCurAngle(), 0.0f, m_createInfo.unknown10);
  }
  if (unknown28.unknown14 < unknown28.unknown10) {
    f32 next = unknown28.unknown14 + info.unknown10;
    unknown28.unknown14 = unknown28.unknown10 < next ? unknown28.unknown10 : next;
  }
  angle = getCurAngle();
  if (fabsf(angle) <= 0.000001f) {
    unknown28.unknown08 = unknown28.unknown0c = unknown28.unknown10 = unknown28.unknown14 = 0.0f;
  }
}

void GfFieldLocalSteer::dispose() {
  m_createInfo.m_GF_OBJ_HANDLE = unknown020;
  m_createInfo.unknown08 = 2.0f;
  m_createInfo.unknown0c = 1.0f;
  m_createInfo.unknown10 = 0.5f;
  m_createInfo.unknown14 = true;
  m_createInfo.unknown18 = 0;
}

bool GfFieldLocalSteer::isUseLocalSteer(GF_OBJ_HANDLE *handle) {
  const char *model = GfAssetManager::getModelInfo(GfObjUtil::getAssetHandle(handle));
  if (model == nullptr) {
    return true;
  }
  return strcmp(model, "np510301") != 0 && strcmp(model, "np510311") != 0 && strcmp(model, "np550401") != 0;
}

void GfFieldLocalSteer::castRay(const mm::Vec3 &position) {
  unknown40.clear();
  if (m_createInfo.m_GF_OBJ_HANDLE == unknown020) {
    return;
  }
  GfObjAcc acc(m_createInfo.m_GF_OBJ_HANDLE);
  if (!acc.isValid()) {
    return;
  }
  const mm::Vec3 &origin = acc.getWorldTransform().unknown00;
  mm::Vec3 ray = position - origin;
  if (fabsf(ray.x) <= 0.000001f && fabsf(ray.y) <= 0.000001f && fabsf(ray.z) <= 0.000001f) {
    return;
  }
  f32 length = ray.unknown007();
  if (m_createInfo.unknown08 < length) {
    ray *= m_createInfo.unknown08 / length;
  }
  fw::ColiCheckConfig config;
  config.unknown14 = true;
  config.unknown00 = 2;
  config.unknown10 = m_createInfo.unknown14 ? 1 : 2;
  mm::Vec3 end = ray + (origin + mm::Vec3(0.0f, m_createInfo.unknown0c, 0.0f));
  fw::ColiCheck::testLineChara(unknown40, origin, end, config);
}

void GfFieldLocalSteer::apply(mm::Vec3 &result, const mm::Vec3 &direction) const {
  f32 angle = getCurAngle();
  if (angle == 0.0f) {
    result = direction;
  } else {
    mm::Mat44 rotation;
    rotation.setRotY(angle);
    result = mm::unknown019(rotation, direction);
  }
}

void validateGmkRouteNaviConsideringGfLocalSteer(gmk::GmkRouteNavi &navi, const GfFieldLocalSteer &steer, const mm::Vec3 &position) {
  if (navi.m_createInfo.isValid() && navi.m_gmkAcc.isValid() && navi.unknown80 && steer.m_createInfo.m_GF_OBJ_HANDLE != unknown020 && steer.unknown20) {
    f32 dx = navi.unknown90.x - position.x;
    f32 dy = navi.unknown90.y - position.y;
    f32 dz = navi.unknown90.z - position.z;
    if (sqrtf(dx * dx + dy * dy + dz * dz) < steer.m_createInfo.unknown08) {
      navi.updateNextPos();
    }
  }
}

bool canGetMoveVec(const navi::NvmshAcObj *navi) {
  bool result = false;
  if (navi != nullptr && (navi->unknown10 & 2) != 0 && navi->unknown08 == 1) {
    result = true;
  }
  return result;
}

bool getMoveVec(mm::Vec3 &vector, const navi::NvmshAcObj *navi) {
  if (canGetMoveVec(navi)) {
    vector = navi->getMoveVec();
    return true;
  }
  return false;
}

bool execEndSchedule(fw::ComponentObject &component) {
  GfComAsm *comAsm = static_cast<GfObj *>(component.unknown08)->getComponent<GfComAsm>();
  if (comAsm != nullptr) {
    const char *state = comAsm->getStateName(ANIM_LAYER_UNKNOWN_0);
    if (state != nullptr && strstr(state, "S_schedule_") != nullptr) {
      mm::mtl::FixStr<32> command(state);
      command[0] = 'C';
      command[command.length() - 1] = '2';
      return comAsm->execCmd(command.c_str(), ANIM_LAYER_UNKNOWN_0);
    }
  }
  return false;
}

// Inferred helper: squad of the behavior component T of an object; original name unknown.
template <typename T> static gmk::GmkSquad *unknown002(GF_OBJ_HANDLE *handle) {
  GfObjAcc acc(handle);
  GfObj *obj = acc.getObj();
  if (obj != nullptr) {
    T *behavior = obj->getComponent<T>();
    if (behavior != nullptr) {
      return behavior->unknown009();
    }
  }
  return nullptr;
}

template <typename T> bool GfFieldLocalSteer::TIsTargetNotSameSquad<T>::operator()(const GfFieldLocalSteer &steer, GF_OBJ_HANDLE *handle) const {
  gmk::GmkSquad *squad = unknown002<T>(steer.m_createInfo.m_GF_OBJ_HANDLE);
  if (squad == nullptr) {
    return true;
  }
  if (squad == unknown002<T>(handle)) {
    const gmk::GmkSquadLeader *leader = squad->getBindedGmkSquadLeader();
    if (leader != nullptr && leader->getData()->unknown00 == 1) {
      return false;
    }
  }
  return true;
}

} // namespace gf

template class gf::GfFieldLocalSteer::TIsTargetNotSameSquad<gf::GfComBehaviorEnemy>;
template class gf::GfFieldLocalSteer::TIsTargetNotSameSquad<gf::GfComBehaviorMob>;
