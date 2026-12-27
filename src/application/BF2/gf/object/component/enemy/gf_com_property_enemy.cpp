#include "gf/object/component/enemy/gf_com_property_enemy.h"

#include "battle/btl_system_balance_access.h"
#include "framework/object/updatable_object.h"
#include "framework/reference_frame.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_setup.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/rtti.h"

namespace gf {

GfComPropertyEnemy::GfComPropertyEnemy() : unknown60(mm::Vec3::zero), unknown70(mm::Quat::identity), unknown80(mm::Vec3::zero), unknown90(mm::Quat::identity) {}

GfComPropertyEnemy::~GfComPropertyEnemy() {}

void GfComPropertyEnemy::writeBack() {
  unknown60 = unknown80;
  unknown70 = unknown90;
}

// 1.0.0: 0x710051ab5c, 52 instructions. The game inlines the two copies of writeBack() here (ruling 8, P4): the call form `writeBack();` measured 53 instructions (the second `ldr w10, [x8, #68]`
// moves), the two statements written out give the game's code.
void GfComPropertyEnemy::setup(const SetupInfo &info) {
  m_battleProperty.Initialize(*this);
  const fw::Transform &transform = unknown08->getComponent<GfComTransform>()->unknown001()->unknown40;
  unknown80 = transform.unknown00;
  unknown90 = transform.unknown10;
  unknown60 = unknown80;
  unknown70 = unknown90;
}

void GfComPropertyEnemy::flush() {
  m_battleProperty.Update(*this);
  const fw::Transform &transform = unknown08->getComponent<GfComTransform>()->unknown001()->unknown40;
  unknown80 = transform.unknown00;
  unknown90 = transform.unknown10;
}

// Inferred role: gets the env sensor component of an object; original name unknown. getWaterHeight (1.0.0: 0x710051ad18) and isFieldDeadCondMatched (0x710051ae64) keep the null test of the
// component (cbz x21 at 0x710051ad40): read directly after getComponent<GfComEnvSensor>(), the test is dropped (43 instructions against 44). The cause is written at UpdatableObject::getComponent.
static GfComEnvSensor *unknown030(fw::UpdatableObject *object) { return object->getComponent<GfComEnvSensor>(); }

bool GfComPropertyEnemy::getWaterHeight(f32 &height) const {
  GfComEnvSensor *envSensor = unknown030(unknown08);
  if (!envSensor->m_envSensor.unknown24_1) {
    return false;
  }
  GfObjAcc acc(static_cast<GfObj *>(unknown08)->unknownf8);
  if (acc.getObj() == nullptr) {
    return false;
  }
  height = envSensor->m_envSensor.m_verticalData.unknown70.unknown00 - acc.getWorldTransformNoSync().unknown00.y;
  return true;
}

void GfComPropertyEnemy::cleanup() { m_battleProperty.Finalize(*this); }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Gets the chest height rate at which water kills an enemy of this move type, false for the types water cannot kill. Written into isFieldDeadCondMatched the switch gives 161 instructions against 166.
static bool getWaterDeadRate(fw::UpdatableObject *object, f32 &rate) {
  DataParamAcc acc(static_cast<GfObj *>(object)->unknownf8);
  rate = 1.0f;
  switch (acc.getSDataEnemy()->unknown9a) {
  case 0:
    rate = btl::BtlSystemBalanceAccess::get()->unknownad;
    break;
  case 1:
  case 3:
    return false;
  case 2:
    rate = btl::BtlSystemBalanceAccess::get()->unknownae;
    break;
  }
  return true;
}

bool GfComPropertyEnemy::isFieldDeadCondMatched() const {
  GfComEnvSensor *envSensor = unknown030(unknown08);
  if (envSensor->m_envSensor.unknown24_2) {
    const fw::Transform &transform = unknown08->getComponent<GfComTransform>()->unknown001()->getSyncedWorldTransform();
    f32 deadHeight = envSensor->m_envSensor.m_verticalData.unknownb0.unknown00.y;
    if (deadHeight < unknown60.y && transform.unknown00.y <= deadHeight) {
      return true;
    }
  }
  bool isUnder = false;
  bool isTarget = true;
  f32 waterHeight;
  if (getWaterHeight(waterHeight)) {
    f32 chestHeight = getChestHeight();
    f32 rate;
    isTarget = getWaterDeadRate(unknown08, rate);
    if (!isTarget || chestHeight * rate <= waterHeight) {
      isUnder = true;
    }
  }
  return isUnder && isTarget;
}

f32 GfComPropertyEnemy::getChestHeight() const {
  DataParamAcc acc(static_cast<GfObj *>(unknown08)->unknownf8);
  f32 height = acc.getChestHeight() * 0.01f;
  GfObjSetupEnemy *setup = mm::mtl::dynamicCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(static_cast<GfObj *>(unknown08)->unknownf8)->unknown30);
  return height * setup->unknown40;
}

const mm::mtl::RTTI *GfComPropertyEnemy::getRTTI() const { return &m_rtti; }

} // namespace gf
