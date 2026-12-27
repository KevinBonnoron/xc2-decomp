#include "framework/render/rim_bloom_calc.h"

namespace fw {

f32 RimBloomCalc::getVal(f32 time, u32 channel) const {
  if (unknown00[channel].unknown18.front().unknown00 >= time) {
    return unknown00[channel].unknown18.front().unknown04;
  }
  if (unknown00[channel].unknown18.front().unknown00 < time && time < unknown00[channel].unknown18.back().unknown00) {
    return calcValFromCurve(time, channel);
  }
  return unknown00[channel].unknown18.back().unknown04;
}

f32 RimBloomCalc::calcValFromCurve(f32 time, u32 channel) const {
  int index = 0;
  int nextIndex = 1;
  for (; index < static_cast<int>(unknown00[channel].unknown18.size()) - 1; index++, nextIndex++) {
    const unknown001 &key = unknown00[channel].unknown18[index];
    const unknown001 &next = unknown00[channel].unknown18[nextIndex];
    if (key.unknown00 <= time && time <= next.unknown00) {
      break;
    }
  }
  const unknown001 &key = unknown00[channel].unknown18[index];
  const unknown001 &next = unknown00[channel].unknown18[nextIndex];
  f32 startTime = key.unknown00;
  f32 startValue = key.unknown04;
  f32 endTime = next.unknown00;
  f32 endValue = next.unknown04;
  f32 startTangent = key.unknown0c;
  f32 endTangent = next.unknown08;
  f32 rise = endValue - startValue;
  f32 length = startTime - endTime;
  // Cubic a t^3 + b t^2 + c t + d through both keys with their tangents.
  f32 a = (rise * 2.0f + length * (startTangent + endTangent)) / (length * length * length);
  f32 b = (startTangent - endTangent) * 0.5f / length + (startTime + endTime) * -1.5f * a;
  f32 c = (startTangent + endTangent + (startTime * startTime + endTime * endTime) * -3.0f * a - (startTime + endTime) * (b + b)) * 0.5f;
  f32 d = ((-(startTime * startTime * startTime + endTime * endTime * endTime) * a - (startTime * startTime + endTime * endTime) * b - (startTime + endTime) * c) + (startValue + endValue)) * 0.5f;
  return a * time * time * time + b * time * time + c * time + d;
}

void RimBloomCalc::calcEndFrame() {
  for (u32 channel = 0; channel < 3; channel++) {
    if (unknownc80 < unknown00[channel].unknown18.back().unknown00) {
      unknownc80 = unknown00[channel].unknown18.back().unknown00;
    }
  }
}

} // namespace fw
