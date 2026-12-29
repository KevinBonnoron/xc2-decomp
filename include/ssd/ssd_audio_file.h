#pragma once
#include <stddef.h>

#include "ssd/ssd_behavior.h"
#include "ssd/ssd_result.h"
#include "ssd/ssd_text.h"
#include "ssd/ssd_wave_info.h"
#include "types.h"

namespace ssd {
class IoStreamBase;

class AudioMarker : public List<AudioMarker>::Node {
public:
  AudioMarker() : unknown1a(0) {}

  u16 unknown18;            // Inferred role: marker id; original member name unknown.
  u16 unknown1a;            // Inferred role: cleared by the constructor; original member name unknown.
  u32 unknown1c;            // Inferred role: marker position; original member name unknown.
  TextFixed<256> unknown20; // Inferred role: marker name; original member name unknown.
};

static_assert(offsetof(AudioMarker, unknown20) == 0x20, "");
static_assert(sizeof(AudioMarker) == 0x248, "");

class AudioMarkerList : public List<AudioMarker> {
public:
  AudioMarker *GetMarkerDataByIndex(int index);
  AudioMarker *GetMarkerDataByID(int id);
};

static_assert(sizeof(AudioMarkerList) == 0x28, "");

// AudioFileSadf::PreLoad (0x710099df24) reads a 0x80-byte header and splits the 64-bit load at 0x48 into two frame indices.
class AudioContents {
public:
  AudioContents();

  u8 _00[0x08];
  u32 unknown08; // Inferred role: codec tag; original member name unknown.
  u8 _0c[0x18 - 0x0c];
  u8 unknown18; // Inferred role: channel count; original member name unknown.
  u8 unknown19; // Inferred role: flags, bit 1 enables the loop; original member name unknown.
  u8 _1a[0x1c - 0x1a];
  u32 unknown1c; // Inferred role: data offset; original member name unknown.
  u32 unknown20; // Inferred role: data size; original member name unknown.
  u32 unknown24; // Inferred role: sample rate; original member name unknown.
  u32 unknown28; // Inferred role: sample count; original member name unknown.
  u32 unknown2c; // Inferred role: loop start; original member name unknown.
  u32 unknown30; // Inferred role: loop end; original member name unknown.
  u8 _34[0x38 - 0x34];
  u32 unknown38; // Inferred role: copied to the data info; original member name unknown.
  u8 _3c[0x44 - 0x3c];
  u32 unknown44; // Inferred role: frame duration in microseconds; original member name unknown.
  u64 unknown48; // Inferred role: loop start and end frames; original member name unknown.
  u32 unknown50; // Inferred role: frame count; original member name unknown.
  u32 unknown54; // Inferred role: copied to the frame info; original member name unknown.
  u32 unknown58; // Inferred role: frame position table size; original member name unknown.
  u8 _5c[0x80 - 0x5c];
};

static_assert(offsetof(AudioContents, unknown18) == 0x18, "");
static_assert(offsetof(AudioContents, unknown48) == 0x48, "");
static_assert(sizeof(AudioContents) == 0x80, "");

class AudioChunk {
public:
  u32 unknown00; // Inferred role: chunk tag; original member name unknown.
  u32 unknown04; // Inferred role: chunk size; original member name unknown.
};

static_assert(sizeof(AudioChunk) == 0x8, "");

struct unknown002 {
  u32 unknown00; // Inferred role: RIFF or FORM tag; original member name unknown.
  u32 unknown04; // Inferred role: file size minus 8; original member name unknown.
  u32 unknown08; // Inferred role: WAVE, AIFF or AIFC tag; original member name unknown.
};

static_assert(sizeof(unknown002) == 0xc, "");

// Inferred role: 32 bit byte swap; original name unknown.
inline u32 unknown004(u32 value) {
  value = (value & 0xff00ff00) >> 8 | (value & 0x00ff00ff) << 8;
  return value >> 16 | value << 16;
}

// Inferred role: 16 bit byte swap; original name unknown.
inline u16 unknown010(u16 value) { return value >> 8 | value << 8; }

enum MediaFileType : u8 {
  MEDIA_FILE_TYPE_UNKNOWN_0 = 0, // Inferred role: unknown format.
  MEDIA_FILE_TYPE_UNKNOWN_1 = 1, // Inferred role: AIFF.
  MEDIA_FILE_TYPE_UNKNOWN_2 = 2, // Inferred role: WAVE.
  MEDIA_FILE_TYPE_UNKNOWN_3 = 3, // Inferred role: sadf.
};

class MediaContentsHeader {
public:
  static Result CheckFileType(IoStreamBase *stream, MediaFileType *fileType);
};

class AudioFileBase {
public:
  AudioFileBase();

  virtual Result Open(IoStreamBase *stream);
  virtual Result Close();
  virtual Result PreLoad();
  virtual void SetPositionBySample(u64 sample);
  virtual Result PreSave();
  virtual Result SaveAudioData(const s16 *data, int count);
  virtual ~AudioFileBase();

  void DeleteReadBuffer();
  void NewReadBuffer(size_t size);
  int ReadBySamples(s16 *buffer, int count);
  int ReadBySamples(s16 *buffer, int count, int offset);
  int WriteBySamples(const s16 *buffer, int count);
  static Result OpenFileBase(AudioFileBase **file, const TextRef &name);
  static Result OpenFileBase(AudioFileBase **file, IoStreamBase *stream);
  static Result CloseFileBase(AudioFileBase **file);
  static AudioFileBase *CreateFileBase(MediaFileType fileType, u8 *data);
  static Result NewFileBase(AudioFileBase **file, const TextRef &name, MediaFileType fileType);

