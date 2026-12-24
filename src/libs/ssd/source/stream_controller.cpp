#include "nn/diag.h"
#include <stddef.h>

#include "nn/codec.h"
#include "ssd/ssd_allocator.h"
#include "ssd/ssd_file_stream.h"
#include "ssd/ssd_io_stream.h"
#include "ssd/ssd_memory_buffer.h"
#include "ssd/ssd_sound_core.h"
#include "ssd/ssd_stream_buffer.h"
#include "ssd/ssd_stream_controller.h"
#include "ssd/ssd_text.h"
#include "ssd/ssd_wave_info.h"
#include "ssd/ssd_wave_source.h"
#include "types.h"

namespace ssd {
enum Result : long;

int StreamController::idCounter_ = 0;

// Inferred role: initial loop counts (no loops done, unlimited remaining); original name unknown.
// The pair is stored as one 64-bit constant right after the OpusDecoder constructor (0x710099f154).
static const StreamController::unknown001 unknown002 = {0, -1};

StreamController::StreamController()
    : unknownec(false), unknowned(false), unknownee(false), unknownef(false), unknownf0(false), unknownf1(false), unknownf3(false), unknownf4(false), unknownf5(false), unknownf6(false),
      unknownf7(false), unknownf8(0), unknown24c(unknown002) {
  unknowne8 = idCounter_;
  idCounter_++;
  unknown208 = 0;
  unknown1f8 = nullptr;
  unknown148 = nullptr;
  unknown138 = nullptr;
  unknown1b8 = nullptr;
  unknown1c0 = nullptr;
}

StreamController::~StreamController() {}

s64 StreamController::ResetStream() {
  unknownf8 = 4;
  return 0;
}

s64 StreamController::InitStream(WaveSource *source, u64 bufferSize, u64 size) {
  if (SoundCore::instance_->unknown11) {
    unknownf8 = 1;
    return 0;
  }
  if (!unknownef) {
    m_fileStream.Clear();
    m_streamBuffer.Alloc(bufferSize, SoundMemory::allocator_);
    m_memoryBuffer.Alloc(0x20000, 16, nullptr);
    m_waveSource.unknown19 = true;
    // The game calls TextRef::Set through the vtable (blr at 0x710099fc48); WaveSource::SetName writes the same call.
    static_cast<TextRef &>(m_waveSource.m_string).Set(source->m_string);
    unknownf8 = 4;
    unknownec = true;
    static_cast<SystemCore *>(SoundCore::instance_)->AddStreamController(this);
  }
  unknown1f8 = nullptr;
  unknown200 = size;
  unknown1b8 = nullptr;
  unknown1c0 = nullptr;
  unknown1f0 = 1;
  unknownef = true;
  unknown1e0 = 0.0;
  unknown1e8 = 0;
  unknown1ec = 0;
  return 0;
}

u32 StreamController::SampleToPosition(int sample) { return 0; }

void StreamController::SetReadPosition(u64 position) {
  if (unknownf0) {
    unknownf7 = true;
    unknownf1 = false;
    unknown208 = position;
    unknownf6 = true;
  }
}

int StreamController::PositionToFrame(u64 position) {
  if (unknown1c0 != nullptr) {
    for (int i = 0; i < unknown248; i++) {
      if (unknown1c0[i] <= position && position < unknown1c0[i + 1]) {
        return i;
      }
    }
  }
  return 0;
}

void StreamController::ExecAdpcmDecode() {}

void StreamController::ClearReadBuffer() { m_streamBuffer.Clear(); }

int StreamController::OutData(u8 *buffer, u64 size, u64 *outSize, bool *isMark) {
  switch (m_waveSource.unknown1a) {
  case 4:
    if (unknown1f0 == 1) {
      unknown1c8 = buffer;
      unknown1d0 = size >> (m_waveSource.unknown34.unknown01 == 1);
      unknown1d8 = 0;
      unknown1f0 = 2;
      *outSize = 0;
      return unknown1f0;
    }
    if (unknown1f0 == 4) {
      *outSize = unknown1d8;
      unknown1f0 = 1;
      return 4;
    }
    return unknown1f0;
  case 3:
    SoundCore::instance_->LockAudio();
    m_streamBuffer.OutData64(buffer, size, outSize, isMark);
    SoundCore::instance_->UnlockAudio();
    return 4;
  default:
    SoundCore::instance_->LockAudio();
    m_streamBuffer.OutData16(buffer, size, outSize, isMark);
    SoundCore::instance_->UnlockAudio();
    return 4;
  }
}

s64 StreamController::CloseStream() {
  if (unknownf5) {
    return 0;
  }
  unknownf1 = false;
  unknownee = true;
  unknownf8 = 3;
  return 1;
}

void StreamController::ExecCloseStream() {
  unknown148 = nullptr;
  unknown138 = nullptr;
  m_fileStream.Close();
  Allocator *allocator = SoundMemory::allocator_;
  if (unknown1b8 != nullptr) {
    Allocator::Block *block = allocator->GetMemoryBlock(unknown1b8);
    allocator->DeleteBufferImpl(block);
    unknown1b8 = nullptr;
  }
  if (unknown1c0 != nullptr) {
    Allocator::Block *block = allocator->GetMemoryBlock(unknown1c0);
    allocator->DeleteBufferImpl(block);
    unknown1c0 = nullptr;
  }
  unknown1f0 = 0;
  if (unknown1f8 != nullptr) {
    Allocator::Block *block = allocator->GetMemoryBlock(unknown1f8);
    allocator->DeleteBufferImpl(block);
    unknown1f8 = nullptr;
  }
  unknownf8 = 1;
  unknownec = false;
}

void StreamController::ExecSetPosition() {
  m_streamBuffer.Clear();
  if (unknown1f0 == 4) {
    unknown1f0 = 1;
  }
  unknownf1 = false;
  unknownf3 = false;
  unknownf4 = false;
  u64 dataSize = m_waveSource.dataInfo_.unknown08;
  u64 readPosition;
  switch (m_waveSource.unknown34.unknown00) {
  case WaveSource::unknown001_4: {
    int frame = 0;
    if (m_waveSource.unknown34.unknown0c != 0) {
      frame = unknown208 / m_waveSource.unknown34.unknown0c;
    }
    int index = frame / m_waveSource.unknown54.unknown08;
    if (index >= m_waveSource.unknown54.unknown14) {
      index = m_waveSource.unknown54.unknown14;
    }
    unknown1ec = index;
    readPosition = unknown1c0[index];
    break;
  }
  case WaveSource::unknown001_3:
    readPosition = (unknown208 & ~0xfULL) * m_waveSource.unknown34.unknown01;
    if (readPosition >= dataSize) {
      readPosition = dataSize;
    }
    break;
  default:
    readPosition = unknown208;
    if (readPosition >= dataSize) {
      readPosition = dataSize;
    }
    break;
  }
  if (unknown208 == dataSize) {
    unknownf1 = true;
    unknownf3 = true;
    unknownf4 = true;
  }
  unknown218 = readPosition;
  unknown208 = 0;
  unknownf6 = false;
  unknownf7 = false;
}

void StreamController::ExecOpenStream() {
  if (!unknownec) {
    return;
  }
  unknown218 = 0;
  unknown24c = unknown002;
  if (!unknownf0) {
    if (m_fileStream.Open(m_waveSource.m_string, IoStreamBase::OPEN_MODE_READ) < 0) {
      unknownf8 = -1;
      return;
    }
    if (m_waveSource.PreLoad(&m_fileStream, true) < 0) {
      m_fileStream.Close();
      return;
    }
    u64 channels = m_waveSource.unknown34.unknown01;
    unknownf2 = m_waveSource.unknown44.unknown0c;
    u64 readSize;
    switch (m_waveSource.unknown1a) {
    case 1: {
      unknown210 = m_waveSource.dataInfo_.unknown04;
      unknown220 = m_waveSource.dataInfo_.unknown08;
      if (m_waveSource.unknown44.unknown0c) {
        unknown228 = static_cast<u64>(m_waveSource.unknown44.unknown00) * m_waveSource.unknown34.unknown0c;
        unknown230 = static_cast<u64>(m_waveSource.unknown44.unknown04) * m_waveSource.unknown34.unknown0c;
      } else {
        unknown228 = 0;
        unknown230 = m_waveSource.dataInfo_.unknown08;
      }
      unknown238 = m_waveSource.dataInfo_.unknown08;
      unknown138 = channels == 1 ? &StreamBuffer::InData16 : &StreamBuffer::InData32;
      unknown148 = nullptr;
      break;
    }
    case 3: {
      unknown1f8 = static_cast<SystemCore *>(SoundCore::instance_)->AllocAudioDataBuffer(channels << 7);
      m_fileStream.Read(channels << 7, unknown1f8, &readSize);
      m_waveSource.unknown90 = static_cast<const WaveSource::unknown002 *>(unknown1f8);
      unknown210 = m_waveSource.dataInfo_.unknown04;
      unknown220 = m_waveSource.dataInfo_.unknown08;
      unknown244 = m_waveSource.unknown54.unknown10;
      unknown240 = m_waveSource.unknown54.unknown0c;
      unknown228 = m_waveSource.unknown54.unknown0c * channels * 16;
      unknown230 = m_waveSource.unknown54.unknown10 * channels * 16;
      unknown248 = m_waveSource.unknown54.unknown14;
      unknown238 = m_waveSource.unknown54.unknown14 * channels * 16;
      unknown138 = &StreamBuffer::InData64;
      unknown148 = &StreamController::ExecAdpcmDecode;
      break;
    }
    case 4: {
      Allocator *allocator = SoundMemory::allocator_;
      Allocator::Block *block = allocator->NewBufferImpl(m_waveSource.unknown54.unknown04, 1, 16);
      u32 *table = block != nullptr ? static_cast<u32 *>(block->unknown08) : nullptr;
      nn::codec::OpusDecoder &decoder = unknown188;
      unknown1c0 = table;
      m_fileStream.Read(m_waveSource.unknown54.unknown04, table, &readSize);
      int sampleRate = static_cast<int>(m_waveSource.dataInfo_.unknown10 + 0.5f);
      block = allocator->NewBufferImpl(decoder.GetWorkBufferSize(sampleRate, channels), 8, 16);
      unknown1b8 = block != nullptr ? block->unknown08 : nullptr;
      NN_ABORT_UNLESS(nn::diag::detail::NotNullImpl(reinterpret_cast<u64>(unknown1b8)));
      NN_ABORT_UNLESS(decoder.Initialize(sampleRate, channels, unknown1b8, decoder.GetWorkBufferSize(sampleRate, channels)) == 0);
      unknown218 = unknown1c0[0];
      unknown210 = m_waveSource.dataInfo_.unknown04;
      unknown220 = m_waveSource.dataInfo_.unknown08;
      unknown1ec = 0;
      unknown244 = m_waveSource.unknown54.unknown10;
      unknown240 = m_waveSource.unknown54.unknown0c;
      unknown248 = m_waveSource.unknown54.unknown14;
      unknown228 = unknown1c0[m_waveSource.unknown54.unknown0c];
      unknown230 = unknown1c0[m_waveSource.unknown54.unknown10];
      unknown238 = unknown1c0[m_waveSource.unknown54.unknown14];
      unknown138 = &StreamBuffer::InData8;
      unknown148 = &StreamController::ExecOpusDecode;
      break;
    }
    }
    unknownf0 = true;
  }
  unknowned = false;
  unknownf1 = false;
  unknownf3 = false;
  unknownf4 = false;
  if (unknownf6) {
    ExecSetPosition();
  }
  ExecReadStream(&StreamBuffer::InData64);
  if (unknownf8 != 3) {
    unknownf8 = 6;
  }
}

void StreamController::Execution() {
  switch (unknownf8) {
  case 3:
    ExecCloseStream();
    break;
  case 4:
    ExecOpenStream();
    break;
  case 6:
    if (unknownf6) {
      ExecSetPosition();
    }
    if (unknown138) {
      ExecReadStream(unknown138);
    }
    break;
  }
  if (unknown148) {
    (this->*unknown148)();
  }
  if (unknownee) {
    unknownf8 = 3;
    unknownee = false;
  }
}

s64 StreamController::QuitStream() {
  unknownef = false;
  unknownf8 = 0;
  static_cast<SystemCore *>(SoundCore::instance_)->RemoveStreamController(this);
  m_memoryBuffer.Free();
  m_streamBuffer.Free();
  m_fileStream.Close();
  m_waveSource.Quit();
  return 0;
}

void StreamController::ExecReadStream(Result (StreamBuffer::*read)(const void *data, u64 size, bool mark)) {
  if (unknownf6) {
    return;
  }
  if (m_streamBuffer.m_dataSize >= 0x20000) {
    unknownf1 = true;
  }
  SoundCore::instance_->LockAudio();
  u64 freeSize = m_streamBuffer.m_bufferSize - m_streamBuffer.m_dataSize;
  SoundCore::instance_->UnlockAudio();
  if (freeSize >= 0x10000 && !unknownf6) {
    u64 remain = unknown230 - unknown218;
    if (remain == 0) {
      if (!unknownf2 && !unknownf3) {
        unknownf1 = true;
      }
      unknownf3 = true;
    } else {
      u64 size = freeSize;
      if (remain <= freeSize) {
        size = remain;
      }
      if (size > 0x20000) {
        size = 0x20000;
      }
      bool mark;
      if (unknown24c.unknown00 == 0) {
        mark = false;
      } else {
        mark = unknown228 == unknown218;
      }
      u64 offset = unknown210 + unknown218;
      u64 readSize;
      m_fileStream.GetData(offset, size, m_memoryBuffer.unknown08, &readSize);
      if (!unknownf6) {
        SoundCore::instance_->LockAudio();
        (m_streamBuffer.*read)(m_memoryBuffer.unknown08, size, mark);
        SoundCore::instance_->UnlockAudio();
        unknown218 += size;
        if (unknownf2 && unknown24c.unknown04 != 0 && unknown218 >= unknown230) {
          unknown24c.unknown00++;
          unknown218 = unknown228;
          if (unknown24c.unknown04 > 0) {
            unknown24c.unknown04--;
          }
        }
      }
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: decodes Opus frames into the output buffer until it is full; returns true when a decode fails. User: ExecOpusDecode (0x710099fd34). Tried: the loop written in ExecOpusDecode, 118 instructions
// against 119 (the four exits of the loop do not join); this helper reading m_streamBuffer and unknown188 itself, 119 with 3 register rows.
inline bool StreamController::decodeFrames(StreamBuffer &buffer, nn::codec::OpusDecoder &decoder, u8 *&output, int &frame, size_t frameSize, u64 remain) {
  size_t consumed;
  int sampleCount;
  u8 input[0x400];
  bool isMark;
  u64 inputSize;
  do {
    int size = unknown1c0[frame + 1] - unknown1c0[frame];
    buffer.OutData8(input, size, &inputSize, &isMark);
    if (inputSize == 0) {
      break;
    }
    if (decoder.DecodeInterleaved(&consumed, &sampleCount, reinterpret_cast<s16 *>(output), frameSize, input, size) != 0) {
      return true;
    }
    output += frameSize;
    frame++;
    if (unknownf2) {
      if (frame >= unknown244) {
        frame = unknown240;
      }
    } else if (frame >= m_waveSource.unknown54.unknown14) {
      break;
    }
    remain -= static_cast<int>(frameSize);
  } while (remain != 0);
  return false;
}

void StreamController::ExecOpusDecode() {
  if (unknownf7 || unknownf6) {
    unknown1f0 = 1;
    return;
  }
  if ((unknown1f0 & ~1) != 2) {
    return;
  }
  int frame = unknown1ec;
  if (frame >= m_waveSource.unknown54.unknown14) {
    unknown1d8 = 0;
    unknown1f0 = 4;
    return;
  }
  f64 startTime = SystemCorePlatform::GetSystemTime();
  unknown1f0 = 3;
  size_t frameSize = m_waveSource.unknown54.unknown08 * m_waveSource.unknown34.unknown01 * sizeof(s16);
  u8 *output = unknown1c8;
  u64 remain = unknown1d0 / frameSize * frameSize;
  if (remain != 0 && decodeFrames(m_streamBuffer, unknown188, output, frame, frameSize, remain)) {
    unknown1f0 = 1;
  }
  unknown1d8 = output - unknown1c8;
  unknown1e0 = SystemCorePlatform::GetSystemTime() - startTime;
  unknown1e8 = frame - unknown1ec;
  unknown1ec = frame;
  unknown1f0 = unknownf7 == false || unknownf6 == false ? 4 : 1;
}

u64 StreamController::SizeToReadPosition(u64 size) {
  if (m_waveSource.unknown34.unknown00 == WaveSource::unknown001_3) {
    return m_waveSource.unknown34.unknown01 * (size & ~0xfULL);
  }
  if (m_waveSource.unknown34.unknown00 == WaveSource::unknown001_4) {
    int frame = 0;
    if (m_waveSource.unknown34.unknown0c != 0) {
      frame = size / m_waveSource.unknown34.unknown0c;
    }
    int index = frame / m_waveSource.unknown54.unknown08;
    unknown1ec = index;
    size = unknown1c0[index];
  }
  return size;
}

u32 StreamController::PlayTimeToPosition(f32 time) {
  int index = static_cast<int>(m_waveSource.dataInfo_.unknown10 * time) / m_waveSource.unknown54.unknown08;
  if (index > m_waveSource.unknown54.unknown14) {
    index = m_waveSource.unknown54.unknown14;
  }
  return unknown1c0[index];
}

template List<StreamController>::Node::~Node();

} // namespace ssd
