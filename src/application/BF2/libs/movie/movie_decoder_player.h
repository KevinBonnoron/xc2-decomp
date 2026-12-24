#pragma once
#include <stddef.h>
#include <vector>

#include "nn/movie.h"
#include "nn/os.h"
#include "types.h"

class AudioOutRenderer;
class MediaClock;
class VideoRenderer;
namespace movie {
class ClientStreamReader;
} // namespace movie

class MovieDecoderPlayer {
public:
  MovieDecoderPlayer();
  movie::Status AddBufferToAudioIndexList(int index);
  movie::Status RemoveBufferFromAudioIndexList(int *index);
  movie::Status GetAudioIndexListSize(int *size);
  movie::Status GetVideoIndexListSize(int *size);
  movie::Status AddBufferToVideoIndexList(int index);
  movie::Status RemoveBufferFromVideoIndexList(int *index);
  movie::Status SignalAudioVideoWorkerThreadExit();
  void StopAndDestroyAudioVideoWorkerThread();
  movie::Status SignalVideoInputReadThreadExit();
  movie::Status SignalAudioInputReadThreadExit();
  movie::Status SignalVideoInputBufferAvailable();
  movie::Status SignalAudioInputBufferAvailable();
  void StopAndDestroyVideoInputReaderThread();
  void StopAndDestroyAudioInputReaderThread();
  void StartVideoInputReaderThread();
  void StartAudioInputReaderThread();
  void StartAudioVideoWorkerThread();
  void ResetPlaybackComplete();
  bool IsPlaybackComplete();
  bool StartPlayback();
  movie::Status AudioFormatChangedEvent();
  void Reset();
  movie::Status ReadInputDataFromExtractorSendTodecoder(int index, movie::Decoder *decoder);
  movie::Status SendEosToDecoder();
  movie::Status Initialize(u64 coreMask);
  void Finalize();
  void StopAudioVideoRenderer();
  movie::Status VideoFormatChangedEvent();
  movie::Status AudioOutputBufferAvailableEvent();
  movie::Status VideoOutputBufferAvailableEvent();
  movie::Status CreateDecoders(movie::Extractor *extractor);
  movie::Status VideoInputBufferAvailableEvent();
  movie::Status AudioInputBufferAvailableEvent();
  movie::Status CreateExtractor(const char *path, movie::ContainerType type, movie::Extractor **extractor, movie::ClientStreamReader **reader);
  movie::Status CreateDecoder(movie::Decoder **decoder, movie::DecoderType type, movie::DecoderOutputFormat format);
  movie::Status ConfigureDecoder(movie::Decoder *decoder, movie::DecoderEvents *events, movie::MediaData *format);
  movie::Status StartDecoder(movie::Decoder *decoder);
  movie::Status StopDecoder(movie::Decoder *decoder);
  movie::Status FlushDecoder(movie::Decoder *decoder);
  void DestroyDecoder(movie::Decoder *decoder);
  void DestroyExtractor(movie::Extractor *extractor);
  movie::Status CreateThreadForVideoInputReader();
  movie::Status CreateThreadForAudioInputReader();
  movie::Status CreateThreadForAudioVideoWorker();
  void DestroypAudioVideoRenderer();
  movie::Status CreateAudioVideoRenderer();
  movie::Status CheckForInputBuffersAndReadVideoInputData();
  movie::Status CheckForInputBuffersAndReadAudioInputData();

