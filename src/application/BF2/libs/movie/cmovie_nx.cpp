#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <vector>

#include "libs/movie/audio_out_renderer.h"
#include "libs/movie/cmovie_nx.h"
#include "libs/movie/media_clock.h"
#include "libs/movie/movie_decoder_player.h"
#include "libs/movie/stream_reader.h"
#include "libs/movie/video_renderer.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/fixstr.h"
#include "mtl/mem_manager.h"
#include "nn/audio.h"
#include "nn/diag.h"
#include "nn/fs.h"
#include "nn/movie.h"
#include "nn/os.h"
#include "nn/result.h"
#include "nn/time_span.h"
#include "types.h"

namespace {

bool unknown001; // Inferred role: movie is paused; original name unknown.
bool unknown002; // Inferred role: home menu entered; original name unknown.

// Inferred role: releases a block of the movie allocator, reached through the ICMovie instance; original name unknown.
void unknown003(void *pointer) {
  CMovieNX::CMovie *movie = static_cast<CMovieNX::CMovie *>(ICMovie::get());
  if (movie != nullptr) {
    movie->unknown20->deallocate(pointer);
  }
}

// Inferred role: releases a block of the movie allocator and clears the pointer to it; original name unknown.
void unknown005(void *&pointer) {
  if (pointer != nullptr) {
    unknown003(pointer);
    pointer = nullptr;
  }
}

// Inferred role: writes one RGB pixel from a luma sample and the centred chroma samples (BT.601). User: CMovie::update (0x710069b148). Form tried without it: the four colour terms
// computed in the caller and passed, 21 differing rows.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
void writePixel(u8 *pixel, f32 luma, f32 du, f32 dv) {
  int r = luma + 1.402f * dv;
  int g = luma - 0.34414f * du - 0.71414f * dv;
  int b = luma + 1.772f * du;
  r = mm::max(r, 0);
  g = mm::max(g, 0);
  b = mm::max(b, 0);
  r = mm::min(255, r);
  g = mm::min(255, g);
  b = mm::min(255, b);
  pixel[0] = r;
  pixel[1] = g;
  pixel[2] = b;
}

// Inferred role: fills an NV12 frame with grey noise. User: CMovie::update (0x710069b148). Forms tried without it: written in place, or with the sizes by value, 379 instructions
// against 371.
// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
void fillNoise(CMovieNX::CMovie &movie, u8 *buffer, const int &width, const int &height) {
  u8 *end = movie.randfill(buffer, width * height);
  memset(end, 0x80, width / 2 * height / 2 * 2);
}

} // namespace

namespace CMovieNX {

u8 *CMovie::randfill(u8 *buffer, size_t size) {
  unsigned int seed = rand();
  u8 *p = buffer;
  for (size_t i = 0; i < size; i++) {
    *p++ = seed >> 8;
    seed = seed * 1103515245 + 12345;
  }
  return p;
}

void CMovie::update(unsigned char *buffer, int width, int height, int pitch) {
  bool isReady = unknown08 != nullptr && unknown10 != nullptr;
  if (!isReady) {
    if (pitch == 3) {
      randfill(buffer, width * height * pitch);
    } else if (pitch != 2) {
      fillNoise(*this, buffer, width, height);
    }
  } else if (pitch == 3) {
    const u8 *luma = static_cast<const u8 *>(unknown10);
    int videoWidth = unknown08->unknown444;
    int videoHeight = unknown08->unknown448;
    const u8 *chroma = luma + videoWidth * videoHeight;
    for (int y = 0; y < videoHeight; y += 2) {
      u8 *line = buffer + y * (width * 3);
      const u8 *firstLine = luma;
      for (int x = 0; x < videoWidth; x += 2) {
        f32 du = chroma[0] - 128.0f;
        f32 dv = chroma[1] - 128.0f;
        writePixel(line, firstLine[0], du, dv);
        writePixel(line + 3, firstLine[1], du, dv);
        writePixel(line + width * 3, luma[videoWidth], du, dv);
        writePixel(line + width * 3 + 3, luma[videoWidth + 1], du, dv);
        luma += 2;
        chroma += 2;
        firstLine += 2;
        line += 6;
      }
      luma += videoWidth;
    }
  } else {
    const u8 *luma = static_cast<const u8 *>(unknown10);
    int videoWidth = unknown08->unknown444;
    int videoHeight = unknown08->unknown448;
    if (pitch != 2) {
      u8 *lumaLine = buffer;
      const u8 *chroma = luma + videoWidth * videoHeight;
      u8 *chromaLine = buffer + width * height;
      for (int y = 0; y < videoHeight; y += 2) {
        memcpy(lumaLine, luma, videoWidth);
        lumaLine += width;
        luma += videoWidth;
        memcpy(lumaLine, luma, videoWidth);
        lumaLine += width;
        luma += videoWidth;
        memcpy(chromaLine, chroma, videoWidth / 2 * 2);
        chromaLine += width / 2 * 2;
        chroma += videoWidth / 2 * 2;
      }
    }
  }
  nn::os::FlushDataCache(buffer, width * height * pitch);
  if (!unknown001 && !unknown002 && unknown08 != nullptr && unknown08->unknown438 != nullptr) {
    unknown08->unknown438->unknown268 = false;
  }
}

void CMovie::initialize(mm::mtl::IAllocator *allocator) {
  unknown08 = nullptr;
  unknown18 = 0x151800;
  unknown20 = allocator;
  unknown10 = allocator->allocate(unknown18, 0x1000);
  u8 *end = randfill(static_cast<u8 *>(unknown10), 0xe1000);
  *static_cast<u32 *>(unknown10) = 0xdeadbeef;
  memset(end, 0x80, 0x70800);
  nn::os::FlushDataCache(unknown10, unknown18);
  unknown001 = false;
  unknown002 = false;
}

void CMovie::doHomeMenu(bool isEnter) { unknown002 = isEnter; }

void CMovie::finalize() {
  if (unknown10 != nullptr) {
    unknown20->deallocate(unknown10);
    unknown10 = nullptr;
  }
}

int CMovie::set_file(const char *path) {
  *static_cast<u32 *>(unknown10) = 0xdeadbeef;
  mm::mtl::FixStr<256> fullPath;
  fullPath.format("rom:/%s", path);
  unknown08 = new MovieDecoderPlayer();
  movie::Status status = unknown08->Initialize(5);
  unknown08->unknownb0a = false;
  if (status != movie::Status_Success) {
    return 1;
  }
  if (unknown08 != nullptr && unknown08->CreateExtractor(fullPath.c_str(), static_cast<movie::ContainerType>(3), &unknown08->unknown00, &unknown08->unknownb20) == movie::Status_Success &&
      unknown08->CreateDecoders(unknown08->unknown00) == movie::Status_Success) {
    unknown08->CreateAudioVideoRenderer();
    if (unknown08->unknownb08) {
      if (unknown08->unknown430->Initialize(unknown08->unknownb28) != movie::Status_Success) {
        return 1;
      }
      if (unknown08->unknown430->Open(unknown08->unknown08, 48000, 2, true) != movie::Status_Success) {
        return 1;
      }
    }
    if (unknown08->unknownb09) {
      if (unknown08->unknown438->Initialize(static_cast<char *>(unknown10), unknown18, unknown08->unknownb28) != movie::Status_Success) {
        return 1;
      }
      if (unknown08->unknownb08) {
        unknown08->unknown458 = -1.0;
      }
      unknown08->unknown438->Open(unknown08->unknown10, unknown08->unknown444, unknown08->unknown448, unknown08->unknown458);
    }
    unknown08->StartAudioInputReaderThread();
    unknown08->StartVideoInputReaderThread();
    unknown08->StartAudioVideoWorkerThread();
    movie::Status startStatus = movie::Status_Success;
    if (unknown08->unknown08 != nullptr) {
      startStatus = unknown08->unknown08->unknown004();
    }
    if (unknown08->unknown10 != nullptr) {
      startStatus = unknown08->unknown10->unknown004();
    }
    if (startStatus == movie::Status_Success) {
      if (unknown08->unknown430 != nullptr) {
        unknown08->unknown430->Start();
      }
      if (unknown08->unknown438 != nullptr) {
        unknown08->unknown438->Start(unknown08->unknown444, unknown08->unknown448);
      }
      unknown001 = true;
      return 0;
    }
  }
  return 1;
}

float CMovie::get_length() { return 0.0f; }

float CMovie::pos() { return 0.0f; }

void CMovie::play() {
  if (unknown001 == true) {
    unknown001 = false;
  }
}

void CMovie::pause() {
  if (!unknown001) {
    unknown001 = true;
  }
}

bool CMovie::isstandby() {
  if (unknown08 == nullptr) {
    return false;
  }
  if (unknown08->unknown438 != nullptr) {
    return unknown08->unknown438->unknown268;
  }
  return false;
}

bool CMovie::ispause() { return unknown001; }

bool CMovie::isplaying() {
  MovieDecoderPlayer *player = unknown08;
  if (player == nullptr) {
    return false;
  }
  return !player->IsPlaybackComplete();
}

void CMovie::stop() {
  MovieDecoderPlayer *player = unknown08;
  if (player == nullptr || !player->unknownb09) {
    return;
  }
  if (player->unknown08 != nullptr) {
    player->unknown08->unknown005();
    player = unknown08;
  }
  if (player->unknown10 != nullptr) {
    player->unknown10->unknown005();
    player = unknown08;
  }
  if (player->unknown481) {
    player->unknown480 = true;
    nn::os::SendMessageQueue(&player->unknowna68, 2);
    nn::os::WaitThread(&player->unknown488);
    nn::os::DestroyThread(&player->unknown488);
    player->unknown481 = false;
    player = unknown08;
  }
  if (player->unknown651) {
    player->unknown650 = true;
    nn::os::SendMessageQueue(&player->unknownab8, 4);
    nn::os::WaitThread(&player->unknown658);
    nn::os::DestroyThread(&player->unknown658);
    player->unknown651 = false;
    player = unknown08;
  }
  player->StopAudioVideoRenderer();
  unknown08->DestroypAudioVideoRenderer();
  player = unknown08;
  if (player->unknown08 != nullptr) {
    delete player->unknown08;
    unknown08->unknown08 = nullptr;
    player = unknown08;
  }
  if (player->unknown10 != nullptr) {
    delete player->unknown10;
    unknown08->unknown10 = nullptr;
    player = unknown08;
  }
  if (player->unknown00 != nullptr) {
    delete player->unknown00;
    unknown08->unknown00 = nullptr;
    player = unknown08;
  }
  if (player->unknownb20 != nullptr) {
    delete player->unknownb20;
    unknown08->unknownb20 = nullptr;
    player = unknown08;
  }
  player->Finalize();
  player = unknown08;
  delete player;
  unknown08 = nullptr;
  nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(1));
}

} // namespace CMovieNX

