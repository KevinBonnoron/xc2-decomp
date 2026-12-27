#include "event/cam_eva_player_eff.h"

#include "event/env_manager.h"
#include "event/memory_manager.h"
#include "event/skip_manager.h"
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"
#include "rcha/rcha_cam_eff.h"

namespace event {

CamEvaPlayerEff::CamEvaPlayerEff() : m_rchaCamEff(nullptr) {}

CamEvaPlayerEff::~CamEvaPlayerEff() { stop(); }

void CamEvaPlayerEff::stop() {
  if (m_rchaCamEff != nullptr) {
    m_rchaCamEff->clear();
    if (m_rchaCamEff != nullptr) {
      delete m_rchaCamEff;
      m_rchaCamEff = nullptr;
    }
  }
}

void CamEvaPlayerEff::play(void *data) {
  stop();
  m_rchaCamEff = new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) RchaCamEff;
  m_rchaCamEff->setup(mtl::ALLOC_HANDLE(), data);
  unknown10 = 0.0f;
}

void CamEvaPlayerEff::update(f32 deltaFrame) {
  if (m_rchaCamEff == nullptr) {
    return;
  }
  f32 speed = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() ? 1.0f : deltaFrame;
  do {
    f32 frame = this->unknown10;
    f32 lastFrame = m_rchaCamEff->getFrameCount() - 1.0f;
    frame = frame < lastFrame ? frame : lastFrame;
    f32 rest = 0.0f;
    if (speed >= 1.0f) {
      rest = speed - 1.0f;
    }
    if (speed > 1.0f) {
      speed = 1.0f;
    }
    {
      int type = 0;
      m_rchaCamEff->getColFilter(type, frame);
      int nearFilter = m_rchaCamEff->getNearColFilter(frame);
      int farFilter = m_rchaCamEff->getFarColFilter(frame);
      f32 filterFrame = m_rchaCamEff->getFrColFilter(frame);
      if (type == EnvManager::COLORFILTER_TYPE_UNKNOWN_1) {
        mm::mtl::Singleton<EnvManager>::getPtr()->setColorFilter(EnvManager::COLORFILTER_TYPE_UNKNOWN_1, nearFilter, farFilter, filterFrame);
      } else if (type == EnvManager::COLORFILTER_TYPE_UNKNOWN_2) {
        mm::mtl::Singleton<EnvManager>::getPtr()->setColorFilter(EnvManager::COLORFILTER_TYPE_UNKNOWN_2, nearFilter, farFilter, filterFrame);
      }
    }
    this->unknown10 += speed;
    if (m_rchaCamEff->getFrameCount() - 1.0f < this->unknown10) {
      this->unknown10 = m_rchaCamEff->getFrameCount() - 1.0f;
    }
    speed = rest;
  } while (speed > 0.0f);
  if (m_rchaCamEff != nullptr && m_rchaCamEff->getFrameCount() <= unknown10) {
    stop();
  }
}

} // namespace event
