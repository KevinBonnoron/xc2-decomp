#pragma once
#include <stddef.h>

#include <vector>

#include "nn/movie.h"
#include "nn/os.h"
#include "types.h"

class MediaClock;

class VideoRenderer {
public:
  struct VideoData {
    int unknown00; // Inferred role: index; original member name unknown.
    s64 unknown08; // Inferred role: presentation time us; original member name unknown.
    u32 unknown10; // Inferred role: flags; original member name unknown.
  };

  movie::Status Open(movie::Decoder *decoder, int unknown01, int unknown02, double unknown03);
  VideoRenderer();
  ~VideoRenderer();
  movie::Status Initialize(char *buffer, u64 length, MediaClock *clock);
  movie::Status Finalize();
  void Stop();
  s64 GetVideoPostDelayUs();
  void OnOutputAvailable(int index, s64 presentationTimeUs, u32 flags);
  void Close();
  movie::Status Start(int unknown01, int unknown02);
  bool DoneProcessing();
  bool AVSync(s64 presentationTimeUs);
  s64 GetRealTimeUs(s64 mediaTimeUs, s64 currentTimeUs);
  movie::Status Render();

  movie::Decoder *unknown00; // Inferred role: decoder passed to Open; original member name unknown.
  bool unknown08;            // Inferred role: thread must be joined; set by Start and cleared after WaitThread in Close; original member name unknown.
  bool m_doneProcessing;     // Named by the accessor DoneProcessing, which returns it; Close also sets it.
  bool unknown0a;            // Inferred role: thread was created; gates the thread shutdown in Close; original member name unknown.
  u8 _0b[0x10 - 0x0b];
  s64 unknown10;                // Inferred role: presentation time of the frame being synchronised; set by AVSync, cleared by Initialize; original member name unknown.
  double unknown18;             // Double argument of Open; role unknown, original member name unknown.
  u64 unknown20;                // Inferred role: buffer size passed to the platform decoder by Initialize, 0x40000 from the constructor; original member name unknown.
  void *unknown28;              // Inferred role: object returned by the platform decoder call in Initialize and released in the destructor; original member name unknown.
  nn::os::ThreadType unknown30; // Inferred role: thread passed to nn::os::CreateThread by Initialize, waited and destroyed by Close; original member name unknown.
  u8 _1f0[0x210 - 0x1f0];
  std::vector<VideoData> unknown210; // Inferred role: video data list; original member name unknown.
  u8 _228[0x230 - 0x228];
  nn::os::MutexType unknown230; // Inferred role: video data mutex; original member name unknown.
  u64 unknown250;               // Inferred role: length of the buffer passed to Initialize; original member name unknown.
  char *unknown258;             // Inferred role: buffer passed to Initialize; original member name unknown.
  int unknown260;               // First int argument of Open; role unknown, original member name unknown.
  int unknown264;               // Second int argument of Open; role unknown, original member name unknown.
  bool unknown268;              // Inferred role: flag tested by CMovie::isstandby; original member name unknown.
  bool unknown269;              // Inferred role: flag tested by CMovie::isplaying; original member name unknown.
  u8 _26a[0x270 - 0x26a];
  MediaClock *unknown270; // Inferred role: media clock passed to Initialize; original member name unknown.
  s64 m_videoPostDelayUs; // Read and clamped to 2000..300000 by GetVideoPostDelayUs, hence the accessor-derived name.
  s64 unknown280;         // Inferred role: clock time at the first AVSync; original member name unknown.
  int unknown288;         // Inferred role: count of frames dropped by AVSync; original member name unknown.
  bool unknown28c;        // Inferred role: first AVSync pending; set by Initialize, cleared by AVSync; original member name unknown.
  u8 _28d[0x290 - 0x28d];
  s64 unknown290; // Inferred role: presentation time of the last synchronised frame; original member name unknown.
};

static_assert(offsetof(VideoRenderer, unknown00) == 0x00, "");
static_assert(offsetof(VideoRenderer, unknown08) == 0x08, "");
static_assert(offsetof(VideoRenderer, m_doneProcessing) == 0x09, "");
static_assert(offsetof(VideoRenderer, unknown0a) == 0x0a, "");
static_assert(offsetof(VideoRenderer, unknown10) == 0x10, "");
static_assert(offsetof(VideoRenderer, unknown18) == 0x18, "");
static_assert(offsetof(VideoRenderer, unknown20) == 0x20, "");
static_assert(offsetof(VideoRenderer, unknown28) == 0x28, "");
static_assert(offsetof(VideoRenderer, unknown30) == 0x30, "");
static_assert(offsetof(VideoRenderer, unknown210) == 0x210, "");
static_assert(offsetof(VideoRenderer, unknown230) == 0x230, "");
static_assert(offsetof(VideoRenderer, unknown250) == 0x250, "");
static_assert(offsetof(VideoRenderer, unknown258) == 0x258, "");
static_assert(offsetof(VideoRenderer, unknown260) == 0x260, "");
static_assert(offsetof(VideoRenderer, unknown264) == 0x264, "");
static_assert(offsetof(VideoRenderer, unknown268) == 0x268, "");
static_assert(offsetof(VideoRenderer, unknown269) == 0x269, "");
static_assert(offsetof(VideoRenderer, unknown270) == 0x270, "");
static_assert(offsetof(VideoRenderer, m_videoPostDelayUs) == 0x278, "");
static_assert(offsetof(VideoRenderer, unknown280) == 0x280, "");
static_assert(offsetof(VideoRenderer, unknown288) == 0x288, "");
static_assert(offsetof(VideoRenderer, unknown28c) == 0x28c, "");
static_assert(offsetof(VideoRenderer, unknown290) == 0x290, "");

void VideoRendererThreadFunction(void *argument);