  movie::Extractor *unknown00;               // Inferred role: extractor; original member name unknown.
  movie::Decoder *unknown08;                 // Inferred role: audio decoder; original member name unknown.
  movie::Decoder *unknown10;                 // Inferred role: video decoder; original member name unknown.
  nn::os::EventType unknown18;               // Inferred role: worker thread exit event; signalled by SignalAudioVideoWorkerThreadExit; original member name unknown.
  nn::os::MultiWaitHolderType unknown40;     // Inferred role: holder of the worker thread exit event; original member name unknown.
  nn::os::MultiWaitType unknown80;           // Inferred role: multi wait of the worker thread; original member name unknown.
  movie::DecoderEvents unknownb0;            // Inferred role: events of the audio decoder; original member name unknown.
  movie::DecoderEvents unknownd0;            // Inferred role: events of the video decoder; original member name unknown.
  nn::os::EventType unknownf0[4];            // Inferred role: audio decoder events; original member name unknown.
  nn::os::EventType unknown190[4];           // Inferred role: video decoder events; original member name unknown.
  nn::os::MultiWaitHolderType unknown230[4]; // Inferred role: holders of the audio decoder events; original member name unknown.
  nn::os::MultiWaitHolderType unknown330[4]; // Inferred role: holders of the video decoder events; original member name unknown.
  AudioOutRenderer *unknown430;              // Inferred role: audio renderer; original member name unknown.
  VideoRenderer *unknown438;                 // Inferred role: video renderer; original member name unknown.
  int unknown440;                            // Inferred role: track count of the extractor; original member name unknown.
  int unknown444;                            // Inferred role: video width; original member name unknown.
  int unknown448;                            // Inferred role: video height; original member name unknown.
  int unknown44c;                            // Set to -1 by the constructor; role unknown, original member name unknown.
  int unknown450;                            // Set to -1 by the constructor; role unknown, original member name unknown.
  u8 _454[0x458 - 0x454];
  double unknown458; // Inferred role: video frame rate, -1.0 from the constructor; original member name unknown.
  s64 unknown460;    // Set to -1 by the constructor; role unknown, original member name unknown.
  int unknown468;    // Inferred role: index of the selected audio track, -1 from the constructor; original member name unknown.
  int unknown46c;    // Inferred role: index of the selected video track, -2 from the constructor; original member name unknown.
  u64 unknown470;    // Inferred role: stack size of the three threads, 0x40000 from the constructor; original member name unknown.
  void *unknown478;  // Inferred role: stack of the video input reader thread, allocated by CreateThreadForVideoInputReader; original member name unknown.
  bool unknown480;   // Inferred role: video input reader thread stop requested; set before its message queue is signalled; original member name unknown.
  bool unknown481;   // Inferred role: video input reader thread exists; guards its shutdown; original member name unknown.
  u8 _482[0x488 - 0x482];
  nn::os::ThreadType unknown488; // Inferred role: video input reader thread, waited and destroyed by StopAndDestroyVideoInputReaderThread; original member name unknown.
  void *unknown648;              // Inferred role: stack of the audio input reader thread, allocated by CreateThreadForAudioInputReader; original member name unknown.
  bool unknown650;               // Inferred role: audio input reader thread stop requested; set before its message queue is signalled; original member name unknown.
  bool unknown651;               // Inferred role: audio input reader thread exists; guards its shutdown; original member name unknown.
  u8 _652[0x658 - 0x652];
  nn::os::ThreadType unknown658; // Inferred role: audio input reader thread, waited and destroyed by StopAndDestroyAudioInputReaderThread; original member name unknown.
  void *unknown818;              // Inferred role: stack of the worker thread, allocated by CreateThreadForAudioVideoWorker; original member name unknown.
  bool unknown820;               // Inferred role: worker thread stop requested; set before the worker event is signalled; original member name unknown.
  bool unknown821;               // Inferred role: worker thread exists; guards the worker thread shutdown; original member name unknown.
  u8 _822[0x828 - 0x822];
  nn::os::ThreadType unknown828; // Inferred role: worker thread, waited and destroyed by StopAndDestroyAudioVideoWorkerThread; original member name unknown.
  std::vector<int> unknown9e8;   // Inferred role: audio index list; original member name unknown.
  std::vector<int> unknowna00;   // Inferred role: video index list; original member name unknown.
  nn::os::MutexType unknowna18;  // Inferred role: audio index list mutex; original member name unknown.
  nn::os::MutexType unknowna38;  // Inferred role: video index list mutex; original member name unknown.
  u64 unknowna58;                // Inferred role: capacity of the two message queues, 0x80 from Initialize; original member name unknown.
  size_t *unknowna60;            // Inferred role: buffer of the video input reader message queue; original member name unknown.
  nn::os::MessageQueueType
      unknowna68;     // Inferred role: video input reader message queue; messages sent by SignalVideoInputReadThreadExit and SignalVideoInputBufferAvailable; original member name unknown.
  size_t *unknownab0; // Inferred role: buffer of the audio input reader message queue; original member name unknown.
  nn::os::MessageQueueType
      unknownab8;  // Inferred role: audio input reader message queue; messages sent by SignalAudioInputReadThreadExit and SignalAudioInputBufferAvailable; original member name unknown.
  int unknownb00;  // Inferred role: codec type of the audio decoder, set by CreateDecoders; original member name unknown.
  int unknownb04;  // Inferred role: codec type of the video decoder, set by CreateDecoders; original member name unknown.
  bool unknownb08; // Inferred role: cleared by the constructor and set by CreateDecoders; start of the two decoder flags; original member name unknown.
  bool unknownb09; // Inferred role: set by CreateDecoders; original member name unknown.
  bool unknownb0a; // Inferred role: tested when the extractor reaches the end of the stream; original member name unknown.
  u8 _b0b[0xb0c - 0xb0b];
  int unknownb0c;                        // Inferred role: count of the times the extractor went back to the start; original member name unknown.
  movie::MediaData unknownb10[2];        // Inferred role: format of the tracks; original member name unknown.
  movie::ClientStreamReader *unknownb20; // Inferred role: stream reader of the extractor, set by CreateExtractor; original member name unknown.
  MediaClock *unknownb28;                // Inferred role: media clock, allocated by Initialize and deleted by Finalize; original member name unknown.
  bool unknownb30;                       // Inferred role: playback finished; original member name unknown.
  u8 _b31[0xb38 - 0xb31];
  u64 unknownb38;  // Cleared by the constructor and Initialize; role unknown, original member name unknown.
  u64 unknownb40;  // Cleared by the constructor and Initialize; role unknown, original member name unknown.
  bool unknownb48; // Inferred role: cleared by ResetPlaybackComplete; original member name unknown.
  bool unknownb49; // Inferred role: cleared by ResetPlaybackComplete; original member name unknown.
  bool unknownb4a; // Inferred role: end of stream reached by the extractor; original member name unknown.
  u8 _b4b[0xb4c - 0xb4b];
  int unknownb4c; // Inferred role: count of audio output buffers delivered; incremented by AudioOutputBufferAvailableEvent; original member name unknown.
  int unknownb50; // Inferred role: count of video output buffers delivered; incremented by VideoOutputBufferAvailableEvent; original member name unknown.
  int unknownb54; // Inferred role: audio output buffer target, 6 from the constructor; compared by StartPlayback; original member name unknown.
  int unknownb58; // Inferred role: video output buffer target, 4 from the constructor; compared by StartPlayback; original member name unknown.
};

