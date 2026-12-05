#include <stddef.h>

#include "ssd/ssd_audio_file.h"
#include "ssd/ssd_buffer.h"
#include "ssd/ssd_io_stream.h"
#include "types.h"

namespace ssd {

struct unknown003 {
  AudioChunk m_audioChunk; // Inferred role: RIFF chunk header; original member name unknown.
  u16 unknown08;           // Inferred role: wave format tag; original member name unknown.
  u16 unknown0a;           // Inferred role: channel count; original member name unknown.
  u32 unknown0c;           // Inferred role: sample rate; original member name unknown.
  u8 _10[0x16 - 0x10];
  u16 unknown16; // Inferred role: bits per sample; original member name unknown.
  u8 _18[0x24 - 0x18];
  u32 unknown24; // Inferred role: loop count; original member name unknown.
  u8 _28[0x34 - 0x28];
  u32 unknown34; // Inferred role: loop start; original member name unknown.
  u32 unknown38; // Inferred role: loop end; original member name unknown.
  u8 _3c[0x220 - 0x3c];
};

static_assert(offsetof(unknown003, unknown08) == 0x8, "");
static_assert(offsetof(unknown003, unknown16) == 0x16, "");
static_assert(offsetof(unknown003, unknown24) == 0x24, "");
static_assert(offsetof(unknown003, unknown38) == 0x38, "");
static_assert(sizeof(unknown003) == 0x220, "");

struct unknown005 {
  AudioChunk m_audioChunk; // Inferred role: RIFF chunk header; original member name unknown.
  u16 unknown08;           // Inferred role: wave format tag; original member name unknown.
  u16 unknown0a;           // Inferred role: channel count; original member name unknown.
  u32 unknown0c;           // Inferred role: sample rate; original member name unknown.
  u32 unknown10;           // Inferred role: bytes per second; original member name unknown.
  u16 unknown14;           // Inferred role: block align; original member name unknown.
  u16 unknown16;           // Inferred role: bits per sample; original member name unknown.
};

static_assert(sizeof(unknown005) == 0x18, "");

Result AudioFileWave::Open(IoStreamBase *stream) {
  m_ioStreamBase = stream;
  return static_cast<Result>(0);
}

Result AudioFileWave::Close() {
  if (unknown1b) {
    u64 size;
    m_ioStreamBase->GetSize(&size);
    m_ioStreamBase->Seek(IoStreamBase::SEEK_MODE_BEGIN, 0, nullptr);
    unknown002 header;
    header.unknown00 = 0x46464952;
    header.unknown04 = static_cast<u32>(size) - 8;
    header.unknown08 = 0x45564157;
    m_ioStreamBase->Write(0xc, &header, nullptr);
  }
  AudioFileBase::Close();
  return static_cast<Result>(0);
}

void AudioFileWave::SetPositionBySample(u64 sample) {
  u64 position = unknown20 + sample;
  m_ioStreamBase->Seek(IoStreamBase::SEEK_MODE_BEGIN, position, nullptr);
}

// The game reads the chunk size as a 64 bit local (u64 size, like ReadWaveSound; 0x710099e53c ldr w1 zero extended): with a u32 local or none the vtable slot load (0x710099e544)
// is scheduled right after the vtable load (1 differing row, 29 instructions both ways). The first three statements after the read use the old bits per sample member:
// 0x710099e554 loads unknown38 before the store of the new one and 0x710099e568 stores the derived pair at 0x3c, then 0x710099e578 stores the pair again from the new value.
void AudioFileWave::ReadWaveInfo(AudioChunk *chunk) {
  u64 size = chunk->unknown04;
  unknown003 *buffer = static_cast<unknown003 *>(unknown10);
  m_ioStreamBase->Read(size, &buffer->unknown08, nullptr);
  u16 channels = buffer->unknown0a;
  unknown35 = channels;
  unknown3c = unknown38 >> 3;
  unknown40 = (channels & 0xff) * unknown3c;
  unknown38 = buffer->unknown16;
  unknown3c = unknown38 >> 3;
  unknown40 = unknown35 * unknown3c;
  unknown2c = buffer->unknown0c;
}

void AudioFileWave::ReadWaveSound(AudioChunk *chunk) {
  u64 position;
  m_ioStreamBase->GetPosition(&position);
  u64 size = chunk->unknown04;
  unknown20 = position;
  unknown24 = size;
  u64 skip = size + (size & 1);
  m_ioStreamBase->Seek(IoStreamBase::SEEK_MODE_CURRENT, skip, nullptr);
}

void AudioFileWave::ReadWaveLoopPosition(AudioChunk *chunk) {
  unknown003 *buffer = static_cast<unknown003 *>(unknown10);
  if (buffer != nullptr) {
    m_ioStreamBase->Read(chunk->unknown04, &buffer->unknown08, nullptr);
    if (buffer->unknown24 != 0) {
      u32 start = buffer->unknown34;
      u32 end = buffer->unknown38;
      unknown4c = 1;
      unknown4e = 2;
      unknown44 = start;
      unknown48 = end;
      unknown50 = start != end;
    }
  }
}

Result AudioFileWave::PreSave() {
  unknown002 header;
  header.unknown00 = 0x46464952;
  header.unknown04 = 0;
  header.unknown08 = 0x45564157;
  m_ioStreamBase->Write(0xc, &header, nullptr);
  unknown005 format;
  format.m_audioChunk.unknown00 = 0x20746d66;
  format.m_audioChunk.unknown04 = 0x10;
  format.unknown08 = 1;
  format.unknown0a = unknown35;
  format.unknown0c = static_cast<u32>(unknown2c);
  format.unknown10 = unknown40 * format.unknown0c;
  format.unknown14 = unknown40;
  format.unknown16 = unknown38;
  m_ioStreamBase->Write(0x18, &format, nullptr);
  if (unknown50) {
    unknown003 loop;
    ClearMemory8(&loop, 0x44);
    loop.m_audioChunk.unknown00 = 0x6c706d73;
    loop.m_audioChunk.unknown04 = 0x3c;
    loop.unknown24 = 1;
    loop.unknown34 = unknown44;
    loop.unknown38 = unknown48;
    m_ioStreamBase->Write(0x44, &loop, nullptr);
  }
  return static_cast<Result>(0);
}

Result AudioFileWave::SaveAudioData(const s16 *data, int count) {
  u32 size = unknown40 * count;
  AudioChunk chunk;
  chunk.unknown00 = 0x61746164;
  chunk.unknown04 = size;
  m_ioStreamBase->Write(8, &chunk, nullptr);
  u64 position;
  m_ioStreamBase->GetPosition(&position);
  unknown20 = position;
  WriteBySamples(data, count);
  return static_cast<Result>(0);
}

} // namespace ssd
