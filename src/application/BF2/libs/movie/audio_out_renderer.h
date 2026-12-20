#pragma once
#include <stddef.h>

#include <vector>

#include "nn/audio.h"
#include "nn/movie.h"
#include "nn/os.h"
#include "types.h"

class MediaClock;

class AudioOutRenderer {
public:
  struct audioData {
    int unknown00; // Inferred role: index; original member name unknown.
    s64 unknown08; // Inferred role: presentation time us; original member name unknown.
    u32 unknown10; // Inferred role: flags; original member name unknown.
  };

  struct unknown001 {
    s32 unknown00;
    s32 unknown04;
  };

  AudioOutRenderer();
  ~AudioOutRenderer();
  movie::Status Initialize(MediaClock *clock);
  movie::Status Open(movie::Decoder *decoder, u32 unknown01, int unknown02, bool unknown03);
  movie::Status Finalize();
  movie::Status Start();
  void Stop();
  void Close();
  void GenerateFixedSizeAudioFrame();
  void OnOutputAvailable(int index, s64 presentationTimeUs, u32 flags);
  u64 GetRendererSleepTimeMs();
  bool ExitThread();
  bool IsAudioOutStarted();
  s64 GetPlayedOutAudioDurationUs(s64 currentTimeUs);
  movie::Status Render();

  movie::Decoder *unknown00; // Inferred role: decoder passed to Open; original member name unknown.
  bool unknown08;            // Inferred role: thread must be joined; set by Start and cleared after WaitThread in Close; original member name unknown.
  bool m_exitThread;         // Named by the accessor ExitThread.
  bool unknown0a;            // Inferred role: thread was created; gates the thread shutdown in Close; original member name unknown.
  bool m_audioOutStarted;    // Named by the accessor IsAudioOutStarted.
  bool unknown0c;            // Inferred role: audio out was opened by Open; gates the shutdown in Close; original member name unknown.
  u8 _0d[0x10 - 0x0d];
  unknown001 unknown10; // Inferred role: sample rate and channel count; original member name unknown.
  u32 unknown18;        // First argument of Open after the decoder; role unknown, original member name unknown.
  s32 unknown1c;        // Second argument of Open after the decoder; role unknown, original member name unknown.
  s32 unknown20;        // Set to 4 by Open and 2 by Initialize; role unknown, original member name unknown.
  u8 _24[0x28 - 0x24];
  s64 unknown28;                      // Inferred role: presentation time of the audio block being rendered; original member name unknown.
  u64 unknown30;                      // Inferred role: stack size of the renderer thread, 0x20000 from the constructor; original member name unknown.
  void *unknown38;                    // Inferred role: stack of the renderer thread; original member name unknown.
  nn::os::ThreadType unknown40;       // Inferred role: renderer thread; original member name unknown.
  nn::audio::AudioOut unknown200;     // Inferred role: audio out; original member name unknown.
  nn::audio::SampleFormat unknown368; // Inferred role: sample format of the audio out; original member name unknown.
  u8 _36c[0x370 - 0x36c];
  size_t unknown370;   // Inferred role: byte size of one sample; 0x10 from Initialize; original member name unknown.
  void *unknown378[3]; // Inferred role: audio blocks of the audio out buffers, allocated by Start; original member name unknown.
  void *unknown390;    // Inferred role: block allocated by Initialize; original member name unknown.
  s32 unknown398;      // Inferred role: size of the block allocated by Initialize, 0x20000 from the constructor; original member name unknown.
  u8 _39c[0x3a0 - 0x39c];
  nn::audio::AudioOutBuffer unknown3a0[3]; // Inferred role: audio out buffers appended by Start; original member name unknown.
  unknown001 unknown418;                   // Inferred role: count of buffers and size of one buffer; 0x10 and 0x2000 from the constructor; original member name unknown.
  s32 unknown420;                          // 0x1000 from the constructor; role unknown, original member name unknown.
  bool unknown424;                         // Cleared by the constructor and Initialize; role unknown, original member name unknown.
  u8 _425[0x428 - 0x425];
  s32 unknown428; // Cleared by the constructor; role unknown, original member name unknown.
  u8 _42c[0x430 - 0x42c];
  std::vector<audioData> unknown430;     // Inferred role: audio data list; original member name unknown.
  std::vector<movie::Buffer> unknown448; // Inferred role: buffer list; original member name unknown.
  std::vector<movie::Buffer> unknown460; // Inferred role: buffer list; original member name unknown.
  movie::Buffer *unknown478;             // Inferred role: buffer allocated by Initialize and deleted by Finalize; original member name unknown.
  u64 m_rendererSleepTimeMs;             // Named by the accessor GetRendererSleepTimeMs.
  u64 unknown488;                        // 0x8000 from the constructor; role unknown, original member name unknown.
  nn::os::MutexType unknown490;          // Inferred role: audio data mutex; original member name unknown.
  bool unknown4b0;                       // Inferred role: flag tested by CMovie::isplaying; original member name unknown.
  u8 _4b1[0x4b8 - 0x4b1];
  MediaClock *unknown4b8; // Inferred role: media clock; original member name unknown.
  s64 unknown4c0;         // Inferred role: start time us; original member name unknown.
  s64 unknown4c8;         // Inferred role: played out start time us; original member name unknown.
  s64 unknown4d0;         // Inferred role: played out sample count; original member name unknown.
};

