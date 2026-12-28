#include "framework/debug/pose_debug_drawer.h"

#include "anm/anm_array-inl.h"
#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "framework/debug/debug_draw.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"

namespace fw {

PoseDebugDrawer::PoseDebugDrawer() : unknown00(0), unknown24(1.0f) {}

void PoseDebugDrawer::draw(const mm::Mat44 &world, anm::Pose &pose, ml::Scn *scn) {
  const anm::Skeleton *skeleton = pose.unknown18;
  u32 count = skeleton->unknown30.size();
  if ((unknown00 & FLAG_UNKNOWN_0) != 0) {
    for (u16 i = 0; i < count; i++) {
      if (unknown04.unknown005(i)) {
        u16 parent = skeleton->unknown20[i];
        if (parent != anm::Skeleton::INVALID_BONE) {
          const anm::QsTransform &bone = pose.getBoneModelSpace(i);
          const anm::QsTransform &parentBone = pose.getBoneModelSpace(parent);
          mm::Vec3 parentPos;
          world.unknown031(parentPos, mm::Vec3(parentBone.unknown00.x, parentBone.unknown00.y, parentBone.unknown00.z));
          mm::Vec3 bonePos;
          world.unknown031(bonePos, mm::Vec3(bone.unknown00.x, bone.unknown00.y, bone.unknown00.z));
          mm::Col4 color;
          color.r = mm::Col3::salmon.r;
          color.g = mm::Col3::salmon.g;
          color.b = mm::Col3::salmon.b;
          color.a = 1.0f;
          debug::drawLine(parentPos, bonePos, color);
        }
      }
    }
  }
  if ((unknown00 & FLAG_UNKNOWN_1) != 0) {
    for (u16 i = 0; i < count; i++) {
      if (unknown04.unknown005(i)) {
        const anm::QsTransform &bone = pose.getBoneModelSpace(i);
        mm::Vec3 pos;
        world.unknown031(pos, mm::Vec3(bone.unknown00.x, bone.unknown00.y, bone.unknown00.z));
        mm::Vec3 screen;
        ml::ScnCamUtil::getScreenPos(screen, scn->getCam(0), true, pos);
        const char *name = skeleton->unknown30[i].unknown00;
        debug::drawFont(static_cast<int>(screen.x), static_cast<int>(screen.y), name);
      }
    }
  }
  if ((unknown00 & FLAG_UNKNOWN_2) != 0) {
    for (u16 i = 0; i < count; i++) {
      if (unknown04.unknown005(i)) {
        const anm::QsTransform &bone = pose.getBoneModelSpace(i);
        mm::Mat44 matrix;
        mm::unknown001(matrix, bone.unknown10);
        matrix.setTrans(mm::Vec3(bone.unknown00.x, bone.unknown00.y, bone.unknown00.z));
        matrix = matrix * world;
        debug::drawAxis(matrix, unknown24);
      }
    }
  }
}

} // namespace fw
