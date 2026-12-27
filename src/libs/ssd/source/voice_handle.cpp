#include <math.h>
#include <new>
#include <stddef.h>

#include "nn/audio.h"
#include "nn/diag.h"
#include "ssd/ssd_allocator.h"
#include "ssd/ssd_behavior.h"
#include "ssd/ssd_behavior_impl.h" // IWYU pragma: keep
#include "ssd/ssd_buffer.h"
#include "ssd/ssd_delegate.h"
#include "ssd/ssd_random.h"
#include "ssd/ssd_result.h"
#include "ssd/ssd_sound.h"
#include "ssd/ssd_sound_core.h"
#include "ssd/ssd_sound_listener.h"
#include "ssd/ssd_sound_param.h"
#include "ssd/ssd_stream_controller.h"
#include "ssd/ssd_voice_handle.h"
#include "ssd/ssd_wave_info.h"
#include "ssd/ssd_wave_source.h"
#include "types.h"

namespace ssd {

// NN_LOG embeds __FILE__ and __LINE__: the game's string at 0x7100f60000 is ".../voice_handle_api.cpp", read by the adrp at 0x71009983a4.
#line 38 "D:/ssd/ssd51/ssd/sources/voice_handle_api.cpp"
void VoiceHandle::DisplayDebugVerbose() {
  NN_LOG("VoiceHandle     : 0x%lx\n", this);

  NN_LOG("isActive_       : %d\n", isActive_);
  NN_LOG("isStart_        : %d\n", isStart_);
  NN_LOG("isPlay_         : %d\n", isPlay_);
  NN_LOG("isPause_        : %d\n", isPause_);
  NN_LOG("isPausing_      : %d\n", isPausing_);
  NN_LOG("isResuming_     : %d\n", isResuming_);
  NN_LOG("isStopping_     : %d\n", isStopping_);
  NN_LOG("isStopped_      : %d\n", isStopped_);
  NN_LOG("isCutoff_       : %d\n", isCutoff_);
  NN_LOG("isPregap_       : %d\n", isPregap_);
  NN_LOG("isFinished_     : %d\n", isFinished_);
  NN_LOG("isAllocHWVoice_ : %d\n", isAllocHWVoice_);

  NN_LOG("isAutoStop_     : %d\n", isAutoStop_);
  NN_LOG("isSDKPlaying_   : %d\n", isSDKPlaying_);

  NN_LOG("state_          : %d\n", state_);
  NN_LOG("numChannel_     : %d\n", numChannel_);
  NN_LOG("numSource_      : %d\n", numSource_);
  NN_LOG("number_         : %d\n", number_);
  NN_LOG("soundControlId_ : 0x%x\n", soundControlId_);
  NN_LOG("soundHandle_    : 0x%lx\n", soundHandle_);
  NN_LOG("soundEntry_     : 0x%lx\n", soundEntry_);
  NN_LOG("waveSource_     : 0x%lx\n", waveSource_);
}

VoiceHandle::VoiceHandle()
    : Object(ObjectType::VOICE_HANDLE), isStart_(false), isPlay_(false), isPause_(false), isPausing_(false), isResuming_(false), isStopping_(false), isStopped_(false), isCutoff_(false),
      isAllocHWVoice_(false), unknown3c(false), isAutoStop_(true), state_(0), numChannel_(0), numSource_(0), number_(-1), soundControlId_(0), soundHandle_(nullptr), soundEntry_(nullptr),
      waveSource_(nullptr), m_streamController(nullptr), unknown78(&VoiceHandle::NullBufferProcess), unknown88(0), unknown6b0(false), unknown6b1(false), unknown6b4(1.0f), unknown6b8(1.0f),
      unknown6bc(0.0f), unknown6c0(1.0f), unknown6f0(1.0f) {
  unknown668 = false;
  unknown669 = 0;
  unknown688 = 0;
  unknown690 = 0;
  unknown6a0.unknown00 = 0;
  unknown6a8 = 0;
  for (int i = 0; i < 8; i++) {
    unknown90[i].unknown00 = nn::audio::VoiceType();
    for (int j = 0; j < 3; j++) {
      unknown90[i].unknown98[j] = nullptr;
    }
  }
}

VoiceHandle::~VoiceHandle() {}

void VoiceHandle::AllocAdpcmSplitBuffer() {
  Allocator::Block *block = SoundMemory::allocator_->NewBufferImpl(0x10000, 1, 16);
  if (block != nullptr) {
    adpcmSplitBuffer_ = block->unknown08;
  } else {
    adpcmSplitBuffer_ = nullptr;
  }
}

void VoiceHandle::FreeAdpcmSplitBuffer() {
  if (adpcmSplitBuffer_ != nullptr) {
    Allocator *allocator = SoundMemory::allocator_;
    Allocator::Block *block = allocator->GetMemoryBlock(adpcmSplitBuffer_);
    allocator->DeleteBufferImpl(block);
    adpcmSplitBuffer_ = nullptr;
  }
}

void VoiceHandle::Init(int number) {
  state_ = 0;
  unknown670 = 24000;
  numSource_ = 0;
  number_ = number;
  unknown658 = nullptr;
  unknown678 = 12000;
  for (int i = 0; i < 8; i++) {
    unknown90[i].unknown00 = nn::audio::VoiceType();
    unknown90[i].unknown98[0] = nullptr;
    unknown90[i].unknownb0 = 0;
  }
  unknown660 = 0;
  numChannel_ = 0;
  soundControlId_ = 0;
  soundHandle_ = nullptr;
  soundEntry_ = nullptr;
  unknown78 = &VoiceHandle::NullBufferProcess;
  unknown669 = 0;
  unknown6a8 = 0;
  unknown6a0.unknown00 = 0;
  unknown698 = 0;
  unknown690 = 0;
  unknown688 = 0;
  unknown680 = 0;
  unknown6d0.Reset(0.0f);
  m_streamController = nullptr;
}

void VoiceHandle::Quit() {
  if (unknown658 != nullptr) {
    static_cast<SystemCore *>(SoundCore::instance_)->FreeAudioDataBuffer(unknown658);
    unknown658 = nullptr;
  }
}

void VoiceHandle::DeleteHWVoice() {}

void VoiceHandle::FreeVoice() {
  unknown78 = &VoiceHandle::NullBufferProcess;
  isFinished_ = true;
  if (soundHandle_ != nullptr) {
    soundHandle_->unknown59 = false;
    soundHandle_->unknown5a = true;
    soundHandle_->m_multiCast.ExecuteDelegateImpl(reinterpret_cast<unsigned long long>(soundHandle_), 1);
    soundHandle_->m_soundEntry = nullptr;
    soundHandle_->unknownf8 = 0;
    soundHandle_ = nullptr;
  }
  if (m_streamController != nullptr) {
    DeleteStream();
  }
  static_cast<SystemCore *>(SoundCore::instance_)->FreeVoiceHandle(this);
  if (isAllocHWVoice_) {
    DeleteHWVoice();
    isAllocHWVoice_ = false;
  }
  Quit();
  if (waveSource_ != nullptr) {
    waveSource_->unknown6c--;
    soundEntry_ = nullptr;
    waveSource_ = nullptr;
  }
}

Result VoiceHandle::AllocHWVoice() { return static_cast<Result>(0); }

Result VoiceHandle::ForceStop() {
  isStopping_ = true;
  isStopped_ = false;
  isPlay_ = false;
  state_ = 9;
  if (soundHandle_ != nullptr) {
    soundHandle_->unknownf8 = 0;
    soundHandle_ = nullptr;
  }
  return set_result(static_cast<Result>(0));
}

Result VoiceHandle::Pause(bool isPause, f32 fadeTime) {
  if (isPause) {
    unknown6d0.Set(0.0f, fadeTime);
    if (state_ == 13) {
      state_ = 11;
    }
    isPausing_ = true;
    isResuming_ = false;
    return static_cast<Result>(1);
  }
  if (!isPausing_ && !isPause_) {
    return static_cast<Result>(0);
  }
  if (isPlay_) {
    unknown6d0.Set(1.0f, fadeTime);
    state_ = 13;
    isPausing_ = false;
    isResuming_ = true;
    return static_cast<Result>(1);
  }
  return static_cast<Result>(0);
}

Result VoiceHandle::GetPlayPosition(u64 *position) const {
  u64 limit = unknown690 + unknown680;
  u64 current = unknown688;
  if (limit <= current) {
    current = limit;
  }
  u64 result = current;
  if (!waveSource_->unknown44.unknown0c) {
    result = unknown698;
    if (current <= unknown698) {
      result = current;
    }
  }
  *position = result;
  return set_result(static_cast<Result>(0));
}

Result VoiceHandle::GetPlaySample(unsigned long long *sample) const {
  u64 position;
  Result result = GetPlayPosition(&position);
  if (result < 0) {
    return result;
  }
  u64 value = 0;
  if (waveSource_->unknown34.unknown00 == WaveSource::unknown001_3) {
    if (waveSource_->unknown18) {
      value = position * 14 / 8;
    }
  } else if (waveSource_->unknown18 && waveSource_->unknown34.unknown0c != 0) {
    value = static_cast<u32>(position / waveSource_->unknown34.unknown0c);
  }
  *sample = value;
  return result;
}

Result VoiceHandle::GetPlayTime(f32 *time) const {
  u64 position;
  Result result = GetPlayPosition(&position);
  if (result >= 0) {
    WaveSource *source = waveSource_;
    f32 value = 0.0f;
    if (source->unknown34.unknown00 == WaveSource::unknown001_3) {
      bool hasData = source->unknown18;
      f32 sample = static_cast<f32>(position * 14 / 8);
      if (hasData == false) {
        sample = 0.0f;
      }
      value = sample / source->dataInfo_.unknown10;
    } else if (source->unknown18) {
      f32 sample = 0.0f;
      if (source->unknown34.unknown0c != 0) {
        u64 count = static_cast<u32>(position / source->unknown34.unknown0c);
        sample = count;
      }
      value = sample / source->dataInfo_.unknown10;
    }
    *time = value;
  }
  return set_result(static_cast<Result>(0));
}

Result VoiceHandle::Prepare(const SoundEntry *entry, SoundHandle *handle, u32 *id) {
  isStopping_ = false;
  isStopped_ = false;
  isFinished_ = false;
  isStart_ = false;
  isPlay_ = false;
  isPause_ = false;
  isPausing_ = false;
  isAutoStop_ = true;
  isSDKPlaying_ = false;
  unknown3f = false;
  unknown40 = false;
  unknown6d0.Reset(0.0f);
  SystemCore *core = static_cast<SystemCore *>(SoundCore::instance_);
  SoundCategory category;
  Result result = core->GetCategory(entry->m_soundParam.m_base.unknown02, &category);
  if (result < 0) {
    return result;
  }
  soundHandle_ = handle;
  soundEntry_ = entry;
  waveSource_ = entry->m_waveSource;
  waveSource_->unknown6c++;
  if (!core->unknown11) {
    if (waveSource_->unknown19) {
      size_t size = unknown670 * 0x18;
      void *buffer = core->AllocAudioDataBuffer(size);
      unknown658 = buffer;
      ClearMemory32(buffer, size);
      unknown8c = 3;
      Allocator::Block *block = SoundMemory::allocator_->NewInstanceImpl(sizeof(StreamController), 1, 16);
      StreamController *stream;
      if (block != nullptr) {
        stream = new (block->unknown08) StreamController();
      } else {
        stream = nullptr;
      }
      m_streamController = stream;
      stream->InitStream(waveSource_, 0x40000, unknown670);
    } else {
      m_streamController = nullptr;
    }
  }
  unknown6c0 = entry->m_soundParam.m_state.unknown03 ? entry->m_soundParam.m_surround.unknown10 : 0.0f;
  unknown6c4 = 1.0f;
  unknown6f0 = 1.0f;
  unknown6f4 = 90.0f;
  XorShift128Random *random = &core->m_xorShift128Random;
  f32 volumeRange = entry->m_soundParam.m_base.unknown10;
  f32 volumeOffset = (volumeRange + volumeRange) * random->GetF32Random() - volumeRange;
  f32 volume = entry->m_soundParam.m_base.unknown0c + volumeOffset;
  if (entry->m_soundParam.m_state.unknown07) {
    unknown6ec = powf(10.0f, volume / 20.0f);
    unknown6c8 = powf(10.0f, entry->m_soundParam.m_surround.unknown04 / 20.0f);
    unknown6cc = powf(10.0f, entry->m_soundParam.m_surround.unknown0c_f32 / 20.0f);
  } else {
    unknown6ec = volume;
    unknown6c8 = entry->m_soundParam.m_surround.unknown04;
    unknown6cc = entry->m_soundParam.m_surround.unknown0c_f32;
  }
  f32 pitchScale = entry->m_soundParam.m_base.unknown04;
  f32 pitchRange = entry->m_soundParam.m_base.unknown08;
  f32 pitch = exp2f(((pitchRange + pitchRange) * random->GetF32Random() - pitchRange) / 12.0f);
  state_ = 6;
  unknown6f8 = 0.0f;
  unknown6fc = 0.0f;
  unknown6e8 = pitchScale * pitch;
  numChannel_ = 0;
  numSource_ = 0;
  unknown698 = 0;
  unknown690 = 0;
  unknown688 = 0;
  *id = soundControlId_;
  unknown88 = 0;
  return static_cast<Result>(0);
}

Result VoiceHandle::Start(f32 fadeTime, bool pregap) {
  if (SoundCore::instance_->unknown11) {
    state_ = 4;
    return static_cast<Result>(0);
  }
  if (m_streamController != nullptr && state_ == 2) {
    SetPlayPosition(0);
    m_streamController->ResetStream();
    state_ = 6;
  }
  unknown6d0.Set(1.0f, fadeTime);
  isResuming_ = false;
  isStopping_ = false;
  isStopped_ = false;
  isCutoff_ = false;
  isPregap_ = pregap;
  isStart_ = true;
  return static_cast<Result>(0);
}

Result VoiceHandle::SetPlayPosition(u64 position) {
  SoundCore *core = SoundCore::instance_;
  core->LockAudio();
  unknown6a0.unknown00 = static_cast<s32>(position);
  unknown669 = 1;
  core->UnlockAudio();
  return set_result(static_cast<Result>(0));
}

Result VoiceHandle::Stop(f32 fadeTime) {
  unknown6d0.Set(0.0f, fadeTime);
  if (m_streamController != nullptr) {
    m_streamController->unknownf5 = false;
  }
  state_ = 9;
  isStopping_ = true;
  isStopped_ = false;
  isPlay_ = false;
  isAutoStop_ = true;
  isPause_ = false;
  isPausing_ = false;
  isResuming_ = false;
  return static_cast<Result>(0);
}

Result VoiceHandle::SetPlaySample(unsigned long long sample) {
  SoundCore *core = SoundCore::instance_;
  core->LockAudio();
  unknown6a0.unknown00 = static_cast<s32>(sample);
  unknown669 = 2;
  core->UnlockAudio();
  return set_result(static_cast<Result>(0));
}

Result VoiceHandle::SetPlayTime(f32 time) {
  SoundCore *core = SoundCore::instance_;
  core->LockAudio();
  unknown6a0.unknown01 = time;
  unknown669 = 3;
  core->UnlockAudio();
  return static_cast<Result>(0);
}

Result VoiceHandle::GetFilePosition(u64 *position) const {
  *position = m_streamController != nullptr ? m_streamController->unknown218 : 0;
  return set_result(static_cast<Result>(0));
}

Result VoiceHandle::GetLoopTime(bool *isLoop, f32 *begin, f32 *end) {
  f32 sampleRate = waveSource_->dataInfo_.unknown10;
  *isLoop = waveSource_->unknown44.unknown0c;
  *begin = waveSource_->unknown44.unknown00 / sampleRate;
  *end = waveSource_->unknown44.unknown04 / sampleRate;
  return static_cast<Result>(0);
}

Result VoiceHandle::GetRemainLoopCount(int *count) const {
  if (count == nullptr || m_streamController == nullptr) {
    return static_cast<Result>(-6);
  }
  *count = m_streamController->unknown24c.unknown04;
  return static_cast<Result>(0);
}

Result VoiceHandle::SetRemainLoopCount(int count) {
  if (m_streamController == nullptr) {
    return static_cast<Result>(-6);
  }
  m_streamController->unknown24c.unknown04 = count;
  return static_cast<Result>(0);
}

Result VoiceHandle::GetVoiceQueueCount(int *count) const {
  if (count == nullptr) {
    return static_cast<Result>(-6);
  }
  *count = unknown88;
  return static_cast<Result>(0);
}

Result VoiceHandle::IsEmptyVoiceQueue(bool *isEmpty) {
  if (isEmpty == nullptr) {
    return static_cast<Result>(-6);
  }
  *isEmpty = unknown40;
  unknown40 = false;
  return static_cast<Result>(0);
}

Result VoiceHandle::IsEmptyStreamBuffer(bool *isEmpty) {
  if (isEmpty == nullptr) {
    return static_cast<Result>(-6);
  }
  *isEmpty = unknown3f;
  unknown3f = false;
  return static_cast<Result>(0);
}

void VoiceHandle::UpdateGameFrame(f32 deltaTime) {
  if (soundHandle_ == nullptr) {
    return;
  }
  SoundActor *actor = soundHandle_->m_soundActor;
  if (actor == nullptr) {
    return;
  }
  unknown6c4 = 1.0f;
  if (!actor->unknown32) {
    return;
  }
  SoundActor3D *actor3D = static_cast<SoundActor3D *>(actor);
  // SoundListener::Vec3Transform is not const in the game, so the listener stored as const is cast back.
  SoundListener *listener = const_cast<SoundListener *>(actor3D->m_listener);
  if (listener == nullptr) {
    return;
  }
  const SoundEntry *entry = soundEntry_;
  if (entry->m_soundParam.m_state.unknown03) {
    SystemCore *core = static_cast<SystemCore *>(SoundCore::instance_);
    if (listener->IsEnableDoppler() && core->unknown4e4) {
      f32 x = actor3D->unknown5c.x - listener->unknown48.unknown00.x;
      f32 y = actor3D->unknown5c.y - listener->unknown48.unknown00.y;
      f32 z = actor3D->unknown5c.z - listener->unknown48.unknown00.z;
      f32 distance = sqrtf(x * x + y * y + z * z);
      if (distance != 0.0f) {
        f32 listenerSpeed = (x * listener->unknown48.unknown24.x + y * listener->unknown48.unknown24.y + z * listener->unknown48.unknown24.z) / distance;
        f32 sourceSpeed = (x * actor3D->unknown50.x + y * actor3D->unknown50.y + z * actor3D->unknown50.z) / distance;
        f32 speedOfSound = core->GetSpeedOfSound() * deltaTime;
        f32 limit = speedOfSound / unknown6c0;
        listenerSpeed = listenerSpeed < limit ? listenerSpeed : limit;
        sourceSpeed = sourceSpeed < limit ? sourceSpeed : limit;
        f32 pitch = (speedOfSound - unknown6c0 * listenerSpeed) / (speedOfSound - unknown6c0 * sourceSpeed);
        unknown6c4 = pitch;
        // Original game bug: a pitch out of range returns before the distance volume and the pan are updated.
        if (!(pitch <= 10000.0f && pitch >= 0.0001)) {
          return;
        }
        f32 result;
        if (pitch <= 0.0001f) {
          result = 0.0001f;
        } else if (pitch >= 10000.0f) {
          result = 10000.0f;
        } else {
          result = pitch;
        }
        unknown6c4 = result;
      }
    }
  }
  if (entry->m_soundParam.m_state.unknown01) {
    Vec3 listenerPosition = actor3D->m_listener->unknown18.unknown00;
    f32 x = actor3D->unknown5c.x - listenerPosition.x;
    f32 y = actor3D->unknown5c.y - listenerPosition.y;
    f32 z = actor3D->unknown5c.z - listenerPosition.z;
    f32 distance = sqrtf(x * x + y * y + z * z);
    f32 volume = unknown006(distance, entry->m_soundParam.m_surround.unknown00, unknown6c8, entry->m_soundParam.m_surround.unknown08, unknown6cc);
    f32 result;
    if (volume <= unknown6cc) {
      result = unknown6cc;
    } else if (volume >= unknown6c8) {
      result = unknown6c8;
    } else {
      result = volume;
    }
    unknown6f0 = result;
  }
  if (entry->m_soundParam.m_state.unknown02) {
    listener->Vec3Transform(&actor3D->unknown5c, &m_vec3);
    f32 x = m_vec3.x;
    f32 z = m_vec3.z;
    f32 angle = acosf(x / sqrtf(x * x + z * z)) * 180.0f / 3.1415927f;
    if (z < 0.0f) {
      angle = 360.0f - angle;
    }
    unknown6f4 = angle;
  }
}

template List<VoiceHandle> *List<VoiceHandle>::Delete();
template List<VoiceHandle>::Node::~Node();

} // namespace ssd
