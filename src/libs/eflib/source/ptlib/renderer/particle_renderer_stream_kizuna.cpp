#include "ptlib/renderer/particle_renderer_stream_kizuna.h"

#include <math.h>

#include "grlib/cglib_sampler.h"
#include "ptlib/renderer/particle_renderer_eff_state.h"

namespace ptlib {
namespace renderer {

StreamObjKizuna::StreamObjKizuna() {
  unknown38 = nullptr;
  unknown2c = 1;
  unknown28 = STREAM_SIZE_TYPE_UNKNOWN_24;
  unknown32 = true;
  unknown30 = 1;
  initVertex();
}

StreamObjKizuna::~StreamObjKizuna() { unknown00.delayRelease(); }

void StreamObjKizuna::init(STREAM_SIZE_TYPE sizeType, u32 count, u32 flags) {
  unknown28 = sizeType;
  unknown2c = count;
  unknown32 = true;
  unknown30 = flags;
  initVertex();
}

void StreamObjKizuna::initSub() { initVertex(); }

void StreamObjKizuna::initVertex() {
  // 0x2300 bytes at a 0x1c stride is 320 vertices of 7 floats; only the first three are written here.
  unknown00.createVertexBuff(0x2300, 0x1c);
  void *buffer;
  u32 size;
  unknown00.lock(&buffer, &size);
  f32 *vertex = static_cast<f32 *>(buffer);
  int index = 0;
  for (int row = 0; row < 20; row++) {
    for (int col = 0; col < 16; col++) {
      f32 angle = static_cast<f32>(col) * 6.2831855f * 0.0625f;
      vertex[index] = sinf(angle) * 0.05f;
      vertex[index + 1] = cosf(angle) * 0.05f;
      vertex[index + 2] = static_cast<f32>(row);
      index += 7;
    }
  }
  unknown00.unlock();
}

void StreamObjKizuna::release() { unknown00.delayRelease(); }

void StreamObjKizuna::releaseSub() { unknown00.delayRelease(); }

void *StreamObjKizuna::lockStream(const DrDrawWorkInfoEF *info) {
  u32 size;
  unknown00.lock(&unknown38, &size);
  return unknown38;
}

void StreamObjKizuna::unlockStream(const DrDrawWorkInfoEF *info) { unknown00.unlock(); }

grlib::CGLibSampler *StreamObjKizuna::getSampler(u32 clamp) {
  switch (clamp) {
  case 0:
  case 1:
    return EffStateManager::get()->unknown00;
  case 4:
  case 5:
    return &EffStateManager::get()->unknown00[26];
  default:
    return &EffStateManager::get()->unknown00[13];
  }
}

grlib::CGLibSampler *StreamObjKizuna::getSampler(u32 clampS, u32 clampT) {
  int s = clampS;
  if (s > 2) {
    s = 0;
  }
  EffStateManager *manager = EffStateManager::get();
  int t = clampT * 3;
  if (static_cast<int>(clampT) > 2) {
    t = 0;
  }
  return &manager->unknown00[t + s];
}

} // namespace renderer
} // namespace ptlib
