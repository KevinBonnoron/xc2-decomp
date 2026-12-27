#include "rcha/rcha_anm.h"

#include <math.h>

#include "ml/edian_util.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"

f32 RchaAnm::getValue(f32 frame) const {
  // A pointer to the selected member, not a select of the two values: the game forms both addresses and loads once.
  unknown002 *const *source = &unknown48;
  if (unknown50 == 0) {
    source = &unknown78;
  }
  const unknown002 *data = *source;
  if (data == nullptr) {
    return unknown70;
  }
  f32 time = mm::max(frame, 0.0f);
  f32 previousTime = floorf(time);
  f32 nextTime = ceilf(time);
  f32 result;
  if (unknown80) {
    u32 previousFrame = static_cast<u32>(previousTime);
    u32 nextFrame = static_cast<u32>(nextTime);
    f32 previous = 0.0f;
    unknown002 next;
    unknown002 word;
    u32 start = 0;
    for (;;) {
      u32 header = ml::EdianUtil::read(data++->unknown00);
      u32 type = header & 0xf0000000;
      u32 count = header & 0x0fffffff;
      if (type == 0x10000000) {
        u32 end = start + count;
        if (previousFrame >= start && end > previousFrame) {
          word.unknown00 = ml::EdianUtil::read(data->unknown00);
          previous = word.unknown01;
        }
        if (nextFrame >= start && end > nextFrame) {
          next.unknown00 = ml::EdianUtil::read(data->unknown00);
          break;
        }
        data++;
        start = end;
      } else if (type == 0x20000000) {
        const s16 *delta = reinterpret_cast<const s16 *>(data + 1);
        u32 end = start + count;
        if (previousFrame >= start && end > previousFrame) {
          word.unknown00 = ml::EdianUtil::read(data->unknown00);
          if (previousFrame > start) {
            word.unknown00 -= ml::EdianUtil::read(delta[previousFrame - 1 - start]);
          }
          previous = word.unknown01;
        }
        if (nextFrame >= start && end > nextFrame) {
          next.unknown00 = ml::EdianUtil::read(data->unknown00);
          if (nextFrame > start) {
            next.unknown00 -= ml::EdianUtil::read(delta[nextFrame - 1 - start]);
          }
          break;
        }
        const s16 *last = delta + (count - 1);
        data = reinterpret_cast<const unknown002 *>((count & 1) == 0 ? last + 1 : last);
        start = end;
      } else {
        u32 end = start + count;
        if (previousFrame >= start && end > previousFrame) {
          word.unknown00 = ml::EdianUtil::read(data[previousFrame - start].unknown00);
          previous = word.unknown01;
        }
        if (nextFrame >= start && end > nextFrame) {
          next.unknown00 = ml::EdianUtil::read(data[nextFrame - start].unknown00);
          break;
        }
        data += count;
        start = end;
      }
    }
    result = next.unknown01;
    if (previousTime != nextTime && !(nextTime >= static_cast<f32>(unknown74))) {
      result = previous + (result - previous) * (time - previousTime);
    }
    return mm::isValidFloat(result) ? result : 0.0f;
  }
  if (nextTime >= static_cast<f32>(unknown74)) {
    return data[unknown74 - 1].unknown01;
  }
  result = data[static_cast<u32>(previousTime)].unknown01;
  if (previousTime == nextTime) {
    return result;
  }
  result += (data[static_cast<u32>(nextTime)].unknown01 - result) * (time - previousTime);
  return mm::isValidFloat(result) ? result : 0.0f;
}

int RchaAnm::getValueInt(f32 frame) const {
  f32 value = getValue(frame);
  int whole = static_cast<int>(value);
  return whole + (value - whole > 0.5f);
}