MediaClock::MediaClock() {
  nn::os::InitializeMutex(&unknown00, false, 0);
  unknown20 = -1;
  unknown28 = -1;
  unknown30 = 0x7fffffffffffffff;
  unknown38 = -1;
}

MediaClock::~MediaClock() { nn::os::FinalizeMutex(&unknown00); }

movie::Status MediaClock::SetMediaStartTime(s64 mediaStartTimeUs) {
  nn::os::LockMutex(&unknown00);
  this->unknown38 = mediaStartTimeUs;
  nn::os::UnlockMutex(&unknown00);
  return movie::Status_Success;
}

movie::Status MediaClock::ClearAnchorTime() {
  nn::os::LockMutex(&unknown00);
  unknown20 = -1;
  unknown28 = -1;
  nn::os::UnlockMutex(&unknown00);
  return movie::Status_Success;
}

movie::Status MediaClock::GetMediaTime(s64 currentTimeUs, s64 *mediaTimeUs, bool ignoreClamp) const {
  if (unknown28 == -1) {
    return movie::Status_UNKNOWN_4096;
  }
  s64 mediaTime = unknown20 + (currentTimeUs - unknown28); // Inferred: media time elapsed since the anchor, from the anchor pair.
  if (mediaTime > unknown30 && !ignoreClamp) {
    mediaTime = unknown30;
  }
  if (mediaTime < unknown38) {
    mediaTime = unknown38;
  }
  if (mediaTime < 0) {
    mediaTime = 0;
  }
  *mediaTimeUs = mediaTime;
  return movie::Status_Success;
}

movie::Status MediaClock::UpdateAnchorTime(s64 mediaTimeUs, s64 realTimeUs, s64 maxTimeUs) {
  if (mediaTimeUs < 0 || realTimeUs < 0) {
    return movie::Status_UNKNOWN_4096;
  }
  nn::os::LockMutex(&unknown00);
  movie::Status status = movie::Status_UNKNOWN_4096;
  s64 nowUs = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).unknown001();
  s64 anchorUs = mediaTimeUs + (nowUs - realTimeUs);
  if (anchorUs >= 0) {
    unknown20 = anchorUs;
    unknown28 = nowUs;
    unknown30 = maxTimeUs;
    status = movie::Status_Success;
  }
  nn::os::UnlockMutex(&unknown00);
  return status;
}

movie::Status MediaClock::GetRealTimeForMediaTime(s64 mediaTimeUs, s64 *realTimeUs) {
  if (realTimeUs == nullptr) {
    return movie::Status_UNKNOWN_4107;
  }
  nn::os::LockMutex(&unknown00);
  s64 nowUs = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).unknown001();
  s64 nowMediaTimeUs;
  movie::Status status = GetMediaTime(nowUs, &nowMediaTimeUs, true);
  if (status == movie::Status_Success) {
    *realTimeUs = nowUs + mediaTimeUs - nowMediaTimeUs;
  }
  nn::os::UnlockMutex(&unknown00);
  return status;
}

StreamReader::~StreamReader() {}

bool StreamReader::Open(const char *path, void **handle) {
  unknown08 = new nn::fs::FileHandle;
  unknown08->handle = nullptr;
  if (!nn::fs::OpenFile(unknown08, path, 1).IsSuccess()) {
    return false;
  }
  *handle = unknown08;
  nn::fs::GetFileSize(&unknown10, *unknown08);
  return true;
}

size_t StreamReader::ReadAt(void *handle, s64 offset, void *buffer, size_t size) {
  size_t readSize = 0;
  nn::fs::FileHandle fileHandle = *static_cast<nn::fs::FileHandle *>(handle);
  if (fileHandle.handle == unknown08->handle) {
    nn::fs::ReadFile(&readSize, fileHandle, offset, buffer, size);
  }
  return readSize;
}

bool StreamReader::Close(void *handle) {
  nn::fs::FileHandle fileHandle = *static_cast<nn::fs::FileHandle *>(handle);
  if (fileHandle.handle != unknown08->handle) {
    return false;
  }
  nn::fs::CloseFile(fileHandle);
  delete unknown08;
  return true;
}

void StreamReader::GetSize(void *handle, s64 *size) {
  if (static_cast<nn::fs::FileHandle *>(handle)->handle == unknown08->handle) {
    *size = unknown10;
  }
}

VideoRenderer::VideoRenderer() {
  unknown20 = 0x40000;
  unknown28 = nullptr;
  unknown250 = 0;
  unknown258 = nullptr;
  unknown268 = false;
  unknown269 = false;
}

movie::Status VideoRenderer::Open(movie::Decoder *decoder, int unknown01, int unknown02, double unknown03) {
  unknown260 = unknown01;
  unknown264 = unknown02;
  unknown00 = decoder;
  unknown18 = unknown03;
  return movie::Status_Success;
}

s64 VideoRenderer::GetVideoPostDelayUs() {
  mm::clampRef<s64>(m_videoPostDelayUs, 2000, 300000);
  return m_videoPostDelayUs;
}

void VideoRenderer::Close() {
  m_doneProcessing = true;
  if (unknown0a) {
    if (unknown08) {
      nn::os::WaitThread(&unknown30);
      unknown08 = false;
    }
    nn::os::DestroyThread(&unknown30);
    unknown0a = false;
  }
}

movie::Status VideoRenderer::Start(int unknown01, int unknown02) {
  unknown260 = unknown01;
  unknown264 = unknown02;
  nn::os::StartThread(&unknown30);
  unknown08 = true;
  return movie::Status_Success;
}

VideoRenderer::~VideoRenderer() {
  if (unknown28 != nullptr) {
    unknown003(unknown28);
  }
}

movie::Status VideoRenderer::Initialize(char *buffer, u64 length, MediaClock *clock) {
  unknown258 = buffer;
  unknown250 = length;
  unknown08 = false;
  m_doneProcessing = false;
  unknown10 = 0;
  unknown0a = false;
  unknown270 = clock;
  unknown288 = 0;
  unknown28c = true;
  nn::os::InitializeMutex(&unknown230, false, 0);
  unknown28 = MultimediaAllocate(unknown20, 0x1000, nullptr);
  nn::Result result = nn::os::CreateThread(&unknown30, VideoRendererThreadFunction, this, unknown28, unknown20, 15);
  unknown0a = true;
  if (!result.IsSuccess()) {
    return movie::Status_UNKNOWN_4096;
  }
  nn::os::SetThreadName(&unknown30, "thVideoRenderer");
  return movie::Status_Success;
}

movie::Status VideoRenderer::Finalize() {
  if (unknown28 != nullptr) {
    unknown003(unknown28);
    unknown28 = nullptr;
  }
  nn::os::FinalizeMutex(&unknown230);
  return movie::Status_Success;
}

