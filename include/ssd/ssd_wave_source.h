#pragma once
#include <stddef.h>

#include "ssd/ssd_result.h"
#include "ssd/ssd_sound.h"
#include "ssd/ssd_text.h"
#include "ssd/ssd_wave_info.h"
#include "types.h"

namespace ssd {

class IoStreamBase;

class WaveSource : public Object {
public:
  enum unknown001 : u8 {
    unknown001_3 = 3,
    unknown001_4 = 4,
  };

  struct unknown002 {
    u8 unknown00[0x80]; // Inferred role: adpcm header bytes; original member name unknown.
  };

  struct unknown003 {
    u8 _00[0x34 - 0x00];
    u32 unknown34; // Inferred role: data size; original member name unknown.
    u8 _38[0x60 - 0x38];
    u32 unknown60[8]; // Inferred role: data offsets per channel; original member name unknown.
  };

  WaveSource();
  virtual ~WaveSource();
  Result Init(void *data, size_t size);
  Result PreLoadData(void *data, size_t size);
  Result Quit();
  Result PreLoad(IoStreamBase *stream, bool isStream);
  const unknown002 *GetAdpcmHeader(int index) const;
  u8 *GetDataAddress(int index) const;
  size_t GetDataSize() const;
  Result InitWithFile(const TextRef &name);
  void SetName(const TextRef &text);
  u64 TimeToSample(f32 time) const;
  u64 SampleToPosition(u32 sample) const;

  bool unknown18;              // Inferred role: has data; original member name unknown.
  bool unknown19;              // Inferred role: initialized from a file; original member name unknown.
  u8 unknown1a;                // Inferred role: format read from the file; original member name unknown.
  unknown014 dataInfo_;        // Name from the assert of audio_file_wav.cpp ("dataInfo_.fileSize_ == position").
  unknown015 unknown34;        // Inferred role: sample format; original member name unknown.
  unknown016 unknown44;        // Inferred role: loop; original member name unknown.
  unknown017 unknown54;        // Inferred role: frames of the data; original member name unknown.
  int unknown6c;               // Inferred role: reference counter; original member name unknown.
  unknown003 *unknown70;       // Inferred role: file header; original member name unknown.
  u64 unknown78;               // Inferred role: cleared by Quit; original member name unknown.
  u8 *unknown80;               // Inferred role: data; original member name unknown.
  u64 unknown88;               // Inferred role: cleared by Quit; original member name unknown.
  const unknown002 *unknown90; // Inferred role: adpcm headers; original member name unknown.
  void *unknown98;             // Inferred role: audio data buffer; original member name unknown.
  String m_string;             // Inferred role: name; original member name unknown.
};

static_assert(sizeof(WaveSource::unknown003) == 0x80, "");

static_assert(offsetof(WaveSource, unknown18) == 0x18, "");
static_assert(offsetof(WaveSource, unknown1a) == 0x1a, "");
static_assert(offsetof(WaveSource, dataInfo_) == 0x1c, "");
static_assert(offsetof(WaveSource, unknown34) == 0x34, "");
static_assert(offsetof(WaveSource, unknown44) == 0x44, "");
static_assert(offsetof(WaveSource, unknown54) == 0x54, "");
static_assert(offsetof(WaveSource, unknown6c) == 0x6c, "");
static_assert(offsetof(WaveSource, unknown70) == 0x70, "");
static_assert(offsetof(WaveSource, unknown78) == 0x78, "");
static_assert(offsetof(WaveSource, unknown80) == 0x80, "");
static_assert(offsetof(WaveSource, unknown88) == 0x88, "");
static_assert(offsetof(WaveSource, unknown90) == 0x90, "");
static_assert(offsetof(WaveSource, unknown98) == 0x98, "");
static_assert(offsetof(WaveSource, m_string) == 0xa0, "");
static_assert(sizeof(WaveSource) == 0xd0, "");

} // namespace ssd
