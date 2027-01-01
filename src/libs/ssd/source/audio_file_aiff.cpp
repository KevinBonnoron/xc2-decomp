#include <string.h>

#include "ssd/ssd_audio_file.h"
#include "ssd/ssd_buffer.h"
#include "ssd/ssd_debug.h"
#include "ssd/ssd_extended_float.h"
#include "ssd/ssd_io_stream.h"
#include "ssd/ssd_text.h"
#include "ssd/ssd_wave_info.h"
#include "types.h"

namespace ssd {

// The game defines BufferBase::GetData, Read and ReadValue in this unit (0x71009a5210, right before AudioFileAiff::Open) and ReadAiffMarker inlines them.
void BufferBase::GetData(u64 size, u64 offset, void *buffer) { memcpy(buffer, unknown00 + offset, size); }

long BufferBase::Read(u64 size, void *buffer) {
  u64 newPosition = unknown10 + size;
  if (newPosition > unknown08) {
    log_message("%s : newPosi > dataSize  newPosi=0x%x\n", __FUNCTION__, static_cast<u32>(newPosition));
    return unknown10;
  }
  memcpy(buffer, unknown00 + unknown10, size);
  unknown10 += size;
  return unknown10;
}

u32 BufferBase::ReadValue(u64 size) {
  u64 newPosition = unknown10 + size;
  if (newPosition > unknown08) {
    log_message("BufferClass::ReadBuffer() : access over !\n");
    return unknown10;
  }
  u8 *data = unknown00 + unknown10;
  unknown10 = newPosition;
  u32 value = 0;
  for (u64 i = 0; i < size; i++, data++) {
    value |= *data << (i * 8);
  }
  return value;
}

struct unknown003 {
  AudioChunk m_audioChunk; // Inferred role: chunk header converted to host order; original member name unknown.
  u32 unknown08;           // Inferred role: sound data offset; original member name unknown.
  u32 unknown0c;           // Inferred role: sound data block size; original member name unknown.
};

static_assert(sizeof(unknown003) == 0x10, "");

Result AudioFileAiff::Open(IoStreamBase *stream) {
  m_ioStreamBase = stream;
  return static_cast<Result>(0);
}

Result AudioFileAiff::Close() {
  m_ioStreamBase = nullptr;
  return static_cast<Result>(0);
}

void AudioFileAiff::SetPositionBySample(u64 sample) {}

Result AudioFileAiff::PreLoad() {
  if (!m_ioStreamBase->IsOpen()) {
    return static_cast<Result>(-1);
  }
  unknown002 header;
  m_ioStreamBase->Read(sizeof(header), &header, nullptr);
  if (header.unknown00 != 0x4d524f46 || header.unknown08 != 0x46464941) {
    return static_cast<Result>(-1);
  }
  u64 checkSize = static_cast<u64>(unknown004(header.unknown04)) + 8;
  u64 fileSize;
  m_ioStreamBase->GetSize(&fileSize);
  if (fileSize != checkSize) {
    log_message(u"Error : FileSize != CheckSize\n");
    return static_cast<Result>(-1);
  }
  unknown34.unknown00 = 1;
  u64 position;
  while (m_ioStreamBase->GetPosition(&position) == 0 && position < fileSize) {
    AudioChunk chunk;
    m_ioStreamBase->Read(8, &chunk, nullptr);
    switch (unknown004(chunk.unknown00)) {
    case 0x434f4d4d:
      ReadAiffCommon(&chunk);
      break;
    case 0x494e5354:
      ReadAiffInstrument(&chunk);
      break;
    case 0x4d41524b:
      ReadAiffMarker(&chunk);
      break;
    case 0x53534e44:
      ReadAiffSound(&chunk);
      break;
    default: {
      u32 size = unknown004(chunk.unknown04);
      m_ioStreamBase->Seek(IoStreamBase::SEEK_MODE_CURRENT, size, nullptr);
      break;
    }
    }
  }
  CheckAiffLoopPosition();
  SetPositionBySample(0);
  return static_cast<Result>(0);
}

void AudioFileAiff::ReadAiffCommon(AudioChunk *chunk) {
  u32 size = unknown004(chunk->unknown04);
  m_ioStreamBase->Read(size, &unknowna8, nullptr);
  // All fields are read before the format is set: with the setters called on the fields directly, PreLoad (0x71009a5370), which inlines this function,
  // loads the frame count before the multiply (8 differing registers).
  const u16 channels = unknowna8.unknown001();
  const s16 bits = unknown010(unknowna8.unknown06);
  u32 frames;
  memcpy(&frames, unknowna8.unknown02, sizeof(frames));
  dataInfo_.unknown14 = unknown004(frames);
  // The game loads the five halfwords separately (0x71009a57e4 to 0x71009a57f8). A loop or a direct memcpy gives 41 instructions instead of 47.
  const u16 *words = unknowna8.unknown08;
  const u16 value[5] = {words[0], words[1], words[2], words[3], words[4]};
  unknown34.unknown002(channels);
  unknown34.unknown001(bits);
  ExtendedFloat rate;
  memcpy(rate.unknown00, value, sizeof(value));
  dataInfo_.unknown10 = rate.FP80toFP64();
}

void AudioFileAiff::ReadAiffSound(AudioChunk *chunk) {
  unknown003 sound;
  m_ioStreamBase->Read(8, &sound.unknown08, nullptr);
  sound.m_audioChunk.unknown00 = unknown004(chunk->unknown00);
  sound.m_audioChunk.unknown04 = unknown004(chunk->unknown04);
  u64 position;
  m_ioStreamBase->GetPosition(&position);
  u32 offset = position + sound.unknown08;
  u32 size = sound.m_audioChunk.unknown04 - 8;
  dataInfo_.unknown04 = offset;
  dataInfo_.unknown08 = size;
  m_ioStreamBase->Seek(IoStreamBase::SEEK_MODE_CURRENT, size, nullptr);
}

void AudioFileAiff::ReadAiffMarker(AudioChunk *chunk) {
  u32 size = unknown004(chunk->unknown04);
  m_ioStreamBase->Read(size, &unknowna8, nullptr);
  BufferBase buffer;
  buffer.unknown00 = reinterpret_cast<u8 *>(&unknowna8);
  buffer.unknown08 = sizeof(unknowna8);
  buffer.unknown10 = sizeof(unknowna8.unknown00);
  int count = unknowna8.unknown001();
  for (int i = 0; i < count; i++) {
    u16 id;
    buffer.Read(2, &id);
    u32 position;
    buffer.Read(4, &position);
    u8 length = buffer.ReadValue(1);
    id = unknown010(id);
    char pstring[0x100];
    pstring[0] = length;
    if (length != 0) {
      buffer.Read(static_cast<u8>(length + (~length & 1)), &pstring[1]);
    }
    position = unknown004(position);
    char name[0x100];
    name[0] = length;
    if (pstring[0] != 0) {
      const char *source = &pstring[1];
      char *destination = &name[1];
      while ((*destination++ = *source++) != 0) {
      }
    }
    AudioMarker *marker = new AudioMarker;
    marker->unknown18 = id;
    marker->unknown1c = position;
    marker->unknown20.Set(name);
    m_audioMarkerList.PushBack(marker);
  }
}

// The game reads the 20 bytes behind the chunk header onto the stack at 8 (ReadAiffSound does the same with its 8 bytes), copies the two loop records as
// 6 byte units (0x71009a5b54 to 0x71009a5b70) and byte swaps their six halfwords in place; 0x71009a5b20, 47 instructions, the chunk argument is unused.
// The swap of one halfword is the helper `unknown010` (six uses, like the 32 bit `unknown004`); the six swaps written out match as well (47 instructions),
// a helper that swaps a whole loop record gives 49 instructions with 18 differing lines.
void AudioFileAiff::ReadAiffInstrument(AudioChunk *chunk) {
  unknown007 instrument;
  m_ioStreamBase->Read(0x14, &instrument.unknown08, nullptr);
  unknown98.unknown00 = instrument.unknown10;
  unknown98.unknown06 = instrument.unknown16;
  unknown98.unknown00.unknown00 = unknown010(unknown98.unknown00.unknown00);
  unknown98.unknown00.unknown02 = unknown010(unknown98.unknown00.unknown02);
  unknown98.unknown00.unknown04 = unknown010(unknown98.unknown00.unknown04);
  unknown98.unknown06.unknown00 = unknown010(unknown98.unknown06.unknown00);
  unknown98.unknown06.unknown02 = unknown010(unknown98.unknown06.unknown02);
  unknown98.unknown06.unknown04 = unknown010(unknown98.unknown06.unknown04);
}

void AudioFileAiff::CheckAiffLoopPosition() {
  unknown44.unknown04 = dataInfo_.unknown14;
  unknown44.unknown00 = 0;
  unknown44.unknown08 = 0;
  unknown44.unknown0a = 0;
  unknown44.unknown0c = false;
  if (m_audioMarkerList.unknown002() != m_audioMarkerList.unknown003() && (unknown98.unknown00.unknown02 != 0 || unknown98.unknown00.unknown04 != 0)) {
    AudioMarker *begin = m_audioMarkerList.GetMarkerDataByID(unknown98.unknown00.unknown02);
    if (begin != nullptr) {
      AudioMarker *end = m_audioMarkerList.GetMarkerDataByID(unknown98.unknown00.unknown04);
      if (end != nullptr) {
        u32 start = begin->unknown1c;
        u32 stop = end->unknown1c;
        unknown44.unknown00 = start;
        unknown44.unknown04 = stop;
        unknown44.unknown08 = unknown98.unknown00.unknown02;
        unknown44.unknown0a = unknown98.unknown00.unknown04;
        unknown44.unknown0c = true;
      }
    }
  }
}

} // namespace ssd
