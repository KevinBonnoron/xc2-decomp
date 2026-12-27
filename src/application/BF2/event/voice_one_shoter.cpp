#include "event/voice_one_shoter.h"

#include "event/skip_manager.h"
#include "framework/sound/sound_manager.h"
#include "mm_mtl/singleton.h"

namespace fw {
enum SoundCategory : int;
} // namespace fw

namespace event {

const f32 VoiceOneShoter::TO_SEC = 1.0f / 30.0f;

VoiceOneShoter::VoiceOneShoter() : unknown08(0) {}

void VoiceOneShoter::clear() { stop(10.0f); }

void VoiceOneShoter::stop(f32 frame) {
  for (u32 i = 0; i < unknown10.size(); i++) {
    fw::SoundManager::get()->pause(unknown10[i], false, 0.0f);
    fw::SoundManager::get()->stopVoice(unknown10[i], frame * TO_SEC);
  }
  unknown10.clear();
  unknown08 = 0;
}

void VoiceOneShoter::pause(bool isPause) {
  if (isPause == ((unknown08 & FLAG_UNKNOWN_0) != 0)) {
    return;
  }
  for (u32 i = 0; i < unknown10.size(); i++) {
    fw::SoundManager::get()->pause(unknown10[i], isPause, 0.0f);
  }
  if (isPause) {
    unknown08 |= FLAG_UNKNOWN_0;
  } else {
    unknown08 &= ~FLAG_UNKNOWN_0;
  }
}

bool VoiceOneShoter::play(const char *path, f32 volume) {
  if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
    bool isPause = (unknown08 & FLAG_UNKNOWN_0) != 0;
    u32 handle = fw::SoundManager::get()->playVoice(path, volume, false, static_cast<fw::SoundCategory>(11));
    fw::SoundManager::get()->pause(handle, false, 0.0f);
    if (handle == 0) {
      return false;
    }
    // The game computes the address of the first handle once, before the loop (add x21,x19,#16 at 0x71000fc2d8+), and takes the erase source from it;
    // with unknown10[0] and unknown10.begin() in the loop the two address adds come out in another order (123 instructions, 2 rows differ).
    u32 *oldest = unknown10.begin();
    while (unknown10.size() >= HANDLE_UNKNOWN_4) {
      fw::SoundManager::get()->stopVoice(*oldest, 10.0f * TO_SEC);
      unknown10.erase(oldest);
    }
    if (isPause) {
      fw::SoundManager::get()->pause(handle, true, 0.0f);
    }
    unknown10.push_back(handle);
  }
  return true;
}

void VoiceOneShoter::update() {
  if (unknown10.size() != 0) {
    while (unknown10.size() != 0) {
      if (fw::SoundManager::get()->isPlaying(unknown10[0])) {
        break;
      }
      unknown10.erase(unknown10.begin());
    }
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
      clear();
    }
  }
}

} // namespace event
