#include "event/object_camera.h"

#include <math.h>

#include "event/cam_free.h"
#include "event/cam_hands.h"
#include "event/cam_manager.h"
#include "event/cam_motion.h"
#include "event/cam_obj.h"
#include "event/debug_manager.h"
#include "event/frame_manager.h"
#include "event/manager.h"
#include "event/object_manager.h"
#include "event/object_util.h"
#include "event/seq_info.h"
#include "event/seq_manager.h"
#include "ml/dev_graph.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/singleton.h"

namespace event {

ObjectCamera::ObjectCamera(const char *name, u32 id) : Object(OBJTYPE_UNKNOWN_3, name), m_camObj(nullptr), unknown70(id), unknown4e0(0), unknown4e4(0) {
  m_camObj = mm::mtl::Singleton<CamManager>::getPtr()->createCam(id);
  m_posAxis = PosAxis(PosAxis::AXIS_UNKNOWN_1, m_camObj->getPos());
  m_tarAxis = TarAxis(TarAxis::AXIS_UNKNOWN_1, m_camObj->getTarget());
}

ObjectCamera::~ObjectCamera() {
  mm::mtl::Singleton<CamManager>::getPtr()->destroyCam(m_camObj);
  m_camObj = nullptr;
}

const char *ObjectCamera::getCutName() const { return m_cutName.c_str(); }

void ObjectCamera::start() {}

void ObjectCamera::end() {
  if (m_camObj != nullptr)
    m_camObj->end();
}

void ObjectCamera::tail() { m_camObj->tail(); }

void ObjectCamera::update() {
  const FrameInfo &info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
  m_camObj->update(info);
  if (unknown70 == 0 && mm::mtl::Singleton<DebugManager>::getPtr()->isSyncFreeCam() && mm::mtl::Singleton<CamManager>::getPtr()->isFreeCam()) {
    updateSyncFreeCam();
  }
}

void ObjectCamera::updateSyncFreeCam() {
  CamFree *freeCam = mm::mtl::Singleton<CamManager>::getPtr()->getFreeCam();
  {
    PosAxis axis = unknowna0[0];
    mm::Vec3 pos = axis.calcOrigMatInv().unknown023(freeCam->getPos());
    axis.set(axis.getAxis(), pos);
    m_posAxis = axis;
    unknowna0[0] = axis;
    m_camObj->getHands()->insertAnmPos(0, axis);
  }
  u32 type = m_tarAxis.getAxis();
  if (type < TarAxis::AXIS_UNKNOWN_4) {
    TarAxis axis = unknown2d0[0];
    mm::Vec3 pos = axis.calcOrigMatInv().unknown023(freeCam->getTarget());
    axis.set(axis.getAxis(), pos);
    m_tarAxis = axis;
    unknown2d0[0] = axis;
    m_camObj->getHands()->insertAnmTar(0, axis);
  } else if (type < TarAxis::AXIS_UNKNOWN_6) {
    TarAxis axis = m_tarAxis;
    mm::Vec3 eye = unknowna0[0].calcPos();
    mm::Vec3 delta = freeCam->getTarget() - eye;
    mm::Vec3 local = unknown2d0[0].calcOrigMatInv().unknown026(delta);
    axis.getTar().y = -atan2f(local.x, -local.z);
    axis.getTar().x = atan2f(local.y, sqrtf(local.x * local.x + local.z * local.z));
    m_tarAxis = axis;
    unknown2d0[0] = axis;
    m_camObj->getHands()->insertAnmTar(0, axis);
  } else if (type < mm::mtl::Singleton<ObjectManager>::getPtr()->getCharaCount() + TarAxis::AXIS_UNKNOWN_6) {
    TarAxis axis = unknown2d0[0];
    mm::Vec3 pos = axis.calcOrigMatInv().unknown023(freeCam->getTarget());
    axis.set(axis.getAxis(), pos);
    m_tarAxis = axis;
    unknown2d0[0] = axis;
    m_camObj->getHands()->insertAnmTar(0, axis);
  }
  // Single-use locals: the game reads each value before the camera object (1.0.0: 0x71001146a4); written as arguments the loads swap (2 wrong targets, 5 rows).
  f32 fov = freeCam->getFov();
  m_camObj->getHands()->insertAnmFov(0, fov);
  f32 rotZ = freeCam->getRoll();
  m_camObj->getHands()->insertAnmRotZ(0, rotZ);
}

void ObjectCamera::playMotion(const char *name, const mm::Vec3 &offset) { m_camObj->activateMotion()->play(name, offset); }

void ObjectCamera::stopMotion() { m_camObj->activateMotion()->stop(); }

void ObjectCamera::setPosAxis(const PosAxis &axis, CV_TYPE cv) {
  m_posAxis = axis;
  unknowna0.clear();
  unknowna0.push_back(axis);
  m_camObj->activateHands()->setPos(axis, cv);
}

void ObjectCamera::movePosAxis(const PosAxis &axis, f32 frame, CV_TYPE cv) {
  unknowna0.push_back(axis);
  m_camObj->activateHands()->addAnmPos(frame, axis, cv);
}

mm::Vec3 ObjectCamera::getPos() const { return m_camObj->getPos(); }

void ObjectCamera::setTarAxis(const TarAxis &axis, CV_TYPE cv) {
  m_tarAxis = axis;
  unknown2d0.clear();
  unknown2d0.push_back(axis);
  m_camObj->activateHands()->setTar(axis, cv);
}

void ObjectCamera::moveTarAxis(const TarAxis &axis, f32 frame, CV_TYPE cv) {
  unknown2d0.push_back(axis);
  m_camObj->activateHands()->addAnmTar(frame, axis, cv);
}

mm::Vec3 ObjectCamera::getTar() const { return m_camObj->getTarget(); }

void ObjectCamera::setFov(f32 fov, CV_TYPE cv) { m_camObj->activateHands()->setFov(fov, cv); }

void ObjectCamera::moveFov(f32 fov, f32 frame, CV_TYPE cv) { m_camObj->activateHands()->addAnmFov(frame, fov, cv); }

f32 ObjectCamera::getFov() const { return m_camObj->getFov(); }

void ObjectCamera::setRotZ(f32 rotZ, CV_TYPE cv) { m_camObj->activateHands()->setRotZ(rotZ, cv); }

void ObjectCamera::moveRotZ(f32 rotZ, f32 frame, CV_TYPE cv) { m_camObj->activateHands()->addAnmRotZ(frame, rotZ, cv); }

f32 ObjectCamera::getRotZ() const { return m_camObj->getRoll(); }

void ObjectCamera::setCutName(const char *name) { m_cutName = name; }

void ObjectCamera::followPos(bool isFollow) { m_camObj->activateHands()->followPos(isFollow); }

bool ObjectCamera::isFollowPos() const { return m_camObj->activateHands()->isFollowPos(); }

void ObjectCamera::followTar(bool isFollow) { m_camObj->activateHands()->followTar(isFollow); }

void ObjectCamera::render(const mm::Col4 &color) { mm::mtl::Singleton<SeqManager>::getPtr(); }

void ObjectCamera::OnManiRender(IManiCallback::RenderParam &param) { mm::mtl::Singleton<SeqManager>::getPtr(); }

bool ObjectCamera::isFollowTar() const { return m_camObj->activateHands()->isFollowTar(); }

bool ObjectCamera::OnBouRectSelect(const IBouCallback::SelectParam &param) { return false; }

void ObjectCamera::OnBouRender(const IBouCallback::RenderParam &param) {
  if (mm::mtl::Singleton<SeqManager>::getPtr()->unknown001().unknown54 < 3 && unknown70 == 0) {
    int x = ml::DevGraph::getRootWidth() - 415;
    const mm::Vec3 &pos = m_camObj->getPos();
    const mm::Vec3 &target = m_camObj->getTarget();
    mm::Vec3 rot = m_camObj->getRot();
    ObjectUtil::drawCameraInfo(x, 120, pos, target, rot, m_camObj->getFov(), m_camObj->isFocal());
  }
}

mm::Vec3 ObjectCamera::calcRot() const {
  mm::Vec3 tar = getTar();
  mm::Vec3 pos = getPos();
  f32 dx = tar.x - pos.x;
  f32 dy = tar.y - pos.y;
  f32 dz = tar.z - pos.z;
  mm::Vec3 rot;
  rot.y = -atan2f(dx, -dz);
  rot.x = atan2f(dy, sqrtf(dx * dx + dz * dz));
  rot.z = m_camObj->getRoll();
  return rot;
}

// Inferred helper: translation matrix of a key position; original name unknown. Evidence: inlined in ObjectCamera::OnManiStartPos and OnManiStartTar (1.0.0: 0x710011515c, 0x7100115a7c).
static mm::Mat44 unknown037(const mm::Vec3 &pos) {
  mm::Mat44 mat;
  mat.unknown007(pos);
  return mat;
}

bool ObjectCamera::OnManiStartPos(IManiCallback::StartParam &param) {
  if (mm::mtl::Singleton<SeqManager>::getPtr()->unknown001().unknown54 >= 3) {
    return false;
  }
  {
    mm::Vec3 screen;
    mm::Vec3 position = m_camObj->getPos();
    if (!ml::ScnCamUtil::getScreenPos(screen, Manager::sys()->getScn()->getCam(-1), position)) {
      return false;
    }
  }
  if (unknowna0.size() <= unknown4e0) {
    unknown4e0 = unknowna0.size() - 1;
  }
  mm::Mat44 original = unknowna0[unknown4e0].calcOrigMat();
  mm::Mat44 inverse;
  inverse.unknown014(original);
  mm::Mat44 current = unknown037(unknowna0[unknown4e0].getPos());
  mm::Mat44 relative = current * inverse;
  param.unknown00 = original;
  param.unknown40 = relative;
  return true;
}

// 0x71001158c4, 108 instructions.
void ObjectCamera::OnManiSetPos(IManiCallback::SetParam &param) {
  if (mm::mtl::Singleton<SeqManager>::getPtr()->unknown001().unknown54 < 3) {
    mm::Vec3 pos = param.matrix.unknown004();
    PosAxis axis = unknowna0[unknown4e0];
    mm::Mat44 inverse = axis.calcOrigMatInv();
    mm::Vec3 point = inverse.unknown023(pos);
    axis.set(axis.getAxis(), point.x, point.y, point.z);
    if (unknown4e0 == 0) {
      m_posAxis = axis;
    }
    unknowna0[unknown4e0] = axis;
    m_camObj->getHands()->insertAnmPos(unknown4e0, axis);
  }
}

bool ObjectCamera::OnManiStartTar(IManiCallback::StartParam &param) {
  if (mm::mtl::Singleton<SeqManager>::getPtr()->unknown001().unknown54 >= 3) {
    return false;
  }
  {
    mm::Vec3 screen;
    mm::Vec3 target = m_camObj->getTarget();
    if (!ml::ScnCamUtil::getScreenPos(screen, Manager::sys()->getScn()->getCam(-1), target)) {
      return false;
    }
  }
  if (unknowna0.size() <= unknown4e0) {
    unknown4e0 = static_cast<u32>(unknowna0.size()) - 1;
  }
  if (unknown2d0.size() <= unknown4e4) {
    unknown4e4 = static_cast<u32>(unknown2d0.size()) - 1;
  }
  mm::Mat44 original = unknown2d0[unknown4e4].calcOrigMat();
  mm::Mat44 inverse;
  inverse.unknown014(original);
  mm::Mat44 current = unknown037(unknown2d0[unknown4e4].calcTar(unknowna0[unknown4e0].calcPos()));
  mm::Mat44 relative = current * inverse;
  param.unknown00 = original;
  param.unknown40 = relative;
  return true;
}

// Inline under its own name so that, as in the game, no out-of-line copy exists: the three branches of OnManiSetTar (0x7100116508) end with this block. Written out in each branch it is 374
// instructions as well; one tail after the branch chain gives 346 (the game keeps three tails, two of them tail merged by BranchFolding at 0x7100116a48 and 0x7100116aa4).
inline void ObjectCamera::unknown001(const TarAxis &axis) {
  if (unknown4e4 == 0) {
    m_tarAxis = axis;
  }
  unknown2d0[unknown4e4] = axis;
  m_camObj->getHands()->insertAnmTar(unknown4e4, axis);
}

// 0x7100116508, 374 instructions; the shape of ObjectChara::OnManiSetTar (object_chara.cpp) with the axes read from the keys. Measured forms:
// - The inverse of the two matrix branches goes through the temporary of calcOrigMatInv: the game keeps one frame slot per branch (sp+0, sp+0x90) where a named local matrix shares a
//   slot and the two branches are merged (316 instructions, frame 0xe0 against 0x160).
// - `eye` is a local of the angle branch: the temporary of calcPos is the game's own 16 byte slot (sp+0x80); written as `pos - ....calcPos()` it shares the slot of the matrix (frame 0x150).
void ObjectCamera::OnManiSetTar(IManiCallback::SetParam &param) {
  if (mm::mtl::Singleton<SeqManager>::getPtr()->unknown001().unknown54 < 3) {
    TarAxis axis;
    u32 type = m_tarAxis.getAxis();
    if (type < TarAxis::AXIS_UNKNOWN_4) {
      mm::Vec3 pos = param.matrix.unknown004();
      axis = unknown2d0[unknown4e4];
      pos = axis.calcOrigMatInv().unknown023(pos);
      axis.set(axis.getAxis(), pos);
      unknown001(axis);
    } else if (type < TarAxis::AXIS_UNKNOWN_6) {
      mm::Vec3 pos = param.matrix.unknown004();
      axis = m_tarAxis;
      mm::Vec3 eye = unknowna0[unknown4e0].calcPos();
      pos = pos - eye;
      mm::Mat44 mat = unknown2d0[unknown4e4].calcOrigMatInv();
      mm::Vec3 local = mm::unknown019(mat, pos);
      axis.getTar().y = -atan2f(local.x, -local.z);
      axis.getTar().x = atan2f(local.y, local.unknown008());
      unknown001(axis);
    } else if (type < mm::mtl::Singleton<ObjectManager>::getPtr()->getCharaCount() + TarAxis::AXIS_UNKNOWN_6) {
      mm::Vec3 pos = param.matrix.unknown004();
      axis = unknown2d0[unknown4e4];
      pos = axis.calcOrigMatInv().unknown023(pos);
      axis.set(axis.getAxis(), pos);
      unknown001(axis);
    }
  }
}

} // namespace event
