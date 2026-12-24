#include "event/form_manager.h"

#include <math.h>

#include "bdat.h"
#include "event/data_manager.h"
#include "event/object_chara.h"
#include "event/object_manager.h"
#include "event/pos_axis.h"
#include "event/rot_axis.h"
#include "fw/fw_coli_check.h"
#include "gf/game/gf_game_util.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/singleton.h"

namespace event {

FormManager::FormManager() {}

void FormManager::adjestPosY(mm::Vec3 &position) {
  mm::Vec3 result = position;
  mm::Vec3 start;
  start.x = position.x;
  start.y = position.y + 1.0f;
  start.z = position.z;
  if (fw::ColiCheck::getSnapPos(result, start, 6.0f, 0xffffffff)) {
    position = result;
  }
}

u32 FormManager::getReplaceNum(u32 id) const {
  unsigned char *bdat = Bdat::getFP("EVT_formation");
  u32 end = Bdat::getIdTop(bdat) + Bdat::getIdCount(bdat);
  u32 count = 0;
  if (id < end) {
    for (count = 0; id + count < end; count++) {
      u32 row = id + count;
      const char *name = Bdat::getVal(bdat, "name", row).valueString;
      if (row > id && name[0] != '\0') {
        break;
      }
    }
  }
  return count;
}

// 1.0.0: 0x71000e0ac0, 25 instructions. The game never sets x0 before the call of replace(u32, const Mat44 &): the callee ignores its `this` and is defined in the same
// unit (ruling 6), so the call stays plain.
bool FormManager::replace(u32 id, int npcId) {
  mm::Mat44 matrix = mm::Mat44::identity;
  if (!gf::GfGameUtil::findNpcMat44(matrix, npcId)) {
    return false;
  }
  replace(id, matrix);
  return true;
}

// 1.0.0: 0x71000e0b24, 259 instructions. The characters are placed on the rows of the EVT_formation table that follow `id` (up to the next row that has a name), each at
// the offset (ofsX, 0, ofsZ) of `matrix`, turned by `rot` degrees added to the heading of the matrix (atan2f of the direction (0, 0, 1) transformed without translation,
// whose 0.0f products the game keeps). `charaCount != 0` is tested on its own: the loop guard `id < end` is the loop's, a second `id < end` in the condition gives the
// reverse order of the two tests (Reassociate ranks the count, a load, above the table end). `radian` places the product with DEG_TO_RAD before the position (the game
// converts `rot` to a float before the call of adjestPosY and loads DEG_TO_RAD first in the loop preheader, 0x71000e0c34); computed after the position, or in the sum with
// the heading, the three loop constants take other registers.
bool FormManager::replace(u32 id, const mm::Mat44 &matrix) {
  unsigned char *bdat = Bdat::getFP("EVT_formation");
  u32 end = Bdat::getIdTop(bdat) + Bdat::getIdCount(bdat);
  u32 charaCount = mm::mtl::Singleton<ObjectManager>::getPtr()->getCharaCount();
  if (charaCount != 0) {
    u32 index = 0;
    for (u32 row = id; row < end; row++) {
      f32 ofsX = Bdat::getVal(bdat, "ofsX", row).valueF32;
      f32 ofsZ = Bdat::getVal(bdat, "ofsZ", row).valueF32;
      f32 rot = Bdat::getVal(bdat, "rot", row).valueF32;
      const char *name = Bdat::getVal(bdat, "name", row).valueString;
      if (row > id && name[0] != '\0') {
        break;
      }
      f32 radian = rot * mm::DEG_TO_RAD;
      mm::Vec3 position = DataManager::unknown001(matrix, ofsX, 0.0f, ofsZ);
      adjestPosY(position);
      f32 yaw = radian + atan2f(matrix.rows[0][0] * 0.0f + matrix.rows[1][0] * 0.0f + matrix.rows[2][0], matrix.rows[0][2] * 0.0f + matrix.rows[1][2] * 0.0f + matrix.rows[2][2]);
      ObjectChara *chara = mm::mtl::Singleton<ObjectManager>::getPtr()->getChara(index);
      chara->setPosAxis(PosAxis(1, position));
      chara->setRotAxis(RotAxis(1, 0.0f, yaw, 0.0f));
      index++;
      if (index >= charaCount) {
        break;
      }
    }
  }
  return true;
}

bool FormManager::replace(u32 id, const mm::Vec3 &pos, f32 rot) {
  mm::Mat44 matrix;
  matrix.setRotY(rot);
  matrix.unknown025(pos);
  replace(id, matrix);
  return true;
}

void FormManager::OnEventProc(MSG_TYPE type) {}

} // namespace event
