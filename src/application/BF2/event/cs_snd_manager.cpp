#include "event/cs_snd_manager.h"

#include "event/debug_manager.h"
#include "event/extend.h"
#include "event/frame_manager.h"
#include "event/status_manager.h"
#include "framework/debug/debug_draw.h"
#include "framework/lang_util.h"
#include "framework/sound/sound_manager.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_rect.h"

namespace fw {
enum SoundCategory : int;
} // namespace fw

namespace event {

const s32 CsSndManager::unknown001[7] = {15, 20, 23, 25, 23, 20, 15};

CsSndManager::CsSndManager() : unknown10(0), unknown14(0), unknown18(0), unknown1c(0), unknown238(0), m_syncFrameOffset(0.0f) {}

void CsSndManager::makePath(mm::mtl::FixStr<256> &path, const char *name) {
  path.format("/stream/cs/%s/%s", fw::LangUtil::getVoiceFolder().c_str(), name);
  if (__builtin_strcmp(name, "bf09170100") == 0 || __builtin_strcmp(name, "bf09370100") == 0 || __builtin_strcmp(name, "bf10430100") == 0 || __builtin_strcmp(name, "bf10440100") == 0 ||
      __builtin_strcmp(name, "bf10460100") == 0) {
    if (mm::mtl::Singleton<StatusManager>::getPtr()->getHomuriFlag() == 0) {
      path += "_h";
      mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("call HOMURA cssnd");
    } else {
      path += "_s";
      mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("call HIKARI cssnd");
    }
  }
}

void CsSndManager::clear() {
  stop();
  unknown10 = 0;
}

void CsSndManager::stop() {
  if ((unknown10 & FLAG_UNKNOWN_0) != 0) {
    stopPreload();
  }
  if ((unknown10 & FLAG_UNKNOWN_1) != 0) {
    stopPlay();
  }
}

void CsSndManager::update() {
  if ((unknown10 & FLAG_UNKNOWN_1) == 0) {
    return;
  }
  if (!fw::SoundManager::get()->isPlaying(unknown1c)) {
    unknown1c = 0;
    unknown10 &= ~(FLAG_UNKNOWN_1 | FLAG_UNKNOWN_3);
  }
  if ((unknown10 & FLAG_UNKNOWN_2) != 0 || !fw::SoundManager::get()->isPlaying(unknown1c)) {
    return;
  }
  f32 time = 0.0f;
  if (!fw::SoundManager::get()->getPlayTime(unknown1c, time)) {
    return;
  }
  if (unknown228 != time) {
    unknown22c = 0;
    unknown228 = time;
    return;
  }
  int count = unknown22c++;
  if (count == 18) {
    fw::SoundManager::get()->pause(unknown1c, true, 0.0f);
  } else if (count == 19) {
    unknown22c = 0;
    unknown230++;
    fw::SoundManager::get()->pause(unknown1c, false, 0.0f);
  }
}

void CsSndManager::render() {
  if (!(unknown14 & DISP_FLAG_UNKNOWN_0) || !(unknown10 & FLAG_UNKNOWN_1)) {
    return;
  }
  fw::debug::drawCompareZ(false);
  fw::debug::drawSquare2D(mm::Rect<s32>(20, 490, 350, 60), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
  fw::debug::drawLineSquare2D(mm::Rect<s32>(20, 490, 350, 60), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
  fw::debug::drawFont(25, 495, mm::Col4::white, "CS");
  if (unknown10 & FLAG_UNKNOWN_2) {
    ml::mtInit(0);
  }
  for (s32 i = 0; i < 7; i++) {
    fw::debug::drawSquare2D(mm::Rect<s32>(30 + i * 5, 540, 5, -unknown001[i] - ml::mtRand(5)), mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
  }
  fw::debug::drawFont(70, 510, "  %s", mm::mtl::Singleton<Extend>::getPtr()->filename(unknown124.c_str()));
  fw::debug::drawFont(70, 530, "   %d / %d", static_cast<int>(getPlayFrame()), static_cast<int>(getTotalFrame()));
  fw::debug::drawSquare2D(mm::Rect<s32>(210, 530, 8, -30), mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
  fw::debug::drawFont(225, 510, "vol");
  fw::debug::drawFont(200, 530, "%.2f", 1.0);
  if (unknown10 & FLAG_UNKNOWN_2) {
    fw::debug::drawFont(270, 525, "PAUSE");
  }
}

f32 CsSndManager::getPlayFrame() const {
  if (isPlay()) {
    f32 time;
    if (fw::SoundManager::get()->getPlayTime(unknown1c, time)) {
      return time * 30.0f;
    }
  }
  return 0.0f;
}

f32 CsSndManager::getTotalFrame() const {
  if (isPlay()) {
    f32 time;
    if (fw::SoundManager::get()->getTotalTime(unknown1c, time)) {
      return time * 30.0f;
    }
  }
  return 0.0f;
}

void CsSndManager::preloadAuto(const char *name) {
  mm::mtl::FixStr<256> path;
  makePath(path, name);
  preload(path.c_str());
}

void CsSndManager::preload(const char *path) {}

bool CsSndManager::isLoading() const {
  if ((unknown10 & FLAG_UNKNOWN_0) != 0 && fw::SoundManager::get()->isPreparing(unknown18)) {
    return true;
  }
  return false;
}

void CsSndManager::playAuto(const char *name) {
  mm::mtl::FixStr<256> path;
  makePath(path, name);
  play(path.c_str());
}

void CsSndManager::play(const char *path) {
  if ((unknown10 & FLAG_UNKNOWN_0) == 0 && __builtin_strcmp(unknown20.c_str(), path) != 0) {
    if ((unknown10 & FLAG_UNKNOWN_1) != 0) {
      stopPlay();
    }
    const char *file = mm::mtl::Singleton<Extend>::getPtr()->wav(path);
    u32 handle = fw::SoundManager::get()->playBgm(file, 1.0f, false, -1, static_cast<fw::SoundCategory>(9));
    fw::SoundManager::get()->pause(handle, false, 0.0f);
    unknown1c = handle;
    m_syncFrameOffset = 0.0f;
    m_startedTotalFrame = mm::mtl::Singleton<FrameManager>::getPtr()->getTotalFrame();
    if (unknown1c == 0) {
      return;
    }
  } else {
    unknown1c = unknown18;
    fw::SoundManager::get()->startBgm(unknown18);
    unknown18 = 0;
    unknown20 = "";
    unknown10 &= ~FLAG_UNKNOWN_0;
  }
  unknown124 = path;
  unknown228 = -1.0f;
  unknown22c = 0;
  unknown230 = 0;
  unknown10 |= FLAG_UNKNOWN_1;
}

u32 CsSndManager::playBgm(const char *path, f32 volume, bool isPause) {
  u32 handle = fw::SoundManager::get()->playBgm(path, volume, isPause, -1, static_cast<fw::SoundCategory>(9));
  if (!isPause) {
    fw::SoundManager::get()->pause(handle, false, 0.0f);
  }
  return handle;
}

bool CsSndManager::isPlay() const { return (unknown10 & FLAG_UNKNOWN_1) != 0; }

void CsSndManager::pause(bool isPause) {
  if ((unknown10 & FLAG_UNKNOWN_1) == 0 || ((unknown10 & FLAG_UNKNOWN_2) != 0) == isPause) {
    return;
  }
  if (isPause) {
    unknown10 |= FLAG_UNKNOWN_2;
  } else {
    unknown10 &= ~FLAG_UNKNOWN_2;
  }
  f32 playTime = 0.0f;
  f32 totalTime = 0.0f;
  bool isPlaying = fw::SoundManager::get()->getPlayTime(unknown1c, playTime);
  bool hasTotal = fw::SoundManager::get()->getTotalTime(unknown1c, totalTime);
  if (isPlaying && hasTotal && totalTime > 0.0f && playTime > 0.0f && totalTime - 0.5f <= playTime) {
    fw::SoundManager::get()->pause(unknown1c, false, 0.0f);
    fw::SoundManager::get()->stopVoice(unknown1c, 0.0f);
  } else {
    fw::SoundManager::get()->pause(unknown1c, isPause, 0.0f);
  }
}

void CsSndManager::setDisp(bool isDisp) {
  if (isDisp) {
    unknown14 |= DISP_FLAG_UNKNOWN_0;
  } else {
    unknown14 &= ~DISP_FLAG_UNKNOWN_0;
  }
}

bool CsSndManager::isDisp() const { return (unknown14 & DISP_FLAG_UNKNOWN_0) != 0; }

f32 CsSndManager::getSyncFrame() const {
  f32 frame = 0.0f;
  f32 time;
  if (isPlay() && fw::SoundManager::get()->getPlayTime(unknown1c, time)) {
    frame = time * 30.0f - m_syncFrameOffset;
    frame = frame > 0.0f ? frame : 0.0f;
  }
  return frame;
}

void CsSndManager::setSyncFrame(f32 frame) {
  if (!isPlay()) {
    return;
  }
  frame += m_syncFrameOffset;
  fw::SoundManager::get()->setPlayTime(unknown1c, frame / 30.0f);
}

f32 CsSndManager::getStartedTotalFrame() const { return m_startedTotalFrame; }

void CsSndManager::setSyncFrameOffset(f32 offset) { m_syncFrameOffset = offset; }

void CsSndManager::OnEventProc(MSG_TYPE type) {
  switch (type) {
  case MSG_TYPE_UNKNOWN_4:
    clear();
    break;
  case MSG_TYPE_UNKNOWN_12:
    clear();
    break;
  case MSG_TYPE_UNKNOWN_14:
    update();
    break;
  case MSG_TYPE_UNKNOWN_16:
    render();
    break;
  default:
    break;
  }
}

} // namespace event
