#include <stddef.h>
#include <stdio.h>

#include "ssd/ssd_audio_file.h"
#include "ssd/ssd_buffer.h"
#include "ssd/ssd_debug.h"
#include "ssd/ssd_io_stream.h"
#include "ssd/ssd_wave_info.h"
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
  u64 position = dataInfo_.unknown04 + sample;
  m_ioStreamBase->Seek(IoStreamBase::SEEK_MODE_BEGIN, position, nullptr);
}

// The locals are declared in this order for the game's frame layout; the second GetSize result (0x710099e288) is not used, and the zeroing of the chunk stays two 32 bit stores
// (`AudioChunk chunk = {}` is one 64 bit store and GVN then widens the loads of the tag and the size into one).
Result AudioFileWave::PreLoad() {
  if (!m_ioStreamBase->IsOpen()) {
    return static_cast<Result>(-1);
  }
  unknown002 header;
  u64 totalSize;
  u64 fileSize;
  u64 headerSize;
  u64 position;
  m_ioStreamBase->GetSize(&fileSize);
  dataInfo_.fileSize_ = fileSize;
  m_ioStreamBase->Read(0xc, &header, &headerSize);
  m_ioStreamBase->GetSize(&totalSize);
  dataInfo_.unknown04 = 0;
  dataInfo_.unknown08 = 0;
  unknown34.unknown00 = 1;
  dataInfo_.unknown14 = 0;
  unknown44.unknown00 = 0;
  unknown44.unknown04 = 0;
  unknown44.unknown08 = 0;
  unknown44.unknown0a = 0;
  unknown44.unknown0c = false;
  NewReadBuffer(0x400);
  m_ioStreamBase->GetPosition(&position);
  while (position < dataInfo_.fileSize_) {
    AudioChunk chunk;
    chunk.unknown00 = 0;
    chunk.unknown04 = 0;
    m_ioStreamBase->Read(8, &chunk, nullptr);
    switch (unknown004(chunk.unknown00)) {
    case 0x666d7420:
      ReadWaveInfo(&chunk);
      break;
    case 0x64617461:
      ReadWaveSound(&chunk);
      break;
    case 0x736d706c:
      ReadWaveLoopPosition(&chunk);
      break;
    case 0:
      log_message(u"Panic!! : ");
      ::printf("AudioFileWave::PreLoad() : Check Error !\n");
      abort();
      break;
    default: {
      u64 size = chunk.unknown04;
      u64 skip = size + (size & 1);
      m_ioStreamBase->Seek(IoStreamBase::SEEK_MODE_CURRENT, skip, nullptr);
      break;
    }
    }
    m_ioStreamBase->GetPosition(&position);
  }
  SSD_ASSERT(dataInfo_.fileSize_ == position, u"Assert : \"%s\", %s:%d", u"dataInfo_.fileSize_ == position", u"D:/ssd/ssd51/ssd/sources/media/audio_file_wav.cpp", 106);
  Result result;
  if (dataInfo_.unknown04 == 0) {
    result = static_cast<Result>(-1);
  } else {
    dataInfo_.unknown14 = unknown34.unknown0c != 0 ? dataInfo_.unknown08 / unknown34.unknown0c : 0;
    SetPositionBySample(0);
    result = static_cast<Result>(0);
  }
  DeleteReadBuffer();
  return result;
}

// The game reads the chunk size as a 64 bit local (u64 size, like ReadWaveSound; 0x710099e53c ldr w1 zero extended): with a u32 local or none the vtable slot load (0x710099e544)
// is scheduled right after the vtable load (1 differing row, 29 instructions both ways). The first three statements after the read use the old bits per sample member:
// 0x710099e554 loads unknown38 before the store of the new one and 0x710099e568 stores the derived pair at 0x3c, then 0x710099e578 stores the pair again from the new value.
void AudioFileWave::ReadWaveInfo(AudioChunk *chunk) {
  u64 size = chunk->unknown04;
  unknown003 *buffer = static_cast<unknown003 *>(unknown10);
  m_ioStreamBase->Read(size, &buffer->unknown08, nullptr);
  u16 channels = buffer->unknown0a;
  unknown34.unknown01 = channels;
  unknown34.unknown08 = unknown34.unknown04 >> 3;
  unknown34.unknown0c = (channels & 0xff) * unknown34.unknown08;
  unknown34.unknown04 = buffer->unknown16;
  unknown34.unknown08 = unknown34.unknown04 >> 3;
  unknown34.unknown0c = unknown34.unknown01 * unknown34.unknown08;
  dataInfo_.unknown10 = buffer->unknown0c;
}

void AudioFileWave::ReadWaveSound(AudioChunk *chunk) {
  u64 position;
  m_ioStreamBase->GetPosition(&position);
  u64 size = chunk->unknown04;
  dataInfo_.unknown04 = position;
  dataInfo_.unknown08 = size;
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
      unknown44.unknown00 = start;
      unknown44.unknown04 = end;
      unknown44.unknown08 = 1;
      unknown44.unknown0a = 2;
      unknown44.unknown0c = start != end;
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
  format.unknown0a = unknown34.unknown01;
  format.unknown0c = static_cast<u32>(dataInfo_.unknown10);
  format.unknown10 = unknown34.unknown0c * format.unknown0c;
  format.unknown14 = unknown34.unknown0c;
  format.unknown16 = unknown34.unknown04;
  m_ioStreamBase->Write(0x18, &format, nullptr);
  if (unknown44.unknown0c) {
    unknown003 loop;
    ClearMemory8(&loop, 0x44);
    loop.m_audioChunk.unknown00 = 0x6c706d73;
    loop.m_audioChunk.unknown04 = 0x3c;
    loop.unknown24 = 1;
    loop.unknown34 = unknown44.unknown00;
    loop.unknown38 = unknown44.unknown04;
    m_ioStreamBase->Write(0x44, &loop, nullptr);
  }
  return static_cast<Result>(0);
}

Result AudioFileWave::SaveAudioData(const s16 *data, int count) {
  u32 size = unknown34.unknown0c * count;
  AudioChunk chunk;
  chunk.unknown00 = 0x61746164;
  chunk.unknown04 = size;
  m_ioStreamBase->Write(8, &chunk, nullptr);
  u64 position;
  m_ioStreamBase->GetPosition(&position);
  dataInfo_.unknown04 = position;
  WriteBySamples(data, count);
  return static_cast<Result>(0);
}

} // namespace ssd
