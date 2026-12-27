#pragma once
#include <stddef.h>

#include "nn/movie.h"
#include "nn/os.h"
#include "types.h"

class MediaClock {
public:
  MediaClock();
  ~MediaClock();
  movie::Status SetMediaStartTime(s64 mediaStartTimeUs);
  movie::Status ClearAnchorTime();
  movie::Status UpdateAnchorTime(s64 mediaTimeUs, s64 realTimeUs, s64 maxTimeUs);
  movie::Status GetRealTimeForMediaTime(s64 mediaTimeUs, s64 *realTimeUs);
  movie::Status GetMediaTime(s64 currentTimeUs, s64 *mediaTimeUs, bool ignoreClamp) const;

  nn::os::MutexType unknown00; // Inferred role: mutex; original member name unknown.
  s64 unknown20;               // Inferred role: anchor media time us, -1 when unset; original member name unknown.
  s64 unknown28;               // Inferred role: anchor clock time, -1 when unset; original member name unknown.
  s64 unknown30;               // Inferred role: clamp bound read by GetMediaTime, INT64_MAX when constructed; original member name unknown.
  s64 unknown38;               // Inferred role: media start time us; original member name unknown.
};

static_assert(offsetof(MediaClock, unknown20) == 0x20, "");
static_assert(offsetof(MediaClock, unknown28) == 0x28, "");
static_assert(offsetof(MediaClock, unknown30) == 0x30, "");
static_assert(offsetof(MediaClock, unknown38) == 0x38, "");
