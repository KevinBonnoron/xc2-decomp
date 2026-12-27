#include "event/chara_set_tar.h"

#include <math.h>

#include "event/chara_dys_updater.h"
#include "event/chara_lens_player.h"
#include "event/chara_obj.h"
#include "event/chara_tar_player.h"
#include "event/cmd_variable.h"
#include "event/frame_manager.h"
#include "event/i_attach_actor.h"
#include "event/skip_manager.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/singleton.h"

namespace event {

mm::Vec2 CharaSetTar::calcLensUV(const mm::Vec3 &from, const mm::Vec3 &to) {
  mm::Vec2 fromRot = vec2rot(from);
  mm::Vec2 toRot = vec2rot(to);
  f32 pitch = toRot.x;
  mm::unknown028(pitch, fromRot.x);
  f32 yaw = toRot.y;
  mm::unknown028(yaw, fromRot.y);
  mm::Vec2 sub = getSubRot(fromRot, mm::Vec2(pitch, yaw));
  mm::Vec2 result;
  result.x = sub.y / LENS_LIMIT.y;
  result.y = sub.x / LENS_LIMIT.x;
  mm::clampRef(result.x, -1.0f, 1.0f);
  mm::clampRef(result.y, -1.0f, 1.0f);
  return result;
}

mm::Vec2 CharaSetTar::vec2rot(const mm::Vec3 &direction) {
  mm::Vec2 rotation;
  rotation.y = -atan2f(direction.x, -direction.z);
  rotation.x = atan2f(direction.y, direction.unknown008());
  return rotation;
}

mm::Vec2 CharaSetTar::getSubRot(const mm::Vec2 &from, const mm::Vec2 &to) {
  mm::Vec2 result(to.x - from.x, to.y - from.y);
  mm::unknown028(result.x);
  mm::unknown028(result.y);
  return result;
}

// Inferred role: a row times the 3x3 part of a matrix, the three sums written out (one row of the product of two rotations; three users in rot2vec); original name unknown.
static void unknown001(f32 (&result)[3], const f32 (&row)[4], const f32 (&matrix)[4][4]) {
  result[0] = row[0] * matrix[0][0] + row[1] * matrix[1][0] + row[2] * matrix[2][0];
  result[1] = row[0] * matrix[0][1] + row[1] * matrix[1][1] + row[2] * matrix[2][1];
  result[2] = row[0] * matrix[0][2] + row[1] * matrix[1][2] + row[2] * matrix[2][2];
}

// The direction (0, 0, -1) turned by the pitch matrix and then the yaw matrix (0x71000cfd44, 67 instructions). The 3x3 product is made row by row with the three rows written one
// after the other: the 4x4 product Mat44::unknown008 gives 75 instructions (its fourth terms leave a `+ 0` per entry), a loop over the entries 67 with the operands of the sums in
// the other order, and a loop over the rows 66. The point is multiplied by every entry, so the products by the literal zeros stay.
mm::Vec3 CharaSetTar::rot2vec(const mm::Vec2 &rotation) {
  mm::Mat44 pitch;
  pitch.unknown016(rotation.x);
  mm::Mat44 yaw;
  yaw.setRotY(rotation.y);
  f32 product[3][3];
  unknown001(product[0], pitch.rows[0], yaw.rows);
  unknown001(product[1], pitch.rows[1], yaw.rows);
  unknown001(product[2], pitch.rows[2], yaw.rows);
  mm::Vec3 point(0.0f, 0.0f, -1.0f);
  return mm::Vec3(point.x * product[0][0] + point.y * product[1][0] + point.z * product[2][0],
                  point.x * product[0][1] + point.y * product[1][1] + point.z * product[2][1],
                  point.x * product[0][2] + point.y * product[1][2] + point.z * product[2][2]);
}

// 0x71000cf678, 208 instructions. The rotation of `from` is moved toward the one of `to` by at most JOY_LIMIT in each angle (the difference is the one of calcLensUV), and the
// direction of the result, rot2vec's, is placed at the length of `to` from `origin` with the height of `base`.
mm::Vec3 CharaSetTar::calcWaistTar(const mm::Vec3 &from, const mm::Vec3 &to, const mm::Vec3 &base, const mm::Vec3 &origin) {
  mm::Vec2 fromRot = vec2rot(from);
  mm::Vec2 toRot = vec2rot(to);
  f32 pitch = toRot.x;
  mm::unknown028(pitch, fromRot.x);
  f32 yaw = toRot.y;
  mm::unknown028(yaw, fromRot.y);
  mm::Vec2 sub = getSubRot(fromRot, mm::Vec2(pitch, yaw));
  mm::Vec2 rotation = fromRot;
  if (sub.x < -JOY_LIMIT.x) {
    rotation.x = pitch + JOY_LIMIT.x;
  } else if (JOY_LIMIT.x < sub.x) {
    rotation.x = pitch - JOY_LIMIT.x;
  }
  if (sub.y < -JOY_LIMIT.y) {
    rotation.y = yaw + JOY_LIMIT.y;
  } else if (JOY_LIMIT.y < sub.y) {
    rotation.y = yaw - JOY_LIMIT.y;
  }
  mm::Vec3 direction = rot2vec(rotation);
  f32 length = to.unknown007();
  mm::Vec3 result = origin + direction * length;
  result.y = base.y;
  return result;
}

// The blend frames are chosen at each call: a single local is one non-constant argument to setEnable, and the game has a call with each value.
void CharaSetTar::idle() {
  if (gf::GfObjUtil::getObj(unknown10) != nullptr) {
    u32 aim = unknown90;
    u32 isSkip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip();
    bool isAim = aim == 1 && isSkip == 0;
    m_charaTarPlayer->setEnable(false, isAim ? unknowna0 : 0.0f, false);
    m_charaTarPlayerMot->setEnable(false, isAim ? unknowna0 : 0.0f, false);
    m_charaLensPlayer->setAutoTarget(mm::Vec2::zero, unknown90 == 0);
    if (!isAim) {
      m_charaDysUpdater->resetMovement(0);
    }
  }
}

// Inferred role: looks at the target with a relaxed waist; original name unknown.
inline void CharaSetTar::unknown025(const Param &param, s32 aim) {
  m_charaTarPlayer->setTargetPos(unknown80);
  m_charaTarPlayerMot->setTargetPos(unknown80);
  m_charaLensPlayer->setAutoTarget(mm::Vec2::zero, param.getFrame() <= 0 && aim == 0);
}

ICmd::RESULT CharaSetTar::update(const Param &param) {
  if (gf::GfObjUtil::getObj(unknown10) == nullptr) {
    return RESULT_UNKNOWN_1;
  }
  CharaObj *chara = static_cast<CharaObj *>(param.val(0).getUserdata());
  f32 delta = chara->getFrameInfo().unknown04;
  s32 aim = param.val(6).getS32();
  s32 type = param.val(7).getS32();
  if (param.getFrame() <= 0) {
    u32 axis = param.val(1).getS32();
    f32 x = param.val(2).getF32();
    f32 y = param.val(3).getF32();
    f32 z = param.val(4).getF32();
    f32 life = param.val(5).getF32();
    f32 blendIn = param.val(8).getF32();
    f32 blendOut = param.val(9).getF32();
    if (blendIn < 0.0f) {
      blendIn = 15.0f;
    }
    if (blendOut < 0.0f) {
      blendOut = 15.0f;
    }
    bool isAim = aim == 1;
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
      isAim = false;
    }
    switch (type) {
    case 0:
      m_charaTarPlayerMot->setEnable(false, 0.0f, false);
      m_charaTarPlayer->setEnable(true, isAim ? blendIn : 0.0f, false);
      break;
    case 1:
      m_charaTarPlayerMot->setEnable(false, 0.0f, false);
      m_charaTarPlayer->setEnable(true, isAim ? blendIn : 0.0f, true);
      break;
    case 2:
      m_charaTarPlayer->setEnable(false, 0.0f, false);
      m_charaTarPlayerMot->setEnable(true, isAim ? blendIn : 0.0f, false);
      break;
    case 3:
      m_charaTarPlayer->setEnable(false, 0.0f, false);
      m_charaTarPlayerMot->setEnable(true, isAim ? blendIn : 0.0f, true);
      break;
    }
    if (!isAim) {
      m_charaDysUpdater->resetMovement(0);
    }
    m_tarAxis.set(axis, x, y, z);
    unknown90 = aim;
    setFlag(1, true);
    unknown9c = blendIn;
    unknowna0 = blendOut;
    unknown98 = life;
    setFlag(2, life >= 0.0f);
  }
  unknown80 = m_tarAxis.calcTar(unknown50);
  mm::Mat44 mat;
  if (m_iAttachActor != nullptr && m_iAttachActor->getBoneMatGlobal(mat, "JU_head")) {
    unknown50 = mat.unknown004();
    if (!(fabsf(unknown50.x - unknown80.x) <= 0.000001f && fabsf(unknown50.y - unknown80.y) <= 0.000001f && fabsf(unknown50.z - unknown80.z) <= 0.000001f)) {
      mm::Vec3 direction = unknown80 - unknown50;
      f32 length = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
      mat.setTrans(mm::Vec3::zero);
      mm::Vec3 from = mat.unknown023(unknown40 * length);
      mat.setRotY(chara->getRot().y);
      mm::Vec3 point = mat.unknown023(mm::Vec3(0.0f, 0.0f, length));
      mm::Vec2 uv;
      mm::Vec3 target;
      target = calcWaistTar(point, direction, unknown80, unknown50);
      m_charaTarPlayer->setTargetPos(target);
      m_charaTarPlayerMot->setTargetPos(target);
      point = mm::Vec3(from.x, target.y - unknown50.y, from.z);
      uv = calcLensUV(point, direction);
      m_charaLensPlayer->setAutoTarget(uv, param.getFrame() <= 0 && aim == 0);
    } else {
      unknown025(param, aim);
    }
  } else {
    unknown025(param, aim);
  }
  if (unknown08 & 2) {
    unknown98 -= delta;
    if (unknown98 < 0.0f) {
      idle();
      unknown08 &= ~1;
      return RESULT_UNKNOWN_1;
    }
  }
  return RESULT_UNKNOWN_2;
}

void CharaSetTar::term() {
  if (unknown08 & 1) {
    idle();
    unknown08 &= ~1;
  }
}

} // namespace event
