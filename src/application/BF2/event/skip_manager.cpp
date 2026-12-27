#include "event/skip_manager.h"

#include "event/cs_snd_manager.h"
#include "event/frame_manager.h"
#include "event/movie_manager.h"
#include "event/volume_manager.h"
#include "mm_mtl/singleton.h"

namespace event {

// P1: the return type is the integer the callers use. The game's body is 3 instructions for either type, so the evidence is the four callers: CharaPlayActionAuto::play and idle
// (0x71000d0040, 0x71000d02d4, `and w21, w8, #0x1` kept and tested with cbnz) and CharaPlayFacial::play (fcsel eq at 0x71000d4940) and idle (cbnz at 0x71000d4b28, 0x71000d4b54,
// 0x71000d4b80) test the result with == 0, which clang keeps
// as `icmp eq` with the non-skip arm first only for an integer result. With a bool return (measured 2026-12-04) the same instruction counts come out (172, 165, 81 and 268) with the
// arms laid out the other way, first differences at 0x71000d0380, 0x71000d00e4, 0x71000d4b28 and 0x71000d4940; writing CharaPlayActionAuto::play with the skip arm as the `if`
// still differs (the tbnz at 0x71000d00e4, and "stat1" comes before "cmd0"). FadePlanner::play keeps the `ne` select of the bool form: the select is written as a ternary.
u32 SkipManager::isSkip() const { return unknown10 & FLAG_UNKNOWN_0; }

void SkipManager::skip(bool isSkip, f32 frame) {
  if (isSkip) {
    if (this->isSkip() && unknown18 == frame) {
      return;
    }
    mm::mtl::Singleton<MovieManager>::getPtr()->stop();
    unknown18 = frame;
    unknown10 |= FLAG_UNKNOWN_0;
  } else if (this->isSkip()) {
    unknown10 &= ~FLAG_UNKNOWN_0;
  }
}

void SkipManager::setSkipVolume(bool isSkipVolume) {
  if (isSkipVolume) {
    if (this->isSkipVolume()) {
      return;
    }
    mm::mtl::Singleton<VolumeManager>::get().startSkipVolume();
    unknown10 |= FLAG_UNKNOWN_1;
  } else if (this->isSkipVolume()) {
    mm::mtl::Singleton<VolumeManager>::get().endSkipVolume();
    mm::mtl::Singleton<CsSndManager>::getPtr()->setSyncFrame(mm::mtl::Singleton<FrameManager>::getPtr()->getFrame());
    unknown10 &= ~FLAG_UNKNOWN_1;
  }
}

f32 SkipManager::getEndFrame() const {
  if (!isSkip()) {
    return 0.0f;
  }
  return unknown18 >= 0.0f ? unknown18 : unknown002;
}

SkipManager::SkipManager() : unknown10(0), unknown14(0), unknown18(-1.0f) {}

SkipManager::~SkipManager() {}

void SkipManager::clear() {
  unknown10 = 0;
  unknown18 = -1.0f;
}

void SkipManager::update() {
  if (isSkip() && unknown18 >= 0.0f && unknown18 <= mm::mtl::Singleton<FrameManager>::getPtr()->getFrame()) {
    skip(false, 0.0f);
  }
}

void SkipManager::render() {}

void SkipManager::tail() {
  if (isSkip() && unknown18 >= 0.0f && unknown18 <= mm::mtl::Singleton<FrameManager>::getPtr()->getFrame()) {
    unknown10 &= ~FLAG_UNKNOWN_0;
  }
}

bool SkipManager::isSkipVolume() const { return (unknown10 & FLAG_UNKNOWN_1) != 0; }

void SkipManager::setSkipFastEnable(bool isEnable) {
  if (isEnable) {
    unknown10 |= FLAG_UNKNOWN_2;
  } else {
    unknown10 &= ~FLAG_UNKNOWN_2;
  }
}

void SkipManager::OnEventProc(MSG_TYPE type) {
  switch (type) {
  case MSG_TYPE_UNKNOWN_1:
    clear();
    break;
  case MSG_TYPE_UNKNOWN_2:
    skip(false, 0.0f);
    if (isSkipVolume()) {
      setSkipVolume(false);
    }
    clear();
    break;
  case MSG_TYPE_UNKNOWN_14:
    update();
    break;
  case MSG_TYPE_UNKNOWN_18:
    tail();
    break;
  case MSG_TYPE_UNKNOWN_12:
    if (unknown10 & FLAG_UNKNOWN_2) {
      setSkipFastEnable(false);
    }
    break;
  }
}

} // namespace event
