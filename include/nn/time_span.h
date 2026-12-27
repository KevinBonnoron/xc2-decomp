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

  // Inferred role: the span in microseconds; original name unknown. The name comes from the owner's ruling on
  // issue #114 (2026-12-07) rather than from a symbol. MediaClock::UpdateAnchorTime (0x7100696048),
  // MediaClock::GetRealTimeForMediaTime (0x7100696138), VideoRenderer::AVSync (0x7100697bfc) and
  // AudioOutRenderer::Render (0x7100696b28) take it from a tick-derived span.
  s64 unknown001() const { return unknown003(0x20c49ba5e353f7cfLL, 7); }

  // Inferred role: the span in milliseconds; original name unknown. Both ssd::get_log_time_stamp bodies
  // (0x710099b894 and 0x710099ba4c) take it from a tick-derived span.
  s64 unknown002() const { return unknown003(0x431bde82d7b634dbLL, 18); }

private:
  // Inferred role: the span divided by a constant, given as its magic multiplier and shift; original name unknown.
  // The game computes the high 64 bits of the product from 32 bit halves (four mul) where a plain division by the
  // constant compiles here to smulh: the sites are the ones named above (decision 52).
  s64 unknown003(s64 magic, int shift) const {
    u64 lo = static_cast<u32>(nanoSeconds);
    s64 hi = nanoSeconds >> 32;
    u64 magicLo = static_cast<u32>(magic);
    s64 magicHi = magic >> 32;
    s64 t = hi * static_cast<s64>(magicLo) + static_cast<s64>((lo * magicLo) >> 32);
    s64 hh = hi * magicHi;
    u64 ll = lo * static_cast<u64>(magicHi);
    u64 b = ll + static_cast<u32>(t);
    s64 a = hh + (t >> 32);
    s64 q = (a + (static_cast<s64>(b) >> 32)) >> shift;
    return q + (static_cast<u64>(nanoSeconds) >> 63);
  }

  s64 nanoSeconds;
};

} // namespace nn
