#include "gf/object/gf_append.h"

#include <string.h>

#include "anm/anm_array-inl.h"
#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_transform_util.h"
#include "fw/fw_model_object.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_mount.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_util.h"
#include "gf/util/gf_util.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_manager.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "scn/scn_obj_acc.h"

namespace gf {

GfAppendWire::GfAppendWire(GF_OBJ_HANDLE *wire, GF_OBJ_HANDLE *owner) {
  unknown00 = wire;
  unknown08 = owner;
  unknown10 = -1;
  unknown12 = -1;
  unknown14 = -1;
  unknown16 = -1;
  unknown18 = unknown020;
  unknown20 = mm::Vec3::zero;
  unknown30 = -1;
  unknown34 = 0;
  unknown38 = 0.0f;
  unknown3c = 0.0f;
  unknown40 = 0.0f;
  unknown44 = 0.0f;
  unknown48 = false;
  GfComModel *ownerModel = GfObjUtil::getComModel(owner);
  if (ownerModel != nullptr) {
    ml::ScnObjAccResNode nodes(ownerModel->unknown18->getInterface());
    unknown12 = nodes.getBoneIndex(GfDataDriver::getBelongingMountBoneA());
    unknown14 = nodes.getBoneIndex(GfDataDriver::getBelongingMountBoneB());
  }

  GfObjAcc ownerAcc(unknown08);
  unknown16 = ownerAcc.getBoneIdx(GfDataDriver::getBelongingMountBoneA());
  const anm::Skeleton *skeleton = GfObjUtil::getComModel(unknown00)->unknown28;
  if (skeleton != nullptr) {
    // The game reads the mount count once before the loop (ldr w28 at 0x71002fd0d8; without the local it is reloaded at each iteration) and masks
    // the index to 16 bits only for the element access (and w25, w26, #0xffff at 0x71002fd108; the counter itself is not masked, add w26 and cmp
    // w26, w28 at 0x71002fd158). anm is a reserved library, so the conversion is written here. Without it the counter widens to 64 bits (108
    // instructions against the game's 109); a `u16` counter or count masks the counter at each increment (110 and 108).
    u32 count = skeleton->unknown70.size();
    for (u32 i = 0; i < count; i++) {
      if (strcmp(skeleton->unknown70[static_cast<u16>(i)], GfDataDriver::getBelongingMountBone()) == 0) {
        unknown10 = i;
        break;
      }
    }
  }

  endWire(0.0f);
}

GfAppendWire::~GfAppendWire() {}

void GfAppendWire::endWire(f32 time) {
  if (time <= 0.0f) {
    unknown3c = 0.0f;
    unknown38 = 0.0f;
    unknown34 = 0;
    unknown18 = unknown020;
    GfObjAcc acc(unknown08);
    acc.setAlphaNormal(0.0f);
  } else {
    unknown34 = 3;
    unknown3c = time;
    unknown18 = unknown020;
  }
}

void GfAppendWire::startWire(GF_OBJ_HANDLE *target, f32 time) { startWireWithClose(target, time, 0.0f, 0.0f); }

void GfAppendWire::startWireWithClose(GF_OBJ_HANDLE *target, f32 time, f32 closeTime, f32 closeDistance) {
  endWire(0.0f);
  if (unknown34 == 0) {
    GfObjAcc acc(unknown08);
    acc.setAlphaNormal(1.0f);
  }
  unknown18 = target;
  unknown34 = 1;
  unknown3c = time;
  unknown38 = 0.0f;
  GfObjAcc targetAcc(target);
  unknown30 = targetAcc.getBoneIdx("JD_hip");
  if (unknown30 < 0) {
    unknown30 = targetAcc.getBoneIdx("JD_hipA");
  }
  unknown40 = closeTime;
  unknown44 = closeDistance;
  checkAndSetupSalvagePoint();
}

void GfAppendWire::startWireWithBone(GF_OBJ_HANDLE *target, const char *bone, f32 time) {
  endWire(0.0f);
  if (unknown34 == 0) {
    GfObjAcc acc(unknown08);
    acc.setAlphaNormal(1.0f);
    GfObjAcc wireAcc(unknown00);
    wireAcc.setExtMeshAlpha(0, 0.0f);
  }
  unknown18 = target;
  unknown34 = 1;
  unknown3c = time;
  unknown38 = 0.0f;
  GfObjAcc targetAcc(target);
  unknown30 = targetAcc.getBoneIdx(bone);
}

void GfAppendWire::checkAndSetupSalvagePoint() {
  GfObjAcc acc(unknown18);
  if (acc.getType() == OBJECT_TYPE_GIMMICK) {
    gmk::AGmkBase *gmkInst = gmk::getBindedGmkInst(unknown18);
    if (gmkInst != nullptr && gmkInst->getGmkType() == gmk::GMK_TYPE_SALVAGE) {
      mm::Vec3 direction = acc.getWorldTransform().unknown10.rotate(mm::Vec3(0.0f, 0.0f, 2.0f)) + acc.getWorldTransform().unknown00;
      unknown20 = acc.getWorldTransform().unknown00;
      direction -= unknown20;
      direction.unknown001();
      direction *= 0.1f;
      mm::Vec3 position = unknown20;
      for (u32 i = 1; i <= 20; i++) {
        position += direction;
        mm::Vec3 start = position + mm::Vec3(0.0f, 1.0f, 0.0f);
        mm::Vec3 end = position + mm::Vec3(0.0f, -0.8f, 0.0f);
        mm::Vec3 hit;
        if (!util::getHitCollision(hit, start, end)) {
          break;
        }
        unknown20 = hit + mm::Vec3(0.0f, -0.1f, 0.0f);
      }
      unknown48 = true;
    }
  }
}

// 1.0.0: 0x71002fd69c, 68 instructions. The model arm is written first, with its own `getWorldTransform` call and sum in each arm: the two arms then end in the same tail (the game's
// `ldp s1, s2` per arm, one shared `fadd` tail); the arm of the plain object first, or one sum after the arms (67 instructions, one load of x and y in the join), differ.
void GfAppendWire::calcTargetPosotion() {
  GfObjAcc acc(unknown18);
  if (acc.getObj() == nullptr) {
    endWire(unknown3c);
  } else if (!unknown48) {
    if (acc.isValidModel()) {
      fw::Transform bone;
      if (acc.getBoneTransform(bone, unknown30)) {
        unknown20 = bone.unknown00;
      } else {
        unknown20 = acc.getWorldTransform().unknown00 + mm::Vec3(0.0f, 0.4f, 0.0f);
      }
    } else {
      unknown20 = acc.getWorldTransform().unknown00 + mm::Vec3(0.0f, -0.2f, 0.0f);
    }
  }
}

void GfAppendWire::updateState(const fw::UpdateInfo &info) {
  switch (unknown34) {
  case 1:
    calcTargetPosotion();
    unknown38 += info.unknown04;
    if (unknown38 >= unknown3c) {
      unknown38 = unknown3c;
      if (unknown40 > 0.0f) {
        unknown34 = 2;
      }
    }
    break;
  case 2:
    calcTargetPosotion();
    unknown40 -= info.unknown04;
    if (unknown40 <= 0.0f) {
      unknown40 = 0.0f;
      if (unknown44 <= 0.0f) {
        endWire(0.0f);
        unknown44 = 0.0f;
      } else {
        unknown34 = 3;
        unknown3c = unknown44;
        unknown44 = 0.0f;
        unknown18 = unknown020;
      }
    }
    break;
  case 3:
    unknown38 -= info.unknown04;
    if (unknown38 <= 0.0f) {
      endWire(0.0f);
    }
    break;
  }
}

void GfAppendWire::updateWire(const fw::UpdateInfo &info) {
  if (unknown34 == 0) {
    return;
  }

  mm::Vec3 position(0.0f, 0.0f, 0.0f);
  f32 length = 0.0f;
  {
    GfObjAcc ownerAcc(unknown08);
    fw::Transform bone;
    if (ownerAcc.getBoneTransform(bone, unknown16)) {
      mm::Vec3 direction = unknown20 - bone.unknown00;
      length = direction.unknown007();
      if (unknown3c > 0.0f) {
        length *= unknown38 / unknown3c;
      }
      direction.unknown001();
      position = direction * length + bone.unknown00;
    }
  }

  GF_OBJ_HANDLE *handle = unknown00;
  s32 mount = unknown10;
  mm::Mat44 matrix;
  auto parentOf = [](const anm::Skeleton &skeleton, u16 index) { return skeleton.unknown60[index]; };
  // At 0x71002fd8e8 the two arms have distinct transform slots. Sharing one gives 709 instructions instead of 724; flattening the lambda gives 734.
  auto getMountMatrix = [&]() {
    const anm::Skeleton *skeleton = GfObjUtil::getComModel(handle)->unknown28;
    anm::Pose *pose = GfObjUtil::getComModel(handle)->unknown30;
    if (skeleton != nullptr && pose != nullptr) {
      GfObjAcc acc(handle);
      const anm::QsTransform &local = skeleton->unknown80[mount];
      const fw::Transform &world = acc.getWorldTransform();
      u16 parent = parentOf(*skeleton, mount);
      if (parent == anm::Skeleton::INVALID_BONE) {
        fw::Transform transform;
        fw::TransformUtil::mul(world, local, 1.0f, &transform);
        transform.unknown001(matrix);
      } else {
        anm::QsTransform model;
        anm::TransformUtil::mul(pose->getBoneModelSpace(parent), local, &model);
        fw::Transform transform;
        fw::TransformUtil::mul(world, model, 1.0f, &transform);
        transform.unknown001(matrix);
      }
    }
  };
  getMountMatrix();

  // Decision 62: null skeleton or pose (0x71002fda6c/74) skips both writes and enters the inverse at 0x71002fdc3c with the matrix unset.
  // Initialising it to identity gives 770 instructions, zero gives 751.
  matrix.unknown012();
  auto getDirection = [](const mm::Mat44 &inverse, mm::Vec3 point) {
    point = inverse.unknown023(point);
    if (point.unknown003()) {
      point = mm::Vec3::unitX;
    }
    // Reading z first preserves the operand order of the two additions in the normalisation at 0x71002fdf3c.
    const f32 z = point.z;
    return mm::Vec3(point.x, point.y, z);
  };
  mm::Vec3 direction = getDirection(matrix, position);

  GfComModel *ownerModel = GfObjUtil::getComModel(unknown08);
  if (ownerModel != nullptr) {
    direction.unknown001();
    mm::Quat rotation;
    mm::unknown005(rotation, mm::Vec3::unitX, direction);
    ml::ScnObjAccResNode nodes(ownerModel->unknown18->getInterface());
    mm::Mat44 *start = nodes.getBoneMatPtr(unknown12);
    if (start != nullptr) {
      mm::Mat44 rotationMatrix;
      mm::unknown001(rotationMatrix, rotation);
      mm::Mat44 bone;
      bone.unknown008(*start, rotationMatrix);
      *start = bone;

      mm::Mat44 *end = nodes.getBoneMatPtr(unknown14);
      end->unknown007(mm::Vec3(length, 0.0f, 0.0f));
      bone.unknown008(*end, rotationMatrix);
      *end = bone;
    }
  }
}

void GfAppendWire::update(const fw::UpdateInfo &info) {
  updateState(info);
  updateWire(info);
}

GF_OBJ_HANDLE *GfAppendWire::getWireObject(GF_OBJ_HANDLE *handle) {
  GfWeapon *belonging = GfMountManager::getAppendHandles(handle, GFATTACH_UNKNOWN_2);
  if (belonging != nullptr) {
    return belonging->getCurrentHandles()[0];
  }
  return unknown020;
}

} // namespace gf
