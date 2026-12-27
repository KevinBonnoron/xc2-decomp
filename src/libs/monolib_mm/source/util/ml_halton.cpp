#include "ml/halton.h"

namespace ml {

float vdC_Hammersley(int index, int base) {
  float result = 0.0f;
  if (index > 0) {
    float digit = 1.0f / base;
    do {
      int next = index / base;
      result += digit * (index - next * base);
      digit = 1.0f / base * digit;
      index = next;
    } while (index > 0);
  }
  return result;
}

void hammersley(float *out, int count) {
  for (int i = 0; i < count; i++) {
    out[i * 2] = (float)i / (float)count;
    if (i < 1) {
      out[i * 2 + 1] = 0.0f;
    } else {
      float digit = 0.5f;
      float result = 0.0f;
      int k = i;
      int cur;
      do {
        cur = k;
        k = cur / 2;
        result += digit * (cur % 2);
        digit *= 0.5f;
      } while (cur > 1);
      out[i * 2 + 1] = result;
    }
  }
}

float vdC_Halton(int index, int base) {
  float result = 0.0f;
  if (index > 0) {
    float digit = 1.0f / base;
    do {
      int next = index / base;
      result += digit * (index - next * base);
      digit = 1.0f / base * digit;
      index = next;
    } while (index > 0);
  }
  return result;
}

// The explicit `count > 0` test removes the guard of the second loop (0x710082c728 has none); without it the function has 61 instructions.
// `digit` is declared before `result` in the second loop only: the game's `mov v3.16b, v1.16b` comes before `mov v2.16b, v0.16b` there (0x710082c74c),
// and after it in the first loop (0x710082c6dc).
void halton(float *out, int count) {
  if (count > 0) {
    for (int i = 0; i < count; i++) {
      float result = 0.0f;
      if (i > 0) {
        float digit = 0.5f;
        int k = i;
        int cur;
        do {
          cur = k;
          k = cur / 2;
          result += digit * (cur % 2);
          digit *= 0.5f;
        } while (cur > 1);
      }
      out[i * 2] = result;
    }
    for (int i = 0; i < count; i++) {
      float digit = 1.0f / 3;
      float result = 0.0f;
      if (i > 0) {
        int k = i;
        int cur;
        do {
          cur = k;
          k = cur / 3;
          result += digit * (cur % 3);
          digit *= 1.0f / 3;
        } while (cur > 2);
      }
      out[i * 2 + 1] = result;
    }
  }
}

} // namespace ml
