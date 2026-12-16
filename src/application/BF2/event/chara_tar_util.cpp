#include "event/chara_tar_util.h"

#include <math.h>

#include "bdat.h"
#include "fw/fw_transform.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"

namespace event {

mm::Vec3 CharaTarUtil::getCharaDefaultEyeVec(gf::GF_OBJ_HANDLE *handle) {
  if (handle != gf::unknown020) {
    switch (gf::GfObjUtil::getEyeRotControl(handle)) {
    case 1:
    case 4:
    case 6:
    case 7:
      return mm::Vec3(1.0f, 0.0f, 0.0f);
    }
  }
  return mm::Vec3(0.0f, 1.0f, 0.0f);
}

// 0x71000b7d18, 51 instructions. The game loads the xy pair and the z word of the bone position before it extracts y (ldr x8, ldr w9, lsr x10): the locals x and z place those loads
// (ruling 2); without them the registers of y and z swap (no local) or the two z stores merge (z alone, 50 instructions).
mm::Vec3 CharaTarUtil::getCharaEyePos(gf::GF_OBJ_HANDLE *handle) {
  gf::GfObjAcc acc(handle);
  int head = acc.getBoneIdx("JU_head");
  fw::Transform bone;
  if (head >= 0 && acc.getBoneTransform(bone, head)) {
    f32 x = bone.unknown00.x;
    f32 z = bone.unknown00.z;
    return mm::Vec3(x, bone.unknown00.y, z);
  }
  return gf::GfObjUtil::getObj(handle)->getComponent<gf::GfComTransform>()->getPosition();
}

f32 CharaTarUtil::getCharaEyeRotY(gf::GF_OBJ_HANDLE *handle) { return mm::quatToEuler(gf::GfObjUtil::getObj(handle)->getComponent<gf::GfComTransform>()->getRotation()).y; }

// Inferred role: the angle brought into [-pi, pi] by whole turns (the four angles of calcTarget and the two of calcWeight; 300 and 116 instructions with it, the same as written
// out); original name unknown.
static f32 unknown001(f32 angle) {
  while (angle < -3.1415927f) {
    angle += 6.2831855f;
  }
  while (angle > 3.1415927f) {
    angle -= 6.2831855f;
  }
  return angle;
}

// The target seen from `position` and from `eyePosition` as a direction and a length each; the result is the point `target` plus the interpolation (by `weight`) of the two, turned
// by the pitch and yaw that come from the angles of the two directions, with a zero roll (0x71000b7f98, 300 instructions, no difference).
mm::Vec3 CharaTarUtil::calcTarget(const mm::Vec3 &position, const mm::Vec3 &eyePosition, f32 weight, const mm::Vec3 &target, f32 rotation) {
  mm::Vec3 posDir = target - position;
  mm::Vec3 eyeDir = target - eyePosition;
  f32 posLength = sqrtf(posDir.x * posDir.x + posDir.y * posDir.y + posDir.z * posDir.z);
  f32 eyeLength = sqrtf(eyeDir.x * eyeDir.x + eyeDir.y * eyeDir.y + eyeDir.z * eyeDir.z);
  if (!posDir.unknown003()) {
    posDir.unknown001();
  }
  if (!eyeDir.unknown003()) {
    eyeDir.unknown001();
  }
  f32 posYaw = -atan2f(posDir.x, -posDir.z) - rotation;
  f32 posPitch = atan2f(posDir.y, sqrtf(posDir.x * posDir.x + posDir.z * posDir.z));
  f32 eyeYaw = -atan2f(eyeDir.x, -eyeDir.z) - rotation;
  f32 eyePitch = atan2f(eyeDir.y, sqrtf(eyeDir.x * eyeDir.x + eyeDir.z * eyeDir.z));
  posPitch = unknown001(posPitch);
  posYaw = unknown001(posYaw);
  eyePitch = unknown001(eyePitch);
  eyeYaw = unknown001(eyeYaw);
  // The two angle differences are taken before they are weighted (the game subtracts pitch and yaw side by side), the length is interpolated last and the rotation is added to the yaw
  // after the three weighted terms: every other order of these statements measured 9 to 100 rows against the game's schedule (this one 0).
  f32 pitchDelta = eyePitch - posPitch;
  f32 yawDelta = eyeYaw - posYaw;
  f32 pitch = posPitch + pitchDelta * weight;
  f32 yaw = posYaw + yawDelta * weight;
  f32 length = posLength + (eyeLength - posLength) * weight;
  yaw += rotation;
  mm::Mat44 matrix;
  matrix.unknown015(mm::Vec3(pitch, yaw, 0.0f));
  mm::Vec3 offset = matrix.unknown023(mm::Vec3(0.0f, 0.0f, length));
  return target + offset;
}

mm::Vec3 CharaTarUtil::calcWeight(const mm::Vec3 &position, const mm::Vec3 &target, f32 rotation) {
  mm::Vec3 diff = target - position;
  f32 yaw = -atan2f(diff.x, -diff.z) - rotation;
  f32 pitch = atan2f(diff.y, sqrtf(diff.x * diff.x + diff.z * diff.z));
  pitch = unknown001(pitch);
  yaw = unknown001(yaw);
  mm::clampRef(pitch, -0.5235988f, 0.5235988f);
  mm::clampRef(yaw, -1.5707964f, 1.5707964f);
  mm::Vec3 weight(pitch / 0.5235988f, yaw / 1.5707964f, 0.0f);
  mm::clampRef(weight.x, -1.0f, 1.0f);
  mm::clampRef(weight.y, -1.0f, 1.0f);
  return weight;
}

const char *CharaTarUtil::aimmotType2stat(int type) { return reinterpret_cast<const char *>(Bdat::getValCheck(Bdat::getFP("EVT_aimmottype"), "stat", type, 7)); }

const char *CharaTarUtil::aimmotType2name(int type) { return reinterpret_cast<const char *>(Bdat::getValCheck(Bdat::getFP("EVT_aimmottype"), "name", type, 7)); }

} // namespace event
