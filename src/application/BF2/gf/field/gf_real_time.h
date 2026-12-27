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

  // Inferred names; kept as an exception to the unknown-name rule (AGENTS.md): single-user helpers whose existence only the match proves; rename if a sibling build gives a symbol.
  // The fields as ints. User: tl::TitleStateDebugSaveContinue::renderSelectInfo (0x7100147b8c), which tests a field as the 64-bit bit-field and prints it from a
  // second extraction in 32 bits (`ubfx w2, w8, #22, #6 ; ubfx x8, x8, #23, #5`). Forms tried without them: the field printed directly, with `< 10` or `< 10ul`, and a
  // helper taking u64 (one extraction compared with `cmp #9`, 3 forms).
  int getMonth() const { return unknown05_7; }
  int getDay() const { return unknown04_1; }
  int getHour() const { return unknown03_4; }
  int getMinute() const { return unknown02_6; }
  int getSecond() const { return unknown02_0; }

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
