#include "ssd/ssd_audio_file.h"
#include "ssd/ssd_io_stream.h"
#include "types.h"

namespace ssd {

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

void AudioFileAiff::ReadAiffSound(AudioChunk *chunk) {
  unknown003 sound;
  m_ioStreamBase->Read(8, &sound.unknown08, nullptr);
  sound.m_audioChunk.unknown00 = unknown004(chunk->unknown00);
  sound.m_audioChunk.unknown04 = unknown004(chunk->unknown04);
  u64 position;
  m_ioStreamBase->GetPosition(&position);
  u32 offset = position + sound.unknown08;
  u32 size = sound.m_audioChunk.unknown04 - 8;
  unknown20 = offset;
  unknown24 = size;
  m_ioStreamBase->Seek(IoStreamBase::SEEK_MODE_CURRENT, size, nullptr);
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
  unknown50 = false;
  unknown44 = 0;
  unknown48 = unknown30;
  unknown4c = 0;
  unknown4e = 0;
  if (m_audioMarkerList.unknown002() != m_audioMarkerList.unknown003() && (unknown98.unknown00.unknown02 != 0 || unknown98.unknown00.unknown04 != 0)) {
    AudioMarker *begin = m_audioMarkerList.GetMarkerDataByID(unknown98.unknown00.unknown02);
    if (begin != nullptr) {
      AudioMarker *end = m_audioMarkerList.GetMarkerDataByID(unknown98.unknown00.unknown04);
      if (end != nullptr) {
        u32 start = begin->unknown1c;
        u32 stop = end->unknown1c;
        unknown44 = start;
        unknown48 = stop;
        unknown4c = unknown98.unknown00.unknown02;
        unknown4e = unknown98.unknown00.unknown04;
        unknown50 = true;
      }
    }
  }
}

} // namespace ssd
