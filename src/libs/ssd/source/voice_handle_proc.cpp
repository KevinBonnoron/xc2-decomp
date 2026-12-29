#include <math.h>
#include <string.h>

#include "nn/audio.h"
#include "ssd/ssd_allocator.h"
#include "ssd/ssd_behavior_impl.h" // IWYU pragma: keep
#include "ssd/ssd_buffer.h"
#include "ssd/ssd_debug.h"
#include "ssd/ssd_sound.h"
#include "ssd/ssd_sound_core.h"
#include "ssd/ssd_sound_param.h"
#include "ssd/ssd_stream_controller.h"
#include "ssd/ssd_voice_handle.h"
#include "ssd/ssd_wave_info.h"
#include "ssd/ssd_wave_source.h"
#include "types.h"

namespace nn {
namespace audio {

// Imports of the game, with the names of nnheaders; include/nn/audio.h does not declare them.
bool AcquireVoiceSlot(AudioRendererConfig *config, VoiceType *voice, int sampleRate, int channelCount, SampleFormat format, int priority, const void *parameter, size_t parameterSize);
void SetVoiceDestination(AudioRendererConfig *config, VoiceType *voice, FinalMixType *mix);
bool AppendWaveBuffer(VoiceType *voice, const WaveBuffer *buffer);
void SetVoicePitch(VoiceType *voice, float pitch);
void SetVoiceMixVolume(VoiceType *voice, FinalMixType *mix, float volume, int sourceIndex, int destinationIndex);

} // namespace audio
} // namespace nn

