#include "gf/object/component/env_sensor/gf_com_env_sensor.h"

#include <float.h>
#include <math.h>

#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "framework/coli/coli_object.h"
#include "framework/message/message_object.h"
#include "framework/object/component_object.h"
#include "framework/object/updatable_object.h"
#include "framework/reference_frame.h"
#include "fw/fw_coli_check.h"
#include "fw/fw_transform.h"
#include "gf/field/gf_field_local_steer.h"
#include "gf/field/gf_field_undulator.h"
#include "gf/game/gf_game_manager.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/behavior/gf_com_behavior.h"
#include "gf/object/component/enemy/gf_behavior_enemy_field.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/gf_com_collider.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_util.h"
#include "idcoli/idcoli_util_coli.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/vector.h"

namespace gf {

namespace {

// Inferred role: ground index of each foot, in the order of the bone indices unknown2b0 (1.0.0: 0x7100f73d78), shared by flushFoot and flushFakeFoot; original name unknown.
const GfEnvProperty::GROUND_INDEX unknown002[6] = {GfEnvProperty::GROUND_INDEX_UNKNOWN_1,
                                                   GfEnvProperty::GROUND_INDEX_UNKNOWN_2,
                                                   GfEnvProperty::GROUND_INDEX_UNKNOWN_3,
                                                   GfEnvProperty::GROUND_INDEX_UNKNOWN_4,
                                                   GfEnvProperty::GROUND_INDEX_UNKNOWN_5,
                                                   GfEnvProperty::GROUND_INDEX_UNKNOWN_6};

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: element of the bone index array. Its user is flushFoot (0x710051b9a4, 259 instructions). Forms tried without it: `unknown2b0[i]` in the loop keeps the pointer on the foot flags at
// this+0x2b0 (`ldrh w1, [x28, x25, lsl #1]`, 258 instructions, measured); the game shares the base this+0x2c0 (`add x8, x28, x25, lsl #1; ldurh w1, [x8, #-16]`). Helpers that take
// `this` and return the element or the value did not match either (behA7 notes). The final IR is the same: the element address made in a callee changes the order in which loop
// strength reduction meets the two arrays.
const u16 &getFootBone(const u16 (&array)[6], u32 index) { return array[index]; }

// Inferred role: bone index of a label, INVALID_BONE without a skeleton; original name unknown.
static u16 unknown004(const anm::Skeleton *skeleton, anm::LabelType type, u16 id) { return skeleton != nullptr ? skeleton->unknown006(type, id) : anm::Skeleton::INVALID_BONE; }

// Inferred role: the three foot bone indices of one label type, stored in every other element of unknown2b0; original name unknown.
static inline void unknown005(u16 *bones, const anm::Skeleton *skeleton, anm::LabelType type) {
  bones[0] = unknown004(skeleton, type, 0);
  bones[2] = unknown004(skeleton, type, 1);
  bones[4] = unknown004(skeleton, type, 2);
}

} // namespace

GfComEnvSensor::GfComEnvSensor() : unknown2bc(0xffff), unknown2d8(nullptr), unknown2e0(), unknown2e8(), unknown360(nullptr), unknown368(nullptr) {
  for (u32 i = 0; i < 6; i++) {
    unknown2b0[i] = 0xffff;
  }
  for (u32 i = 0; i < 6; i++) {
    unknown2c0[i] = 0;
  }
  m_envListener.m_comEnvSensor = this;
}

bool GfComEnvSensor::recieveMessage(fw::MessageObject *sender, fw::Message &message) {
  if (message.unknown00 == MSG_UNKNOWN_16777219) {
    procMsgActivateComponentDebugWindow(sender, static_cast<MsgDebugActivateComponentWindow &>(message));
    return true;
  }

  return false;
}

void GfComEnvSensor::procMsgActivateComponentDebugWindow(fw::MessageObject *sender, MsgDebugActivateComponentWindow &message) {}

GfComEnvSensor::~GfComEnvSensor() {}

void GfComEnvSensor::setup(const SetupInfo &info) {
  m_envSensor.m_envSensorCheckFlags |= info.unknown00;
  unknown2d8 = fw::ParamManager::get()->unknown408[8];
  unknown2e0 = unknown2d8->unknown007(info.unknown04);
  unknown2e8 = unknown2d8->unknown007(2);

  unknown2f0.unknown10.bind<GfComEnvSensor>(this, &GfComEnvSensor::flushRoot);
  fw::SensorManager *manager = fw::SensorManager::get();
  if (manager != nullptr) {
    manager->addUpdaterBeforeGame(getLayer(), unknown2f0);
  }

  const anm::Skeleton *skeleton = unknown08->getComponent<GfComModel>()->unknown28;
  unknown2bc = unknown004(skeleton, static_cast<anm::LabelType>(15), 2);
  unknown005(&unknown2b0[0], skeleton, static_cast<anm::LabelType>(0));
  unknown005(&unknown2b0[1], skeleton, static_cast<anm::LabelType>(1));

  if (info.unknown08 == 2) {
    unknown328.unknown10.bind<GfComEnvSensor>(this, &GfComEnvSensor::flushFoot);
    fw::SensorManager *footManager = fw::SensorManager::get();
    if (footManager != nullptr) {
      footManager->addUpdaterAfterAnimation(getLayer(), unknown328);
    }
  }
  if (info.unknown08 == 1) {
    unknown328.unknown10.bind<GfComEnvSensor>(this, &GfComEnvSensor::flushFakeFoot);
    fw::SensorManager *footManager = fw::SensorManager::get();
    if (footManager != nullptr) {
      footManager->addUpdaterAfterAnimation(getLayer(), unknown328);
    }
  }

  // Always true (unknown2bc is a u16), but the game keeps the test: cmn w8, #0x1 at 0x710051b8a4. Without it, or with INVALID_BONE, 353 instructions against 360.
  if (unknown2bc != -1) {
    unknown2c0[2] = 1;
    unknown2c0[3] = 1;
  }
  if (info.unknown0c) {
#line 148
    unknown360.reset(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfEnemySensor());
  }
}

void GfComEnvSensor::cleanup() {
  unknown360.reset();
  fw::SensorManager *manager = fw::SensorManager::get();
  if (manager != nullptr) {
    if (unknown2f0.unknown30) {
      manager->removeUpdaterBeforeGame(getLayer(), unknown2f0);
    }
    if (unknown328.unknown30) {
      manager->removeUpdaterAfterAnimation(getLayer(), unknown328);
    }
  }
}

void GfComEnvSensor::changeLayer(u32 oldLayer, u32 newLayer) {
  fw::SensorManager *manager = fw::SensorManager::get();
  if (manager == nullptr) {
    return;
  }

  if (unknown2f0.unknown30) {
    manager->removeUpdaterBeforeGame(oldLayer, unknown2f0);
    manager->addUpdaterBeforeGame(newLayer, unknown2f0);
  }
  if (unknown328.unknown30) {
    manager->removeUpdaterAfterAnimation(oldLayer, unknown328);
    manager->addUpdaterAfterAnimation(newLayer, unknown328);
  }
}

void GfComEnvSensor::setEnableSensor(bool isEnable) {
  if (isEnable) {
    if (!unknown2f0.unknown30) {
      fw::SensorManager *manager = fw::SensorManager::get();
      if (manager != nullptr) {
        manager->addUpdaterBeforeGame(getLayer(), unknown2f0);
      }
    }
  } else if (unknown2f0.unknown30) {
    fw::SensorManager *manager = fw::SensorManager::get();
    if (manager != nullptr) {
      manager->removeUpdaterBeforeGame(getLayer(), unknown2f0);
    }
  }
}

void GfComEnvSensor::flushEnv(const fw::Transform &transform) {
  m_envSensor.check(transform, unknown2e0);
  GfComProperty *property = unknown08->getComponent<GfComProperty>();
  if (property != nullptr) {
    GfEnvProperty *env = property->unknown28.get();
    if (env != nullptr) {
      bool isEnable = true;
      GfComCollider *collider = unknown08->getComponent<GfComCollider>();
      if (collider != nullptr) {
        fw::ColiObject *coli = collider->unknown18[0];
        if (coli != nullptr) {
          isEnable = coli->testAttribute(fw::COLI_ATRR_UNKNOWN_0);
        }
      }
      m_envSensor.writeBackProperty(isEnable, env);
    }
  }
  if (unknown360) {
    unknown360->update(static_cast<GfObj *>(unknown08)->unknownf8);
  }
}

void GfComEnvSensor::resolveTransform() {
  GfComTransform *transform = mm::mtl::dynamicCast<GfComTransform>(unknown08->unknown38[GfComTransform::COMPONENT_INDEX]);
  if (transform->unknown10->m_referenceFrame != nullptr) {
    transform->unknown10->invalidateWorld();
  }
  transform->unknown10->syncWorldTransform();
}

const fw::Transform &GfComEnvSensor::getTransform() {
  GfComTransform *transform = mm::mtl::dynamicCast<GfComTransform>(unknown08->unknown38[GfComTransform::COMPONENT_INDEX]);
  return transform->unknown10->unknown40;
}

void GfComEnvSensor::flushRoot() {
  resolveTransform();
  flushEnv(getTransform());
}

// 1.0.0: 0x710051b9a4. The ray of the foot that fails is retried from the position moved by `unitZ * scale` rotated by the world rotation (mm::Quat::unknown006).
void GfComEnvSensor::flushFoot() {
  anm::Pose *pose = mm::mtl::dynamicCast<GfComModel>(unknown08->unknown38[GfComModel::COMPONENT_INDEX])->unknown30;
  if (pose == nullptr) {
    return;
  }
  resolveTransform();
  flushRootAfterMovement();
  const unknown001 *param = unknown2e8.get<unknown001>();
  GfComTransform *transform = mm::mtl::dynamicCast<GfComTransform>(unknown08->unknown38[GfComTransform::COMPONENT_INDEX]);
  const fw::Transform &world = transform->unknown10->unknown40;
  GfEnvProperty *env = GfComProperty::unknown003(*unknown08);
  if (env == nullptr) {
    return;
  }
  for (u32 i = 0; i < 6; i++) {
    if (getFootBone(unknown2b0, i) == 0xffff) {
      continue;
    }
    const mm::Vec4 &bone = pose->getBoneModelSpace(getFootBone(unknown2b0, i)).unknown00;
    mm::Vec3 foot(bone.x, bone.y, bone.z);
    const mm::Vec3 *base = nullptr;
    if ((unknown2c0[i] & 1) != 0 && env->unknown003(GfEnvProperty::GROUND_INDEX_UNKNOWN_7)) {
      const mm::Vec4 &root = pose->getBoneModelSpace(unknown2bc).unknown00;
      foot -= mm::Vec3(root.x, root.y, root.z);
      base = &env->unknown00[GfEnvProperty::GROUND_INDEX_UNKNOWN_7].unknown00;
    }
    world.unknown10.unknown006(foot, foot);
    if (base != nullptr) {
      foot += *base;
    } else {
      foot += world.unknown00;
    }
    GfEnvProperty::GROUND_INDEX index = unknown002[i];
    if (!flushGroundSingle(env, foot, param->unknown04, param->unknown08, index)) {
      mm::Vec3 position;
      mm::Vec3 offset = mm::Vec3::unitZ * param->unknown00;
      world.unknown10.unknown006(offset, position);
      position += foot;
      if (!flushGroundSingle(env, position, param->unknown04, param->unknown08, index)) {
        env->unknown2d0 &= ~(1 << (index + 1));
      }
    }
  }
}

// Evidence (1.0.0: 0x710051bdb0): the same prologue and foot loop as flushFoot, but without the root-relative branch. When ground sample 0 is not valid (flag bit 1) the six foot bits
// (2..7) are cleared at once (`and w8, w8, #0xffffff03`: the loop over the GROUND_INDEX table folds into one mask). Otherwise the segment from `foot + (0, up, 0)` to `foot - (0, down, 0)`
// is clipped against the plane of sample 0 (the same distance tests, FLT_EPSILON guard and `start + direction * ratio` as fw::PlaneRayCaster::castRay, 1.0.0: 0x71001808f8): when it
// crosses, the foot sample is a copy of sample 0 (the 28 byte tail through the stack, 0x710051c034-0x710051c068) with the crossing point as position, otherwise the valid bit is cleared.
void GfComEnvSensor::flushFakeFoot() {
  anm::Pose *pose = mm::mtl::dynamicCast<GfComModel>(unknown08->unknown38[GfComModel::COMPONENT_INDEX])->unknown30;
  if (pose == nullptr) {
    return;
  }
  resolveTransform();
  flushRootAfterMovement();
  const unknown001 *param = unknown2e8.get<unknown001>();
  GfComTransform *transform = mm::mtl::dynamicCast<GfComTransform>(unknown08->unknown38[GfComTransform::COMPONENT_INDEX]);
  const fw::Transform &world = transform->unknown10->unknown40;
  GfEnvProperty *env = GfComProperty::unknown003(*unknown08);
  if (env == nullptr) {
    return;
  }
  if (!env->unknown003(GfEnvProperty::GROUND_INDEX_UNKNOWN_0)) {
    for (u32 i = 0; i < 6; i++) {
      env->unknown2d0 &= ~(1 << (unknown002[i] + 1));
    }
    return;
  }
  const GfEnvProperty::unknown002 &ground = env->unknown00[GfEnvProperty::GROUND_INDEX_UNKNOWN_0];
  for (u32 i = 0; i < 6; i++) {
    if (unknown2b0[i] == 0xffff) {
      continue;
    }
    const mm::Vec4 &bone = pose->getBoneModelSpace(unknown2b0[i]).unknown00;
    mm::Vec3 foot(bone.x, bone.y, bone.z);
    world.unknown10.unknown006(foot, foot);
    foot += world.unknown00;
    mm::Vec3 start = foot + mm::Vec3(0.0f, param->unknown04, 0.0f);
    mm::Vec3 end = foot + mm::Vec3(0.0f, -param->unknown08, 0.0f);
    const mm::Plane &plane = ground.unknown10;
    f32 startDistance = plane.normal.unknown005(start) + plane.distance;
    f32 endDistance = plane.normal.unknown005(end) + plane.distance;
    if (startDistance >= 0.0f && endDistance <= 0.0f) {
      GfEnvProperty::unknown002 sample = ground;
      mm::Vec3 direction = end - start;
      f32 slope = fabsf(direction.unknown005(plane.normal));
      f32 ratio = slope > FLT_EPSILON ? fabsf(startDistance) / slope : 0.0f;
      sample.unknown00 = start + direction * ratio;
      GfEnvProperty::GROUND_INDEX index = unknown002[i];
      env->unknown2d0 |= 1 << (index + 1);
      env->unknown00[index] = sample;
    } else {
      GfEnvProperty::GROUND_INDEX index = unknown002[i];
      env->unknown2d0 &= ~(1 << (index + 1));
    }
  }
}

void GfComEnvSensor::flushRootAfterMovement() {
  if (unknown2bc == -1) {
    return;
  }
  anm::Pose *pose = mm::mtl::dynamicCast<GfComModel>(unknown08->unknown38[GfComModel::COMPONENT_INDEX])->unknown30;
  if (pose == nullptr) {
    return;
  }
  GfComTransform *transform = mm::mtl::dynamicCast<GfComTransform>(unknown08->unknown38[GfComTransform::COMPONENT_INDEX]);
  const fw::Transform &world = transform->unknown10->unknown40;
  GfEnvProperty *env = GfComProperty::unknown003(*unknown08);
  if (env == nullptr) {
    return;
  }
  // The bone position is a copy (`const mm::Vec4 v`): the game loads it before the quaternion (1.0.0: 0x710051c674-0x710051c74c).
  const mm::Vec4 v = pose->getBoneModelSpace(unknown2bc).unknown00;
  mm::Vec3 position;
  world.unknown10.unknown006(mm::Vec3(v.x, v.y, v.z), position);
  position += world.unknown00;
  // The game (0x710051c764) never sets x0 for this call: flushGroundSingle, defined in this file, never reads `this` (ruling 6), so the object the original called it on cannot be
  // checked; `this` is the most plausible one.
  const unknown001 *param = static_cast<const unknown001 *>(unknown2e8.unknown00->param);
  flushGroundSingle(env, position, param->unknown0c, param->unknown10, GfEnvProperty::GROUND_INDEX_UNKNOWN_7);
}

bool GfComEnvSensor::flushGroundSingle(GfEnvProperty *property, const mm::Vec3 &position, f32 up, f32 down, GfEnvProperty::GROUND_INDEX index) {
  mm::Vec3 start = position + mm::Vec3(0.0f, up, 0.0f);
  mm::Vec3 end = position + mm::Vec3(0.0f, -down, 0.0f);
  fw::ColiCheckConfig config;
  config.unknown10 = 1;
  config.unknown04 = 0xfffffffa;
  config.unknown00 = 9;
  fw::TColiCheckResult<256> result;
  fw::ColiCheck::testLine(result, start, end, config);
  if (result.getCount() == 0) {
    return false;
  }
  GfEnvProperty::unknown002 ground;
  ground.unknown00 = result.getPosition(0);
  ground.unknown10.set(result.getPosition(0), result.getNormal(0));
  ground.unknown30 = result.getMaterial(0).m_materialBit;
  ground.unknown34 = result.getMaterial(0).unknown00;
  // The game (1.0.0: 0x710051c77c) keeps four ldr b + ucvtf. Through material.unknown18[0] the first load keeps the 4-byte alignment of the member and GVN widens the four loads
  // into one word load (ldr w + ubfx); through a u8 pointer every load has alignment 1 and stays a byte load.
  const u8 *color = result.getMaterial(0).unknown18;
  ground.unknown38.r = color[0];
  ground.unknown38.g = color[1];
  ground.unknown38.b = color[2];
  ground.unknown38.a = color[3];
  ground.unknown48 = 0;
  property->unknown2d0 |= 1 << (index + 1);
  property->unknown00[index] = ground;
  return true;
}

const mm::mtl::RTTI *GfComEnvSensor::getRTTI() const { return &m_rtti; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Its user is GfEnemySensor::update (0x710051cde4, 129 instructions). Casts the ray of the local steering of an enemy. Written in the function, the call leaves 2 blocks in another order.
static void castLocalSteerRay(GfComBehaviorEnemy *behavior, const mm::Vec3 &position) { behavior->m_behaviorEnemyField.m_fieldLocalSteer.castRay(position); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Its user is GfEnemySensor::update (0x710051cde4, 129 instructions). Casts the rays of the undulator of an enemy. Written in the function, the call leaves 1 wrong branch target.
static void castUndulatorRay(GfComBehaviorEnemy *behavior, mm::mtl::IntrusivePtr<fw::ReferenceFrame> &frame) { behavior->m_fieldUndulator.castRay(frame, true); }

void GfEnemySensor::update(GF_OBJ_HANDLE *handle) {
  unknown00 = 0;
  GfObjAcc acc(handle);
  GfObj *obj = acc.getObj();
  if (obj != nullptr) {
    GfComBehaviorEnemy *enemy = obj->getComponent<GfComBehaviorEnemy>();
    if (enemy != nullptr) {
      castLocalSteerRay(enemy, enemy->m_behaviorEnemyField.unknownc0);
      GfComTransform *transform = obj->getComponent<GfComTransform>();
      castUndulatorRay(enemy, transform->unknown18.get() == nullptr ? transform->unknown10 : transform->unknown18);
    }

    mm::Vec3 start;
    mm::Vec3 end;
    GfComBehaviorEnemy *behavior = obj->getComponent<GfComBehaviorEnemy>();
    if (behavior != nullptr) {
      start = behavior->getTransformToSearchPlayer().unknown00;
      bool isFound = false;
      GfObj *player = GfObjUtil::getObj(GfGameManager::getControlMover());
      if (player != nullptr) {
        MsgPcGetLookPoint message;
        bool isHandled = obj->sendMessage(player, message);
        if (message.unknown20 && isHandled) {
          end = message.unknown10;
          isFound = true;
        }
      }
      if (isFound) {
        fw::TColiCheckResult<256> result;
        result.clear();
        fw::ColiCheckConfig config;
        config.unknown14 = false;
        config.unknown10 = 2;
        config.unknown04 = 0x80200040;
        config.unknown00 = fw::ColiCheckConfig::FLAG_UNKNOWN_0 | fw::ColiCheckConfig::FLAG_UNKNOWN_3;
        fw::ColiCheck::testLineChara(result, start, end, config);
        unknown00 = result.isHit;
      }
    }
  }
}

} // namespace gf

template void mm::mtl::UniquePtr<gf::GfEnemySensor>::_safe_bool_helper::safe_bool_function() const;
template void mm::mtl::Delegate<void()>::memberFuncInvoker<gf::GfComEnvSensor>(const mm::mtl::Delegate<void()> *);
