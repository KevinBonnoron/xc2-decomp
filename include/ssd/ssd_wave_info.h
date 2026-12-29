#pragma once
#include "types.h"

namespace ssd {

// The blocks below describe the sound data, at 0x1c, 0x34, 0x44 and 0x54 of AudioFileBase and of WaveSource.
// Evidence: WaveSource::PreLoad (0x710099b474 to 0x710099b4c4) copies them from the audio file one by one (0x18, 0x10, 0xe, the size of
// the loop block without its tail padding, then 0x18 bytes), and StreamController::ExecOpenStream reads 0x20/0x24 and 0x40/0x44 with two
// 32-bit loads and 0x60/0x64 with ldpsw, so they are objects of alignment 4.

// Inferred role: place and length of the sound data; original type name unknown.
struct unknown014 {
  unknown014() : fileSize_(0), unknown04(0), unknown08(0), unknown0c(0), unknown10(48000.0f), unknown14(0) {}

  u32 fileSize_; // Name from the assert of audio_file_wav.cpp ("dataInfo_.fileSize_ == position").
  u32 unknown04; // Inferred role: data offset; original member name unknown.
  u32 unknown08; // Inferred role: data size; original member name unknown.
  u32 unknown0c; // Inferred role: cleared by the constructors; original member name unknown.
  f32 unknown10; // Inferred role: sample rate; original member name unknown.
  u32 unknown14; // Inferred role: sample count; original member name unknown.
};

static_assert(sizeof(unknown014) == 0x18, "");

// Inferred role: sample format of the sound data; original type name unknown.
struct unknown015 {
  unknown015() : unknown00(0), unknown01(0), unknown04(0), unknown08(0), unknown0c(0) {}

  // Inferred role: sets the bit depth and updates the sample size; original name unknown.
  void unknown001(u32 bits) {
    unknown04 = bits;
    unknown08 = unknown04 >> 3;
    unknown0c = unknown01 * unknown08;
  }

  // Inferred role: sets the channel count and updates the sample size; original name unknown.
  void unknown002(u32 channels) {
    unknown01 = channels;
    unknown08 = unknown04 >> 3;
    unknown0c = unknown01 * unknown08;
  }

  u8 unknown00; // Inferred role: format; original member name unknown.
  u8 unknown01; // Inferred role: channel count; original member name unknown.
  u8 _02[0x04 - 0x02];
  u32 unknown04; // Inferred role: bits per sample; original member name unknown.
  u32 unknown08; // Inferred role: bytes per channel sample; original member name unknown.
  u32 unknown0c; // Inferred role: sample size; original member name unknown.
};

static_assert(sizeof(unknown015) == 0x10, "");

// Inferred role: loop of the sound data; original type name unknown.
struct unknown016 {
  unknown016() : unknown00(0), unknown04(0), unknown08(0), unknown0a(0), unknown0c(false) {}

  // Inferred role: clears the loop; original name unknown.
  void unknown001() {
    unknown00 = 0;
    unknown04 = 0;
    unknown08 = 0;
    unknown0a = 0;
    unknown0c = false;
  }

  // Inferred role: sets the loop bounds; original name unknown.
  void unknown002(u32 start, u32 end) {
    unknown00 = start;
    unknown04 = end;
    unknown08 = 1;
    unknown0a = 2;
    unknown0c = start != end;
  }

  u32 unknown00;  // Inferred role: loop start; original member name unknown.
  u32 unknown04;  // Inferred role: loop end; original member name unknown.
  u16 unknown08;  // Inferred role: cleared by the constructors; original member name unknown.
  u16 unknown0a;  // Inferred role: cleared by the constructors; original member name unknown.
  bool unknown0c; // Inferred role: loop; original member name unknown.
  u8 unknown0d;   // Inferred role: unknown flag copied with the block; original member name unknown.
};

static_assert(sizeof(unknown016) == 0x10, "");

// Inferred role: frame description of the compressed formats; original type name unknown.
struct unknown017 {
  u32 unknown00; // Inferred role: unknown; original member name unknown.
  u32 unknown04; // Inferred role: frame position table size; original member name unknown.
  int unknown08; // Inferred role: frame size; original member name unknown.
  int unknown0c; // Inferred role: loop start frame; original member name unknown.
  int unknown10; // Inferred role: loop end frame; original member name unknown.
  int unknown14; // Inferred role: frame count; original member name unknown.
};

static_assert(sizeof(unknown017) == 0x18, "");

} // namespace ssd
