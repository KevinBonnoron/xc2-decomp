#include "event/fade_manager.h"

#include "event/fade_updater.h"
#include "event/frame_manager.h"
#include "event/skip_manager.h"
#include "event/ui_manager.h"
#include "mm_mtl/singleton.h"

namespace event {

FadeManager::FadeManager() : unknown10(0) {}

void FadeManager::update() {
  const FrameInfo &info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
  m_fadePlanner.update(info.unknown04);
  mm::mtl::Singleton<FadeCtrl>::getPtr()->update();
}

void FadeManager::playEventSkip(bool isFadeOut, int frame) {
  if (unknown10 & FLAG_UNKNOWN_0) {
    return;
  }
  int fadeFrame = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() ? 0 : frame;
  if (isFadeOut) {
    mm::mtl::Singleton<FadeCtrl>::getPtr()->fadeoutEventSkip(fadeFrame);
  } else {
    mm::mtl::Singleton<FadeCtrl>::getPtr()->fadeinEventSkip(fadeFrame);
  }
  mm::mtl::Singleton<UIManager>::getPtr()->setPadDisable(isFadeOut);
}

void FadeManager::play(bool isFadeOut, u32 frame, FadeCtrl::PRIO prio, const mm::Col4 *color) {
  if (unknown10 & FLAG_UNKNOWN_0) {
    return;
  }
  int fadeFrame = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() ? 0 : frame;
  if (isFadeOut) {
    // A single nullable fadeout call merges the two FadeCtrl guards at 0x71000e03a0 and 0x71000e044c.
    if (color != nullptr) {
      mm::mtl::Singleton<FadeCtrl>::getPtr()->unknown001(prio).unknown002(true, fadeFrame, *color);
    } else {
      mm::mtl::Singleton<FadeCtrl>::getPtr()->unknown001(prio).unknown001(true, fadeFrame);
    }
  } else {
    mm::mtl::Singleton<FadeCtrl>::getPtr()->fadein(fadeFrame);
  }
}

void FadeManager::clear() {
  m_fadePlanner.clear();
  mm::mtl::Singleton<FadeCtrl>::getPtr()->clear();
}

bool FadeManager::isFading() const { return mm::mtl::Singleton<FadeCtrl>::getPtr()->isFading(); }

void FadeManager::plan(FadePlanner::TYPE type, bool isEnable, u32 frame, u32 wait, FadeCtrl::PRIO prio, const mm::Col4 &color) {
  if (!(unknown10 & FLAG_UNKNOWN_0)) {
    m_fadePlanner.plan(type, isEnable, frame, wait, prio, color);
  }
}

void FadeManager::request(FadePlanner::TYPE type) {
  if (!(unknown10 & FLAG_UNKNOWN_0)) {
    m_fadePlanner.request(type);
  }
}

bool FadeManager::isSkipFading() const { return mm::mtl::Singleton<FadeCtrl>::getPtr()->isFading(FadeCtrl::PRIO_UNKNOWN_2); }

void FadeManager::setDisableFade(bool isDisable) {
  if (isDisable) {
    unknown10 |= FLAG_UNKNOWN_0;
  } else {
    unknown10 &= ~FLAG_UNKNOWN_0;
  }
}

bool FadeManager::isDisableFade() const { return (unknown10 & FLAG_UNKNOWN_0) != 0; }

void FadeManager::OnEventProc(MSG_TYPE type) {
  switch (type) {
  case MSG_TYPE_UNKNOWN_1:
    clear();
    break;
  case MSG_TYPE_UNKNOWN_15:
    update();
    break;
  default:
    break;
  }
}

} // namespace event