void VideoRenderer::Stop() {
  nn::os::LockMutex(&unknown230);
  int count = static_cast<int>(unknown210.size());
  for (int i = 0; i < count; i++) {
    unknown00->unknown014(unknown210.front().unknown00);
    unknown210.erase(unknown210.begin());
  }
  nn::os::UnlockMutex(&unknown230);
}

s64 VideoRenderer::GetRealTimeUs(s64 mediaTimeUs, s64 currentTimeUs) {
  s64 realTimeUs;
  if (unknown270->GetRealTimeForMediaTime(mediaTimeUs, &realTimeUs) != movie::Status_Success) {
    realTimeUs = currentTimeUs + (mediaTimeUs - unknown290);
  }
  return realTimeUs;
}

bool VideoRenderer::AVSync(s64 presentationTimeUs) {
  unknown10 = presentationTimeUs;
  if (unknown28c) {
    unknown28c = false;
    unknown280 = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).unknown001();
    unknown270->UpdateAnchorTime(unknown10, unknown280, 0x7fffffffffffffff);
  }
  s64 nowUs = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).unknown001();
  s64 lateUs = nowUs - GetRealTimeUs(unknown10, nowUs);
  unknown290 = unknown10;
  m_videoPostDelayUs = -lateUs;
  bool isDropped = false;
  if (lateUs > 40000) {
    unknown288++;
    isDropped = true;
  } else if (lateUs <= 0) {
    return false;
  }
  m_videoPostDelayUs = 0;
  return isDropped;
}

movie::Status VideoRenderer::Render() {
  movie::Buffer buffer;
  nn::os::LockMutex(&unknown230);
  if (static_cast<int>(unknown210.size()) > 0) {
    VideoData *data = &unknown210.front();
    int flags = data->unknown10;
    int index = data->unknown00;
    bool dropped = AVSync(data->unknown08);
    if (flags == 4) {
      unknown269 = true;
    }
    if (dropped) {
      unknown00->unknown014(index);
      unknown210.erase(unknown210.begin());
    } else {
      if (!unknown268) {
        buffer.SetDataAndCapacity(unknown258, unknown250);
        buffer.SetRange(0, static_cast<int>(unknown250));
        unknown00->unknown012(data->unknown00, &buffer);
        unknown00->unknown014(data->unknown00);
        unknown210.erase(unknown210.begin());
        unknown268 = true;
      }
      if (data->unknown10 == 4) {
        unknown269 = true;
      }
    }
    nn::os::UnlockMutex(&unknown230);
    return movie::Status_Success;
  }
  nn::os::UnlockMutex(&unknown230);
  return movie::Status_Success;
}

void VideoRendererThreadFunction(void *argument) {
  VideoRenderer *renderer = static_cast<VideoRenderer *>(argument);
  while (!renderer->DoneProcessing()) {
    if (!renderer->unknown268 || (unknown001 == false && !unknown002)) {
      renderer->Render();
    }
    nn::os::SleepThread(nn::TimeSpan::FromMicroSeconds(renderer->GetVideoPostDelayUs()));
  }
}

bool VideoRenderer::DoneProcessing() { return m_doneProcessing; }

AudioOutRenderer::AudioOutRenderer() {
  unknown398 = 0x20000;
  unknown418.unknown00 = 0x10;
  unknown418.unknown04 = 0x2000;
  unknown488 = 0x8000;
  unknown390 = nullptr;
  unknown30 = 0x20000;
  unknown38 = nullptr;
  unknown4b0 = false;
  unknown428 = 0;
  unknown420 = 0x1000;
  unknown424 = false;
}

AudioOutRenderer::~AudioOutRenderer() {}

movie::Status AudioOutRenderer::Initialize(MediaClock *clock) {
  unknown20 = 2;
  m_rendererSleepTimeMs = 5;
  unknown370 = 0x10;
  unknown488 = 0x8000;
  unknown4b8 = clock;
  unknown10.unknown04 = 0;
  unknown08 = false;
  unknown28 = 0;
  unknown0a = false;
  unknown0c = false;
  unknown38 = nullptr;
  unknown4c8 = -1;
  m_exitThread = false;
  unknown4c0 = -1;
  m_audioOutStarted = false;
  unknown4d0 = 0;
  unknown10.unknown00 = 0;
  unknown424 = false;
  nn::os::InitializeMutex(&unknown490, false, 0);
  unknown378[2] = nullptr;
  unknown378[1] = nullptr;
  unknown378[0] = nullptr;
  unknown478 = new movie::Buffer(0x4000);
  unknown478->SetRange(0, 0);
  unknown390 = MultimediaAllocate(unknown398, 0x1000, nullptr);
  if (unknown390 == nullptr) {
    return movie::Status_UNKNOWN_4098;
  }
  int offset = 0;
  for (int i = 0; i < unknown418.unknown00; i++) {
    movie::Buffer buffer(static_cast<char *>(unknown390) + offset, unknown418.unknown04);
    offset += unknown418.unknown04;
    unknown448.push_back(buffer);
  }
  unknown38 = MultimediaAllocate(unknown30, 0x1000, nullptr);
  nn::Result result = nn::os::CreateThread(&unknown40, AudioOutRendererThreadFunction, this, unknown38, unknown30, 8);
  unknown0a = true;
  if (!result.IsSuccess()) {
    return movie::Status_UNKNOWN_4096;
  }
  nn::os::SetThreadName(&unknown40, "thAudioRenderer");
  return movie::Status_Success;
}

movie::Status AudioOutRenderer::Render() {
  GenerateFixedSizeAudioFrame();
  nn::os::LockMutex(&unknown490);
  if (unknown460.size() == 0) {
    nn::os::UnlockMutex(&unknown490);
    return movie::Status_Success;
  }
  movie::Buffer &front = unknown460.front();
  void *source = front.Base();
  int sourceSize = front.Size();
  u32 flags = front.GetUint32Data();
  s64 presentationTimeUs = front.GetInt64Data();
  void *block = front.Base();
  size_t capacity = front.Capacity();
  nn::os::UnlockMutex(&unknown490);
  if (source == nullptr || sourceSize == 0) {
    if (flags == 4) {
      unknown4b0 = true;
    }
    return movie::Status_Success;
  }
  nn::audio::AudioOutBuffer *released = nn::audio::GetReleasedAudioOutBuffer(&unknown200);
  if (released == nullptr) {
    return movie::Status_Success;
  }
  void *destination = nn::audio::GetAudioOutBufferDataPointer(released);
  nn::audio::GetAudioOutBufferDataSize(released);
  unknown28 = presentationTimeUs;
  if (unknown4c0 >= 0 && unknown4b8 != nullptr) {
    s64 nowUs = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).unknown001();
    s64 startTimeUs = unknown4c0;
    s64 mediaTimeUs = startTimeUs + GetPlayedOutAudioDurationUs(nowUs);
    unknown4b8->UpdateAnchorTime(mediaTimeUs, nowUs, unknown28);
    if (unknown4c8 == -1) {
      unknown4c8 = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).unknown001();
      unknown4b8->SetMediaStartTime(unknown4c0);
    }
  }
  size_t size = sourceSize;
  if (unknown1c < unknown10.unknown04) {
    u16 *output = static_cast<u16 *>(destination);
    const u16 *input = static_cast<const u16 *>(source);
    int count = size / 2;
    for (int i = 0; i < count; i++) {
      u16 sample = input[i];
      for (int j = 0; j < unknown10.unknown04; j++) {
        *output++ = sample;
      }
    }
    size *= unknown10.unknown04;
  } else {
    memcpy(destination, source, size);
  }
  unknown4d0 += size / unknown20;
  int durationMs = size * 1000 / unknown20 / unknown10.unknown00;
  m_rendererSleepTimeMs = durationMs / static_cast<int>(ceil(durationMs / 8.3333));
  nn::audio::SetAudioOutBufferInfo(released, destination, unknown488, size);
  nn::audio::AppendAudioOutBuffer(&unknown200, released);
  if (flags == 4) {
    unknown4b0 = true;
  }
  movie::Buffer buffer(block, capacity);
  nn::os::LockMutex(&unknown490);
  unknown448.push_back(buffer);
  unknown460.erase(unknown460.begin());
  nn::os::UnlockMutex(&unknown490);
  return movie::Status_Success;
}

