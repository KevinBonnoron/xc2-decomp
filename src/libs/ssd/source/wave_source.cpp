#include <stddef.h>

#include "ssd/ssd_audio_file.h"
#include "ssd/ssd_io_stream.h"
#include "ssd/ssd_sound.h"
#include "ssd/ssd_sound_core.h"
#include "ssd/ssd_text.h"
#include "ssd/ssd_wave_info.h"
#include "ssd/ssd_wave_source.h"
#include "types.h"

namespace ssd {
enum Result : long;

WaveSource::WaveSource()
    : Object(ObjectType::WAVE_SOURCE), unknown18(false), unknown19(false), unknown1a(0), unknown6c(0), unknown70(nullptr), unknown78(0), unknown80(nullptr), unknown88(0), unknown90(nullptr),
      unknown98(nullptr) {}

WaveSource::~WaveSource() { Quit(); }

Result WaveSource::Quit() {
  unknown80 = nullptr;
  unknown88 = 0;
  unknown70 = nullptr;
  unknown78 = 0;
  if (unknown98 != nullptr) {
    static_cast<SystemCore *>(SoundCore::instance_)->FreeAudioDataBuffer(unknown98);
    unknown98 = nullptr;
  }
  m_string.FreeImpl();
  return static_cast<Result>(0);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// The adpcm headers follow the file header.
static inline const WaveSource::unknown002 *getAdpcmTable(u8 format, const WaveSource::unknown003 *header) {
  return format == WaveSource::unknown001_3 ? reinterpret_cast<const WaveSource::unknown002 *>(header + 1) : nullptr;
}

Result WaveSource::Init(void *data, size_t size) {
  unknown19 = false;
  unknown6c = 0;
  unknown70 = static_cast<unknown003 *>(data);
  unknown78 = size;
  return PreLoadData(data, size);
}

Result WaveSource::PreLoadData(void *data, size_t size) {
  MemoryStream stream;
  Result result = static_cast<Result>(stream.Open(data, size, IoStreamBase::OPEN_MODE_READ));
  if (result >= 0) {
    result = PreLoad(&stream, false);
  }
  stream.Close();
  return result;
}

Result WaveSource::PreLoad(IoStreamBase *stream, bool isStream) {
  MediaFileType fileType;
  Result result = MediaContentsHeader::CheckFileType(stream, &fileType);
  if (result < 0) {
    return result;
  }
  u8 buffer[0x100];
  AudioFileBase *file = AudioFileBase::CreateFileBase(fileType, buffer);
  if (file == nullptr) {
    return static_cast<Result>(-1);
  }
  file->Open(stream);
  file->PreLoad();
  unknown1a = file->unknown34.unknown00;
  dataInfo_ = file->dataInfo_;
  unknown34 = file->unknown34;
  unknown44 = file->unknown44;
  unknown54 = file->unknown54;
  AudioFileBase::CloseFileBase(&file);
  if (isStream) {
    unknown18 = true;
    return static_cast<Result>(0);
  }
  if (dataInfo_.unknown0c != 0) {
    return static_cast<Result>(-1);
  }
  unknown90 = getAdpcmTable(unknown34.unknown00, unknown70);
  u64 size = dataInfo_.unknown08;
  u8 *data = reinterpret_cast<u8 *>(unknown70) + dataInfo_.unknown04;
  if ((reinterpret_cast<u64>(data) & 0x3f) != 0) {
    data = static_cast<u8 *>(static_cast<SystemCore *>(SoundCore::instance_)->AllocAudioDataBuffer(size));
    if (data == nullptr) {
      return static_cast<Result>(-1);
    }
    unknown98 = data;
    stream->GetData(dataInfo_.unknown04, size, data, nullptr);
  }
  unknown80 = data;
  unknown88 = size;
  unknown18 = true;
  return static_cast<Result>(0);
}

u64 WaveSource::TimeToSample(f32 time) const {
  f32 sample = dataInfo_.unknown10 * time;
  if (unknown34.unknown00 == unknown001_3) {
    sample = (sample * 8.0f) / 14.0f;
  }
  return static_cast<u64>(sample);
}

const WaveSource::unknown002 *WaveSource::GetAdpcmHeader(int index) const {
  if (unknown90 != nullptr) {
    return &unknown90[index];
  }
  return nullptr;
}

u8 *WaveSource::GetDataAddress(int index) const {
  u32 offset = 0;
  if (unknown34.unknown00 == unknown001_3) {
    offset = unknown70->unknown60[index];
  }
  return unknown80 + offset;
}

size_t WaveSource::GetDataSize() const {
  if (unknown34.unknown00 == unknown001_3) {
    return unknown70->unknown34;
  }
  return dataInfo_.unknown08;
}

Result WaveSource::InitWithFile(const TextRef &name) {
  unknown19 = true;
  static_cast<TextRef &>(m_string).Set(name);
  unknown70 = nullptr;
  unknown78 = 0;
  return static_cast<Result>(0);
}

u64 WaveSource::SampleToPosition(u32 sample) const {
  u64 position = sample;
  if (unknown34.unknown00 == unknown001_3) {
    return position * 16 / 28;
  }
  return unknown34.unknown0c * position;
}

void WaveSource::SetName(const TextRef &text) { static_cast<TextRef &>(m_string).Set(text); }

} // namespace ssd
