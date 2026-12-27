#include "gf/camera/chain_attack/gf_camera_chain_attack.h"

#include <math.h>

#include "bdat.h"
#include "framework/framework.h"
#include "framework/memory/framework_memory.h"
#include "fw/fw_camera.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/camera/gf_camera_utilities.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_object_type.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gmk/gmk_bdat.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/intrusive_ptr.h"

namespace gf {

// Inferred role: moves a point of the camera in front of the collision of the level when it is not at the position; original name unknown. Helper for the
// four identical blocks of ChainAttackCamera::change (0x71001d4210); the four blocks written out also match (212 instructions), the helper is the shorter form.
static inline void unknown002(const ChainAttackCamera &camera, mm::Vec3 &point, const mm::Vec3 &position) {
  if (!(fabsf(position.x - point.x) <= 0.000001f) || !(fabsf(position.y - point.y) <= 0.000001f) || !(fabsf(position.z - point.z) <= 0.000001f)) {
    CameraUtilities::updateCollision(camera.m_coliCheckConfig, point, position, 45.0f, 0.4f);
  }
}

ChainAttackCameraEntity::ChainAttackCameraEntity()
    : fw::Camera(CAMERA_PRIO_UNKNOWN_55), unknownb0(mm::Vec3::zero), unknownc0(mm::Vec3::zero), unknownd0(mm::Vec3::zero), unknowne0(mm::Vec3::zero), unknownf0(mm::Vec3::zero),
      unknown100(mm::Vec3::zero), unknown110(0.0f), unknown114(0.0f), m_moveType(-1), unknown11c(0.0f) {
  m_fov = 45.0f;
  m_nearClip = 0.4f;
  m_farClip = 80000.0f;
  m_coliCheckConfig.unknown00 = 9;
  m_coliCheckConfig.unknown10 = 1;
  m_coliCheckConfig.unknown04 = -9;
}

ChainAttackCameraEntity::~ChainAttackCameraEntity() {}

mm::mtl::IntrusivePtr<fw::Camera> ChainAttackCameraEntity::create() {
  // __LINE__ must be 57 as in the original file: it is the line argument of the allocation.
#line 57
  return new (fw::Framework::getAllocator(), 16, __FILE__, __LINE__) ChainAttackCameraEntity();
}

void ChainAttackCameraEntity::onActivate() {}

void ChainAttackCameraEntity::setPoint(const mm::Vec3 &startPosition, const mm::Vec3 &startTarget, const mm::Vec3 &endPosition, const mm::Vec3 &endTarget) {
  if (!startTarget.unknown009(startPosition)) {
    unknownb0 = startPosition;
    unknownc0 = startTarget;
  } else {
    unknownb0 = unknownf0;
    unknownc0 = unknown100;
  }
  unknownd0 = endPosition;
  unknowne0 = endTarget;
  unknownf0 = unknownb0;
  unknown100 = unknownc0;
  mm::Vec3 middle = unknownf0 + 0.5f * (unknownd0 - unknownf0);
  mm::Vec3 middleTarget = unknown100 + 0.5f * (unknowne0 - unknown100);
  mm::Vec3 start = unknownf0;
  mm::Vec3 startLook = unknown100;
  mm::Vec3 halfway = middle;
  mm::Vec3 halfwayLook = middleTarget;
  mm::Vec3 end = unknownd0;
  mm::Vec3 endLook = unknowne0;
  CameraUtilities::updateCollision(m_coliCheckConfig, start, startLook, f32(m_fov), f32(m_nearClip));
  CameraUtilities::updateCollision(m_coliCheckConfig, halfway, halfwayLook, f32(m_fov), f32(m_nearClip));
  CameraUtilities::updateCollision(m_coliCheckConfig, end, endLook, f32(m_fov), f32(m_nearClip));

  f32 startRate = (start - startLook).unknown007() / (unknownf0 - unknown100).unknown007();
  f32 middleRate = (halfway - halfwayLook).unknown007() / (middle - middleTarget).unknown007();
  f32 endRate = (end - endLook).unknown007() / (unknownd0 - unknowne0).unknown007();
  f32 rate = mm::min(endRate, mm::min(middleRate, startRate));
  if (rate < 1.0f) {
    mm::Vec3 startOffset = (unknownf0 - unknown100) * rate;
    mm::Vec3 endOffset = (unknownd0 - unknowne0) * rate;
    unknownf0 = unknownb0 = unknown100 + startOffset;
    unknownd0 = unknowne0 + endOffset;
  }
}

void ChainAttackCameraEntity::calcSpeedTypeLinearSpacing() {
  f32 rate = unknown11c / unknown114;
  unknownf0 = unknownb0 + (unknownd0 - unknownb0) * rate;
  unknown100 = unknownc0 + (unknowne0 - unknownc0) * rate;
}

void ChainAttackCameraEntity::calcSpeedTypeFastOut() {
  f32 rate = fastOut(unknown11c / unknown114);
  unknownf0 = unknownb0 + (unknownd0 - unknownb0) * rate;
  unknown100 = unknownc0 + (unknowne0 - unknownc0) * rate;
}

void ChainAttackCameraEntity::calcSpeedTypeSlowOut() {
  f32 rate = slowOut(unknown11c / unknown114);
  unknownf0 = unknownb0 + (unknownd0 - unknownb0) * rate;
  unknown100 = unknownc0 + (unknowne0 - unknownc0) * rate;
}

void ChainAttackCameraEntity::calcSpeedTypeFastInFastOut() {
  f32 rate = fastInFastOut(unknown11c / unknown114);
  unknownf0 = unknownb0 + (unknownd0 - unknownb0) * rate;
  unknown100 = unknownc0 + (unknowne0 - unknownc0) * rate;
}

// 1.0.0: 0x71001d253c, 127 instructions; two arms with their own `rate`, as GimmickCamera::calcSpeedTypeSlowInSlowOut.
void ChainAttackCameraEntity::calcSpeedTypeSlowInSlowOut() {
  f32 t = unknown11c / unknown114;
  if (t < 0.5f) {
    f32 rate = fastOut(t + t);
    unknownf0 = unknownb0 + (unknownd0 - unknownb0) * 0.5f * rate;
    unknown100 = unknownc0 + (unknowne0 - unknownc0) * 0.5f * rate;
  } else {
    f32 rate = slowOut((t - 0.5f) * 2.0f);
    unknownf0 = unknownb0 + (unknownd0 - unknownb0) * 0.5f + (unknownd0 - unknownb0) * 0.5f * rate;
    unknown100 = unknownc0 + (unknowne0 - unknownc0) * 0.5f + (unknowne0 - unknownc0) * 0.5f * rate;
  }
}

void ChainAttackCameraEntity::update(const fw::UpdateInfo &info) {
  if (unknown110 > 0.0f) {
    unknownf0 = unknownf0 + (unknownd0 - unknownf0) * unknown110;
    unknown100 = unknown100 + (unknowne0 - unknown100) * unknown110;
  } else if (unknown114 > 0.0f) {
    // The game dispatches on m_moveType through a jump table of four entries (1.0.0: `cmp w8, #3` at 0x71001d225c, table at 0x7100f68fa8) whose entries 0 and "above 3" reach the same block
    // (0x71001d227c). Only two separate cases with the same body give that table: `case 0:` stacked on `default:` (in either order), a switch without case 0 and an if chain all compile to a compare
    // chain (194 or 192 instructions against the game's 197). The game calls calcSpeedTypeSlowInSlowOut (0x71001d22ec, 0x1fc bytes) and inlines the other three.
    switch (m_moveType) {
    case 0:
      calcSpeedTypeLinearSpacing();
      break;
    case 1:
      calcSpeedTypeSlowInSlowOut();
      break;
    case 2:
      calcSpeedTypeFastOut();
      break;
    case 3:
      calcSpeedTypeSlowOut();
      break;
    default:
      calcSpeedTypeLinearSpacing();
      break;
    }
    unknown11c += info.unknown04 / (1.0f / 30.0f);
    if (unknown114 < unknown11c) {
      unknown11c = unknown114;
    }
  }
  setLookAt(unknownf0, unknown100, 0.0f);
}

f32 ChainAttackCameraEntity::curve(f32 a, f32 b, f32 t) {
  f32 x = sinf(t * 1.5707964f + 4.712389f) + 1.0f;
  return (1.0f - x) * a + x * b;
}

// 1.0.0: 0x71001d2eac, 21 instructions. In slowInSlowOut (0x71001d2f88), the named `angle` leaves a DBG_VALUE between the fmul and fadd under -g. Comparing -print-after-all with and without
// the local, ignoring debug locations and DBG_VALUE, the machine passes through register allocation are identical; the A57 FP anti-dependency breaker first differs, renaming s0 to s3 without it.
// The game keeps s0. This is the debug-value effect of decisions 44 and 57, as in FusionComboCamera::slowOut.
f32 ChainAttackCameraEntity::slowOut(f32 t) {
  f32 angle = (1.0f - t) * 1.5707964f;
  f32 x = sinf(angle + 4.712389f) + 1.0f;
  return 1.0f - (x + (1.0f - x) * 0.0f);
}

f32 ChainAttackCameraEntity::fastOut(f32 t) {
  f32 x = sinf(t * 1.5707964f + 4.712389f) + 1.0f;
  return x + (1.0f - x) * 0.0f;
}

f32 ChainAttackCameraEntity::fastInFastOut(f32 t) { return (tanf(t * 1.8849556f + 2.1991148f) + 1.38f) / 2.76f; }

f32 ChainAttackCameraEntity::slowInSlowOut(f32 t) {
  if (t < 0.5f) {
    return fastOut(t * 2.0f);
  }
  return slowOut((t - 0.5f) * 2.0f);
}

void ChainAttackCameraEntity::setPlayTimeRate(f32 rate) {
  unknown110 = rate;
  unknown114 = 0.0f;
  unknown11c = 0.0f;
}

void ChainAttackCameraEntity::setPlayTimeDuration(f32 duration) {
  unknown110 = 0.0f;
  unknown114 = duration;
  unknown11c = 0.0f;
}

void ChainAttackCameraEntity::setMoveType(int moveType) { m_moveType = moveType; }

const mm::mtl::RTTI *ChainAttackCameraEntity::getRTTI() const { return &m_rtti; }

const char *ChainAttackCameraEntity::getName() const { return "ChainAttackCameraEntity"; }

ChainAttackCamera::ChainAttackCamera() : unknown70(0xf), m_GF_OBJ_HANDLE(unknown020) {
  m_coliCheckConfig.unknown10 = 1;
  m_coliCheckConfig.unknown00 = 9;
  m_coliCheckConfig.unknown04 = -9;
}

ChainAttackCamera::~ChainAttackCamera() {}

void ChainAttackCamera::start() {}

void ChainAttackCamera::end() { destroyCamera(&unknown08, 0.0f); }

void ChainAttackCamera::destroyCamera(mm::mtl::IntrusivePtr<fw::Camera> *camera, f32 time) {
  if (camera->get() != nullptr) {
    if (!(*camera)->unknowna0) {
      *camera = nullptr;
    } else {
      fw::CameraManager::get()->unknown20[0].pop(*camera, time);
      *camera = nullptr;
    }
  }
}

void ChainAttackCamera::setCameraParam(const Param &param) {
  ChainAttackCameraEntity *entity = static_cast<ChainAttackCameraEntity *>(unknown08.get());
  if (entity != nullptr && entity->unknowna0) {
    if (param.unknown00 != 0) {
      entity->setPlayTimeDuration(param.unknown04);
    } else {
      entity->setPlayTimeRate(param.unknown04 * 0.0001f);
    }
    entity->setMoveType(param.unknown08);
    entity->setPoint(param.unknown10, param.unknown20, param.unknown40, param.unknown50);
  }
}

// 1.0.0: 0x71001d3244, 382 instructions. The six collision blocks are written out (ruling 8, genuine duplication; measured against the game): with the helper `unknown002` that `change`
// uses the function has the same 382 instructions but the stack frame differs, because the temporaries of `45.0f` and `0.4f` of the inlined copies get the first slots of the frame
// (the near clip sits above the GfObjAcc, 0x71001d327c loads the accessor at x29-104 instead of x29-96); written out they are the last allocas, as in the game.
void ChainAttackCamera::setup(GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *target) {
  if (handle == unknown020) {
    return;
  }
  GfObjAcc acc(handle);
  if (acc.getType() == OBJECT_TYPE_ENEMY) {
    return;
  }
  m_GF_OBJ_HANDLE = target;
  if (target == unknown020) {
    GfObjAcc handleAcc(handle);
    target = handleAcc.getTarget();
    if (target == unknown020) {
      target = handle;
    }
    m_GF_OBJ_HANDLE = target;
  }
  unknown70 = 0xf;
  DataParamAcc dataParam(target);
  const SDataEnemy *dataEnemy = dataParam.getSDataEnemy();
  if (dataEnemy != nullptr) {
    switch (dataEnemy->unknown1e) {
    case 0:
      unknown70 = 1;
      break;
    case 1:
      unknown70 = 2;
      break;
    case 2:
      unknown70 = 4;
      break;
    case 3:
      unknown70 = 8;
      break;
    }
  }
  u32 startId = lottery(0);
  u32 endId = lottery(1);
  Param start;
  getParam(startId, start);
  getParam(endId, m_param);
  mm::Vec3 position;
  CameraUtilities::getCameraLookBonePosition(handle, position);
  mm::Vec3 look;
  CameraUtilities::getCameraLookBonePosition(m_GF_OBJ_HANDLE, look);
  const fw::Transform &transform = acc.getWorldTransform();
  updateParam(start, transform, position, look);
  updateParam(m_param, transform, position, look);
  m_param.unknown10 = mm::Vec3::zero;
  m_param.unknown20 = mm::Vec3::zero;
  if (!(fabsf(position.x - start.unknown20.x) <= 0.000001f) || !(fabsf(position.y - start.unknown20.y) <= 0.000001f) || !(fabsf(position.z - start.unknown20.z) <= 0.000001f)) {
    CameraUtilities::updateCollision(m_coliCheckConfig, start.unknown20, position, 45.0f, 0.4f);
  }
  if (!(fabsf(position.x - start.unknown50.x) <= 0.000001f) || !(fabsf(position.y - start.unknown50.y) <= 0.000001f) || !(fabsf(position.z - start.unknown50.z) <= 0.000001f)) {
    CameraUtilities::updateCollision(m_coliCheckConfig, start.unknown50, position, 45.0f, 0.4f);
  }
  if (!(fabsf(position.x - start.unknown10.x) <= 0.000001f) || !(fabsf(position.y - start.unknown10.y) <= 0.000001f) || !(fabsf(position.z - start.unknown10.z) <= 0.000001f)) {
    CameraUtilities::updateCollision(m_coliCheckConfig, start.unknown10, position, 45.0f, 0.4f);
  }
  if (!(fabsf(position.x - start.unknown40.x) <= 0.000001f) || !(fabsf(position.y - start.unknown40.y) <= 0.000001f) || !(fabsf(position.z - start.unknown40.z) <= 0.000001f)) {
    CameraUtilities::updateCollision(m_coliCheckConfig, start.unknown40, position, 45.0f, 0.4f);
  }
  if (!(fabsf(position.x - m_param.unknown50.x) <= 0.000001f) || !(fabsf(position.y - m_param.unknown50.y) <= 0.000001f) || !(fabsf(position.z - m_param.unknown50.z) <= 0.000001f)) {
    CameraUtilities::updateCollision(m_coliCheckConfig, m_param.unknown50, position, 45.0f, 0.4f);
  }
  if (!(fabsf(position.x - m_param.unknown40.x) <= 0.000001f) || !(fabsf(position.y - m_param.unknown40.y) <= 0.000001f) || !(fabsf(position.z - m_param.unknown40.z) <= 0.000001f)) {
    CameraUtilities::updateCollision(m_coliCheckConfig, m_param.unknown40, position, 45.0f, 0.4f);
  }
  if (unknown08.get() == nullptr) {
    unknown08 = ChainAttackCameraEntity::create();
  }
  if (!unknown08->unknowna0) {
    fw::CameraManager::get()->unknown20[0].push(unknown08, 0.0f);
  }
  setCameraParam(start);
}

u32 ChainAttackCamera::lottery(u8 camType) {
  u8 *bdat = GfDataBdat::getFP(BDAT_BTL_CHAIN_ATTACK_CAM);
  s32 top = Bdat::getIdTop(bdat);
  s32 count = Bdat::getIdCount(bdat);
  mm::mtl::FixedVector<u32, 64> candidates;
  for (s32 id = top; id < top + count; id++) {
    u8 enSize = Bdat::getValCheck(bdat, "EnSize", id, gmk::BDAT_TYPE_UNKNOWN_1);
    if ((enSize & unknown70) != 0 && static_cast<u8>(Bdat::getValCheck(bdat, "CamType", id, gmk::BDAT_TYPE_UNKNOWN_1)) == camType) {
      candidates.push_back(id);
    }
  }
  if (candidates.size() == 0) {
    for (s32 id = top; id < top + count; id++) {
      if (static_cast<u8>(Bdat::getValCheck(bdat, "CamType", id, gmk::BDAT_TYPE_UNKNOWN_1)) == camType) {
        candidates.push_back(id);
      }
    }
  }
  int index = ml::mtRand() % candidates.size();
  return candidates[index];
}

void ChainAttackCamera::getParam(int id, Param &param) {
  u8 *bdat = GfDataBdat::getFP(BDAT_BTL_CHAIN_ATTACK_CAM);
  param.unknown00 = Bdat::getValCheck(bdat, "SpeedType", id, gmk::BDAT_TYPE_UNKNOWN_1);
  param.unknown04 = static_cast<u16>(Bdat::getValCheck(bdat, "SpeedNum", id, gmk::BDAT_TYPE_UNKNOWN_2));
  param.unknown08 = Bdat::getValCheck(bdat, "MoveType", id, gmk::BDAT_TYPE_UNKNOWN_1);
  param.unknown09 = Bdat::getValCheck(bdat, "S_LookPosType", id, gmk::BDAT_TYPE_UNKNOWN_1);
  param.unknown10.x = static_cast<s32>(Bdat::getValCheck(bdat, "S_PosX", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown10.y = static_cast<s32>(Bdat::getValCheck(bdat, "S_PosY", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown10.z = static_cast<s32>(Bdat::getValCheck(bdat, "S_PosZ", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown20.x = static_cast<s32>(Bdat::getValCheck(bdat, "S_LookX", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown20.y = static_cast<s32>(Bdat::getValCheck(bdat, "S_LookY", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown20.z = static_cast<s32>(Bdat::getValCheck(bdat, "S_LookZ", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown30 = Bdat::getValCheck(bdat, "E_LookPosType", id, gmk::BDAT_TYPE_UNKNOWN_1);
  param.unknown40.x = static_cast<s32>(Bdat::getValCheck(bdat, "E_PosX", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown40.y = static_cast<s32>(Bdat::getValCheck(bdat, "E_PosY", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown40.z = static_cast<s32>(Bdat::getValCheck(bdat, "E_PosZ", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown50.x = static_cast<s32>(Bdat::getValCheck(bdat, "E_LookX", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown50.y = static_cast<s32>(Bdat::getValCheck(bdat, "E_LookY", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown50.z = static_cast<s32>(Bdat::getValCheck(bdat, "E_LookZ", id, gmk::BDAT_TYPE_UNKNOWN_6));
  param.unknown10 *= 0.01f;
  param.unknown20 *= 0.01f;
  param.unknown40 *= 0.01f;
  param.unknown50 *= 0.01f;
}

void ChainAttackCamera::updateParam(Param &param, const fw::Transform &transform, const mm::Vec3 &position, const mm::Vec3 &target) {
  transform.unknown10.unknown006(param.unknown10, param.unknown10);
  transform.unknown10.unknown006(param.unknown20, param.unknown20);
  transform.unknown10.unknown006(param.unknown40, param.unknown40);
  transform.unknown10.unknown006(param.unknown50, param.unknown50);
  param.unknown10 += position;
  param.unknown20 += param.unknown09 == 0 ? position : target;
  param.unknown40 += position;
  param.unknown50 += param.unknown30 == 0 ? position : target;
}

void ChainAttackCamera::change(GF_OBJ_HANDLE *handle) {
  if (handle != unknown020) {
    GfObjAcc acc(handle);
    Param start;
    Param end;
    u32 startId = lottery(0);
    u32 endId = lottery(1);
    getParam(startId, start);
    getParam(endId, end);
    mm::Vec3 position;
    CameraUtilities::getCameraLookBonePosition(handle, position);
    mm::Vec3 look;
    CameraUtilities::getCameraLookBonePosition(m_GF_OBJ_HANDLE, look);
    const fw::Transform &transform = acc.getWorldTransform();
    updateParam(start, transform, position, look);
    updateParam(end, transform, position, look);
    end.unknown10 = start.unknown10;
    end.unknown20 = start.unknown20;
    // The game (0x71001d4210) moves the points in this order: target of the start, target of the end, position of the start, position of the end.
    unknown002(*this, end.unknown20, position);
    unknown002(*this, end.unknown50, position);
    unknown002(*this, end.unknown10, position);
    unknown002(*this, end.unknown40, position);
    setCameraParam(end);
  }
}

} // namespace gf