static_assert(offsetof(AudioOutRenderer, unknown08) == 0x08, "");
static_assert(offsetof(AudioOutRenderer, m_exitThread) == 0x09, "");
static_assert(offsetof(AudioOutRenderer, unknown0a) == 0x0a, "");
static_assert(offsetof(AudioOutRenderer, m_audioOutStarted) == 0x0b, "");
static_assert(offsetof(AudioOutRenderer, unknown0c) == 0x0c, "");
static_assert(offsetof(AudioOutRenderer, unknown10) == 0x10, "");
static_assert(offsetof(AudioOutRenderer, unknown18) == 0x18, "");
static_assert(offsetof(AudioOutRenderer, unknown20) == 0x20, "");
static_assert(offsetof(AudioOutRenderer, unknown28) == 0x28, "");
static_assert(offsetof(AudioOutRenderer, unknown30) == 0x30, "");
static_assert(offsetof(AudioOutRenderer, unknown38) == 0x38, "");
static_assert(offsetof(AudioOutRenderer, unknown40) == 0x40, "");
static_assert(offsetof(AudioOutRenderer, unknown200) == 0x200, "");
static_assert(offsetof(AudioOutRenderer, unknown368) == 0x368, "");
static_assert(offsetof(AudioOutRenderer, unknown370) == 0x370, "");
static_assert(offsetof(AudioOutRenderer, unknown378) == 0x378, "");
static_assert(offsetof(AudioOutRenderer, unknown390) == 0x390, "");
static_assert(offsetof(AudioOutRenderer, unknown398) == 0x398, "");
static_assert(offsetof(AudioOutRenderer, unknown3a0) == 0x3a0, "");
static_assert(offsetof(AudioOutRenderer, unknown418) == 0x418, "");
static_assert(offsetof(AudioOutRenderer, unknown430) == 0x430, "");
static_assert(offsetof(AudioOutRenderer, unknown448) == 0x448, "");
static_assert(offsetof(AudioOutRenderer, unknown460) == 0x460, "");
static_assert(offsetof(AudioOutRenderer, unknown478) == 0x478, "");
static_assert(offsetof(AudioOutRenderer, m_rendererSleepTimeMs) == 0x480, "");
static_assert(offsetof(AudioOutRenderer, unknown490) == 0x490, "");
static_assert(offsetof(AudioOutRenderer, unknown4b8) == 0x4b8, "");
static_assert(offsetof(AudioOutRenderer, unknown4b0) == 0x4b0, "");
static_assert(offsetof(AudioOutRenderer, unknown4c0) == 0x4c0, "");
static_assert(offsetof(AudioOutRenderer, unknown4c8) == 0x4c8, "");
static_assert(offsetof(AudioOutRenderer, unknown4d0) == 0x4d0, "");
static_assert(sizeof(AudioOutRenderer) == 0x4d8, "");

void AudioOutRendererThreadFunction(void *argument);