namespace ssd {
enum Result : long;

void VoiceHandle::UpdateAudioFrame(f32 deltaTime) {
  if (m_streamController != nullptr) {
    UpdateAudioStream(deltaTime);
  } else {
    UpdateAudioInternal(deltaTime);
  }
}

void VoiceHandle::UpdateAudioInternal(f32 deltaTime) {
  if (state_ == 6) {
    state_ = 8;
  }
  if (state_ == 8) {
    if (isStart_) {
      AcquireBuffer();
      EnableBuffer();
    }
  }
  isAutoStop_ = true;
  UpdateAudioVoice(deltaTime);
  if (state_ == 4) {
    isActive_ = false;
    state_ = 3;
    ReleaseBuffer();
  }
}

// The wave source takes the format of the stream's wave source in three copies (0x1c to 0x34, 0x34 to 0x44, 0x44 to 0x52): the game reloads both pointers before each copy
// (measured: one memcpy of 0x36 bytes is 198 instructions against the game's 210).
void VoiceHandle::UpdateAudioStream(f32 deltaTime) {
  if (m_streamController->unknownf0 && !waveSource_->unknown18) {
    memcpy(&waveSource_->dataInfo_, &m_streamController->m_waveSource.dataInfo_, 0x18);
    memcpy(&waveSource_->unknown34.unknown00, &m_streamController->m_waveSource.unknown34.unknown00, 0x10);
    memcpy(&waveSource_->unknown44.unknown00, &m_streamController->m_waveSource.unknown44.unknown00, 0x0e);
    waveSource_->unknown18 = true;
  }
  if (waveSource_->unknown18 && m_streamController->unknownf0 && unknown669 != 0) {
    for (int i = 0; i < numSource_; i++) {
      nn::audio::SetVoicePlayState(&unknown90[i].unknown00, nn::audio::VoiceType::PlayState_Stop);
    }
    SetPlayPositionImpl();
    return;
  }
  if (state_ == 6) {
    if (unknown669 == 0) {
      if (m_streamController->unknownf1) {
        state_ = 8;
      }
      if (m_streamController->unknownf4) {
        state_ = 4;
      }
    }
  }
  if (state_ == 8) {
    if (isStart_) {
      AcquireBuffer();
      EnableBuffer();
      if (isPause_) {
        state_ = 10;
      }
    }
  }
  UpdateAudioVoice(deltaTime);
  if (isPlay_) {
    if (state_ == 4) {
      if (m_streamController->unknownf1) {
        if (m_streamController->unknownf4) {
          if (unknown88 == 0) {
            isStopping_ = true;
            isCutoff_ = true;
            isAutoStop_ = false;
            isPlay_ = false;
          }
        } else {
          state_ = 8;
        }
      }
    }
  } else {
    if (state_ == 4 || m_streamController->unknownf8 == 0xffffffff) {
      state_ = m_streamController->CloseStream() == 1 ? 3 : 2;
    }
    if (state_ == 3) {
      if (m_streamController->unknowned) {
        isActive_ = false;
        ReleaseBuffer();
      }
    }
  }
}

void VoiceHandle::UpdateAudioVoice(f32 deltaTime) {
  if (state_ == 9 || state_ == 11 || state_ == 13) {
    if (!nn::audio::IsVoiceValid(&unknown90[0].unknown00)) {
      isPause_ = false;
      isPausing_ = false;
      state_ = 4;
      isSDKPlaying_ = false;
      unknown88 = 0;
      return;
    }
    SSD_ASSERT(unknown78 != nullptr, u"Assert : \"%s\" = nullptr, %s:%d", u"bufferProcess_", u"D:/ssd/ssd51/ssd/sources/voice_handle_proc.cpp", 0x1ba);
    (this->*unknown78)();
    u64 playedSample = nn::audio::GetVoicePlayedSampleCount(&unknown90[0].unknown00);
    if (waveSource_->unknown34.unknown00 == WaveSource::unknown001_3) {
      unknown680 = playedSample * 8 / 14;
    } else {
      unknown680 = waveSource_->unknown34.unknown0c * playedSample;
    }
    int waveBufferCount = nn::audio::GetWaveBufferCount(&unknown90[0].unknown00);
    isSDKPlaying_ = waveBufferCount != 0;
    if (!isAutoStop_ || (waveBufferCount != 0 && !isStopped_)) {
      if (soundHandle_ != nullptr) {
        soundHandle_->UpdateAudioFrame(deltaTime);
        UpdateOutputParam(deltaTime);
      }
    } else {
      isPause_ = false;
      isPausing_ = false;
      state_ = 4;
      isSDKPlaying_ = false;
      unknown88 = 0;
    }
  }
  if (isPausing_ && unknown6d0.unknown00 == 0.0f) {
    isPause_ = true;
    isPausing_ = false;
    if (isPlay_) {
      for (int i = 0; i < numSource_; i++) {
        nn::audio::SetVoicePlayState(&unknown90[i].unknown00, nn::audio::VoiceType::PlayState_Pause);
      }
      state_ = 10;
    }
  }
  if (isResuming_) {
    isResuming_ = false;
    isPause_ = false;
    for (int i = 0; i < numSource_; i++) {
      nn::audio::SetVoicePlayState(&unknown90[i].unknown00, nn::audio::VoiceType::PlayState_Start);
    }
  }
  if (isStopping_ && (unknown6d0.unknown00 == 0.0f || !nn::audio::IsVoiceValid(&unknown90[0].unknown00))) {
    isStopping_ = false;
    DisableBuffer();
    state_ = 9;
  }
}

Result VoiceHandle::EnableBuffer() {
  UpdateOutputParam(0.0f);
  if (!isPause_) {
    for (int i = 0; i < numSource_; i++) {
      if (nn::audio::IsVoiceValid(&unknown90[i].unknown00)) {
        nn::audio::SetVoicePlayState(&unknown90[i].unknown00, nn::audio::VoiceType::PlayState_Start);
      }
    }
  }
  return static_cast<Result>(0);
}

Result VoiceHandle::AcquireBuffer() {
  if (isPregap_) {
    if (SystemCorePlatform::GetSystemTime() - soundHandle_->unknown60 < soundHandle_->unknown68) {
      return static_cast<Result>(0);
    }
  }
  isPregap_ = false;
  unknown88 = 0;
  isAllocHWVoice_ = true;
  const WaveSource *wave = unknown002();
  unknown698 = static_cast<u64>(wave->dataInfo_.unknown14) * wave->unknown34.unknown0c;
  switch (wave->unknown34.unknown00) {
  case 1:
    numChannel_ = wave->unknown34.unknown01;
    numSource_ = 1;
    break;
  case WaveSource::unknown001_4:
    numChannel_ = wave->unknown34.unknown01;
    numSource_ = 1;
    break;
  case WaveSource::unknown001_3:
    numChannel_ = 1;
    numSource_ = wave->unknown34.unknown01;
    break;
  default:
    numChannel_ = 0;
    numSource_ = 0;
    break;
  }
  m_systemCore = static_cast<SystemCore *>(SoundCore::instance_);
  bool isAcquired = false;
  if (!wave->unknown19) {
    isAutoStop_ = true;
    nn::audio::SampleFormat format = nn::audio::SampleFormat_PcmInt8;
    if (wave->unknown34.unknown00 == WaveSource::unknown001_3) {
      format = nn::audio::SampleFormat_Adpcm;
    } else if (wave->unknown34.unknown04 == 16) {
      format = nn::audio::SampleFormat_PcmInt16;
    }
    for (int i = 0; i < numSource_; i++) {
      size_t contextSize = 0;
      const void *context = nullptr;
      const void *header = nullptr;
      if (format == nn::audio::SampleFormat_Adpcm) {
        const WaveSource::unknown002 *adpcm = wave->GetAdpcmHeader(i);
        header = adpcm;
        context = adpcm->unknown00 + 0x40;
        contextSize = 6;
      }
      isAcquired = nn::audio::AcquireVoiceSlot(&m_systemCore->unknown168, &unknown90[i].unknown00, static_cast<int>(wave->dataInfo_.unknown10 + 0.5f), numChannel_, format, 0, header, 0x20);
      if (isAcquired) {
        unknown90[i].unknownb4 = numChannel_;
        static_cast<SystemCore *>(SoundCore::instance_)->m_hWAllocVoiceCount += numChannel_;
        bool isLoop = wave->unknown44.unknown0c;
        nn::audio::WaveBuffer *buffer = &unknown90[i].unknown08[0];
        buffer->buffer = wave->GetDataAddress(i);
        buffer->bufferSize = wave->GetDataSize();
        buffer->startSampleOffset = 0;
        if (!isLoop) {
          buffer->endSampleOffset = wave->dataInfo_.unknown14;
          buffer->context = nullptr;
          buffer->shouldLoop = false;
          buffer->isEndOfStream = false;
          buffer->contextSize = 0;
          nn::audio::AppendWaveBuffer(&unknown90[i].unknown00, buffer);
        } else {
          int end = wave->unknown44.unknown00;
          buffer->context = nullptr;
          buffer->endSampleOffset = end;
          buffer->shouldLoop = false;
          buffer->isEndOfStream = false;
          buffer->contextSize = 0;
          nn::audio::AppendWaveBuffer(&unknown90[i].unknown00, buffer);
          unknown88++;
          buffer = &unknown90[i].unknown08[1];
          buffer->buffer = wave->GetDataAddress(i);
          buffer->bufferSize = wave->GetDataSize();
          buffer->startSampleOffset = wave->unknown44.unknown00;
          buffer->endSampleOffset = wave->unknown44.unknown04;
          buffer->context = const_cast<void *>(context);
          buffer->shouldLoop = true;
          buffer->isEndOfStream = false;
          buffer->contextSize = contextSize;
          nn::audio::AppendWaveBuffer(&unknown90[i].unknown00, buffer);
        }
        unknown88++;
        nn::audio::SetVoiceDestination(&m_systemCore->unknown168, &unknown90[i].unknown00, &m_systemCore->unknown260);
      }
    }
  } else {
    isAutoStop_ = false;
    isAcquired = nn::audio::IsVoiceValid(&unknown90[0].unknown00);
    if (isAcquired) {
      ReleaseBuffer();
    }
    nn::audio::SampleFormat format;
    switch (wave->unknown34.unknown00) {
    case 1:
      format = wave->unknown34.unknown04 == 16 ? nn::audio::SampleFormat_PcmInt16 : nn::audio::SampleFormat_PcmInt8;
      break;
    case WaveSource::unknown001_3:
      format = nn::audio::SampleFormat_Adpcm;
      break;
    case WaveSource::unknown001_4:
      format = nn::audio::SampleFormat_PcmInt16;
      break;
    default:
      format = nn::audio::SampleFormat_PcmInt16;
      break;
    }
    for (int i = 0; i < numSource_; i++) {
      const void *header = nullptr;
      size_t headerSize = 0;
      if (format == nn::audio::SampleFormat_Adpcm) {
        header = wave->GetAdpcmHeader(i);
        headerSize = 0x20;
      }
      u8 *buffer = static_cast<u8 *>(unknown658) + unknown670 * 3 * i;
      for (int j = 0; j < 3; j++) {
        unknown90[i].unknown98[j] = buffer + unknown670 * j;
      }
      isAcquired = nn::audio::AcquireVoiceSlot(&m_systemCore->unknown168, &unknown90[i].unknown00, static_cast<int>(wave->dataInfo_.unknown10 + 0.5f), numChannel_, format, 0, header, headerSize);
      if (isAcquired) {
        unknown90[i].unknownb4 = numChannel_;
        static_cast<SystemCore *>(SoundCore::instance_)->m_hWAllocVoiceCount += numChannel_;
        nn::audio::SetVoiceDestination(&m_systemCore->unknown168, &unknown90[i].unknown00, &m_systemCore->unknown260);
      }
    }
    if (isAcquired) {
      unknown660 = 0;
      unknown78 = &VoiceHandle::StreamingBufferProcess;
      unknown8c = 3;
      for (int i = 0; i < 3; i++) {
        AddStreamingBuffer();
      }
    }
  }
  isPlay_ = true;
  if (isAcquired) {
    soundHandle_->unknown59 = true;
    state_ = 13;
  } else {
    soundHandle_->unknown59 = false;
    state_ = 4;
  }
  return static_cast<Result>(0);
}

// Inferred role: value limited to a range; original name unknown.
static inline f32 unknown004(f32 value, f32 low, f32 high) { return value <= low ? low : (value > high ? high : value); }

// Inferred role: linear interpolation; original name unknown.
static inline f32 unknown005(f32 from, f32 to, f32 rate) { return (to - from) * rate + from; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: final mix channels of the sources for a source count. User: ssd::VoiceHandle::UpdateOutputParam (1.0.0: 0x710099a600). Tried without it (333 instructions in the game):
// the table in the user with a row pointer (335), a row reference (333, 24 register rows) or `unknown006[numSource_]` at each use (334 and 327): the address of the table is
// then formed after the test of the source count.
static inline const int *getSourceMixChannels(int numSource) {
  // Inferred role: final mix channels by source count; original name unknown.
  static const int unknown006[6][6] = {{0, 1}, {0, 1}, {0, 1, 2}, {0, 1, 4, 5}, {0, 1, 4, 5, 2}, {0, 1, 4, 5, 2, 3}};
  return unknown006[numSource];
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: sets the clamped volumes of the pan on two final mix channels. User: ssd::VoiceHandle::UpdateOutputParam (1.0.0: 0x710099a600), twice. With the pan gains computed by
// the user and passed in, the effect volume is the second operand of the products in the effect loops (8 rows left, over 576 orders of the arms) instead of the first.
static inline void setPanVolume(nn::audio::VoiceType *voice, SystemCore *const &core, f32 volume, f32 pan, int isStereo, const int *channels) {
  f32 right;
  f32 left;
  if (pan >= 0.0f) {
    left = unknown005(0.0f, 0.707945f, 1.0f - pan);
    right = unknown005(0.707945f, 1.0f, pan);
  } else {
    left = unknown005(0.707945f, 1.0f, -pan);
    right = unknown005(0.0f, 0.707945f, 1.0f + pan);
  }
  f32 rightVolume = volume * right;
  f32 leftVolume = unknown004(volume * left, 0.0f, 128.0f);
  rightVolume = unknown004(rightVolume, 0.0f, 128.0f);
  nn::audio::SetVoiceMixVolume(voice, &core->unknown260, leftVolume, 0, channels[0]);
  nn::audio::SetVoiceMixVolume(voice, &core->unknown260, rightVolume, isStereo, channels[1]);
}

void VoiceHandle::UpdateOutputParam(f32 deltaTime) {
  SoundHandle *handle = soundHandle_;
  if (handle == nullptr) {
    return;
  }
  SystemCore *core = static_cast<SystemCore *>(SoundCore::instance_);
  const SoundEntry *entry = handle->m_soundEntry;
  unknown6b4 = unknown6e8 * handle->unknown6c.unknown00;
  unknown6b8 = unknown6ec * handle->unknown84.unknown00 * handle->m_soundCategory.unknown08.unknown04 * unknown6d0.unknown00;
  unknown6bc = entry->m_soundParam.m_base.unknown14 + handle->unknown9c.unknown00;
  handle->unknownb4 = unknown6d0.unknown00;
  SoundActor *actor = soundHandle_->m_soundActor;
  if (actor != nullptr) {
    unknown6b4 *= actor->m_pitch;
    unknown6b8 *= actor->m_volume;
    unknown6bc += actor->unknown40;
  }
  unknown6b4 *= unknown6c4;
  unknown6b8 = unknown6f0 * unknown6b8;
  unknown6b8 *= unknown6b8;
  soundHandle_->unknownb8 = unknown6b8;
  soundHandle_->unknownbc = unknown6bc;
  if (nn::audio::IsVoiceValid(&unknown90[0].unknown00)) {
    f32 pitch = unknown6b4 * core->GetMasterPitch();
    f32 volume = unknown6b8 * core->GetMasterVolume();
    pitch = unknown004(pitch, 0.0625f, 16.0f);
    f32 angle = unknown6f4 * 3.1415927f / 180.0f;
    unknown6f8 = -cosf(angle);
    unknown6fc = 0.0f;
    unknown700 = sinf(angle);
    f32 pan = unknown004(unknown6f8 + unknown6bc, -1.0f, 1.0f);
    const int *channels = getSourceMixChannels(numSource_);
    if (numSource_ == 1) {
      nn::audio::SetVoicePitch(&unknown90[0].unknown00, pitch);
      int isStereo = numChannel_ != 1;
      setPanVolume(&unknown90[0].unknown00, m_systemCore, volume, pan, isStereo, channels);
      // Inferred role: final mix channels of each effect bus; original name unknown.
      static const int unknown007[2][2] = {{6, 7}, {8, 9}};
      for (int i = 0; i < 2; i++) {
        if (soundHandle_->m_effect[i].unknown00 && core->m_effectBusInfo[i].m_soundEffecter != nullptr && core->m_effectBusInfo[i].unknown00) {
          f32 effectVolume = soundHandle_->m_effect[i].unknown04.unknown00;
          setPanVolume(&unknown90[0].unknown00, m_systemCore, effectVolume, pan, isStereo, unknown007[i]);
        }
      }
    } else {
      for (int i = 0; i < numSource_; i++) {
        nn::audio::SetVoicePitch(&unknown90[i].unknown00, pitch);
        nn::audio::SetVoiceMixVolume(&unknown90[i].unknown00, &m_systemCore->unknown260, volume, 0, channels[i]);
      }
    }
  }
  unknown6d0.unknown004(deltaTime);
}

Result VoiceHandle::ReleaseBuffer() {
  if (nn::audio::IsVoiceValid(&unknown90[0].unknown00)) {
    for (int i = 0; i < numSource_; i++) {
      if (nn::audio::IsVoiceValid(&unknown90[i].unknown00)) {
        nn::audio::ReleaseVoiceSlot(&m_systemCore->unknown168, &unknown90[i].unknown00);
        SystemCore *core = static_cast<SystemCore *>(SoundCore::instance_);
        core->m_hWAllocVoiceCount -= unknown90[i].unknownb4;
        unknown90[i].unknownb4 = 0;
      }
    }
  }
  return static_cast<Result>(0);
}

Result VoiceHandle::SetPlayPositionImpl() {
  StreamController *stream = m_streamController;
  u64 position;
  if (stream == nullptr) {
    position = static_cast<u32>(unknown6a0.unknown00);
  } else {
    WaveSource *source = &stream->m_waveSource;
    if (unknown669 == 3) {
      position = source->TimeToSample(unknown6a0.unknown01) * source->unknown34.unknown0c;
    } else if (unknown669 == 2) {
      position = source->SampleToPosition(static_cast<u32>(unknown6a0.unknown00));
    } else {
      position = static_cast<u32>(unknown6a0.unknown00);
    }
  }
  state_ = 6;
  unknown88 = 0;
  unknown669 = 0;
  unknown668 = false;
  unknown688 = position;
  unknown690 = position;
  if (m_streamController != nullptr) {
    m_streamController->SetReadPosition(position);
  }
  return static_cast<Result>(1);
}

Result VoiceHandle::DisableBuffer() {
  if (nn::audio::IsVoiceValid(&unknown90[0].unknown00)) {
    SetHWVoiceState(nn::audio::VoiceType::PlayState_Stop);
    isStopped_ = true;
  }
  unknown668 = false;
  return static_cast<Result>(0);
}

void VoiceHandle::DeleteStream() {
  if (m_streamController != nullptr) {
    m_streamController->QuitStream();
    StreamController *stream = m_streamController;
    SoundMemory::allocator_->unknown001(stream);
    state_ = 1;
    m_streamController = nullptr;
  }
}

void VoiceHandle::StreamingBufferProcess() {
  for (int i = 0; i < numSource_; i++) {
    nn::audio::WaveBuffer *buffer = nn::audio::GetReleasedWaveBuffer(&unknown90[i].unknown00);
    if (i == 0 && buffer != nullptr) {
      unknown690 += buffer->bufferSize;
      unknown680 = 0;
      unknown8c++;
      unknown88--;
    }
  }
  if (unknown8c != 0) {
    AddStreamingBuffer();
  }
  unknown40 |= unknown88 == 0;
}

void VoiceHandle::SetHWVoiceState(nn::audio::VoiceType::PlayState state) {
  for (int i = 0; i < numSource_; i++) {
    if (nn::audio::IsVoiceValid(&unknown90[i].unknown00)) {
      // Original game bug: the requested state is ignored and every voice is stopped.
      nn::audio::SetVoicePlayState(&unknown90[i].unknown00, nn::audio::VoiceType::PlayState_Stop);
    }
  }
}

void VoiceHandle::NullBufferProcess() {}

void VoiceHandle::OneShotBufferProcess() {
  if (nn::audio::GetReleasedWaveBuffer(&unknown90[0].unknown00) != nullptr) {
    unknown88--;
  }
}

void VoiceHandle::LooppingBufferProcess() {}

void VoiceHandle::AddLooppingBuffer() { unknown88++; }

// The alignment test takes copySize first only with the divisor read before the source pointer (measured: without sourceCount, 12 orders of the three locals keep
// the other operand order or move the division).
u64 VoiceHandle::AddStreamingBuffer() {
  if (m_streamController->unknownf4) {
    return 0;
  }
  const WaveSource *source = unknown002();
  u64 size;
  if (source->unknown1a == WaveSource::unknown001_3) {
    u64 outSize;
    bool isMark;
    u64 total = unknown670 * numSource_;
    if (m_streamController->OutData(static_cast<u8 *>(adpcmSplitBuffer_), total, &outSize, &isMark) != 4) {
      return 0;
    }
    if (outSize == 0) {
      if (m_streamController->unknownf3) {
        m_streamController->unknownf4 = true;
        isAutoStop_ = true;
      }
      unknown3f = true;
      return 0;
    }
    if (outSize > total) {
      log_error(static_cast<Result>(-1), Debug::LogFlag::All, u"取得したデータサイズが異常 : retSize=%d", outSize);
      m_streamController->unknownf4 = true;
      isAutoStop_ = true;
      return 0;
    }
    u64 channelSize = outSize / numSource_;
    if (numSource_ > 0) {
      s32 channelSamples = channelSize / 8 * 14;
      s64 i = 0;
      do {
        u64 sourceCount = numSource_;
        const u64 *sourceBuffer = static_cast<const u64 *>(adpcmSplitBuffer_) + i * 2;
        u64 *destinationBuffer = static_cast<u64 *>(unknown90[i].unknown98[unknown660]);
        u64 copySize = outSize / sourceCount;
        if (((copySize | reinterpret_cast<u64>(sourceBuffer)) & 0xf) != 0 || (reinterpret_cast<u64>(destinationBuffer) & 0xf) != 0) {
          log_error(static_cast<Result>(-1), Debug::LogFlag::All, u"取得したデータサイズが異常 : copySize=%d, srcBuffer=%d, dstBuffer=%d", copySize, sourceBuffer, destinationBuffer);
          m_streamController->unknownf4 = true;
          isAutoStop_ = true;
          return 0;
        }
        for (u64 remain = copySize; remain != 0; remain -= 16) {
          destinationBuffer[0] = sourceBuffer[0];
          destinationBuffer[1] = sourceBuffer[1];
          sourceBuffer += numSource_ * 2;
          destinationBuffer += 2;
        }
        nn::audio::WaveBuffer *wave = &unknown90[i].unknown08[unknown660];
        wave->buffer = unknown90[i].unknown98[unknown660];
        wave->bufferSize = channelSize;
        wave->startSampleOffset = 0;
        wave->endSampleOffset = channelSamples;
        wave->shouldLoop = false;
        wave->isEndOfStream = true;
        wave->context = nullptr;
        wave->contextSize = 0;
        nn::audio::AppendWaveBuffer(&unknown90[i].unknown00, wave);
      } while (++i < numSource_);
    }
    unknown660 = unknown660 > 1 ? 0 : unknown660 + 1;
    unknown688 += outSize;
    size = outSize;
  } else {
    u64 outSize;
    bool isMark;
    u8 *buffer = static_cast<u8 *>(unknown90[0].unknown98[unknown660]);
    if (m_streamController->OutData(buffer, unknown670, &outSize, &isMark) != 4) {
      return 0;
    }
    if (outSize >= unknown670) {
      size = unknown670;
    } else {
      if (outSize == 0) {
        if (m_streamController->unknownf3) {
          m_streamController->unknownf4 = true;
          isAutoStop_ = true;
        } else {
          unknown3f = true;
        }
        return 0;
      }
      size = (outSize + 63) & ~static_cast<u64>(63);
      ClearMemory16(buffer + outSize, size - outSize);
    }
    s32 sampleCount = size / source->unknown34.unknown0c;
    nn::audio::WaveBuffer *wave = &unknown90[0].unknown08[unknown660];
    wave->buffer = buffer;
    wave->bufferSize = size;
    wave->startSampleOffset = 0;
    wave->endSampleOffset = sampleCount;
    wave->shouldLoop = false;
    wave->isEndOfStream = true;
    wave->context = nullptr;
    wave->contextSize = 0;
    nn::audio::AppendWaveBuffer(&unknown90[0].unknown00, wave);
    unknown660 = unknown660 > 1 ? 0 : unknown660 + 1;
    unknown688 += outSize;
  }
  unknown88++;
  unknown8c--;
  return size;
}

} // namespace ssd
