#include "event/shaker.h"

#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "rcha/rcha_cam.h"

namespace event {

static constexpr f32 unknown026 = 99999.0f; // Inferred role: play frame max; original name unknown.

Shaker::Shaker() : unknown08(0), unknown310(1), m_shakerRes(nullptr) {}

void Shaker::create() {
  m_shakerUpdater.clear();
  unknown08 = 0;
  m_shakerRes = nullptr;
}

void Shaker::destroy() {
  while (unknown310 > 1) {
    unknown10[--unknown310].destroy();
  }
  create();
}

void Shaker::exec(f32 delta, f32 streamDelta) {
  for (u32 i = 1; i < unknown310; i++) {
    unknown10[i].update();
  }
  if (!isPlay()) {
    return;
  }
  if ((unknown08 & FLAG_UNKNOWN_1) != 0) {
    unknown328 -= delta;
    if (unknown328 < 0.0f) {
      stop();
    }
  }
  if (!isPlay()) {
    return;
  }
  unknown320 += streamDelta;
  RchaCam *rcha = m_shakerRes->getRcha();
  if (rcha != nullptr) {
    while (rcha->getFrameCount() <= unknown320) {
      unknown320 -= rcha->getFrameCount();
    }
    f32 alpha = getAlpha();
    mm::Vec3 pos;
    mm::Vec3 rot;
    rcha->getPos(&pos, unknown320);
    rcha->getRot(&rot, unknown320);
    rot *= mm::DEG_TO_RAD;
    m_shakerUpdater.reserve(mm::Vec3(alpha * pos.x, alpha * pos.y, alpha * pos.z), mm::Vec3(alpha * rot.x, alpha * rot.y, alpha * rot.z));
  }
  unknown324 += streamDelta;
  if (unknown324 > unknown026) {
    unknown324 = unknown026;
  }
}

void Shaker::stop() { unknown08 = 0; }

f32 Shaker::getAlpha() const {
  if (unknown330 > 0.0f && (unknown08 & FLAG_UNKNOWN_1) != 0 && unknown328 <= unknown330) {
    return __builtin_fmaxf(unknown328 - 1.0f, 0.0f) / unknown330;
  }
  if (unknown32c > 0.0f && unknown324 < unknown32c) {
    return unknown324 / unknown32c;
  }
  return 1.0f;
}

void Shaker::tail() { m_shakerUpdater.update(); }

u32 Shaker::registerShake(const char *name) {
  u32 index = search(name);
  if (index != 0) {
    return index;
  }
  index = unknown310++;
  unknown10[index].create(name);
  return index;
}

u32 Shaker::search(const char *name) {
  for (u32 i = 1; i < unknown310; i++) {
    if (__builtin_strcmp(name, unknown10[i].getName()) == 0) {
      return i;
    }
  }
  return 0;
}

bool Shaker::play(u32 index, f32 life, f32 fadeIn, f32 fadeOut) {
  if (life > 0.0f) {
    unknown08 |= FLAG_UNKNOWN_0 | FLAG_UNKNOWN_1;
  } else {
    unknown08 = (unknown08 & ~(FLAG_UNKNOWN_0 | FLAG_UNKNOWN_1)) | FLAG_UNKNOWN_0;
  }
  m_shakerRes = &unknown10[index];
  unknown320 = 0.0f;
  unknown324 = 0.0f;
  this->unknown328 = life;
  this->unknown32c = fadeIn;
  this->unknown330 = fadeOut;
  return true;
}

} // namespace event
