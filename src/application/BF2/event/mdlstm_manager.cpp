#include "event/mdlstm_manager.h"

#include "event/frame_manager.h"
#include "event/mdlstm_data.h"
#include "event/skip_manager.h"
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"

namespace event {

bool MdlstmManager::isReuseEnable() const { return (unknown14 & REUSE_FLAG_UNKNOWN_0) != 0; }

bool MdlstmManager::isLoadingPrio(f32 priority) const {
  for (MdlstmObj *const *it = unknown3c020.begin(); it != unknown3c020.end(); ++it) {
    if ((*it)->isLoading(priority))
      return true;
  }
  return false;
}

bool MdlstmManager::searchByHandle(gf::GF_OBJ_HANDLE *handle) const {
  for (MdlstmObj *const *it = unknown3c020.begin(); it != unknown3c020.end(); ++it) {
    if ((*it)->checkByHandle(handle))
      return true;
  }
  return false;
}

MdlstmManager::MdlstmManager() : unknown10(), unknown14(0), unknown3c018(0) {}

void MdlstmManager::clear() {
  mm::mtl::Singleton<MdlstmData>::getPtr()->clear();
  for (u32 i = 0; i < unknown3c020.size(); i++) {
    unknown3c020[i]->dispose();
  }
  for (u32 i = 0; i < unknown3c020.size(); i++) {
    unknown3c020[i]->finishFree();
  }
  unknown3c020.clear();
  unknown3c018 = 0;
  _3e028 = 0;
  _3e02c = 0;
  m_reuseFlag = 0;
  unknown10.clear();
  unknown14 = 0;
}

void MdlstmManager::dispose(ModelObj *model) {
  if (model == nullptr) {
    return;
  }
  for (u32 i = 0; i < _3e028; i++) {
    if (unknown3c020[i]->isDisposeable(model)) {
      unknown3c020[i]->dispose();
      return;
    }
  }
}

f32 MdlstmManager::getNextCutFrame(f32 frame) {
  f32 next = frame;
  if (unknown3c018 != 0) {
    next = m_mdlstmObj[unknown3c018 - 1].unknown10;
    for (u32 i = 0; i < unknown3c018; i++) {
      if (frame < unknown3c020[i]->unknown10) {
        if (unknown3c020[i]->unknown10 < next) {
          next = unknown3c020[i]->unknown10;
        }
      }
    }
  }
  return next;
}

void MdlstmManager::create(mtl::ALLOC_HANDLE handle) {
  unknown10.unknown002(1 << FLAG_UNKNOWN_2);
  unknown3c018 = 0;
  _3e028 = 0;
  _3e02c = 0;
  m_reuseFlag = 0;
  mm::mtl::Singleton<MdlstmData>::getPtr()->clear();
  unknown10.set(FLAG_UNKNOWN_0);
}

void MdlstmManager::update() {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  if (!unknown10.test(FLAG_UNKNOWN_0)) {
    return;
  }
  // The flag is stored only when it differs, as AreaeffManager::updateDisable does (0x71000a7274: tst #2; cset eq; ubfx; cmp; b.eq).
  bool isOff = !unknown10.test(FLAG_UNKNOWN_1);
  if (unknown10.test(FLAG_UNKNOWN_2) != isOff) {
    unknown10.set(FLAG_UNKNOWN_2, isOff);
  }
  if (!unknown10.test(FLAG_UNKNOWN_2)) {
    if (!unknown10.test(FLAG_UNKNOWN_3)) {
      if (_3e028 < unknown3c020.size()) {
        f32 frame = unknown3c020[_3e028]->unknown10;
        do {
          unknown3c020[_3e028]->unknown0c = MdlstmObj::STATE_UNKNOWN_2;
          _3e028++;
        } while (_3e028 < unknown3c020.size() && !(frame < unknown3c020[_3e028]->unknown10));
        unknown10.set(FLAG_UNKNOWN_3);
      }
    } else {
      for (; _3e02c < _3e028; _3e02c++) {
        if (unknown3c020[_3e02c]->unknown0c <= MdlstmObj::STATE_UNKNOWN_3) {
          break;
        }
      }
      if (_3e02c == _3e028) {
        unknown10.set(FLAG_UNKNOWN_3, false);
      }
    }
  }
  f32 frame = mm::mtl::Singleton<FrameManager>::getPtr()->getFrame();
  f32 skipFrame = frame + 99999.0f;
  f32 nextFrame = getNextCutFrame(frame);
  // Both arguments are selects `a > b ? a : b` with a pair of fcmp ogt in the game (0x71000a743c); mm::max gives one fcmp olt shared by both.
  f32 minFrame = skipFrame > nextFrame ? skipFrame : nextFrame;
  f32 maxFrame = nextFrame > skipFrame ? nextFrame : skipFrame;
  for (u32 i = 0; i < _3e028; i++) {
    unknown3c020[i]->exec(minFrame, maxFrame);
  }
}

void MdlstmManager::render() {}

void MdlstmManager::addReplaceInfo(const MdlstmData::Info &info) { mm::mtl::Singleton<MdlstmData>::getPtr()->addReplaceInfo(info); }

void MdlstmManager::start() {
  if (unknown10.test(FLAG_UNKNOWN_0)) {
    unknown10.set(FLAG_UNKNOWN_1);
  }
}

void MdlstmManager::setReuseEnable(bool isReuseEnable) {
  if (isReuseEnable) {
    unknown14 |= REUSE_FLAG_UNKNOWN_0;
  } else {
    unknown14 &= ~REUSE_FLAG_UNKNOWN_0;
  }
}

void MdlstmManager::setReuseFlag(int reuseFlag) { m_reuseFlag = reuseFlag; }

void MdlstmManager::load(f32 frame, const char *path, u32 value, bool isActive) {
  if (unknown10.test(FLAG_UNKNOWN_0)) {
    MdlstmObj *obj = &m_mdlstmObj[unknown3c018++];
    obj->init(frame, path, value, isActive, m_reuseFlag);
    unknown001(obj);
  }
}

void MdlstmManager::load(f32 frame, MODEL_TYPE type, u32 id, u32 value, bool isActive) {
  if (unknown10.test(FLAG_UNKNOWN_0)) {
    MdlstmObj *obj = &m_mdlstmObj[unknown3c018++];
    obj->init(frame, type, id, value, isActive, m_reuseFlag);
    unknown001(obj);
  }
}

ModelObj *MdlstmManager::build(const char *path, u32 value) {
  for (u32 i = 0; i < _3e028; i++) {
    if (unknown3c020[i]->isBuildable(path, value)) {
      return unknown3c020[i]->build();
    }
  }
  return nullptr;
}

ModelObj *MdlstmManager::build(MODEL_TYPE type, u32 id, u32 value) {
  for (u32 i = 0; i < _3e028; i++) {
    if (unknown3c020[i]->isBuildable(type, id, value)) {
      return unknown3c020[i]->build();
    }
  }
  return nullptr;
}

void MdlstmManager::OnEventProc(MSG_TYPE type) {
  switch (type) {
  case MSG_TYPE_UNKNOWN_14:
    update();
    break;
  case MSG_TYPE_UNKNOWN_12:
    clear();
    break;
  default:
    break;
  }
}

} // namespace event