static_assert(offsetof(MovieDecoderPlayer, unknown9e8) == 0x9e8, "");
static_assert(offsetof(MovieDecoderPlayer, unknowna00) == 0xa00, "");
static_assert(offsetof(MovieDecoderPlayer, unknowna18) == 0xa18, "");
static_assert(offsetof(MovieDecoderPlayer, unknown430) == 0x430, "");
static_assert(offsetof(MovieDecoderPlayer, unknown438) == 0x438, "");
static_assert(offsetof(MovieDecoderPlayer, unknownb30) == 0xb30, "");
static_assert(offsetof(MovieDecoderPlayer, unknowna38) == 0xa38, "");
static_assert(offsetof(MovieDecoderPlayer, unknown18) == 0x18, "");
static_assert(offsetof(MovieDecoderPlayer, unknown478) == 0x478, "");
static_assert(offsetof(MovieDecoderPlayer, unknown480) == 0x480, "");
static_assert(offsetof(MovieDecoderPlayer, unknown481) == 0x481, "");
static_assert(offsetof(MovieDecoderPlayer, unknown488) == 0x488, "");
static_assert(offsetof(MovieDecoderPlayer, unknown648) == 0x648, "");
static_assert(offsetof(MovieDecoderPlayer, unknown650) == 0x650, "");
static_assert(offsetof(MovieDecoderPlayer, unknown651) == 0x651, "");
static_assert(offsetof(MovieDecoderPlayer, unknown658) == 0x658, "");
static_assert(offsetof(MovieDecoderPlayer, unknown820) == 0x820, "");
static_assert(offsetof(MovieDecoderPlayer, unknown821) == 0x821, "");
static_assert(offsetof(MovieDecoderPlayer, unknown828) == 0x828, "");
static_assert(offsetof(MovieDecoderPlayer, unknowna68) == 0xa68, "");
static_assert(offsetof(MovieDecoderPlayer, unknownab8) == 0xab8, "");
static_assert(offsetof(MovieDecoderPlayer, unknownb08) == 0xb08, "");
static_assert(offsetof(MovieDecoderPlayer, unknownb09) == 0xb09, "");
static_assert(offsetof(MovieDecoderPlayer, unknownb4c) == 0xb4c, "");
static_assert(offsetof(MovieDecoderPlayer, unknownb50) == 0xb50, "");
static_assert(offsetof(MovieDecoderPlayer, unknownb54) == 0xb54, "");
static_assert(offsetof(MovieDecoderPlayer, unknownb58) == 0xb58, "");
static_assert(offsetof(MovieDecoderPlayer, unknown00) == 0x00, "");
static_assert(offsetof(MovieDecoderPlayer, unknown08) == 0x08, "");
static_assert(offsetof(MovieDecoderPlayer, unknown10) == 0x10, "");
static_assert(offsetof(MovieDecoderPlayer, unknown440) == 0x440, "");
static_assert(offsetof(MovieDecoderPlayer, unknown458) == 0x458, "");
static_assert(offsetof(MovieDecoderPlayer, unknown468) == 0x468, "");
static_assert(offsetof(MovieDecoderPlayer, unknown470) == 0x470, "");
static_assert(offsetof(MovieDecoderPlayer, unknown818) == 0x818, "");

void VideoInputReadThreadFunction(void *argument);
void AudioInputReadThreadFunction(void *argument);
void AudioVideoWorkerThreadFunction(void *argument);
void *MultimediaAllocate(size_t size, size_t alignment, void *context);
void MultimediaFree(void *pointer, void *context);
void *MultimediaReallocate(void *pointer, size_t size, void *context);
