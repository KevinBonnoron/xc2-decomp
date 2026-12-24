#include "event/chara_set_tar.h"

#include <math.h>

#include "event/chara_dys_updater.h"
#include "event/chara_lens_player.h"
#include "event/chara_tar_player.h"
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
  while (pitch < fromRot.x - 3.1415927f) {
    pitch += 6.2831855f;
  }
  while (fromRot.x + 3.1415927f < pitch) {
    pitch -= 6.2831855f;
  }
  f32 yaw = toRot.y;
  while (yaw < -3.1415927f + fromRot.y) {
    yaw += 6.2831855f;
  }
  while (3.1415927f + fromRot.y < yaw) {
    yaw -= 6.2831855f;
  }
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
  rotation.x = atan2f(direction.y, sqrtf(direction.x * direction.x + direction.z * direction.z));
  return rotation;
}

mm::Vec2 CharaSetTar::getSubRot(const mm::Vec2 &from, const mm::Vec2 &to) {
  mm::Vec2 result(to.x - from.x, to.y - from.y);
  while (result.x < -3.1415927f) {
    result.x += 6.2831855f;
  }
  while (result.x > 3.1415927f) {
    result.x -= 6.2831855f;
  }
  while (result.y < -3.1415927f) {
    result.y += 6.2831855f;
  }
  while (result.y > 3.1415927f) {
    result.y -= 6.2831855f;
  }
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

// 0x71000cf678, 208 instructions. The rotation of `from` is moved toward the one of `to` by at most JOY_LIMIT in each angle (the difference is the one of calcLensUV, whose alignment loops
// are written again here: a shared helper returning the aligned pitch and yaw flips the first loop's compare in both functions, 2 rows each, 208 and 142 instructions), and the direction
// of the result, rot2vec's, is placed at the length of `to` from `origin` with the height of `base`.
mm::Vec3 CharaSetTar::calcWaistTar(const mm::Vec3 &from, const mm::Vec3 &to, const mm::Vec3 &base, const mm::Vec3 &origin) {
  mm::Vec2 fromRot = vec2rot(from);
  mm::Vec2 toRot = vec2rot(to);
  f32 pitch = toRot.x;
  while (pitch < fromRot.x - 3.1415927f) {
    pitch += 6.2831855f;
  }
  while (fromRot.x + 3.1415927f < pitch) {
    pitch -= 6.2831855f;
  }
  f32 yaw = toRot.y;
  while (yaw < -3.1415927f + fromRot.y) {
    yaw += 6.2831855f;
  }
  while (3.1415927f + fromRot.y < yaw) {
    yaw -= 6.2831855f;
  }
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
  f32 length = sqrtf(to.x * to.x + to.y * to.y + to.z * to.z);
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

void CharaSetTar::term() {
  if (unknown08 & 1) {
    idle();
    unknown08 &= ~1;
  }
}

} // namespace event
