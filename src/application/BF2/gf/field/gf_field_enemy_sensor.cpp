#include "gf/field/gf_field_enemy_sensor.h"

#include <math.h>

#include "bdat.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_bdat_chrenarrange.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_obj_enemy.h"
#include "gf/object/component/enemy/gf_beh_field_owner.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_manager.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/unique_ptr.h"

namespace gf {

GfFieldEnemySensor::GfFieldEnemySensor(const CreateInfo *info)
    : unknown60(0), unknown61(false), unknown80(false), unknown88(nullptr), unknown90(0.0f), unknown94(0.0f), unknown98(false), unknown99(false), unknowna0(nullptr), unknowna8(0.0f), unknownac(false),
      unknownf0(false) {
  if (info != nullptr) {
    create(*info);
  }
}

void GfFieldEnemySensor::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  unknown60 = Bdat::getValCheck(GfDataBdat::getFP(BDAT_CHR_EN_ARRANGE), "Detects", m_createInfo.unknown44, 1);
  u8 *rsc = GfDataBdat::getFP(BDAT_RSC_EN);
  unknown61 = Bdat::getFlagVal(rsc, "Flag", m_createInfo.unknown40, "UseSearchBone") != 0;
  // Debug value case of decisions 44 and 57 (the three angle locals), measured with `-mllvm -print-after-all -mllvm -filter-print-funcs=<mangled>`
  // against `mm::unknown005(unknown70, mm::Vec3(<the three expressions>))` (DBG_VALUE, debug locations and the scratch file name normalised away):
  // from the first InstCombine on (the temporary `Vec3` of the call form differs only in the early passes up to Simplify the CFG) the IR and every
  // machine pass up to Stack Slot Coloring are identical, with DBG_VALUE `rotX`, `rotY`, `rotZ` after the three `scvtf` products; the first pass that
  // differs is "A57 FP Anti-dependency breaker": `fmul s3, s0, s8` (and `fmul s17` for the last product) without the locals, the game's
  // `fmul s0, s0, s8` (0x71005112ac) with them.
  f32 rotX = static_cast<s16>(Bdat::getValCheck(rsc, "SearchBoneRX", m_createInfo.unknown40, 5)) * mm::DEG_TO_RAD;
  f32 rotY = static_cast<s16>(Bdat::getValCheck(rsc, "SearchBoneRY", m_createInfo.unknown40, 5)) * mm::DEG_TO_RAD;
  f32 rotZ = static_cast<s16>(Bdat::getValCheck(rsc, "SearchBoneRZ", m_createInfo.unknown40, 5)) * mm::DEG_TO_RAD;
  mm::unknown005(unknown70, mm::Vec3(rotX, rotY, rotZ));
  if ((m_createInfo.unknown48 | m_createInfo.unknown4c) >= 0) {
    createByGmkBattleLock();
  } else if (unknown60 != 0) {
    createBy_CHR_EnArrange();
  }
}

void GfFieldEnemySensor::dispose() {
  unknownf0 = false;
  unknownac = false;
  unknowna8 = 0.0f;
  mm::mtl::safeRelease(unknowna0);
  unknown98 = false;
  unknown99 = false;
  unknown90 = 0.0f;
  unknown94 = 0.0f;
  mm::mtl::safeRelease(unknown88);
}

bool GfFieldEnemySensor::isPlayerEnter() const {
  if (unknown98 && unknown99) {
    return true;
  }

  if (unknownac) {
    return true;
  }

  return unknownf0;
}

f32 GfFieldEnemySensor::getEyeRadiusSq() const {
  f32 rate = static_cast<f32>(GfGameManager::getOwnerBonus()->unknown00[OWNER_BONUS_UNKNOWN_9]) * -0.01f + 1.0f;
  if (rate < 0.5f) {
    rate = 0.5f;
  } else if (rate > 1.0f) {
    rate = 1.0f;
  }

  return unknown90 * rate * rate;
}

