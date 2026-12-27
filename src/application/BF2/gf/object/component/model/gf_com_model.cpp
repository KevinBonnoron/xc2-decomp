#include "gf/object/component/model/gf_com_model.h"

#include "anm/anm_array-inl.h"
#include "anm/anm_extra_truck.h"
#include "anm/anm_factory.h"
#include "anm/anm_pose.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_reference_object.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_transform_util.h"
#include "framework/anim/anim_manager.h"
#include "framework/message/message_object.h"
#include "framework/object/updatable_object.h"
#include "fw/fw_model_object.h"
#include "fw/fw_transform.h"
#include "gf/asset/gf_asset_def.h"
#include "gf/asset/gf_asset_manager.h"
#include "gf/asset/gf_asset_resource.h"
#include "gf/gf_allocator.h"
#include "gf/gf_manager.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/reference_object.h"
#include "scn/scn_obj_acc.h"

namespace gf {

// Inferred helper: the bone of a name, INVALID_BONE for a null name; original name unknown. Written out in createBoneReferenceFrame, destroyBoneReferenceFrame and getBoneReferenceFrame (0x7100530db0,
// 0x7100531af8, 0x7100532588) the block is the same three-line search (all three still match with the helper: 549, 469 and 195 instructions).
static u16 unknown002(const anm::Skeleton *skeleton, const char *name) {
  u16 bone = anm::Skeleton::INVALID_BONE;
  if (name != nullptr) {
    bone = skeleton->getBoneID(name);
  }
  return bone;
}

// Inferred helper: drops one reference of a frame entry (never below 0) and tells whether none is left; original name unknown. destroyBoneReferenceFrame (0x7100531af8) does it three times, for the
// bone entry, the parent bone entry and the mount entry; written out each time the function is 469 instructions as well.
static bool unknown003(GfComModel::BoneFrameInfo *info) {
  if (info->unknown0c > 0) {
    info->unknown0c--;
  }
  return info->unknown0c == 0;
}

GfComModel::GfComModel() : unknown10(unknown018), unknown18(nullptr), unknown28(nullptr), unknown30(nullptr), unknown38(nullptr), m_modelScale(1.0f), unknown11a8(nullptr) {
  m_viewerListener.m_comModel = this;
}

GfComModel::~GfComModel() { ; }

void GfComModel::setup(const SetupInfo &info) {
  if (info.m_GF_ASSET_HANDLE == unknown018) {
    return;
  }
  unknown10 = info.m_GF_ASSET_HANDLE;
  m_modelScale = info.unknown24;
  fw::ModelObject::ModelSetup setup;
  GfAssetResource *resource = GfAssetManager::getResource(unknown10, info.unknown00, ASSET_TYPE_UNKNOWN_0);
  if (resource != nullptr) {
    setup.unknown10 = resource->getAssetName();
    setup.unknown08 = resource->getAssetData();
    setup.m_scn = GfManager::getSetupParam().unknown00;
    setup.unknown2c = getLayer();
    setup.unknown20 = info.unknown14;
    setup.unknown26 = info.unknown21;
    setup.unknown30 = info.unknown24;
    unknown18 = fw::ModelObject::create(getAllocator(ALLOCATOR_UNKNOWN_0), setup);
    GfComTransform *transform = unknown08->getComponent<GfComTransform>();
    if (transform != nullptr) {
      unknown20 = transform->unknown001();
      unknown18->unknown40 = unknown20;
    }
    if (info.unknown20) {
      ml::ScnObjAccEtcParams(unknown18->getInterface()).setRimBloom(false);
    }
  }

  if (unknown18 != nullptr && info.m_skeleton != nullptr) {
    unknown28 = info.m_skeleton;
    unknown28->addRef();
    unknown30 = anm::Factory::createPose(unknown28, getAllocator(ALLOCATOR_UNKNOWN_0));
    unknown30->setReferencePose();
    anm::Pose *pose = unknown30;
    pose->syncLocalSpace();
    pose->syncModelSpace();
    unknown38 = anm::Factory::createExtraTruckBuffer(unknown28, "EX_extraControl", getAllocator(ALLOCATOR_UNKNOWN_0));
    m_animPoseModifier.bind(unknown30, unknown18, unknown38, getAllocator(ALLOCATOR_UNKNOWN_0));
    fw::AnimationManager::get()->addPoseModifier(getLayer(), m_animPoseModifier);
    if (!info.unknown20) {
      m_animVolumeFadeModifier.bind(unknown18);
      m_animVolumeFadeModifier.unknown50.bind(this, &GfComModel::isVolumeFadeForUser);
      fw::AnimationManager::get()->addAfterModifier(getLayer(), m_animVolumeFadeModifier);
    }
  }
  if (info.unknown10 != 0) {
    unknown1140.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
    unknown1140.reserve(info.unknown10);
    unknown1168.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
    unknown1168.reserve(info.unknown10);
  }
}

bool GfComModel::hasBone(const char *name) const {
  if (name != nullptr) {
    return unknown28->getBoneID(name) != anm::Skeleton::INVALID_BONE;
  }

  return false;
}

bool GfComModel::isRender() const {
  if (unknown18 != nullptr) {
    return unknown18->isRender();
  }

  return false;
}

bool GfComModel::isVolumeFadeForUser() const { return GfObjUtil::isVolumeFadeForUser(static_cast<GfObj *>(unknown08)->unknownf8); }

bool GfComModel::recieveMessage(fw::MessageObject *sender, fw::Message &message) {
  switch (message.unknown00) {
  case MSG_UNKNOWN_16777219:
    procMsgActivateComponentDebugWindow(sender, static_cast<MsgDebugActivateComponentWindow &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777271:
    procMsgObjectNotifyDamage(sender, static_cast<MsgObjectNotifyDamage &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777272:
    procMsgObjectNotifyDead(sender, static_cast<MsgObjectNotifyDead &>(message));
    return true;
  default:
    return false;
  }
}

void GfComModel::procMsgObjectNotifyDead(fw::MessageObject *, MsgObjectNotifyDead &) {}

void GfComModel::procMsgObjectNotifyDamage(fw::MessageObject *, MsgObjectNotifyDamage &) {}

void GfComModel::procMsgActivateComponentDebugWindow(fw::MessageObject *, MsgDebugActivateComponentWindow &) {}

void GfComModel::setModelScale(f32 scale) {
  m_modelScale = scale;
  if (unknown18 != nullptr) {
    unknown18->setScale(scale);
  }
}

bool GfComModel::clacBoneRotateMS(u16 bone, mm::Quat *rotation) const {
  const anm::Skeleton *skeleton = unknown28;
  if (skeleton != nullptr && bone < skeleton->unknown40.size()) {
    anm::QsTransform transform = skeleton->unknown40[bone];
    s16 parent = unknown28->unknown003(bone);
    while (parent != -1) {
      anm::TransformUtil::mul(skeleton->unknown40[parent], transform, &transform);
      parent = unknown28->unknown003(parent);
    }
    *rotation = transform.unknown10;
    return true;
  }
  return false;
}

mm::mtl::IntrusivePtr<fw::ReferenceFrame> GfComModel::createBoneReferenceFrame(const char *name) {
  mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame;
  if (unknown28 != nullptr) {
    u16 bone = unknown002(unknown28, name);
    if (bone != anm::Skeleton::INVALID_BONE) {
      BoneFrameInfo *info = findBoneFrameInfo(bone);
      if (info != unknown1140.end()) {
        info->unknown0c++;
        frame = info->unknown00;
        return frame;
      }

      frame = createBoneReferenceFrameImpl(bone);
      unknown001(unknown1140, frame, bone);
      return frame;
    }

    const anm::Skeleton *skeleton = unknown28;
    u16 mount = skeleton->unknown005(name);
    if (mount != anm::Skeleton::INVALID_BONE) {
      u16 parentBone = skeleton->unknown60[mount];
      mm::mtl::IntrusivePtr<fw::ReferenceFrame> parent;
      if (parentBone != anm::Skeleton::INVALID_BONE) {
        BoneFrameInfo *parentInfo = findBoneFrameInfo(parentBone);
        if (parentInfo == unknown1140.end()) {
          parent = createBoneReferenceFrameImpl(parentBone);
          unknown001(unknown1140, parent, parentBone);
        } else {
          parentInfo->unknown0c++;
          parent = parentInfo->unknown00;
        }
      }

      BoneFrameInfo *info = findMountFrameInfo(mount);
      if (info == unknown1168.end()) {
        frame = createMountReferenceFrameImpl(mount);
        unknown001(unknown1168, frame, mount);
      } else {
        info->unknown0c++;
        frame = info->unknown00;
      }

      if (parent.get() != nullptr) {
        parent->addChild(*frame);
      }
    }
  }

  return frame;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the parent bone of a mount of the skeleton. User: GfComModel::destroyBoneReferenceFrame (0x7100531af8, 469 instructions), which masks the mount (`and w, w27, #0xffff`) separately for
// the INVALID_BONE test (0x7100531d54), the search of the mount frame (0x7100531dc0) and this read (0x7100531e2c). Written as `skeleton->unknown60[mount]` in the function the u32 index
// of the checked Array::operator[] is a zext of the mount that EarlyCSE merges with the one of the INVALID_BONE test before inlining, and the three masks become one (467 instructions,
// 8 differing lines); createBoneReferenceFrame, which reads the same array right after the test, does keep the shared mask and is written without the helper.
static u16 getMountParentBone(const anm::Skeleton *skeleton, u16 mount) { return skeleton->unknown60[mount]; }

// Ruling 8: the search block (bone of the name, then findBoneFrameInfo and the end test) repeats the head of createBoneReferenceFrame and getBoneReferenceFrame, as in the game. A helper that
// does the search and returns the entry (the bone through a reference parameter) gives 392 instructions against the game's 469 here and 133 against 195 in getBoneReferenceFrame.
void GfComModel::destroyBoneReferenceFrame(const char *name) {
  if (unknown28 == nullptr) {
    return;
  }
  u16 bone = unknown002(unknown28, name);
  if (bone != anm::Skeleton::INVALID_BONE) {
    BoneFrameInfo *info = findBoneFrameInfo(bone);
    if (info != unknown1140.end()) {
      if (unknown003(info)) {
        mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame = info->unknown00;
        unknown1140.erase(info);
        destroyBoneReferenceFrameImpl(frame);
      }
    }
    return;
  }
  const anm::Skeleton *skeleton = unknown28;
  u16 mount = skeleton->unknown005(name);
  if (mount == anm::Skeleton::INVALID_BONE) {
    return;
  }
  BoneFrameInfo *info = findMountFrameInfo(mount);
  if (info == unknown1168.end()) {
    return;
  }
  mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame = info->unknown00;
  u16 parentBone = getMountParentBone(skeleton, mount);
  if (parentBone != anm::Skeleton::INVALID_BONE) {
    BoneFrameInfo *parentInfo = findBoneFrameInfo(parentBone);
    if (parentInfo != unknown1140.end()) {
      mm::mtl::IntrusivePtr<fw::ReferenceFrame> parent = parentInfo->unknown00;
      parent->removeChild(*frame);
      if (unknown003(parentInfo)) {
        unknown1140.erase(parentInfo);
        destroyBoneReferenceFrameImpl(parent);
      }
    }
  }
  if (unknown003(info)) {
    unknown1168.erase(info);
    destroyMountReferenceFrameImpl(frame);
  }
}

GfComModel::BoneFrameInfo *GfComModel::findBoneFrameInfo(u16 bone) {
  return mm::mtl::find_if(unknown1140.begin(), unknown1140.end(), [bone](const BoneFrameInfo &info) { return info.unknown08 == bone; });
}

GfComModel::BoneFrameInfo *GfComModel::findMountFrameInfo(u16 mount) {
  return mm::mtl::find_if(unknown1168.begin(), unknown1168.end(), [mount](const BoneFrameInfo &info) { return info.unknown08 == mount; });
}

mm::mtl::IntrusivePtr<fw::ReferenceFrame> GfComModel::getBoneReferenceFrame(const char *name) {
  if (unknown28 == nullptr) {
    return mm::mtl::IntrusivePtr<fw::ReferenceFrame>();
  }

  u16 bone = unknown002(unknown28, name);
  if (bone != anm::Skeleton::INVALID_BONE) {
    BoneFrameInfo *info = findBoneFrameInfo(bone);
    if (info != unknown1140.end()) {
      return info->unknown00;
    }
  } else {
    u16 mount = unknown28->unknown005(name);
    if (mount != anm::Skeleton::INVALID_BONE) {
      BoneFrameInfo *info = findMountFrameInfo(mount);
      if (info != unknown1168.end()) {
        return info->unknown00;
      }
    }
  }

  return mm::mtl::IntrusivePtr<fw::ReferenceFrame>();
}

bool GfComModel::addBoneReferenceFrame(const char *name, mm::mtl::IntrusivePtr<fw::ReferenceFrame> &frame) {
  mm::mtl::IntrusivePtr<fw::ReferenceFrame> boneFrame = createBoneReferenceFrame(name);
  if (boneFrame.get() != nullptr) {
    boneFrame->addChild(*frame.get());
    return true;
  }

  return false;
}

void GfComModel::removeBoneReferenceFrame(const char *name, mm::mtl::IntrusivePtr<fw::ReferenceFrame> &frame) {
  mm::mtl::IntrusivePtr<fw::ReferenceFrame> boneFrame = getBoneReferenceFrame(name);
  if (boneFrame.get() != nullptr) {
    boneFrame->removeChild(*frame);
    destroyBoneReferenceFrame(name);
  }
}

// __LINE__ must be 544 and 549 as in the original source: they are the line arguments of operator new and of the assert.
mm::mtl::IntrusivePtr<fw::ReferenceFrame> GfComModel::createBoneReferenceFrameImpl(u16 bone) {
#line 544
  mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) fw::ReferenceFrame();
  bindReferenceFrameToBone(bone, frame);
  GfComTransform *com_trans = unknown08->getComponent<GfComTransform>();
#line 549
  MM_ASSERT(com_trans != NULL);
  com_trans->addReferenceFrame(frame);
  return frame;
}

// __LINE__ must be 564 as in the original source: it is the line argument of the assert.
void GfComModel::destroyBoneReferenceFrameImpl(mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame) {
  GfComTransform *com_trans = unknown08->getComponent<GfComTransform>();
#line 564
  MM_ASSERT(com_trans != NULL);
  com_trans->removeReferenceFrame(frame);
  unbindReferenceFrameToBone(frame);
}

// __LINE__ must be 580 and 583 as in the original source: they are the line arguments of operator new and of the assert.
mm::mtl::IntrusivePtr<fw::ReferenceFrame> GfComModel::createMountReferenceFrameImpl(u16 mount) {
#line 580
  mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) fw::ReferenceFrame();
  GfComTransform *com_trans = unknown08->getComponent<GfComTransform>();
#line 583
  MM_ASSERT(com_trans != NULL);
  com_trans->addAfterReferenceFrame(frame);
  const anm::Skeleton *skeleton = unknown28;
  if (skeleton != nullptr) {
    fw::Transform &local = frame->unknown002();
    const anm::QsTransform &transform = skeleton->unknown80[mount];
    local.unknown00 = mm::Vec3(transform.unknown00.x, transform.unknown00.y, transform.unknown00.z);
    local.unknown10 = transform.unknown10;
  }
  return frame;
}

// __LINE__ must be 604 as in the original source: it is the line argument of the assert.
void GfComModel::destroyMountReferenceFrameImpl(mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame) {
  GfComTransform *com_trans = unknown08->getComponent<GfComTransform>();
#line 604
  MM_ASSERT(com_trans != NULL);
  com_trans->removeAfterReferenceFrame(frame);
}

// __LINE__ must be 618 as in the original source: it is the line argument of the assert.
void GfComModel::bindReferenceFrameToBone(u16 bone, mm::mtl::IntrusivePtr<fw::ReferenceFrame> &frame) {
  m_animPoseModifier.bindReferenceFrameToBone(bone, frame);
  GfComTransform *com_trans = unknown08->getComponent<GfComTransform>();
#line 618
  MM_ASSERT(com_trans != NULL);
  com_trans->unknown001().get()->addChild(*frame.get());
}

void GfComModel::cleanup() {
  if (unknown1140.capacity() != 0) {
    for (u32 i = 0; i < unknown1140.size(); i++) {
      unbindReferenceFrameToBone(unknown1140[i].unknown00);
      fw::ReferenceFrame &frame = *unknown1140[i].unknown00.get();
      fw::ReferenceFrame::unlinkParent(frame);
      fw::ReferenceFrame::unlinkChild(frame);
    }
    unknown1140.destroy();
  }
  if (m_animPoseModifier.unknown18 != nullptr && m_animPoseModifier.m_modelObject != nullptr) {
    m_animPoseModifier.unbind();
    fw::AnimationManager::get()->removePoseModifier(getLayer(), m_animPoseModifier);
  }
  if (m_animVolumeFadeModifier.m_modelObject != nullptr) {
    m_animVolumeFadeModifier.unknown50.clear();
    m_animVolumeFadeModifier.unbind();
    fw::AnimationManager::get()->removeAfterModifier(getLayer(), m_animVolumeFadeModifier);
  }
  anm::unknown001(unknown38);
  anm::unknown001(unknown30);
  anm::unknown001(unknown28);
  unknown20 = nullptr;
  mm::mtl::safeRelease(unknown18);
  unknown10 = unknown018;
}

void GfComModel::unbindReferenceFrameToBone(mm::mtl::IntrusivePtr<fw::ReferenceFrame> &frame) {
  m_animPoseModifier.unbindReferenceFrame(frame);
  GfComTransform *com_trans = unknown08->getComponent<GfComTransform>();
  if (com_trans != nullptr) {
    com_trans->unknown001().get()->removeChild(*frame.get());
  }
}

void GfComModel::changeLayer(u32 oldLayer, u32 newLayer) {
  if (oldLayer == newLayer) {
    return;
  }

  fw::AnimationManager *manager = fw::AnimationManager::get();
  if (manager != nullptr && unknown18 != nullptr && unknown28 != nullptr) {
    manager->removePoseModifier(getLayer(), m_animPoseModifier);
    manager->addPoseModifier(newLayer, m_animPoseModifier);
    manager->removeAfterModifier(getLayer(), m_animVolumeFadeModifier);
    manager->addAfterModifier(newLayer, m_animVolumeFadeModifier);
  }
  unknown18->changeLayer(newLayer);
}

const mm::mtl::RTTI *GfComModel::getRTTI() const { return &m_rtti; }

} // namespace gf

template void mm::mtl::Vector<gf::GfComModel::BoneFrameInfo>::destroy();
template void mm::mtl::Vector<gf::GfComModel::BoneFrameInfo>::push_back(const gf::GfComModel::BoneFrameInfo &);
template gf::GfComModel::BoneFrameInfo *mm::mtl::Vector<gf::GfComModel::BoneFrameInfo>::erase(gf::GfComModel::BoneFrameInfo *);
template void mm::mtl::Vector<gf::GfComModel::BoneFrameInfo>::expand(size_t, size_t);
template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfComModel>(const mm::mtl::Delegate<bool()> *);