void AudioOutRendererThreadFunction(void *argument) {
  AudioOutRenderer *renderer = static_cast<AudioOutRenderer *>(argument);
  while (!renderer->ExitThread()) {
    if (renderer->IsAudioOutStarted() && unknown001 == false && !unknown002) {
      renderer->Render();
    }
    nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(renderer->GetRendererSleepTimeMs()));
  }
}
movie::Status AudioOutRenderer::Open(movie::Decoder *decoder, u32 unknown01, int unknown02, bool unknown03) {
  const unknown001 format = {48000, 2};
  unknown18 = unknown01;
  unknown1c = unknown02;
  unknown10 = format;
  unknown00 = decoder;
  unknown20 = 4;
  nn::audio::AudioOutParameter parameter;
  nn::audio::InitializeAudioOutParameter(&parameter);
  parameter.sampleRate = unknown10.unknown00;
  unknown424 = unknown03;
  nn::Result result = nn::audio::OpenDefaultAudioOut(&unknown200, parameter);
  movie::Status status;
  if (!result.IsSuccess()) {
    status = movie::Status_UNKNOWN_4096;
  } else {
    nn::audio::GetAudioOutChannelCount(&unknown200);
    status = movie::Status_Success;
  }
  unknown368 = nn::audio::GetAudioOutSampleFormat(&unknown200);
  unknown370 = nn::audio::GetSampleByteSize(unknown368);
  unknown0c = true;
  return status;
}

movie::Status AudioOutRenderer::Start() {
  unknown4c8 = -1;
  unknown4b8->SetMediaStartTime(-1);
  nn::audio::GetAudioOutChannelCount(&unknown200);
  nn::audio::GetAudioOutSampleRate(&unknown200);
  nn::audio::GetAudioOutSampleFormat(&unknown200);
  for (int i = 0; i < 3; i++) {
    unknown378[i] = MultimediaAllocate(unknown488, 0x1000, nullptr);
    memset(unknown378[i], 0, 0x400);
    nn::audio::SetAudioOutBufferInfo(&unknown3a0[i], unknown378[i], unknown488, 0x400);
    nn::audio::AppendAudioOutBuffer(&unknown200, &unknown3a0[i]);
  }
  nn::Result result = nn::audio::StartAudioOut(&unknown200);
  movie::Status status;
  if (!result.IsSuccess()) {
    status = movie::Status_UNKNOWN_4096;
  } else {
    status = movie::Status_Success;
    m_audioOutStarted = true;
  }
  nn::os::StartThread(&unknown40);
  unknown08 = true;
  return status;
}

movie::Status AudioOutRenderer::Finalize() {
  nn::os::FinalizeMutex(&unknown490);
  if (unknown38 != nullptr) {
    unknown003(unknown38);
  }
  unknown005(unknown378[0]);
  unknown005(unknown378[1]);
  unknown005(unknown378[2]);
  unknown005(unknown390);
  if (unknown478 != nullptr) {
    delete unknown478;
    unknown478 = nullptr;
  }
  unknown430.clear();
  unknown448.clear();
  unknown460.clear();
  return movie::Status_Success;
}

void AudioOutRenderer::Stop() {
  nn::os::LockMutex(&unknown490);
  int count = static_cast<int>(unknown430.size());
  for (int i = 0; i < count; i++) {
    if (unknown00 != nullptr) {
      audioData *data = &unknown430.front();
      unknown00->unknown014(data->unknown00);
    }
    unknown430.erase(unknown430.begin());
  }
  nn::os::UnlockMutex(&unknown490);
}

void AudioOutRenderer::Close() {
  m_exitThread = true;
  if (unknown0a) {
    if (unknown08) {
      nn::os::WaitThread(&unknown40);
      unknown08 = false;
    }
    nn::os::DestroyThread(&unknown40);
    unknown0a = false;
  }
  if (unknown0c) {
    nn::audio::StopAudioOut(&unknown200);
    nn::audio::CloseAudioOut(&unknown200);
    unknown0c = false;
  }
  nn::os::LockMutex(&unknown490);
  int count = static_cast<int>(unknown430.size());
  for (int i = 0; i < count; i++) {
    unknown00->unknown014(unknown430.front().unknown00);
    unknown430.erase(unknown430.begin());
  }
  nn::os::UnlockMutex(&unknown490);
}

u64 AudioOutRenderer::GetRendererSleepTimeMs() { return m_rendererSleepTimeMs; }

s64 AudioOutRenderer::GetPlayedOutAudioDurationUs(s64 currentTimeUs) {
  s64 startTimeUs = unknown4c8;
  if (unknown4c8 == -1) {
    unknown4c8 = currentTimeUs;
    startTimeUs = currentTimeUs;
  }
  s64 elapsed = currentTimeUs - startTimeUs;
  s64 duration = unknown4d0 * 1000000 / unknown10.unknown00;
  return elapsed > duration ? duration : elapsed;
}

bool AudioOutRenderer::ExitThread() { return m_exitThread; }

bool AudioOutRenderer::IsAudioOutStarted() { return m_audioOutStarted; }

// Inferred role: appends the data of a buffer behind the data of another; original name unknown.
static inline void unknown003(movie::Buffer &destination, movie::Buffer *const &source) {
  memcpy(destination.Base() + destination.Offset(), source->Base() + source->Offset(), source->Size());
  destination.SetRange(0, destination.Offset() + source->Size());
}

void AudioOutRenderer::GenerateFixedSizeAudioFrame() {
  nn::os::LockMutex(&unknown490);
  int audioCount = static_cast<int>(unknown430.size());
  int bufferCount = static_cast<int>(unknown448.size());
  if (audioCount > 0 && bufferCount > 0) {
    audioData &data = unknown430.front();
    movie::Buffer &buffer = unknown448.front();
    if (unknown424) {
      if (unknown478->Size() > 0 && static_cast<size_t>(unknown478->Size()) <= buffer.Capacity()) {
        unknown003(buffer, unknown478);
        buffer.SetInt64Data(unknown478->GetInt64Data());
      } else {
        unknown478->SetInt64Data(data.unknown08);
      }
    }
    if (unknown00 != nullptr) {
      unknown00->unknown012(data.unknown00, unknown478);
      buffer.SetUint32Data(data.unknown10);
      buffer.SetInt64Data(data.unknown08);
    }
    if (unknown424) {
      if (buffer.Size() == 0) {
        buffer.SetInt64Data(unknown478->GetInt64Data());
      }
      size_t blockSize = unknown420;
      size_t size = buffer.Size();
      size_t capacity = buffer.Capacity();
      u32 rest = unknown478->Size();
      size_t limit = blockSize > capacity ? capacity : blockSize;
      u32 space = limit > size ? limit - size : 0;
      int copy = 0;
      if (static_cast<int>(space) > 0 && rest != 0) {
        copy = rest < space ? rest : space;
      }
      if (copy > 0) {
        memcpy(buffer.Base() + size, unknown478->Base() + unknown478->Offset(), copy);
        buffer.SetRange(0, copy + size);
        movie::Buffer *source = unknown478;
        if (rest > static_cast<u32>(copy)) {
          source->SetRange(source->Offset() + copy, rest - copy);
          s64 time = data.unknown08 + (unknown20 > 0 && unknown10.unknown00 > 0 ? copy * 1000 / unknown20 / unknown10.unknown00 * 1000 : 0);
          unknown478->SetInt64Data(time);
        } else {
          source->SetInt64Data(-1);
          unknown478->SetInt32Data(-1);
          unknown478->SetUint32Data(0);
          unknown478->SetRange(0, 0);
        }
      }
    } else {
      unknown003(buffer, unknown478);
    }
    if (!unknown424 || buffer.Size() == unknown420 || buffer.GetUint32Data() == 4) {
      unknown460.emplace_back(buffer);
      unknown448.erase(unknown448.begin());
    }
    if (unknown00 != nullptr) {
      unknown00->unknown014(data.unknown00);
    }
    unknown430.erase(unknown430.begin());
  }
  nn::os::UnlockMutex(&unknown490);
}

void AudioOutRenderer::OnOutputAvailable(int index, s64 presentationTimeUs, u32 flags) {
  audioData data;
  data.unknown00 = index;
  data.unknown08 = presentationTimeUs;
  data.unknown10 = flags;
  nn::os::LockMutex(&unknown490);
  unknown430.push_back(data);
  nn::os::UnlockMutex(&unknown490);
  GenerateFixedSizeAudioFrame();
  if (unknown4c0 == -1) {
    unknown4b8->SetMediaStartTime(presentationTimeUs);
    unknown4c0 = presentationTimeUs;
  }
}

void VideoRenderer::OnOutputAvailable(int index, s64 presentationTimeUs, u32 flags) {
  VideoData data;
  data.unknown00 = index;
  data.unknown08 = presentationTimeUs;
  data.unknown10 = flags;
  nn::os::LockMutex(&unknown230);
  unknown210.push_back(data);
  nn::os::UnlockMutex(&unknown230);
}