  IoStreamBase *m_ioStreamBase; // Inferred role: stream; original member name unknown.
  void *unknown10;              // Inferred role: read buffer; original member name unknown.
  bool unknown18;               // Inferred role: owns the read buffer; original member name unknown.
  bool unknown19;               // Inferred role: allocated by CreateFileBase; original member name unknown.
  bool unknown1a;               // Inferred role: owns the stream; original member name unknown.
  bool unknown1b;               // Inferred role: opened for saving; original member name unknown.
  unknown014 dataInfo_;         // Name from the assert of audio_file_wav.cpp ("dataInfo_.fileSize_ == position").
  unknown015 unknown34;         // Inferred role: sample format; original member name unknown.
  unknown016 unknown44;         // Inferred role: loop; original member name unknown.
  unknown017 unknown54;         // Inferred role: frames of the data; original member name unknown.
  u8 _6c[0x70 - 0x6c];
  AudioMarkerList m_audioMarkerList; // Inferred role: markers; original member name unknown.
};

static_assert(offsetof(AudioFileBase, m_ioStreamBase) == 0x8, "");
static_assert(offsetof(AudioFileBase, unknown18) == 0x18, "");
static_assert(offsetof(AudioFileBase, dataInfo_) == 0x1c, "");
static_assert(offsetof(AudioFileBase, unknown34) == 0x34, "");
static_assert(offsetof(AudioFileBase, unknown44) == 0x44, "");
static_assert(offsetof(AudioFileBase, unknown54) == 0x54, "");
static_assert(offsetof(AudioFileBase, m_audioMarkerList) == 0x70, "");
static_assert(sizeof(AudioFileBase) == 0x98, "");

// Inferred role: loop points of an AIFF instrument chunk (play mode, begin and end marker ids); original name unknown.
struct unknown009 {
  u16 unknown00; // Inferred role: play mode; original member name unknown.
  u16 unknown02; // Inferred role: begin marker id; original member name unknown.
  u16 unknown04; // Inferred role: end marker id; original member name unknown.
};

static_assert(sizeof(unknown009) == 0x6, "");

struct unknown001 {
  unknown009 unknown00; // Inferred role: sustain loop; original member name unknown.
  unknown009 unknown06; // Inferred role: release loop; original member name unknown.
};

static_assert(sizeof(unknown001) == 0xc, "");

// Inferred role: AIFF instrument chunk as the game reads it onto the stack (chunk header, base note, detune, key and velocity range, gain, sustain and release loop); original name unknown.
struct unknown007 {
  AudioChunk m_audioChunk; // Inferred role: chunk header; original member name unknown.
  u8 unknown08[0x08];      // Inferred role: base note, detune, key and velocity range and gain; original member name unknown.
  unknown009 unknown10;    // Inferred role: sustain loop; original member name unknown.
  unknown009 unknown16;    // Inferred role: release loop; original member name unknown.
};

static_assert(sizeof(unknown007) == 0x1c, "");

// Inferred role: common or marker chunk at 0xa8; original type name unknown. ReadAiffCommon (0x71009a5778) loads the frame count at 0xaa and the sample depth at 0xae.
struct unknown011 {
  // Inferred role: leading big-endian count of channels or markers; original name unknown.
  u16 unknown001() const { return unknown010(unknown00); }

  u16 unknown00;    // Inferred role: channel or marker count; original member name unknown.
  u8 unknown02[4];  // Inferred role: unaligned frame count; original member name unknown.
  u16 unknown06;    // Inferred role: sample bit depth; original member name unknown.
  u16 unknown08[5]; // Inferred role: extended precision sample rate; original member name unknown.
  u8 _12[0x40 - 0x12];
};

static_assert(sizeof(unknown011) == 0x40, "");

class AudioFileAiff : public AudioFileBase {
public:
  Result Open(IoStreamBase *stream) override;
  Result Close() override;
  Result PreLoad() override;
  void SetPositionBySample(u64 sample) override;
  void ReadAiffInstrument(AudioChunk *chunk);
  void ReadAiffMarker(AudioChunk *chunk);
  void ReadAiffCommon(AudioChunk *chunk);
  void ReadAiffSound(AudioChunk *chunk);
  void CheckAiffLoopPosition();

  unknown001 unknown98; // Inferred role: instrument loop points; original member name unknown.
  // The game allocates the object with operator new(0xe8) (AudioFileBase::CreateFileBase, 0x710099d740); the common chunk that
  // ReadAiffCommon reads directly into the object starts at 0xa8 (0x71009a5778, ldrh [x19, #0xa8]).
  u8 _a4[0xa8 - 0xa4];
  unknown011 unknowna8; // Inferred role: chunk data buffer; original member name unknown.
};

static_assert(offsetof(AudioFileAiff, unknown98) == 0x98, "");
static_assert(sizeof(AudioFileAiff) == 0xe8, "");

class AudioFileWave : public AudioFileBase {
public:
  Result Open(IoStreamBase *stream) override;
  Result Close() override;
  Result PreLoad() override;
  void SetPositionBySample(u64 sample) override;
  Result PreSave() override;
  Result SaveAudioData(const s16 *data, int count) override;
  void ReadWaveInfo(AudioChunk *chunk);
  void ReadWaveSound(AudioChunk *chunk);
  void ReadWaveLoopPosition(AudioChunk *chunk);
};

static_assert(sizeof(AudioFileWave) == 0x98, "");

class AudioFileSadf : public AudioFileBase {
public:
  Result Open(IoStreamBase *stream) override;
  Result Close() override;
  Result PreLoad() override;
  void SetPositionBySample(u64 sample) override;
};

static_assert(sizeof(AudioFileSadf) == 0x98, "");

} // namespace ssd
