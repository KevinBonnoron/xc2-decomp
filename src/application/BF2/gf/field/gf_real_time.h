#pragma once
#include "types.h"

namespace gf {

// The bit-fields are also read as one 64-bit word: tl::TitleStateDebugSaveContinue::enter (1.0.0: 0x710014783c) compares two times as 64-bit words (`cmp x22, x8`) and
// tests the year in the top bits of the word (`lsr x9, x22, #51; cbz`). The anonymous struct is a GNU extension of Clang.
struct RealTime {
  RealTime &operator=(const RealTime &other) {
    unknown00 = other.unknown00;
    return *this;
  }

  union {
    u64 unknown00; // Inferred role: the whole time as a word; original member name unknown.
    struct {
      u64 : 6;
      u64 unknown00_6 : 10; // Inferred role: millisecond; original member name unknown.
      u64 unknown02_0 : 6;  // Inferred role: second; original member name unknown.
      u64 unknown02_6 : 6;  // Inferred role: minute; original member name unknown.
      u64 unknown03_4 : 5;  // Inferred role: hour; original member name unknown.
      u64 unknown04_1 : 5;  // Inferred role: day; original member name unknown.
      u64 unknown04_6 : 9;  // Inferred role: day of year; original member name unknown.
      u64 unknown05_7 : 4;  // Inferred role: month; original member name unknown.
      u64 unknown06_3 : 13; // Inferred role: year; original member name unknown.
    };
  };
};

static_assert(sizeof(RealTime) == 8, "");

} // namespace gf
