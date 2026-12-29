#include "ssd/ssd_audio_file.h"
#include "ssd/ssd_io_stream.h"
#include "ssd/ssd_wave_info.h"
#include "types.h"

namespace ssd {

Result AudioFileSadf::Open(IoStreamBase *stream) {
  m_ioStreamBase = stream;
  return static_cast<Result>(0);
}

Result AudioFileSadf::Close() {
  m_ioStreamBase = nullptr;
  return static_cast<Result>(0);
}

// Inferred role: sets the compressed frame information; original name unknown.
static void unknown018(unknown017 &frames, const AudioContents &contents) {
  frames.unknown00 = contents.unknown54;
  frames.unknown04 = contents.unknown58;
  frames.unknown0c = contents.unknown48;
  frames.unknown10 = contents.unknown48 >> 32;
  frames.unknown14 = contents.unknown50;
  frames.unknown08 = contents.unknown24 * (contents.unknown44 / 1000000.0);
}

Result AudioFileSadf::PreLoad() {
  AudioContents contents;
  u64 readSize;
  m_ioStreamBase->Read(sizeof(contents), &contents, &readSize);
  unknown44.unknown001();
  switch (contents.unknown08) {
  case 0x6d637069:
    unknown34.unknown00 = 1;
    unknown34.unknown001(16);
    break;
  case 0x6d637064: {
    unknown34.unknown00 = 3;
    // The game stores the sample size before the frame size, then the bit depth and byte count as a pair.
    // Calling unknown001(16) here merges the two compressed cases (97/123 instructions).
    u32 sampleSize = unknown34.unknown01 * 2;
    unknown018(unknown54, contents);
    unknown34.unknown04 = 16;
    unknown34.unknown08 = 2;
    unknown34.unknown0c = sampleSize;
    break;
  }
  case 0x7375706f:
    unknown34.unknown00 = 4;
    unknown018(unknown54, contents);
    unknown34.unknown001(16);
    break;
  }
  if (contents.unknown19 & 2) {
    unknown44.unknown002(contents.unknown2c, contents.unknown30);
  }
  unknown34.unknown002(contents.unknown18);
  dataInfo_.unknown10 = contents.unknown24;
  dataInfo_.unknown14 = contents.unknown28;
  dataInfo_.unknown0c = contents.unknown38;
  u32 offset = contents.unknown1c;
  u32 size = contents.unknown20;
  dataInfo_.unknown04 = offset;
  dataInfo_.unknown08 = size;
  return static_cast<Result>(0);
}

void AudioFileSadf::SetPositionBySample(u64 sample) {}

} // namespace ssd
