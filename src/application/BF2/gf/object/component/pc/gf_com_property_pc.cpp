#include "gf/object/component/pc/gf_com_property_pc.h"

#include <float.h>
#include <math.h>

#include "anm/anm_qs_transform.h"
#include "framework/coli/coli_object.h"
#include "framework/message/message_object.h"
#include "framework/object/component_object.h"
#include "framework/object/updatable_object.h"
#include "framework/reference_frame.h"
#include "fw/fw_camera.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/game/gf_game_player_formation.h"
#include "gf/object/component/behavior/gf_com_behavior.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/gf_com_collider.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/gf_component.h"
#include "gf/object/component/pc/gf_pc_agent.h" // IWYU pragma: keep
#include "gf/object/component/pc/param/gf_pc_param.h"
#include "gf/object/component/pc/plugin/gf_pc_attach_plugin.h"
#include "gf/object/component/property/gf_env_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/unique_ptr.h" // IWYU pragma: keep

namespace gf {

GfComPropertyPc::GfComPropertyPc()
    : unknown38(0xffffffff), unknown3c(0), unknown40(0.0f), unknown50(mm::Vec3::zero), unknown60(), unknown6c(), unknown80(mm::Vec3::zero), unknown90(0.0f), unknown94(0.0f), unknownc0(0.0f),
      unknownd0(mm::Vec3::zero), unknowne0(mm::Vec3::zero), unknownf0(0.0f), unknown100(mm::Vec3::zero), unknown110(), unknown114(0), unknown118(0.0f), unknown11c(0.0f), unknown120(0), unknown150(0),
      unknown1c0(mm::Vec3::zero), unknown1d0(mm::Vec3::zero), unknown1e0(mm::Vec3::zero), unknown1f0(mm::Vec3::zero), unknown200(mm::Vec3::zero), unknown210(mm::Vec3::zero),
      unknown220(mm::Vec3::zero), unknown230(mm::Vec3::zero), unknown240(mm::Vec3::zero), unknown250(mm::Vec3::zero), unknown260(mm::Vec3::zero), unknown270(mm::Vec3::zero),
      unknown280(mm::Vec3::zero), unknown290(mm::Vec3::zero), unknown2a0(mm::Vec3::zero), unknown2b0(mm::Vec3::zero), unknown2c0(mm::Vec3::zero), unknown2d0(mm::Vec3::zero),
      unknown2e0(mm::Vec3::zero), unknown2f0(0.0f), unknown2f4(0.0f), unknown2f8(0.0f) {
  m_locomotion.unknown00 = mm::Vec3::zero;
  m_locomotion.unknown10 = mm::Quat::identity;
}

bool GfComPropertyPc::existInputXY() const {
  const pc::InputParam *param = static_cast<const pc::InputParam *>(unknown300->unknown10[0].param);
  bool exist = false;
  if (!(fabsf(unknown60.unknown00) < param->threshold) || !(fabsf(unknown60.unknown04) < param->threshold)) {
    exist = true;
  }

  return exist;
}

const mm::mtl::RTTI *GfComPropertyPc::getRTTI() const { return &m_rtti; }

f32 GfComPropertyPc::getGravity() const {
  if (!unknown110.unknown110_3) {
    return 0.0f;
  }

  return -static_cast<const pc::MoveParam *>(unknown300->unknown10[1].param)->gravity;
}

const fw::Transform &GfComPropertyPc::getLocomotion() const {
  static const fw::Transform unknown014 = {mm::Vec3::zero, mm::Quat::identity}; // Inferred role: identity; original name unknown.
  const fw::Transform &locomotion = unknown110.unknown110_2 ? m_locomotion : unknown014;
  return locomotion;
}

void GfComPropertyPc::setup(const SetupInfo &info) {
  unknown38 = info.unknown00;
  unknown3c = info.unknown04;
  unknown40 = info.unknown08;
  resetInput();
  if (info.unknown0c) {
    unknown110.unknown113_7 = true;
  } else {
    unknown110.unknown113_7 = false;
  }
  if (info.unknown0c) {
    unknown110.unknown111_6 = true;
  } else {
    unknown110.unknown111_6 = false;
  }
  unknown110.unknown110_3 = true;
  unknown110.unknown110_4 = true;
  unknown110.unknown111_0 = true;
  if (unknown38 == 0) {
    unknown110.unknown111_2 = true;
  } else {
    unknown110.unknown111_2 = false;
  }

  const fw::ReferenceFrame *frame = unknown08->getComponent<GfComTransform>()->unknown001().operator->();
  unknown160 = frame->unknown40;
  unknown180 = unknown160;
  syncDirection();

  {
    mm::Mat44 view;
    view.unknown030(mm::Vec3(0.0f, 5.0f, 20.0f), mm::Vec3::zero, 0.0f);
    setViewMtx(view);
  }
  updateWorldDirs();
  if (unknown40 > FLT_EPSILON) {
    mm::Vec3 head = unknown1e0 * unknown40;
    head += unknown160.unknown00;
    unknown50 = head;
  }
  resetParams();

  {
    DataParamAcc acc(static_cast<GfObj *>(unknown08)->unknownf8);
    unknown2f0 = static_cast<u16>(acc.getChestHeight()) * 0.01f;
    unknown2f4 = (unknown2f0 + unknown2f0) / 3.0f;
    unknown2f8 = static_cast<u16>(acc.getLandingHeight()) * 0.01f;
  }

  m_propertyField.setup(*this);
  m_battleProperty.setup(*this);
  getEnvSensor()->unknown021(m_propertyField.getWallHeightOffset());

  MsgObjectFlushProperty message;
  procMsgObjectFlushProperty(static_cast<GfObj *>(unknown08), message);
}

void GfComPropertyPc::setLocomotion(const anm::QsTransform &locomotion) {
  m_locomotion.unknown00 = mm::Vec3(locomotion.unknown00.x, locomotion.unknown00.y, locomotion.unknown00.z);
  m_locomotion.unknown10 = locomotion.unknown10;
  unknown110.unknown110_2 = true;
}

void GfComPropertyPc::setPadControl(bool padControl) {
  if (padControl) {
    unknown110.unknown111_2 = true;
  } else {
    unknown110.unknown111_2 = false;
  }

  resetParams();
  m_propertyField.resetStatus(*this);
}

void GfComPropertyPc::resetParams() {
  fw::ParamManager *manager = fw::ParamManager::get();
  unknown300 = manager->unknown408[13];
  if (unknown110.unknown111_2) {
    m_propertyField.unknown08 = manager->unknown408[14];
  } else {
    m_propertyField.unknown08 = manager->unknown408[15];
  }
}

void GfComPropertyPc::cleanup() {
  m_battleProperty.cleanup(*this);
  m_propertyField.cleanup(*this);
  m_propertyField.unknown08 = nullptr;
  unknown300 = nullptr;
  unknown38 = 0xffffffff;
  unknown3c = 0;
}

void GfComPropertyPc::procMsgObjectFlushProperty(fw::MessageObject *sender, MsgObjectFlushProperty &message) {
  GfObjProperty *property = GfObjUtil::getProperty(static_cast<GfObj *>(unknown08)->unknownf8);
  unknown070 *move = property->unknown18;
  if (move != nullptr) {
    move->unknown10 = unknown160.unknown00;
    move->unknown20 = unknown160.unknown10;
    GfComTransform *transform = unknown08->getComponent<GfComTransform>();
    if (transform != nullptr) {
      fw::ReferenceFrame *frame = transform->unknown001().get();
      if (frame != nullptr) {
        move->unknown30 = frame->unknown40.unknown00;
        move->unknown40 = frame->unknown40.unknown10;
      }
    }
    move->unknown7d = unknown110.unknown110_4;
    const EnviromentSensor &sensor = *getEnvSensor();
    const EnviromentSensor::GroundInfo *ground = sensor.unknown007();
    if (move->unknown7d && sensor.unknown24_0) {
      move->unknown70 = ground->unknown00.y;
      move->unknown50 = ground->unknown10;
    }
    if (unknown110.unknown111_3) {
      move->unknown00 = PROPERTY_MOVE_UNKNOWN_6;
    } else if (unknown110.unknown110_5) {
      move->unknown00 = PROPERTY_MOVE_UNKNOWN_2;
    } else if (m_propertyField.unknown10_4) {
      move->unknown00 = PROPERTY_MOVE_UNKNOWN_3;
    } else if (m_propertyField.unknown11_1) {
      move->unknown00 = PROPERTY_MOVE_UNKNOWN_1;
    } else if (m_propertyField.unknown11_2) {
      move->unknown00 = PROPERTY_MOVE_UNKNOWN_4;
    } else if (m_propertyField.unknown11_3) {
      move->unknown00 = PROPERTY_MOVE_UNKNOWN_5;
    } else if (unknown110.unknown110_1 && m_battleProperty.unknown17) {
      move->unknown00 = PROPERTY_MOVE_UNKNOWN_1;
    } else {
      move->unknown00 = PROPERTY_MOVE_UNKNOWN_0;
    }
    move->unknown7f = !unknown80.unknown003() || !(fabsf(unknown90) <= FLT_EPSILON) || !(fabsf(unknown94) <= FLT_EPSILON) || !m_locomotion.unknown00.unknown003() ||
                      !m_locomotion.unknown10.unknown003() || !(fabsf(unknownc0) <= FLT_EPSILON);
    move->unknown80 = unknown120 == 1;
    const GfEnvProperty *env = unknown28.get();
    if (env != nullptr) {
      const GfEnvProperty::unknown002 *sample = env->unknown004(0);
      move->unknownb0 = sample != nullptr ? sample->unknown34 : 0;
      if (env->unknown2d0 & 1) {
        move->unknownb4 = env->unknown280.unknown38;
        move->unknown74 = env->unknown280.unknown00;
        move->unknown78 = env->unknown280.unknown34;
      } else {
        move->unknownb4 = 1;
        move->unknown74 = 0.0f;
        move->unknown78 = 0.0f;
      }
    }
    move->unknownb8 = unknown2f0;
    move->m_GF_OBJ_HANDLE = unknown020;
    const GfComBehavior *behavior = unknown08->getComponent<GfComBehavior>();
    if (behavior != nullptr) {
      pc::AttachPlugin *attach = behavior->unknown001<pc::AttachPlugin>(12);
      if (attach != nullptr) {
        move->m_GF_OBJ_HANDLE = attach->m_GF_OBJ_HANDLE;
      }
    }
    move->unknownc8 = unknownc0;
  }
  if (property->unknown10 != nullptr) {
    property->unknown10->unknown30 = unknown110.unknown110_1;
  }
  if (unknown110.unknown110_0) {
    m_propertyField.recieveMessage(*this, sender, message);
  }
  if (unknown110.unknown110_1) {
    m_battleProperty.recieveMessage(*this, sender, message);
  }
}

void GfComPropertyPc::writeBack() {
  GfComTransform *transform = unknown08->getComponent<GfComTransform>();
  transform->unknown10->unknown003() = unknown160;
  if (transform->unknown10->m_referenceFrame != nullptr) {
    transform->unknown10->syncLocalTransform();
  }
  if (transform->unknown18.get() != nullptr) {
    transform->unknown18->invalidateWorld();
    transform->unknown18->syncWorldTransform();
  }
  unknown180 = unknown1a0;
}

void GfComPropertyPc::procMsgObjectGetVelocity(fw::MessageObject *sender, MsgObjectGetVelocity &message) { message.unknown10 = unknown80 + mm::Vec3::unitY * unknown90; }

void GfComPropertyPc::updateWorldDirs() {
  unknown290 = mm::Vec3::unitY;
  unknown2b0 = unknown250 - unknown290 * (unknown250.x * unknown290.x + unknown250.y * unknown290.y + unknown250.z * unknown290.z);
  if (unknown2b0.unknown003()) {
    unknown2b0 = unknown1e0 - unknown290 * (unknown1e0.x * unknown290.x + unknown1e0.y * unknown290.y + unknown1e0.z * unknown290.z);
  }
  if (!unknown2b0.unknown003()) {
    unknown2b0.unknown001();
  }
  unknown2d0 = unknown270 - unknown290 * (unknown270.x * unknown290.x + unknown270.y * unknown290.y + unknown270.z * unknown290.z);
  if (unknown2d0.unknown003()) {
    unknown2d0 = unknown200 - unknown290 * (unknown200.x * unknown290.x + unknown200.y * unknown290.y + unknown200.z * unknown290.z);
  }
  if (!unknown2d0.unknown003()) {
    unknown2d0.unknown001();
  }
  unknown2a0 = mm::Vec3(-unknown290.x, -unknown290.y, -unknown290.z);
  unknown2c0 = mm::Vec3(-unknown2b0.x, -unknown2b0.y, -unknown2b0.z);
  unknown2e0 = mm::Vec3(-unknown2d0.x, -unknown2d0.y, -unknown2d0.z);
}

// Inferred helper: row of a matrix as a vector; original name unknown.
static mm::Vec3 unknown015(const mm::Mat44 &matrix, int row) { return mm::Vec3(matrix.rows[row][0], matrix.rows[row][1], matrix.rows[row][2]); }

void GfComPropertyPc::setViewMtx(const mm::Mat44 &view) {
  mm::Mat44 matrix(view);
  matrix.unknown012();
  unknown220 = unknown015(matrix, 3);
  unknown270 = unknown015(matrix, 0);
  unknown230 = unknown015(matrix, 1);
  unknown260 = unknown015(matrix, 2);
  unknown250 = unknown015(matrix, 2) * -1.0f;
  unknown240 = unknown015(matrix, 1) * -1.0f;
  unknown280 = unknown015(matrix, 0) * -1.0f;
}

void GfComPropertyPc::resetInput() {
  unknown60.unknown00 = 0.0f;
  unknown60.unknown04 = 0.0f;
  unknown60.unknown08.clear();
  unknown6c.unknown00 = 0.0f;
  unknown6c.unknown04 = 0.0f;
  unknown6c.unknown08.clear();
}

void GfComPropertyPc::setInputDirPow(const mm::Vec3 &direction, f32 power) {
  // Decision 2026-11-14 #5: the three axes of the input basis are written as the columns of the matrix (0x7100570be4);
  // written row by row the same 169 instructions load the axes in another order.
  mm::Mat44 axes;
  axes.rows[0][0] = unknown2e0.x;
  axes.rows[1][0] = unknown290.x;
  axes.rows[2][0] = unknown2b0.x;
  axes.rows[3][0] = 0.0f;
  axes.rows[0][1] = unknown2e0.y;
  axes.rows[1][1] = unknown290.y;
  axes.rows[2][1] = unknown2b0.y;
  axes.rows[3][1] = 0.0f;
  axes.rows[0][2] = unknown2e0.z;
  axes.rows[1][2] = unknown290.z;
  axes.rows[2][2] = unknown2b0.z;
  axes.rows[3][2] = 0.0f;
  axes.rows[0][3] = 0.0f;
  axes.rows[1][3] = 0.0f;
  axes.rows[2][3] = 0.0f;
  axes.rows[3][3] = 1.0f;
  mm::Mat44 inverse = axes.unknown003();
  mm::Vec3 input(direction.x * inverse.rows[0][0] + direction.y * inverse.rows[1][0] + direction.z * inverse.rows[2][0] + inverse.rows[3][0],
                 0.0f,
                 direction.x * inverse.rows[0][2] + direction.y * inverse.rows[1][2] + direction.z * inverse.rows[2][2] + inverse.rows[3][2]);
  if (!input.unknown003()) {
    input.unknown001();
  }
  unknown60.unknown00 = -(input.x * power);
  unknown60.unknown04 = input.z * power;
}

EnviromentSensor *GfComPropertyPc::getEnvSensor() const { return &unknown08->getComponent<GfComEnvSensor>()->m_envSensor; }

void GfComPropertyPc::setEnvSensorCheckFlags(u32 flags, bool isEnable) {
  EnviromentSensor *sensor = &unknown08->getComponent<GfComEnvSensor>()->m_envSensor;
  if (isEnable) {
    sensor->m_envSensorCheckFlags |= flags;
  } else {
    sensor->m_envSensorCheckFlags &= ~flags;
  }
}

bool GfComPropertyPc::testEnvSensorCheckFlags(EnviromentSensor::Flag flag) {
  EnviromentSensor *sensor = &mm::mtl::dynamicCast<GfComEnvSensor>(unknown08->unknown38[GfComEnvSensor::COMPONENT_INDEX])->m_envSensor;
  return (sensor->m_envSensorCheckFlags & flag) != 0;
}

bool GfComPropertyPc::recieveMessage(fw::MessageObject *sender, fw::Message &message) {
  // The order of the cases is free in the source but not for the code: of the 24 orders of these four cases only the 8 that put 0x100003b (flush) before 0x100001c and 0x1000046 give the game's
  // compare tree (split at 0x100003a, then 0x1000003 and 0x100001c below, 0x1000046 and 0x100003b above: 82 instructions); the ascending order gives 81, first difference at +0x3c.
  switch (message.unknown00) {
  case MSG_UNKNOWN_16777219:
    procMsgActivateComponentDebugWindow(sender, static_cast<MsgDebugActivateComponentWindow &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777275:
    procMsgObjectFlushProperty(sender, static_cast<MsgObjectFlushProperty &>(message));
    return true;
  case MSG_UNKNOWN_16777286:
    procMsgObjectGetVelocity(sender, static_cast<MsgObjectGetVelocity &>(message));
    return true;
  case MSG_PC_FIELD_NOTIFY_UNKNOWN_16777244:
    procMsgPcFieldNotifyChangePlayerID(sender, static_cast<MsgPcFieldNotifyChangePlayerID &>(message));
    return true;
  }
  if (unknown110.unknown110_0 && m_propertyField.recieveMessage(*this, sender, message)) {
    return true;
  }
  if (unknown110.unknown110_1 && m_battleProperty.recieveMessage(*this, sender, message)) {
    return true;
  }
  return GfComProperty::recieveMessage(sender, message);
}

void GfComPropertyPc::procMsgActivateComponentDebugWindow(fw::MessageObject *sender, MsgDebugActivateComponentWindow &message) {}

void GfComPropertyPc::procMsgPcFieldNotifyChangePlayerID(fw::MessageObject *object, MsgPcFieldNotifyChangePlayerID &message) { unknown38 = message.playerId; }

void GfComPropertyPc::procMsgPcFieldWarpCancel(fw::MessageObject *object, MsgPcFieldWarpCancel &message) { unknown110.unknown113_2 = false; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: whether the slip flag 0x20 of the ground is set for a pc with the attribute flag unknown110_4. Single user: GfComPropertyPc::flush (0x7100570610, 241 instructions). The same test written in
// the caller gives 243 instructions or two differing blocks (about 20 forms).
static bool isGroundFlagOn(bool isOn, const EnviromentSensor::GroundInfo *ground, bool isGround) {
  if (!isGround || !isOn) {
    return false;
  }
  return (ground->unknown30 & 0x20) != 0;
}

void GfComPropertyPc::flush() {
  GfComTransform *transform = unknown08->getComponent<GfComTransform>();
  if (transform->unknown10->m_referenceFrame != nullptr) {
    transform->unknown10->invalidateWorld();
  }
  const fw::Transform &world = transform->unknown10->getSyncedWorldTransform();
  unknown1a0 = unknown160;
  unknown160 = world;
  syncDirection();
  m_locomotion.unknown00 = mm::Vec3::zero;
  m_locomotion.unknown10 = mm::Quat::identity;
  unknown110.unknown110_2 = false;

  fw::ColiObject *coli = unknown08->getComponent<GfComCollider>()->unknown001();
  if (coli != nullptr) {
    unknown041(coli->testAttribute(fw::COLI_ATRR_UNKNOWN_0));
  }

  const EnviromentSensor &sensor = *getEnvSensor();
  bool isGround = sensor.unknown24_0;
  const EnviromentSensor::GroundInfo *ground = isGround ? &sensor.m_verticalData : nullptr;
  if (sensor.unknown24_1) {
    unknown118 = sensor.m_verticalData.unknown70.unknown00;
    f32 depth = unknown118 - unknown160.unknown00.y;
    bool isInWater = false;
    if (depth <= 0.0f) {
      unknown114 = 0;
    } else {
      isInWater = true;
      if (depth < unknown2f4) {
        unknown114 = 1;
      } else if (depth < unknown2f0 - 0.0001f) {
        unknown114 = 2;
      } else {
        unknown114 = 3;
      }
    }
    unknown11c = ground != nullptr ? unknown118 - ground->unknown00.y : FLT_MAX;
    if (isInWater) {
      if (sensor.m_verticalData.unknown70.unknown30 != fw::COLI_INVALID_DAMAGE_ID) {
        unknown110.unknown111_5 = true;
      } else {
        unknown110.unknown111_5 = false;
      }
    } else {
      unknown110.unknown111_5 = false;
    }
  } else {
    unknown114 = 0;
    unknown11c = 0.0f;
  }
  if (isGroundFlagOn(unknown110.unknown110_4, ground, isGround)) {
    unknown110.unknown110_7 = true;
  } else {
    unknown110.unknown110_7 = false;
  }

  if (fw::CameraManager::get() != nullptr) {
    setViewMtx(fw::CameraManager::get()->unknown20[0].unknown40);
    updateWorldDirs();
  }
  if (unknown110.unknown110_0) {
    m_propertyField.flush(*this);
    m_propertyField.flushOwner(*this);
  }
  if (unknown110.unknown110_1) {
    m_battleProperty.flush(*this);
    m_battleProperty.flushOwner(*this);
  }
}

void GfComPropertyPc::syncDirection() {
  const mm::Quat &rotation = unknown160.unknown10;
  rotation.unknown006(mm::Vec3::unitY, unknown1c0);
  rotation.unknown006(mm::Vec3::unitZ, unknown1e0);
  rotation.unknown006(mm::Vec3::unitX, unknown210);
  unknown1f0 = -unknown1e0;
  unknown1d0 = -unknown1c0;
  unknown200 = -unknown210;
}

} // namespace gf

template void mm::mtl::UniquePtr<gf::pc::Agent>::_safe_bool_helper::safe_bool_function() const;