MovieDecoderPlayer::MovieDecoderPlayer() {
  unknown00 = nullptr;
  unknown08 = nullptr;
  unknown10 = nullptr;
  unknown430 = nullptr;
  unknown438 = nullptr;
  unknownb00 = 0;
  unknownb54 = 6;
  unknown440 = 0;
  unknownb58 = 4;
  unknown470 = 0x40000;
  unknownb04 = 0;
  unknown444 = -1;
  unknown448 = -1;
  unknown44c = -1;
  unknown450 = -1;
  unknown468 = -1;
  unknown46c = -2;
  unknown458 = -1.0;
  unknown460 = -1;
  unknownb48 = true;
  unknownb49 = true;
  unknownb08 = false;
  unknownb09 = false;
  unknownb20 = nullptr;
  unknownb28 = nullptr;
  unknownb30 = false;
  unknownb38 = 0;
  unknownb40 = 0;
  unknownb4c = 0;
  unknownb50 = 0;
  nn::os::InitializeMutex(&unknowna38, false, 0);
  nn::os::InitializeMutex(&unknowna18, false, 0);
}

movie::Status MovieDecoderPlayer::AddBufferToAudioIndexList(int index) {
  nn::os::LockMutex(&unknowna18);
  unknown9e8.push_back(index);
  nn::os::UnlockMutex(&unknowna18);
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::RemoveBufferFromAudioIndexList(int *index) {
  int front = -1;
  nn::os::LockMutex(&unknowna18);
  if (static_cast<int>(unknown9e8.size()) > 0) {
    front = unknown9e8.front();
    unknown9e8.erase(unknown9e8.begin());
  }
  *index = front;
  nn::os::UnlockMutex(&unknowna18);
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::GetAudioIndexListSize(int *size) {
  nn::os::LockMutex(&unknowna18);
  *size = unknown9e8.size();
  nn::os::UnlockMutex(&unknowna18);
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::GetVideoIndexListSize(int *size) {
  nn::os::LockMutex(&unknowna38);
  *size = unknowna00.size();
  nn::os::UnlockMutex(&unknowna38);
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::AddBufferToVideoIndexList(int index) {
  nn::os::LockMutex(&unknowna38);
  unknowna00.push_back(index);
  nn::os::UnlockMutex(&unknowna38);
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::RemoveBufferFromVideoIndexList(int *index) {
  int front = -1;
  nn::os::LockMutex(&unknowna38);
  if (static_cast<int>(unknowna00.size()) > 0) {
    front = unknowna00.front();
    unknowna00.erase(unknowna00.begin());
  }
  *index = front;
  nn::os::UnlockMutex(&unknowna38);
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::SignalAudioVideoWorkerThreadExit() {
  nn::os::SignalEvent(&unknown18);
  return movie::Status_Success;
}

void MovieDecoderPlayer::StopAndDestroyAudioVideoWorkerThread() {
  if (unknown821) {
    unknown820 = true;
    nn::os::SignalEvent(&unknown18);
    nn::os::WaitThread(&unknown828);
    nn::os::DestroyThread(&unknown828);
    unknown821 = false;
  }
}

movie::Status MovieDecoderPlayer::SignalVideoInputReadThreadExit() {
  nn::os::SendMessageQueue(&unknowna68, 2);
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::SignalAudioInputReadThreadExit() {
  nn::os::SendMessageQueue(&unknownab8, 4);
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::SignalVideoInputBufferAvailable() {
  nn::os::SendMessageQueue(&unknowna68, 1);
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::SignalAudioInputBufferAvailable() {
  nn::os::SendMessageQueue(&unknownab8, 3);
  return movie::Status_Success;
}

void MovieDecoderPlayer::StopAndDestroyVideoInputReaderThread() {
  if (unknown481) {
    unknown480 = true;
    nn::os::SendMessageQueue(&unknowna68, 2);
    nn::os::WaitThread(&unknown488);
    nn::os::DestroyThread(&unknown488);
    unknown481 = false;
  }
}

void MovieDecoderPlayer::StopAndDestroyAudioInputReaderThread() {
  if (unknown651) {
    unknown650 = true;
    nn::os::SendMessageQueue(&unknownab8, 4);
    nn::os::WaitThread(&unknown658);
    nn::os::DestroyThread(&unknown658);
    unknown651 = false;
  }
}

void MovieDecoderPlayer::StartVideoInputReaderThread() { nn::os::StartThread(&unknown488); }

void MovieDecoderPlayer::StartAudioInputReaderThread() { nn::os::StartThread(&unknown658); }

void MovieDecoderPlayer::StartAudioVideoWorkerThread() { nn::os::StartThread(&unknown828); }

void MovieDecoderPlayer::ResetPlaybackComplete() {
  unknownb48 = false;
  unknownb49 = false;
}

movie::Status MovieDecoderPlayer::AudioFormatChangedEvent() { return movie::Status_Success; }

void MovieDecoderPlayer::Reset() {
  if (unknown08 != nullptr) {
    unknown08->unknown006();
    nn::os::LockMutex(&unknowna18);
    unknown9e8.clear();
    unknown430->Stop();
    nn::os::UnlockMutex(&unknowna18);
  }
  if (unknown10 != nullptr) {
    unknown10->unknown006();
    nn::os::LockMutex(&unknowna38);
    unknowna00.clear();
    unknown438->Stop();
    nn::os::UnlockMutex(&unknowna38);
  }
  if (unknown46c >= 0) {
    if (ConfigureDecoder(unknown10, &unknownd0, &unknownb10[unknown46c]) == movie::Status_Success) {
      StartDecoder(unknown10);
    }
  }
  if (unknown468 >= 0) {
    if (ConfigureDecoder(unknown08, &unknownb0, &unknownb10[unknown468]) == movie::Status_Success) {
      StartDecoder(unknown08);
    }
  }
}

bool MovieDecoderPlayer::IsPlaybackComplete() {
  bool audioFinished = unknown430 == nullptr || unknown430->unknown4b0;
  if ((unknown438 == nullptr || unknown438->unknown269) && audioFinished) {
    unknownb30 = true;
  }
  return unknownb30;
}

bool MovieDecoderPlayer::StartPlayback() {
  bool audioFilled = unknownb08 && unknownb4c < unknownb54;
  bool videoFilled = unknownb09 && unknownb50 < unknownb58;
  return !(audioFilled || videoFilled);
}

movie::Status MovieDecoderPlayer::CreateExtractor(const char *path, movie::ContainerType type, movie::Extractor **extractor, movie::ClientStreamReader **reader) {
  movie::Extractor *newExtractor = new movie::Extractor(type);
  nn::fs::FileHandle file;
  file.handle = nullptr;
  if (!nn::fs::OpenFile(&file, path, 1).IsSuccess()) {
    delete newExtractor;
    return movie::Status_UNKNOWN_4104;
  }
  nn::fs::CloseFile(file);
  StreamReader *newReader = new StreamReader;
  movie::Status status = newExtractor->unknown014(newReader, path);
  if (status == movie::Status_Success) {
    unknown440 = 0;
    status = newExtractor->unknown003(&unknown440);
    if (status == movie::Status_Success) {
      status = unknown440 < 1 ? static_cast<movie::Status>(0x3000) : movie::Status_Success;
    }
  }
  *extractor = newExtractor;
  *reader = newReader;
  return status;
}

movie::Status MovieDecoderPlayer::CreateDecoder(movie::Decoder **decoder, movie::DecoderType type, movie::DecoderOutputFormat format) {
  if (decoder == nullptr) {
    return movie::Status_UNKNOWN_4107;
  }
  *decoder = new movie::Decoder(type, format);
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::ConfigureDecoder(movie::Decoder *decoder, movie::DecoderEvents *events, movie::MediaData *format) {
  if (decoder == nullptr) {
    return movie::Status_UNKNOWN_4107;
  }
  movie::Status status = decoder->unknown002(events);
  if (status != movie::Status_Success) {
    return status;
  }
  return decoder->unknown001(format);
}

movie::Status MovieDecoderPlayer::StartDecoder(movie::Decoder *decoder) {
  if (decoder == nullptr) {
    return movie::Status_UNKNOWN_8196;
  }
  return decoder->unknown004();
}

movie::Status MovieDecoderPlayer::StopDecoder(movie::Decoder *decoder) {
  if (decoder == nullptr) {
    return movie::Status_UNKNOWN_8196;
  }
  return decoder->unknown005();
}

movie::Status MovieDecoderPlayer::FlushDecoder(movie::Decoder *decoder) {
  if (decoder == nullptr) {
    return movie::Status_UNKNOWN_8196;
  }
  return decoder->unknown007();
}

void MovieDecoderPlayer::DestroyDecoder(movie::Decoder *decoder) {
  if (decoder != nullptr) {
    delete decoder;
  }
}

void MovieDecoderPlayer::DestroyExtractor(movie::Extractor *extractor) {
  if (extractor != nullptr) {
    delete extractor;
  }
}

movie::Status MovieDecoderPlayer::CreateDecoders(movie::Extractor *extractor) {
  movie::MediaData format;
  movie::Status status;
  if (extractor == nullptr) {
    status = movie::Status_UNKNOWN_12291;
  } else if (unknown440 < 1) {
    status = movie::Status_Success;
  } else {
    status = movie::Status_Success;
    for (int i = 0; i < unknown440; i++) {
      extractor->unknown004(i, &format);
      const char *mime;
      if (format.FindString("mime", &mime)) {
        int codec = 0;
        if (strncasecmp("video/", mime, 6) == 0 && unknown10 == nullptr) {
          if (strncasecmp("video/avc", mime, 9) == 0) {
            codec = 1;
          } else if (strncasecmp("video/x-vnd.on2.vp8", mime, 19) == 0) {
            codec = 2;
          } else {
            codec = strncasecmp("video/x-vnd.on2.vp9", mime, 19) == 0 ? 3 : 0;
          }
          movie::Decoder *decoder = new movie::Decoder(static_cast<movie::DecoderType>(codec), static_cast<movie::DecoderOutputFormat>(3));
          unknown10 = decoder;
          status = decoder->unknown002(&unknownd0);
          if (status == movie::Status_Success) {
            status = decoder->unknown001(&format);
          }
          if (status == movie::Status_Success) {
            unknown46c = i;
            int width = 0;
            int height = 0;
            format.FindInt32("width", &width);
            unknown444 = width;
            format.FindInt32("height", &height);
            unknown448 = height;
            int first = 0;
            int second = 0;
            int frameRate = 0;
            format.FindInt32("frame-rate", &frameRate);
            unknown458 = frameRate > 0 ? static_cast<double>(frameRate) : 60.0;
            unknown10->unknown013(&first, &second);
            status = extractor->unknown005(i);
            unknownb04 = codec;
            unknownb09 = true;
            unknownb49 = false;
          } else {
            if (unknown10 != nullptr) {
              delete unknown10;
            }
            unknown10 = nullptr;
          }
        }
        if (strncasecmp("audio/", mime, 6) == 0 && unknown08 == nullptr) {
          if (strncasecmp("audio/mp4a-latm", mime, 15) == 0) {
            codec = 4;
          } else if (strncasecmp("audio/vorbis", mime, 12) == 0) {
            codec = 5;
          }
          int sampleRate = 0;
          format.FindInt32("sample-rate", &sampleRate);
          int channelCount = 0;
          format.FindInt32("channel-count", &channelCount);
          bool failed = true;
          if (sampleRate == 48000 && channelCount == 2) {
            movie::Decoder *decoder = new movie::Decoder(static_cast<movie::DecoderType>(codec), static_cast<movie::DecoderOutputFormat>(1));
            unknown08 = decoder;
            if (decoder->unknown002(&unknownb0) == movie::Status_Success && decoder->unknown001(&format) == movie::Status_Success) {
              unknown468 = i;
              int first = 0;
              int second = 0;
              unknown08->unknown013(&first, &second);
              status = extractor->unknown005(i);
              unknownb08 = true;
              unknownb00 = codec;
              unknownb48 = false;
              failed = status != movie::Status_Success;
            }
          }
          if (failed) {
            unknownb00 = 0;
            unknownb08 = false;
            if (unknown08 != nullptr) {
              delete unknown08;
            }
            unknown08 = nullptr;
          }
          status = movie::Status_Success;
        }
      }
      unknownb10[i] = format;
      format.Clear();
    }
  }
  if (unknown08 == nullptr && unknown10 == nullptr) {
    status = movie::Status_UNKNOWN_4096;
  }
  return status;
}

movie::Status MovieDecoderPlayer::CreateThreadForVideoInputReader() {
  unknown478 = aligned_alloc(0x1000, unknown470);
  if (unknown478 == nullptr) {
    return movie::Status_UNKNOWN_4098;
  }
  unknown480 = false;
  nn::Result result = nn::os::CreateThread(&unknown488, VideoInputReadThreadFunction, this, unknown478, unknown470, 15);
  if (!result.IsSuccess()) {
    return movie::Status_UNKNOWN_4109;
  }
  nn::os::SetThreadName(&unknown488, "VideoInputReadThread");
  unknown481 = true;
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::CreateThreadForAudioInputReader() {
  unknown648 = aligned_alloc(0x1000, unknown470);
  if (unknown648 == nullptr) {
    return movie::Status_UNKNOWN_4098;
  }
  unknown650 = false;
  nn::Result result = nn::os::CreateThread(&unknown658, AudioInputReadThreadFunction, this, unknown648, unknown470, 15);
  if (!result.IsSuccess()) {
    return movie::Status_UNKNOWN_4109;
  }
  nn::os::SetThreadName(&unknown658, "AudioInputReadThread");
  unknown651 = true;
  return movie::Status_Success;
}

movie::Status MovieDecoderPlayer::CreateThreadForAudioVideoWorker() {
  unknown818 = aligned_alloc(0x1000, unknown470);
  if (unknown818 == nullptr) {
    return movie::Status_UNKNOWN_4098;
  }
  unknown820 = false;
  nn::Result result = nn::os::CreateThread(&unknown828, AudioVideoWorkerThreadFunction, this, unknown818, unknown470, 15);
  if (!result.IsSuccess()) {
    return movie::Status_UNKNOWN_4109;
  }
  nn::os::SetThreadName(&unknown828, "AudioVideoWorkerThread");
  unknown821 = true;
  return movie::Status_Success;
}

#line 2840
void AudioVideoWorkerThreadFunction(void *argument) {
  MovieDecoderPlayer *player = static_cast<MovieDecoderPlayer *>(argument);
  nn::os::LinkMultiWaitHolder(&player->unknown80, &player->unknown40);
  nn::os::LinkMultiWaitHolder(&player->unknown80, &player->unknown230[3]);
  nn::os::LinkMultiWaitHolder(&player->unknown80, &player->unknown230[2]);
  nn::os::LinkMultiWaitHolder(&player->unknown80, &player->unknown230[0]);
  nn::os::LinkMultiWaitHolder(&player->unknown80, &player->unknown230[1]);
  nn::os::LinkMultiWaitHolder(&player->unknown80, &player->unknown330[3]);
  nn::os::LinkMultiWaitHolder(&player->unknown80, &player->unknown330[2]);
  nn::os::LinkMultiWaitHolder(&player->unknown80, &player->unknown330[0]);
  nn::os::LinkMultiWaitHolder(&player->unknown80, &player->unknown330[1]);
  for (;;) {
    nn::os::MultiWaitHolderType *holder = nn::os::WaitAny(&player->unknown80);
    if (holder == &player->unknown330[0]) {
      nn::os::ClearEvent(player->unknownd0.unknown00);
      player->VideoInputBufferAvailableEvent();
    } else if (holder == &player->unknown330[1]) {
      nn::os::ClearEvent(player->unknownd0.unknown08);
      player->VideoOutputBufferAvailableEvent();
    } else if (holder == &player->unknown330[2]) {
      nn::os::ClearEvent(player->unknownd0.unknown10);
      player->VideoFormatChangedEvent();
    } else if (holder == &player->unknown330[3]) {
      nn::os::ClearEvent(player->unknownd0.unknown18);
#line 2869
      NN_LOG("\n Error event received from Video Decoder \n");
      movie::Status status = player->unknown10->unknown015();

      if (status != movie::Status_Success) {
        NN_LOG("\n Error = 0x%x \"%s\" \n", status, movie::StatusToString(status));
        NN_LOG("\n Terminate Playback \n");
        player->unknownb30 = true;
      }
    }
    if (holder == &player->unknown230[0]) {
      nn::os::ClearEvent(player->unknownb0.unknown00);
      player->AudioInputBufferAvailableEvent();
    } else if (holder == &player->unknown230[1]) {
      nn::os::ClearEvent(player->unknownb0.unknown08);
      player->AudioOutputBufferAvailableEvent();
    } else if (holder == &player->unknown230[2]) {
      nn::os::ClearEvent(player->unknownb0.unknown10);
      player->AudioFormatChangedEvent();
    } else if (holder == &player->unknown230[3]) {
      nn::os::ClearEvent(player->unknownb0.unknown18);
#line 2897
      NN_LOG("\n Error event received from Audio Decoder \n");
      movie::Status status = player->unknown08->unknown015();

      if (status != movie::Status_Success) {
        NN_LOG("\n Error = 0x%x \"%s\" \n", status, movie::StatusToString(status));
        NN_LOG("\n Terminate Playback \n");
        player->unknownb30 = true;
      }
    } else if (holder == &player->unknown40) {
      nn::os::ClearEvent(&player->unknown18);
      player->unknown820 = true;
      break;
    }
  }
  nn::os::UnlinkMultiWaitHolder(&player->unknown330[3]);
  nn::os::UnlinkMultiWaitHolder(&player->unknown330[2]);
  nn::os::UnlinkMultiWaitHolder(&player->unknown330[0]);
  nn::os::UnlinkMultiWaitHolder(&player->unknown330[1]);
  nn::os::UnlinkMultiWaitHolder(&player->unknown230[3]);
  nn::os::UnlinkMultiWaitHolder(&player->unknown230[2]);
  nn::os::UnlinkMultiWaitHolder(&player->unknown230[0]);
  nn::os::UnlinkMultiWaitHolder(&player->unknown230[1]);
  nn::os::UnlinkMultiWaitHolder(&player->unknown40);
}

void MovieDecoderPlayer::DestroypAudioVideoRenderer() {
  if (unknown430 != nullptr) {
    delete unknown430;
    unknown430 = nullptr;
  }
  if (unknown438 != nullptr) {
    delete unknown438;
    unknown438 = nullptr;
  }
}

movie::Status MovieDecoderPlayer::CreateAudioVideoRenderer() {
  if (unknownb08) {
    unknown430 = new AudioOutRenderer();
  }
  if (unknownb09) {
    unknown438 = new VideoRenderer();
  }
  return movie::Status_Success;
}

void VideoInputReadThreadFunction(void *argument) {
  MovieDecoderPlayer *player = static_cast<MovieDecoderPlayer *>(argument);
  size_t message;
  for (;;) {
    nn::os::ReceiveMessageQueue(&message, &player->unknowna68);
    if (message == 1) {
      player->CheckForInputBuffersAndReadVideoInputData();
    } else if (message == 2) {
      break;
    }
  }
  player->unknown480 = true;
}

void AudioInputReadThreadFunction(void *argument) {
  MovieDecoderPlayer *player = static_cast<MovieDecoderPlayer *>(argument);
  size_t message;
  for (;;) {
    nn::os::ReceiveMessageQueue(&message, &player->unknownab8);
    if (message == 3) {
      player->CheckForInputBuffersAndReadAudioInputData();
    } else if (message == 4) {
      break;
    }
  }
  player->unknown650 = true;
}

movie::Status MovieDecoderPlayer::VideoFormatChangedEvent() {
  movie::MediaData format;
  movie::Status status = unknown10->unknown003(&format);
  if (status == movie::Status_Success) {
    int width = 0;
    int height = 0;
    format.FindInt32("width", &width);
    unknown444 = width;
    format.FindInt32("height", &height);
    unknown448 = height;
  }
  format.Clear();
  return status;
}

movie::Status MovieDecoderPlayer::AudioOutputBufferAvailableEvent() {
  int index = -1;
  s64 presentationTimeUs = 0;
  int flags = 0;
  int count = 0;
  movie::Status status = unknown08->unknown011(&index, &presentationTimeUs, &flags, &count);
  if (status == movie::Status_Success) {
    unknown430->OnOutputAvailable(index, presentationTimeUs, flags);
    unknownb4c++;
    if (flags == 4) {
      unknownb48 = true;
    }
    for (int i = 0; i < count; i++) {
      int remaining = 0;
      status = unknown08->unknown011(&index, &presentationTimeUs, &flags, &remaining);
      if (status == movie::Status_Success) {
        unknownb4c++;
        unknown430->OnOutputAvailable(index, presentationTimeUs, flags);
      }
      if (flags == 4) {
        unknownb48 = true;
      }
    }
  }
  return status;
}

movie::Status MovieDecoderPlayer::VideoOutputBufferAvailableEvent() {
  int index = -1;
  s64 presentationTimeUs = 0;
  int flags = 0;
  int count = 0;
  movie::Status status = unknown10->unknown011(&index, &presentationTimeUs, &flags, &count);
  if (status == movie::Status_Success) {
    unknown438->OnOutputAvailable(index, presentationTimeUs, flags);
    unknownb50++;
    if (flags == 4) {
      unknownb49 = true;
    }
    for (int i = 0; i < count; i++) {
      int remaining = 0;
      status = unknown10->unknown011(&index, &presentationTimeUs, &flags, &remaining);
      if (status == movie::Status_Success) {
        if (flags == 4) {
          unknownb49 = true;
        }
        unknown438->OnOutputAvailable(index, presentationTimeUs, flags);
        unknownb50++;
      }
    }
  }
  return status;
}

movie::Status MovieDecoderPlayer::VideoInputBufferAvailableEvent() {
  int index = -1;
  int count = 0;
  movie::Status status = unknown10->unknown008(&index, &count);
  if (status == movie::Status_Success) {
    AddBufferToVideoIndexList(index);
    SignalVideoInputBufferAvailable();
    for (int i = 0; i < count; i++) {
      int remaining = 0;
      status = unknown10->unknown008(&index, &remaining);
      if (status == movie::Status_Success) {
        AddBufferToVideoIndexList(index);
        SignalVideoInputBufferAvailable();
      }
    }
  }
  return status;
}

movie::Status MovieDecoderPlayer::AudioInputBufferAvailableEvent() {
  int index = -1;
  int count = 0;
  movie::Status status = unknown08->unknown008(&index, &count);
  if (status == movie::Status_Success) {
    AddBufferToAudioIndexList(index);
    SignalAudioInputBufferAvailable();
    for (int i = 0; i < count; i++) {
      int remaining = 0;
      status = unknown08->unknown008(&index, &remaining);
      if (status == movie::Status_Success) {
        AddBufferToAudioIndexList(index);
        SignalAudioInputBufferAvailable();
      }
    }
  }
  return status;
}

movie::Status MovieDecoderPlayer::ReadInputDataFromExtractorSendTodecoder(int index, movie::Decoder *decoder) {
  movie::Buffer buffer;
  s64 presentationTimeUs = 0;
  movie::Status status = decoder->unknown009(index, &buffer);
  if (status != movie::Status_Success) {
    return status;
  }
  u32 flags;
  status = unknown00->unknown009(&buffer);
  if (status == movie::Status_Success) {
    if (buffer.Size() > 0) {
      flags = 0;
    } else {
      unknownb4a = true;
      flags = 4;
    }
  } else {
    unknownb4a = true;
    if (status == movie::Status_UNKNOWN_8192) {
      if (!unknownb0a) {
        flags = 4;
      } else {
        unknownb4a = false;
        unknownb0c++;
        status = unknown00->unknown007(0);
        if (status == movie::Status_Success) {
          status = unknown00->unknown009(&buffer);
          if (status != movie::Status_Success || buffer.Size() < 1) {
            unknownb4a = true;
            flags = 4;
          } else {
            flags = 0;
          }
        } else {
          flags = 0;
        }
      }
    } else {
      flags = 4;
    }
  }
  unknown00->unknown011(&presentationTimeUs);
  decoder->unknown010(index, buffer.Offset(), buffer.Size(), presentationTimeUs, flags);
  unknown00->unknown010();
  if (unknownb4a) {
    SendEosToDecoder();
  }
  return status;
}

movie::Status MovieDecoderPlayer::CheckForInputBuffersAndReadVideoInputData() {
  s64 trackIndex = -1;
  movie::Status status = movie::Status_Success;
  if (unknown00 != nullptr) {
    status = unknown00->unknown008(&trackIndex);
    if (status != movie::Status_Success) {
      bool isEndOfStream = status == movie::Status_UNKNOWN_8192; // The game compares before the store (cmp w20, #8192 ahead of strb).
      unknownb4a = true;
      if (isEndOfStream && unknownb0a) {
        unknownb4a = false;
        status = unknown00->unknown007(0);
        if (status == movie::Status_Success) {
          unknownb0c++;
          status = unknown00->unknown008(&trackIndex);
          if (status != movie::Status_Success) {
            unknownb4a = true;
          }
        }
      }
    }
    if (unknownb4a) {
      SendEosToDecoder();
      return status;
    }
  }
  if (trackIndex == unknown46c) {
    int index;
    RemoveBufferFromVideoIndexList(&index);
    if (index != -1) {
      ReadInputDataFromExtractorSendTodecoder(index, unknown10);
    }
    trackIndex = -1;
    if (unknown00 != nullptr) {
      status = unknown00->unknown008(&trackIndex);
      if (status == movie::Status_Success && trackIndex == unknown46c) {
        int size;
        GetVideoIndexListSize(&size);
        if (size > 0) {
          SignalVideoInputBufferAvailable();
        }
      }
    }
  } else {
    int size;
    GetAudioIndexListSize(&size);
    if (size > 0) {
      SignalAudioInputBufferAvailable();
    }
  }
  return status;
}

movie::Status MovieDecoderPlayer::CheckForInputBuffersAndReadAudioInputData() {
  movie::Status status = movie::Status_Success;
  s64 trackIndex = -1;
  if (unknown00 != nullptr) {
    trackIndex = -1;
    status = unknown00->unknown008(&trackIndex);
    if (status != movie::Status_Success) {
      bool isEndOfStream = status == movie::Status_UNKNOWN_8192; // The game compares before the store (cmp w20, #8192 ahead of strb).
      unknownb4a = true;
      if (isEndOfStream && unknownb0a) {
        unknownb4a = false;
        status = unknown00->unknown007(0);
        if (status == movie::Status_Success) {
          unknownb0c++;
          status = unknown00->unknown008(&trackIndex);
          if (status != movie::Status_Success) {
            unknownb4a = true;
          }
        }
      }
    }
    if (unknownb4a) {
      SendEosToDecoder();
      return status;
    }
  } else if (static_cast<u32>(unknownb04 - 1) <= 2) {
    trackIndex = unknown46c;
  }
  if (trackIndex == unknown468) {
    int size;
    GetAudioIndexListSize(&size);
    if (size >= 1) {
      int index;
      RemoveBufferFromAudioIndexList(&index);
      if (index != -1) {
        ReadInputDataFromExtractorSendTodecoder(index, unknown08);
      }
    }
    if (unknown00 != nullptr) {
      trackIndex = -1;
      status = unknown00->unknown008(&trackIndex);
      if (status == movie::Status_Success) {
        if (trackIndex == unknown468) {
          GetAudioIndexListSize(&size);
          if (size >= 1) {
            SignalAudioInputBufferAvailable();
          }
        }
      }
    }
  } else {
    int size;
    GetVideoIndexListSize(&size);
    if (size >= 1) {
      SignalVideoInputBufferAvailable();
    }
  }
  return status;
}

movie::Status MovieDecoderPlayer::SendEosToDecoder() {
  movie::Buffer buffer;
  int size;
  GetAudioIndexListSize(&size);
  for (int i = 0; i < size; i++) {
    int index;
    RemoveBufferFromAudioIndexList(&index);
    if (index != -1) {
      unknown08->unknown009(index, &buffer);
      unknown08->unknown010(index, 0, 0, 0, 4);
    }
  }
  GetVideoIndexListSize(&size);
  for (int i = 0; i < size; i++) {
    int index;
    RemoveBufferFromVideoIndexList(&index);
    if (index != -1) {
      unknown10->unknown009(index, &buffer);
      unknown10->unknown010(index, 0, 0, 0, 4);
    }
  }
  return movie::Status_Success;
}

void MovieDecoderPlayer::StopAudioVideoRenderer() {
  if (unknown430 != nullptr) {
    unknown430->Stop();
    unknown430->Close();
    unknown430->Finalize();
  }
  if (unknown438 == nullptr) {
    return;
  }
  unknown438->Stop();
  unknown438->Close();
  unknown438->Finalize();
}

movie::Status MovieDecoderPlayer::Initialize(u64 coreMask) {
  movie::SetAllocator(MultimediaAllocate, MultimediaFree, MultimediaReallocate, nullptr);
  unknownb4a = false;
  unknownb0c = 0;
  unknowna58 = 0x80;
  unknownb30 = false;
  unknownb40 = 0;
  unknownb38 = 0;
  if (coreMask != 0) {
    movie::SetCoreMask(coreMask);
  }
  nn::os::InitializeEvent(&unknown18, false, nn::os::EventClearMode_ManualClear);
  nn::os::InitializeMultiWaitHolder(&unknown40, &unknown18);
  nn::os::InitializeMultiWait(&unknown80);
  nn::os::InitializeEvent(&unknownf0[3], false, nn::os::EventClearMode_ManualClear);
  nn::os::InitializeEvent(&unknownf0[2], false, nn::os::EventClearMode_ManualClear);
  nn::os::InitializeEvent(&unknownf0[0], false, nn::os::EventClearMode_ManualClear);
  nn::os::InitializeEvent(&unknownf0[1], false, nn::os::EventClearMode_ManualClear);
  unknownb0.unknown10 = &unknownf0[2];
  unknownb0.unknown18 = &unknownf0[3];
  unknownb0.unknown00 = &unknownf0[0];
  unknownb0.unknown08 = &unknownf0[1];
  nn::os::InitializeMultiWaitHolder(&unknown230[3], &unknownf0[3]);
  nn::os::InitializeMultiWaitHolder(&unknown230[2], &unknownf0[2]);
  nn::os::InitializeMultiWaitHolder(&unknown230[0], &unknownf0[0]);
  nn::os::InitializeMultiWaitHolder(&unknown230[1], &unknownf0[1]);
  nn::os::InitializeEvent(&unknown190[3], false, nn::os::EventClearMode_ManualClear);
  nn::os::InitializeEvent(&unknown190[2], false, nn::os::EventClearMode_ManualClear);
  nn::os::InitializeEvent(&unknown190[0], false, nn::os::EventClearMode_ManualClear);
  nn::os::InitializeEvent(&unknown190[1], false, nn::os::EventClearMode_ManualClear);
  unknownd0.unknown10 = &unknown190[2];
  unknownd0.unknown18 = &unknown190[3];
  unknownd0.unknown00 = &unknown190[0];
  unknownd0.unknown08 = &unknown190[1];
  nn::os::InitializeMultiWaitHolder(&unknown330[3], &unknown190[3]);
  nn::os::InitializeMultiWaitHolder(&unknown330[2], &unknown190[2]);
  nn::os::InitializeMultiWaitHolder(&unknown330[0], &unknown190[0]);
  nn::os::InitializeMultiWaitHolder(&unknown330[1], &unknown190[1]);
  unknowna60 = static_cast<size_t *>(MultimediaAllocate(unknowna58 << 3, 0x1000, nullptr));
  if (unknowna60 == nullptr) {
    return movie::Status_UNKNOWN_4098;
  }
  unknownab0 = static_cast<size_t *>(MultimediaAllocate(unknowna58 << 3, 0x1000, nullptr));
  if (unknownab0 == nullptr) {
    return movie::Status_UNKNOWN_4098;
  }
  nn::os::InitializeMessageQueue(&unknowna68, unknowna60, unknowna58);
  nn::os::InitializeMessageQueue(&unknownab8, unknownab0, unknowna58);
  movie::Status status = CreateThreadForVideoInputReader();
  if (status == movie::Status_Success) {
    status = CreateThreadForAudioInputReader();
    if (status == movie::Status_Success) {
      status = CreateThreadForAudioVideoWorker();
    }
  }
  unknownb28 = new MediaClock();
  return status;
}

void MovieDecoderPlayer::Finalize() {
  StopAndDestroyAudioVideoWorkerThread();
  unknown005(unknown818);
  unknown005(unknown478);
  unknown005(unknown648);
  nn::os::FinalizeEvent(&unknown18);
  nn::os::FinalizeEvent(&unknown190[3]);
  nn::os::FinalizeEvent(&unknown190[2]);
  nn::os::FinalizeEvent(&unknown190[0]);
  nn::os::FinalizeEvent(&unknown190[1]);
  nn::os::FinalizeMultiWaitHolder(&unknown330[3]);
  nn::os::FinalizeMultiWaitHolder(&unknown330[2]);
  nn::os::FinalizeMultiWaitHolder(&unknown330[0]);
  nn::os::FinalizeMultiWaitHolder(&unknown330[1]);
  nn::os::FinalizeEvent(&unknownf0[3]);
  nn::os::FinalizeEvent(&unknownf0[2]);
  nn::os::FinalizeEvent(&unknownf0[0]);
  nn::os::FinalizeEvent(&unknownf0[1]);
  nn::os::FinalizeMultiWaitHolder(&unknown230[3]);
  nn::os::FinalizeMultiWaitHolder(&unknown230[2]);
  nn::os::FinalizeMultiWaitHolder(&unknown230[0]);
  nn::os::FinalizeMultiWaitHolder(&unknown230[1]);
  nn::os::FinalizeMultiWait(&unknown80);
  nn::os::FinalizeMutex(&unknowna38);
  nn::os::FinalizeMutex(&unknowna18);
  nn::os::FinalizeMessageQueue(&unknowna68);
  if (unknowna60 != nullptr) {
    unknown003(unknowna60);
  }
  nn::os::FinalizeMessageQueue(&unknownab8);
  if (unknownab0 != nullptr) {
    unknown003(unknownab0);
  }
  if (unknownb28 != nullptr) {
    delete unknownb28;
    unknownb28 = nullptr;
  }
}

void *MultimediaAllocate(size_t size, size_t alignment, void *context) {
  CMovieNX::CMovie *movie = static_cast<CMovieNX::CMovie *>(ICMovie::get());
  if (movie == nullptr) {
    return nullptr;
  }
  return movie->unknown20->allocate(size, alignment);
}

void MultimediaFree(void *pointer, void *context) { unknown003(pointer); }

void *MultimediaReallocate(void *pointer, size_t size, void *context) { return mtl::MemManager::reallocate(pointer, size, false); }

template void std::vector<movie::Buffer>::__emplace_back_slow_path<movie::Buffer &>(movie::Buffer &);
