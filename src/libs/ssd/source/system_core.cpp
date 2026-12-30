#include <new>
#include <stddef.h>

#include "nn/os.h"
#include "ssd/ssd_allocator.h"
#include "ssd/ssd_array.h"
#include "ssd/ssd_array_impl.h" // IWYU pragma: keep
#include "ssd/ssd_behavior.h"
#include "ssd/ssd_behavior_impl.h" // IWYU pragma: keep
#include "ssd/ssd_command_manager.h"
#include "ssd/ssd_debug.h"
#include "ssd/ssd_file_stream.h"
#include "ssd/ssd_mutex.h"
#include "ssd/ssd_random.h"
#include "ssd/ssd_result.h"
#include "ssd/ssd_sound.h"
#include "ssd/ssd_sound_core.h"
#include "ssd/ssd_sound_listener.h"
#include "ssd/ssd_stream_controller.h"
#include "ssd/ssd_thread.h"
#include "ssd/ssd_voice_handle.h"
#include "types.h"

namespace ssd {

SystemCore::SystemCore() : m_soundActor(nullptr) {}

SystemCore::~SystemCore() {}

void SystemCore::AudioThreadEntry(SystemCore *core, void *argument) { core->AudioThreadImpl(); }

Result SystemCore::Init(const InitParam &param) {
  InitPlatform(param);
  unknown708.unknown001();
  FileStream::Initialize();
  m_commandManager.Init(0x100);
  unknown308.unknown18 = 1.0f;
  unknown308.unknown24 = 1.0f;
  unknown308.unknown20 = 1.0f;
  unknowna20 = 0;
  unknown308.unknown1c = 0.0f;
  unknown308.unknown28 = 0.0f;
  unknown308.unknown2c = 0.0f;
  unknown350.unknown18 = 1.0f;
  unknown350.unknown1c = 0.0f;
  unknown350.unknown20 = 1.0f;
  unknown350.unknown24 = 1.0f;
  unknown350.unknown28 = 0.0f;
  unknown350.unknown2c = 0.0f;
  m_xorShift128Random.SetSeed(static_cast<u32>(GetSystemTime() * 1000000.0));
  unknown398 = param.unknown30;
  if (unknown398 <= 0) {
    unknown398 = 16;
  } else if (unknown398 > 128) {
    unknown398 = 128;
  }
  unknown3f0 = SoundMemory::allocator_->unknown002<VoiceHandle>(unknown398);
  for (int i = 0; i < unknown398; i++) {
    VoiceHandle *voice = &unknown3f0[i];
    voice->Init(i);
    unknown3c8.PushBack(voice);
  }
  Allocator::Block *block = SoundMemory::allocator_->NewInstanceImpl(sizeof(VoiceHandle *), unknown398, 16);
  unknown400 = block != nullptr ? static_cast<VoiceHandle **>(block->unknown08) : nullptr;
  size_t voiceCount = unknown398;
  block = SoundMemory::allocator_->NewInstanceImpl(sizeof(VoiceHandle *), voiceCount, 16);
  unknown408 = block != nullptr ? static_cast<VoiceHandle **>(block->unknown08) : nullptr;
  for (int i = 0; i < unknown398; i++) {
    unknown400[i] = nullptr;
    unknown408[i] = nullptr;
  }
  VoiceHandle::AllocAdpcmSplitBuffer();
  unknown39c = 1;
  m_hWAllocVoiceCount = 0;
  unknown468.SetSize(16);
  SoundCategory category;
  unknown468.unknown004(category);
  unknown9b8.unknown001();
  unknown9e0.SetArraySize(64);
  m_soundGroup.unknown18 = 0;
  m_soundGroup.unknown1c = 256;
  Allocator::Block *actorBlock = SoundMemory::allocator_->NewInstanceImpl(sizeof(SoundActor), 1, 16);
  if (actorBlock != nullptr) {
    m_soundActor = new (actorBlock->unknown08) SoundActor();
  } else {
    m_soundActor = nullptr;
  }
  m_soundActor->Init();
  unknown11 = InitAudioDevice(param) < 0;
  unknown3f8 = 0;
  for (int i = 0; i < unknown398; i++) {
    unknown3f0[i].AllocHWVoice();
  }
  unknown288 = 0;
  m_audioTimerCounter = 0.0;
  unknown278 = 0;
  m_gameFrameCounter = 0;
  unknown290 = 200.0;
  unknown298 = 0.005;
  unknown2a0 = 0.0;
  m_speedOfSound = 343.3f;
  unknown4e4 = true;
  m_outputMode = static_cast<OutputMode::Type>(2);
  unknown4a8 = 0;
  {
    Thread::Param streamParam;
    streamParam.unknown00 = nullptr;
    streamParam.unknown08 = param.unknown18.unknown08;
    streamParam.unknown10 = param.unknown18.unknown00;
    streamParam.unknown18 = u"StreamThread";
    streamParam.unknown20 = param.unknown18.unknown10;
    unknown730.CreateThreadImpl(this, reinterpret_cast<void (*)(void *, void *)>(&SystemCore::StreamThreadEntry), streamParam);
  }
  {
    Thread::Param audioParam;
    audioParam.unknown00 = nullptr;
    audioParam.unknown08 = param.unknown00.unknown08;
    audioParam.unknown10 = param.unknown00.unknown00;
    audioParam.unknown18 = u"AudioThread";
    audioParam.unknown20 = param.unknown00.unknown10;
    audioParam.unknown28 = unknown298;
    unknown4e8.CreateThreadImpl(this, reinterpret_cast<void (*)(void *, void *)>(&SystemCore::AudioThreadEntry), audioParam);
  }
  if (unknown11) {
    log_error(static_cast<Result>(-2), Debug::LogFlag::All, u"オーディオを初期化できませんでした。ライブラリは動作しますが発音は行なわれません。", u"");
  }
  return set_result(static_cast<Result>(0));
}

void SystemCore::StreamThreadEntry(SystemCore *core, void *argument) { core->StreamThreadImpl(); }

void SystemCore::SetMasterVolume(f32 volume, f32 fadeTime) { unknown308.Set(this, &SystemCore::MasterVolumeBehavior, volume, fadeTime); }

void SystemCore::MasterVolumeBehavior(f32 volume) {}

void SystemCore::SetMasterPitch(f32 pitch, f32 fadeTime) { unknown350.Set(this, &SystemCore::MasterPitchBehavior, pitch, fadeTime); }

void SystemCore::MasterPitchBehavior(f32 pitch) {}

void SystemCore::AddBehavior(BehaviorControl *behavior) {
  unknown708.Lock();
  unknown978.PushBack(behavior);
  unknown708.Unlock();
}

OutputMode::Type SystemCore::GetOutputMode() const { return m_outputMode; }

void SystemCore::SetOutputMode(OutputMode::Type mode) { m_outputMode = mode; }

f32 SystemCore::GetMasterVolume() const { return unknown308.unknown18; }

f32 SystemCore::GetMasterPitch() const { return unknown350.unknown18; }

int SystemCore::GetNumPlaySound() const { return unknown3a0.count; }

f32 SystemCore::GetSpeedOfSound() const { return m_speedOfSound; }

void SystemCore::SetSpeedOfSound(f32 speed) { m_speedOfSound = speed; }

f64 SystemCore::GetAudioCpuLoad() const {
  const unknown002 &cpuLoad = unknown9f8[1 - unknowna20];
  if (cpuLoad.unknown08 != 0.0) {
    return cpuLoad.unknown00 / cpuLoad.unknown08;
  }
  return 0.0;
}

void SystemCore::LockAudio() const { unknown708.Lock(); }

void SystemCore::UnlockAudio() const { unknown708.Unlock(); }

void SystemCore::AddStreamController(StreamController *controller) {
  unknown708.Lock();
  unknown950.PushBack(controller);
  unknown708.Unlock();
}

void SystemCore::RemoveStreamController(StreamController *controller) {
  unknown708.Lock();
  unknown950.unknown001(controller);
  unknown708.Unlock();
}

void SystemCore::AddBank(SoundBank *bank) {
  unknown708.Lock();
  unknown418.PushBack(bank);
  set_result(static_cast<Result>(0));
  unknown708.Unlock();
}

Result SystemCore::Quit() {
  if (unknown3a0.count == 0) {
    StopSound(0.0f);
    if (unknown418.count == 0) {
      if (m_soundActor != nullptr) {
        m_soundActor->Quit();
        SoundMemory::unknown001(m_soundActor);
        m_soundActor = nullptr;
      }
      unknown4e8.CloseThread();
      unknown730.CloseThread();
      VoiceHandle::FreeAdpcmSplitBuffer();
      while (VoiceHandle *it = unknown3a0.unknown005()) {
        it->ForceStop();
        it->FreeVoice();
        if (it->m_streamController != nullptr) {
          it->DeleteStream();
        }
      }
      for (int i = 0; i < unknown398; i++) {
        unknown3f0[i].Quit();
      }
      unknown9e0.unknown001();
      unknown9b8.unknown002();
      for (VoiceHandle *it = unknown3a0.unknown002(); it != unknown3a0.unknown003();) {
        VoiceHandle *next = List<VoiceHandle>::unknown004(it);
        unknown3a0.unknown001(it);
        it = next;
      }
      for (VoiceHandle *it = unknown3c8.unknown002(); it != unknown3c8.unknown003();) {
        VoiceHandle *next = List<VoiceHandle>::unknown004(it);
        unknown3c8.unknown001(it);
        it = next;
      }
      SoundMemory::unknown001(unknown400);
      SoundMemory::unknown001(unknown408);
      SoundMemory::unknown001(unknown3f0);
      unknown3f0 = nullptr;
      unknown400 = nullptr;
      unknown408 = nullptr;
      unknown468.unknown001();
      QuitAudioDevice();
      m_commandManager.Quit();
      FileStream::Finalize();
      unknown708.unknown002();
      return set_result(static_cast<Result>(0));
    }
    return static_cast<Result>(-121);
  }
  return static_cast<Result>(-120);
}

void SystemCore::StopSound(f32 fadeTime) {
  set_result(static_cast<Result>(0));
  unknown708.Lock();
  const VoiceHandle *end = unknown3a0.unknown003();
  for (VoiceHandle *it = unknown3a0.unknown002(); it != end; it = List<VoiceHandle>::unknown004(it)) {
    if (it->soundHandle_ != nullptr) {
      it->soundHandle_->Stop(fadeTime);
    }
  }
  unknown708.Unlock();
}

void SystemCore::RemoveBank(SoundBank *bank) {
  unknown708.Lock();
  unknown418.unknown001(bank);
  set_result(static_cast<Result>(0));
  unknown708.Unlock();
}

void SystemCore::PauseSound(bool isPause, f32 fadeTime) {
  set_result(static_cast<Result>(0));
  unknown708.Lock();
  const VoiceHandle *end = unknown3a0.unknown003();
  for (VoiceHandle *it = unknown3a0.unknown002(); it != end; it = List<VoiceHandle>::unknown004(it)) {
    if (it->soundHandle_ != nullptr) {
      it->soundHandle_->Pause(isPause, fadeTime);
    }
  }
  unknown708.Unlock();
}

void SystemCore::StopBank(SoundBank *bank, f32 fadeTime) {
  unknown708.Lock();
  VoiceHandle *it = unknown3a0.unknown002();
  while (it != unknown3a0.unknown003()) {
    if (it->soundEntry_->m_soundBank == bank) {
      it->soundHandle_->Stop(fadeTime);
    }
    it = List<VoiceHandle>::unknown004(it);
  }
  set_result(static_cast<Result>(0));
  unknown708.Unlock();
}

bool SystemCore::IsPlayActor(const SoundActor *actor) const {
  set_result(static_cast<Result>(0));
  unknown708.Lock();
  bool isPlay = false;
  VoiceHandle *it = unknown3a0.unknown002();
  while (it != unknown3a0.unknown003()) {
    if (it->soundHandle_ != nullptr && it->soundHandle_->m_soundActor == actor) {
      isPlay = true;
      break;
    }
    it = List<VoiceHandle>::unknown004(it);
  }
  unknown708.Unlock();
  return isPlay;
}

void SystemCore::StopActor(SoundActor *actor, f32 fadeTime) {
  set_result(static_cast<Result>(0));
  unknown708.Lock();
  const VoiceHandle *end = unknown3a0.unknown003();
  for (VoiceHandle *it = unknown3a0.unknown002(); it != end; it = List<VoiceHandle>::unknown004(it)) {
    SoundHandle *handle = it->soundHandle_;
    if (handle != nullptr && handle->m_soundActor == actor) {
      handle->Stop(fadeTime);
    }
  }
  unknown708.Unlock();
}

void SystemCore::PauseActor(SoundActor *actor, bool isPause, f32 fadeTime) {
  set_result(static_cast<Result>(0));
  unknown708.Lock();
  const VoiceHandle *end = unknown3a0.unknown003();
  for (VoiceHandle *it = unknown3a0.unknown002(); it != end; it = List<VoiceHandle>::unknown004(it)) {
    SoundHandle *handle = it->soundHandle_;
    if (handle != nullptr && handle->m_soundActor == actor) {
      handle->Pause(isPause, fadeTime);
    }
  }
  unknown708.Unlock();
}

int SystemCore::CountPlaySoundHandleActor(const SoundActor *actor) const {
  set_result(static_cast<Result>(0));
  unknown708.Lock();
  int count = 0;
  VoiceHandle *it = unknown3a0.unknown002();
  while (it != unknown3a0.unknown003()) {
    if (it->soundHandle_ != nullptr && it->soundHandle_->m_soundActor == actor) {
      count++;
    }
    it = List<VoiceHandle>::unknown004(it);
  }
  unknown708.Unlock();
  return count;
}

SoundHandle *SystemCore::GetPlaySoundHandle(const SoundActor *actor, int index) const {
  set_result(static_cast<Result>(0));
  unknown708.Lock();
  SoundHandle *handle = nullptr;
  VoiceHandle *it = unknown3a0.unknown002();
  while (it != unknown3a0.unknown003()) {
    if (index == 0) {
      handle = it->soundHandle_;
      if (handle != nullptr && handle->m_soundActor == actor) {
        break;
      }
    }
    handle = nullptr;
    it = List<VoiceHandle>::unknown004(it);
  }
  unknown708.Unlock();
  return handle;
}

int SystemCore::GetPlaySoundHandleFromActor(const SoundActor *actor, Array<SoundHandle *> *handles) const {
  set_result(static_cast<Result>(0));
  unknown708.Lock();
  VoiceHandle *it = unknown3a0.unknown002();
  while (it != unknown3a0.unknown003()) {
    SoundHandle *handle = it->soundHandle_;
    if (handle != nullptr && handle->m_soundActor == actor) {
      int count = handles->unknown08;
      if (handles->unknown0c <= count) {
        handles->SetArraySize(handles->unknown0c + 16);
        count = handles->unknown08;
      }
      handles->unknown10[count] = handle;
      handles->unknown08++;
    }
    it = List<VoiceHandle>::unknown004(it);
  }
  int count = handles->unknown08;
  unknown708.Unlock();
  return count;
}

Result SystemCore::GetSoundActorListByCategoty(int category, Array<SoundActor *> *actors) const {
  unknown708.Lock();
  VoiceHandle *it = unknown3a0.unknown002();
  while (it != unknown3a0.unknown003()) {
    SoundHandle *handle = it->soundHandle_;
    if (handle != nullptr && handle->m_soundActor != nullptr) {
      int count = actors->unknown08;
      if (actors->unknown0c <= count) {
        actors->SetArraySize(actors->unknown0c + 16);
        count = actors->unknown08;
      }
      actors->unknown10[count] = handle->m_soundActor;
      actors->unknown08++;
    }
    it = List<VoiceHandle>::unknown004(it);
  }
  Result result = set_result(static_cast<Result>(0));
  unknown708.Unlock();
  return result;
}

Result SystemCore::GetSoundHandleListByCategoty(int category, Array<SoundHandle *> *handles) const {
  unknown708.Lock();
  VoiceHandle *it = unknown3a0.unknown002();
  if (category < 0) {
    while (it != unknown3a0.unknown003()) {
      SoundHandle *handle = it->soundHandle_;
      if (handle != nullptr) {
        int count = handles->unknown08;
        if (handles->unknown0c <= count) {
          handles->SetArraySize(handles->unknown0c + 16);
          count = handles->unknown08;
        }
        handles->unknown10[count] = handle;
        handles->unknown08++;
      }
      it = List<VoiceHandle>::unknown004(it);
    }
  } else {
    while (it != unknown3a0.unknown003()) {
      SoundHandle *handle = it->soundHandle_;
      if (handle != nullptr && handle->m_soundCategory.unknown08.unknown00 == category) {
        int count = handles->unknown08;
        if (handles->unknown0c <= count) {
          handles->SetArraySize(handles->unknown0c + 16);
          count = handles->unknown08;
        }
        handles->unknown10[count] = handle;
        handles->unknown08++;
      }
      it = List<VoiceHandle>::unknown004(it);
    }
  }
  Result result = set_result(static_cast<Result>(0));
  unknown708.Unlock();
  return result;
}

Result SystemCore::AllocVoiceHandle(int, VoiceHandle **voice) {
  VoiceHandle *allocated = unknown3c8.unknown002();
  VoiceHandle *result = nullptr;
  if (unknown3c8.unknown003() != allocated) {
    unknown3c8.unknown001(allocated);
    unknown3a0.PushBack(allocated);
    int id = unknown39c;
    allocated->state_ = 5;
    allocated->isActive_ = true;
    allocated->soundControlId_ = allocated->number_ + id * 0x100;
    if (unknown39c > 0xffffe) {
      unknown39c = 1;
    } else {
      unknown39c++;
    }
    allocated->waveSource_ = nullptr;
    result = allocated;
  }
  *voice = result;
  return set_result(static_cast<Result>(0));
}

void SystemCore::FreeVoiceHandle(VoiceHandle *voice) {
  unknown3a0.unknown001(voice);
  unknown3c8.PushBack(voice);
  voice->state_ = 0;
  voice->soundHandle_ = nullptr;
  voice->soundControlId_ = 0;
  set_result(static_cast<Result>(0));
}

void SystemCore::ConnectActor(SoundActor *actor) {
  unknown708.Lock();
  unknown440.PushBack(actor);
  actor->unknown31 = true;
  unknown708.Unlock();
}

void SystemCore::DisconnectActor(SoundActor *actor) {
  unknown708.Lock();
  VoiceHandle *it = unknown3a0.unknown002();
  while (it != unknown3a0.unknown003()) {
    SoundHandle *handle = it->soundHandle_;
    if (handle != nullptr && handle->m_soundActor == actor) {
      handle->m_soundActor = nullptr;
    }
    it = List<VoiceHandle>::unknown004(it);
  }
  if (actor->unknown31) {
    actor->unknown31 = false;
    unknown440.unknown001(actor);
  }
  unknown708.Unlock();
}

SoundBank *SystemCore::GetBank(int id) const {
  unknown708.Lock();
  SoundBank *bank = unknown418.unknown002();
  while (bank != unknown418.unknown003()) {
    if (bank->GetNumber() == id) {
      break;
    }
    bank = List<SoundBank>::unknown004(bank);
  }
  if (bank == unknown418.unknown003()) {
    set_result(static_cast<Result>(0));
    bank = nullptr;
  }
  unknown708.Unlock();
  return bank;
}

Result SystemCore::GetBankList(SoundBank **banks, size_t num) const {
  unknown708.Lock();
  // The game tests num and the count once before the loop (0x7100993dd0 cbz x21, 0x7100993dd8 cbz w8) and again at the bottom (cbnz w11): a do loop behind its guard; the for form is 58 instructions.
  if (num != 0 && unknown418.count != 0) {
    size_t i = 0;
    do {
      // The counter is narrowed to an int for the store (sbfiz x12, x8, #3, #32 at 0x7100993e34) and the walk counts a copy down (the for loop and the plain `banks[i]` are 60 instructions).
      int index = i;
      SoundBank *bank = nullptr;
      int remaining = index;
      for (SoundBank *it = unknown418.unknown002(); it != unknown418.unknown003(); it = List<SoundBank>::unknown004(it)) {
        if (remaining-- == 0) {
          bank = it;
          break;
        }
      }
      banks[index] = bank;
      i++;
    } while (i < num && unknown418.count != 0);
  }
  Result result = set_result(static_cast<Result>(0));
  unknown708.Unlock();
  return result;
}

VoiceHandle *SystemCore::GetVoiceHandle(u32 id) const {
  set_result(static_cast<Result>(0));
  VoiceHandle *voice = nullptr;
  if (id != 0) {
    VoiceHandle *candidate = &unknown3f0[id & 0xff];
    if (candidate->soundControlId_ == id) {
      voice = candidate;
    }
  }
  return voice;
}

Result SystemCore::GetSoundEffectList(int bus, SoundEffecter **effecters, int *num) {
  unknown708.Lock();
  int count = 0;
  for (int i = 0; i < 2; i++) {
    if (m_effectBusInfo[i].m_soundEffecter != nullptr && count < bus) {
      effecters[i] = m_effectBusInfo[i].m_soundEffecter;
      count++;
    }
  }
  unknown708.Unlock();
  return static_cast<Result>(0);
}

bool SystemCore::IsActiveEffect(u8 bus) {
  if (bus > 1) {
    return false;
  }
  if (m_effectBusInfo[bus].m_soundEffecter != nullptr) {
    return true;
  }
  if (m_effectBusInfo[bus].unknown00) {
    return true;
  }
  return m_effectBusInfo[bus].unknown01;
}

void SystemCore::StreamThreadImpl() {
  Array<StreamController *> controllers;
  controllers.SetArraySize(8);
  while (!unknown730.unknown02) {
    unknown730.Sleep(0.1f);
    int count = 0;
    for (StreamController *stream = unknown950.unknown002(); stream != unknown950.unknown003(); stream = List<StreamController>::unknown004(stream)) {
      stream->Execution();
      if (!stream->unknownec) {
        if (controllers.unknown0c <= count) {
          controllers.SetArraySize(controllers.unknown0c + 16);
        }
        controllers.unknown10[count] = stream;
        count++;
      }
    }
    unknown708.Lock();
    for (int i = 0; i < count; i++) {
      unknown950.unknown001(controllers.unknown10[i]);
      controllers.unknown10[i]->unknowned = true;
    }
    unknown708.Unlock();
  }
}

Result SystemCore::SetCategory(const SoundCategory &category) {
  if (category.unknown08.unknown00 == 0) {
    return static_cast<Result>(-1);
  }
  for (int i = 1; i < unknown468.unknown08; i++) {
    if (unknown468.unknown10[i].unknown08.unknown00 == category.unknown08.unknown00) {
      unknown468.unknown10[i].unknown08 = category.unknown08;
      ChangeCategoryEvent(category);
      return set_result(static_cast<Result>(0));
    }
  }
  unknown708.Lock();
  unknown468.unknown004(category);
  Result result = set_result(static_cast<Result>(0));
  unknown708.Unlock();
  return result;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Removes a category by shifting count - 1 elements down, in SystemCore::ResetCategory (0x71009944c8). Written in that function the guard of the loop is removed (70 instructions
// against 72). Array::unknown005, which counts up, gives 7 differing register rows; 5 other forms of the loop written in place give 70 or 77.
static inline void removeCategory(Array<SoundCategory> &categories, int index) {
  size_t next = index + 1;
  for (int count = categories.unknown08; --count != 0; index++, next++) {
    categories.unknown10[index] = categories.unknown10[next];
  }
}

Result SystemCore::ResetCategory(int id) {
  if (id == 0) {
    return static_cast<Result>(-1);
  }
  unknown708.Lock();
  Result result;
  for (int i = 1;; i++) {
    if (i >= unknown468.unknown08) {
      result = set_result(static_cast<Result>(-42));
      break;
    }
    if (unknown468.unknown10[i].unknown08.unknown00 == id) {
      removeCategory(unknown468, i);
      unknown468.unknown08--;
      result = set_result(static_cast<Result>(0));
      break;
    }
  }
  unknown708.Unlock();
  return result;
}

SoundCategory *SystemCore::GetCategory(int id) const {
  if (id != 0) {
    SoundCategory *end = unknown468.unknown10 + unknown468.unknown08;
    for (SoundCategory *it = unknown468.unknown10; it != end; it++) {
      if (it->unknown08.unknown00 == id) {
        return it;
      }
    }
  }
  return unknown468.unknown10;
}

Result SystemCore::GetCategory(int id, SoundCategory *category) const {
  // The game checks the count once before the loop (0x710099462c: ldrsw; cbz) and tests the entries at the bottom of the loop (cbnz), which is the do loop behind its guard;
  // the for loop (17 instructions too) swaps x8 and x9 (the pointer, live into the found block, gets the lower register).
  SoundCategory *it = unknown468.unknown10;
  SoundCategory *end = it + unknown468.unknown08;
  if (it != end) {
    do {
      if (it->unknown08.unknown00 == id) {
        category->unknown08 = it->unknown08;
        return set_result(static_cast<Result>(0));
      }
      it++;
    } while (it != end);
  }
  return set_result(static_cast<Result>(-42));
}

void SystemCore::ChangeCategoryEvent(const SoundCategory &category) {
  unknown708.Lock();
  VoiceHandle *it = unknown3a0.unknown002();
  while (it != unknown3a0.unknown003()) {
    SoundHandle *handle = it->soundHandle_;
    if (handle != nullptr && handle->m_soundCategory.unknown08.unknown00 == category.unknown08.unknown00) {
      handle->m_soundCategory.unknown08 = category.unknown08;
    }
    it = List<VoiceHandle>::unknown004(it);
  }
  unknown708.Unlock();
}

Result SystemCore::AddSoundEffecter(u8 bus, SoundEffecter *effecter) {
  unknown708.Lock();
  Result result = InitEffect(bus, effecter);
  unknown708.Unlock();
  return result;
}

Result SystemCore::RemoveSoundEffecter(SoundEffecter *effecter) {
  unknown708.Lock();
  Result result = QuitEffect(effecter);
  unknown708.Unlock();
  return result;
}

void SystemCore::AddSoundListener(SoundListener *listener) {
  unknown708.Lock();
  if (unknown4b0.unknown002(listener) < 0) {
    unknown4b0.unknown003(listener);
  }
  listener->unknown7a = true;
  unknown708.Unlock();
}

void SystemCore::RemoveSoundListener(SoundListener *listener) {
  unknown708.Lock();
  for (int i = 0; i < unknown4b0.unknown08; i++) {
    if (unknown4b0.unknown10[i] == listener) {
      unknown4b0.unknown005(i);
      unknown4b0.unknown08--;
    }
  }
  unknown708.Unlock();
}

const void *SystemCore::GetDebugInfo() const { return &debugInfo_; }

void SystemCore::UpdateGameFrame(f32 deltaTime) {
  unknown2c0 = deltaTime;
  f64 time = GetSystemTime();
  f64 lastTime = unknown2b0;
  unknown2b8 = time - lastTime;
  unknown2b0 = time;
  f32 frameTime = unknown2b8;
  f64 startTime = GetSystemTime();
  unknown708.Lock();
  m_commandManager.SwitchBuffer();
  m_commandManager.ExecuteCommands();
  SoundListener **listenerEnd = unknown4b0.unknown10 + unknown4b0.unknown08;
  for (SoundListener **listener = unknown4b0.unknown10; listener != listenerEnd; listener++) {
    (*listener)->UpdateGameFrame(frameTime);
  }
  for (SoundActor *actor = unknown440.unknown002(); actor != unknown440.unknown003(); actor = List<SoundActor>::unknown004(actor)) {
    actor->UpdateGameFrame(frameTime);
  }
  int freeCount = 0;
  for (VoiceHandle *voice = unknown3a0.unknown002(); voice != unknown3a0.unknown003(); voice = List<VoiceHandle>::unknown004(voice)) {
    voice->UpdateGameFrame(frameTime);
    if (!voice->isActive_) {
      unknown408[freeCount] = voice;
      freeCount++;
    }
  }
  for (int i = 0; i < freeCount; i++) {
    unknown408[i]->FreeVoice();
  }
  unknown3f8 = 0;
  for (VoiceHandle *voice = unknown3a0.unknown002(); voice != unknown3a0.unknown003(); voice = List<VoiceHandle>::unknown004(voice)) {
    unknown400[unknown3f8] = voice;
    unknown3f8++;
  }
  m_gameFrameCounter++;
  unknowna20 = 1 - unknowna20;
  unknown9f8[unknowna20].unknown08 = 0;
  unknown9f8[unknowna20].unknown00 = 0;
  f32 processTime = (GetSystemTime() - startTime) * 1000.0;
  debugInfo_.unknown08 = processTime;
  if (debugInfo_.unknown0c < processTime) {
    debugInfo_.unknown0c = processTime;
  }
  unknown708.Unlock();
  set_result(static_cast<Result>(0));
}

void SystemCore::AudioThreadImpl() {
  f64 time = GetSystemTime();
  unknown2a8 = time;
  unknowna18 = time;
  while (!unknown4e8.unknown02) {
    nn::os::WaitSystemEvent(&unknown138.m_SystemEventType);
    m_audioTimerCounter = unknown278 / unknown290;
    unknown2a0 = unknown290;
    AudioFrameProcess();
    unknown278++;
  }
}

void SystemCore::AudioFrameProcess() {
  unknown708.Lock();
  f64 startTime = GetSystemTime();
  f64 time = GetSystemTime();
  f64 lastTime = unknown2a8;
  unknown2a8 = time;
  unknown2a0 = time - lastTime;
  unknown9f8[unknowna20].unknown08 += time - unknowna18;
  unknowna18 = time;
  unknown003(&unknown308);
  unknown003(&unknown350);
  for (int i = 0; i < unknown3f8; i++) {
    VoiceHandle *voice = unknown400[i];
    if (voice->isActive_) {
      voice->UpdateAudioFrame(unknown2a0);
    }
  }
  f64 endTime = GetSystemTime();
  unknown9f8[unknowna20].unknown00 += endTime - time;
  unknown9f8[unknowna20].unknown08 += unknown298;
  unknown288++;
  f32 processTime = (GetSystemTime() - startTime) * 1000.0;
  debugInfo_.unknown00 = processTime;
  if (debugInfo_.unknown04 < processTime) {
    debugInfo_.unknown04 = processTime;
  }
  UpdateDevice();
  for (int i = 0; i < 2; i++) {
    if (m_effectBusInfo[i].unknown01) {
      DeleteEffect(m_effectBusInfo[i]);
    }
  }
  unknown708.Unlock();
}

template class BehaviorInstance<SystemCore>;

template List<BehaviorControl>::Node::~Node();

} // namespace ssd
