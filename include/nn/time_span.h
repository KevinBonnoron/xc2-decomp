#pragma once
#include "types.h"

namespace nn {

class TimeSpan {
public:
  static TimeSpan FromNanoSeconds(s64 nanoSeconds) {
    TimeSpan span;
    span.nanoSeconds = nanoSeconds;
    return span;
  }

  static TimeSpan FromMicroSeconds(s64 microSeconds) { return FromNanoSeconds(microSeconds * 1000); }

  static TimeSpan FromMilliSeconds(s64 milliSeconds) { return FromMicroSeconds(milliSeconds * 1000); }

  static TimeSpan FromSeconds(s64 seconds) { return FromMilliSeconds(seconds * 1000); }

  s64 GetNanoSeconds() const { return nanoSeconds; }

  // Inferred role: the span in microseconds; original name unknown. No game call site reads this value on its
  // own, so the form is the stored nanoseconds divided by 1000, and the name comes from the owner's ruling on
  // issue #114 (2026-12-07) rather than from a symbol.
  s64 unknown001() const { return nanoSeconds / 1000; }

  // Inferred role: the span in milliseconds; original name unknown. Measured: both ssd::get_log_time_stamp
  // bodies (0x710099b894 and 0x710099ba4c) divide the tick-derived span by 1000000 before formatting it. No
  // unknown003: those two callers are the only evidence, both divide in one step, and neither is reconstructed,
  // so nothing would show a shared helper matching both.
  s64 unknown002() const { return nanoSeconds / 1000000; }

private:
  s64 nanoSeconds;
};

} // namespace nn
