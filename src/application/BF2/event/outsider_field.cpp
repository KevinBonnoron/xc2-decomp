#include "event/outsider_field.h"

#include "event/cam_hands.h"
#include "event/cam_motion.h"
#include "event/cam_obj.h"
#include "event/group_manager.h"
#include "event/manager.h"
#include "event/object_camera.h"
#include "event/object_manager.h"
#include "framework/debug/debug_draw.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_mtl/singleton.h"

namespace event {

OutsiderField::OutsiderField() { clear(); }

void OutsiderField::clear() {
  unknown00 = TYPE_UNKNOWN_1;
  unknown10 = mm::Vec3::zero;
  unknown20 = 0.0f;
  unknown30 = mm::Vec3::zero;
  unknown40 = 0.0f;
}

void OutsiderField::update() {
  switch (unknown00) {
  case TYPE_UNKNOWN_0:
    unknown30 = mm::Vec3::zero;
    unknown40 = 0.0f;
    break;
  case TYPE_UNKNOWN_1:
    unknown30 = mm::mtl::Singleton<GroupManager>::getPtr()->unknown001();
    unknown40 = 0.0f;
    if (0.0f < mm::mtl::Singleton<GroupManager>::getPtr()->unknown002()) {
      unknown40 = mm::mtl::Singleton<GroupManager>::getPtr()->unknown002() + 2.5f;
    }
    break;
  case TYPE_UNKNOWN_2:
    unknown30 = mm::mtl::Singleton<GroupManager>::getPtr()->unknown001();
    unknown40 = unknown20;
    break;
  case TYPE_UNKNOWN_3:
    unknown30 = unknown10;
    unknown40 = unknown20;
    break;
  case TYPE_UNKNOWN_4: {
    if (mm::mtl::Singleton<ObjectManager>::getPtr()->getCameraCount() == 0) {
      return;
    }
    // The game stores the group position (0x71000e6c4c) and overwrites it with the camera position below (statement the code holds).
    unknown30 = mm::mtl::Singleton<GroupManager>::getPtr()->unknown001();
    if ((mm::mtl::Singleton<ObjectManager>::getPtr()->getCamera(0)->getCamObj()->unknown005()->unknown001() & CamMotion::FLAG_UNKNOWN_1) != 0) {
      unknown30 = mm::mtl::Singleton<ObjectManager>::getPtr()->getCamera(0)->getCamObj()->unknown005()->getPos();
    } else {
      unknown30 = mm::mtl::Singleton<ObjectManager>::getPtr()->getCamera(0)->getCamObj()->getHands()->getPos();
    }
    unknown40 = unknown20;
    break;
  }
  }
}

void OutsiderField::setField(TYPE type, const mm::Vec3 &pos, f32 radius) {
  unknown00 = type;
  unknown10 = pos;
  unknown20 = radius;
}

void OutsiderField::draw() {
  if (unknown00 < TYPE_UNKNOWN_1) {
    return;
  }
  ml::ScnObjCam *cam = Manager::get()->getScn()->getCam(-1);
  f32 radius = unknown40 > 0.0f ? unknown40 : 0.1f;
  mm::Mat44 matrix;
  matrix.unknown007(unknown30 + mm::Vec3(0.0f, 0.025f, 0.0f));
  fw::debug::drawCircleLine(matrix, radius, mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
  mm::Vec3 screen;
  if (ml::ScnCamUtil::getScreenPos(screen, cam, unknown30)) {
    fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
    fw::debug::drawFont(static_cast<s32>(screen.x), static_cast<s32>(screen.y), "OUTSIDER");
  }
}

bool OutsiderField::isInside(const mm::Vec3 &pos) const {
  if (unknown00 < TYPE_UNKNOWN_1) {
    return false;
  }
  if (unknown40 <= 0.0f) {
    return false;
  }
  f32 distanceX = unknown30.x - pos.x;
  f32 distanceZ = unknown30.z - pos.z;
  f32 squaredX = distanceX * distanceX;
  f32 squaredZ = distanceZ * distanceZ;
  f32 squaredRadius = unknown40 * unknown40;
  return squaredX + squaredZ < squaredRadius;
}

} // namespace event