void GfFieldEnemySensor::createBy_CHR_EnArrange() {
  u8 *bdat = GfDataBdat::getFP(BDAT_CHR_EN_ARRANGE);
  int id = m_createInfo.unknown44;
  // `int` for the range and the radius: the game squares the zero extended value and converts it with `scvtf` (a `u32` or `u16` gives `ucvtf` or a
  // second `and`); `u32 angle` is converted with `ucvtf` (0x7100511574).
  if (unknown60 & 1) {
    int range = static_cast<u16>(Bdat::getValCheck(bdat, "SearchRange", id, 2));
    if (range != 0) {
      unknown90 = static_cast<f32>(range * range);
      u32 angle = static_cast<u16>(Bdat::getValCheck(bdat, "SearchAngle", id, 2));
      // Debug value case of decisions 44 and 57, measured with `-mllvm -print-after-all -mllvm -filter-print-funcs=<mangled>` with and without
      // this local (DBG_VALUE, debug locations and the scratch file name normalised away): the IR of every pass from SROA on and every machine
      // pass up to Stack Slot Coloring are identical (the DBG_VALUE of `radian` sits between the two `fmul`); the first pass that differs is
      // "A57 FP Anti-dependency breaker", which gives `fmul s3, s0, s1; fmul s0, s3, s1` without the local and the game's
      // `fmul s0, s0, s1; fmul s0, s0, s1` with it (0x71005115f4 and 0x71005115fc).
      f32 radian = angle * mm::DEG_TO_RAD;
      unknown94 = cosf(radian * 0.5f);
    }
  }
  if (unknown60 & 2) {
    int radius = static_cast<u8>(Bdat::getValCheck(bdat, "SearchRadius", id, 1));
    if (radius != 0) {
      unknowna8 = static_cast<f32>(radius * radius);
    }
  }
}

void GfFieldEnemySensor::createByGmkBattleLock() {
  gmk::GmkAcc::CreateInfo createInfo;
  createInfo.unknown00 = m_createInfo.unknown48;
  createInfo.unknown04 = gmk::GMK_TYPE_BATTLE_LOCK;
  createInfo.unknown08 = m_createInfo.unknown4c;
  m_gmkAcc.create(createInfo);
}

void GfFieldEnemySensor::update(GF_OBJ_HANDLE *handle, const IGfBehFieldOwner &owner) {
  unknown98 = false;
  unknown99 = false;
  unknownf0 = false;
  if (m_createInfo.unknown44 <= 0) {
    return;
  }
  if (!gmk::isPlayerExist()) {
    return;
  }
  GfObjAcc acc(handle);
  if (!acc.isValidTransform()) {
    return;
  }
  if (!m_gmkAcc.isValid() && !GfBdatChrEnArrange::get()->isChrEnArrangeFlagAlwaysAttack(owner.getBdatId_CHR_EnArrange())) {
    DataParamAcc leader(GfGameManager::getPartyLeaderDriver());
    u32 leaderLevel = leader.getLevel(false);
    DataParamAcc self(handle);
    u32 level = self.getLevel(false);
    if (level + 8 <= leaderLevel) {
      return;
    }
  }
  unknown80 = GfGameObjEnemy::isGenusLink(handle);
  GfComEnvSensor *envSensor = acc.getObj()->getComponent<GfComEnvSensor>();
  bool isSensorOff = envSensor != nullptr && envSensor->unknown360.get()->unknown00 != 0;
  const mm::Vec3 &playerPos = gmk::getPlayerPos();
  if (!isSensorOff) {
    const fw::Transform &transform = unknown61 ? owner.getTransformToSearchPlayer() : acc.getWorldTransform();
    mm::Vec3 delta = playerPos - transform.unknown00;
    f32 distanceSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    f32 rate = static_cast<f32>(GfGameManager::getOwnerBonus()->unknown00[OWNER_BONUS_UNKNOWN_9]) * -0.01f + 1.0f;
    if (rate < 0.5f) {
      rate = 0.5f;
    } else if (rate > 1.0f) {
      rate = 1.0f;
    }
    f32 radiusSq = unknown90 * rate * rate;
    unknown98 = distanceSq <= radiusSq;
    if (distanceSq > 0.000001f) {
      const mm::Vec3 &axis = unknown61 ? mm::Vec3::unitX : mm::Vec3::unitZ;
      mm::Quat rotation = mm::Quat::mul(unknown70, transform.unknown10);
      mm::Vec3 front = rotation.rotate(axis);
      mm::Vec3 direction = delta * (1.0f / sqrtf(distanceSq));
      f32 dot = direction.unknown005(front);
      unknown99 = unknown94 < dot;
    } else {
      unknown99 = true;
    }
    unknownac = distanceSq <= unknowna8;
  }
  if (unknown60 != 0 && m_gmkAcc.isValid()) {
    unknownf0 = m_gmkAcc.m_aGmkBase->isInsideShape(playerPos, 0.0f);
  }
  debugDraw(handle, owner);
}

void GfFieldEnemySensor::debugDraw(GF_OBJ_HANDLE *handle, const IGfBehFieldOwner &) const {
  if (m_createInfo.unknown44 > 0) {
    GfObjAcc acc(handle);
    acc.isValidTransform();
  }
}

void GfFieldEnemySensor::enter(const EnterInfo &info) {
  if (unknown88 == info.object) {
    unknown98 = true;
    return;
  }
  if (unknowna0 == info.object) {
    unknownac = true;
  }
}

void GfFieldEnemySensor::leave(const LeaveInfo &info) {
  if (unknown88 == info.object) {
    unknown98 = false;
    return;
  }
  if (unknowna0 == info.object) {
    unknownac = false;
  }
}

} // namespace gf
