#include "dr/dr_environment_time.h"

#include "mm_math/mm_col3.h"

namespace ml {

// Inferred role: header of the environment time data block; original type name unknown.
struct unknown004 {
  s32 unknown00; // Inferred role: key count; original member name unknown.
  u32 unknown04; // Inferred role: offset of the keys from the block; original member name unknown.
};

DrEnvironmentTime::DrEnvironmentTime() : unknown00(nullptr), unknown08(nullptr), unknown10(0), unknown14(0.0f), unknown18(0.06f), unknown1c(0.2f), unknown28(false), unknown29(0) {
  unknown2c = 0;
  unknown20 = 0.0f;
  unknown24 = 0;
}

bool DrEnvironmentTime::setEnvTimeData(const LgtFileHeader *header, const u8 *data, bool isLoop) {
  unknown28 = isLoop;
  if (header->unknown1c != 0) {
    unknown00 = data + header->unknown1c;
    const unknown004 *time = reinterpret_cast<const unknown004 *>(unknown00);
    unknown10 = time->unknown00;
    unknown08 = unknown00 + time->unknown04;
    return true;
  }
  return false;
}

void DrEnvironmentTime::changeMemEnvTimeData(const LgtFileHeader *header, const u8 *data) {
  if (header->unknown1c != 0) {
    unknown00 = data + header->unknown1c;
    unknown08 = unknown00 + reinterpret_cast<const unknown004 *>(unknown00)->unknown04;
  }
}

// Inferred role: header of a key set of the environment time data; original type name unknown.
struct unknown971 {
  u32 unknown00; // Inferred role: weather mask; original member name unknown.
  s32 unknown04; // Inferred role: key count; original member name unknown.
  u32 unknown08; // Inferred role: offset of the keys (of the key sets in a time table entry); original member name unknown.
};

// Inferred role: color key of the time data; original type name unknown.
struct unknown972 {
  mm::Col3 unknown00; // Inferred role: color; original member name unknown.
  f32 unknown0c;      // Inferred role: color scale; original member name unknown.
  f32 unknown10;      // Inferred role: rate; original member name unknown.
  f32 unknown14;      // Inferred role: blend length; original member name unknown.
  f32 unknown18;      // Inferred role: time; original member name unknown.
};

void DrEnvironmentTime::calcTimeInfo(mm::Col3 &color, f32 &rate, f32 scale, int index) {
  const unknown971 *sets = reinterpret_cast<const unknown971 *>(unknown08);
  const unknown971 *set = reinterpret_cast<const unknown971 *>(unknown00 + sets[index].unknown08);
  if (unknown2c != 0) {
    u32 mask = sets[index].unknown00;
    u32 bit = 1u << (unknown2c - 1);
    if (mask & bit) {
      s32 selected = 0;
      for (s32 i = 0; i < sets[index].unknown04; i++) {
        if (set[i].unknown00 & bit) {
          selected = i;
          break;
        }
      }
      set += selected;
    }
  }
  const unknown972 *keys = reinterpret_cast<const unknown972 *>(unknown00 + set->unknown08);
  s32 count = set->unknown04;
  // The key that holds the time of the day and the one before it: the last two keys outside them, the time a day later before the first one.
  const unknown972 *current = keys;
  const unknown972 *previous = &keys[count - 1];
  f32 time = unknown14;
  if (previous != current) {
    if (time < current->unknown18) {
      current = previous;
      previous = current - 1;
      time += 1.0f;
    } else if (time >= keys[count - 1].unknown18) {
      current = previous;
      previous = current - 1;
    } else {
      for (s32 i = 1; i < count; i++) {
        if (keys[i].unknown18 >= time) {
          s32 index = count - 1;
          if (i != 1) {
            index = i - 2;
            current = &keys[i - 1];
          }
          previous = &keys[index];
          break;
        }
      }
    }
  }
  const f32 elapsed = time - current->unknown18;
  const f32 length = current->unknown14;
  f32 value;
  if (current != previous && length > elapsed) {
    f32 ratio = elapsed / length;
    f32 inverse = 1.0f - ratio;
    color.r = ratio * current->unknown00.r + inverse * previous->unknown00.r;
    color.g = ratio * current->unknown00.g + inverse * previous->unknown00.g;
    color.b = ratio * current->unknown00.b + inverse * previous->unknown00.b;
    value = ratio * current->unknown0c + inverse * previous->unknown0c;
    rate = ratio * current->unknown10 + inverse * previous->unknown10;
  } else {
    color.r = current->unknown00.r;
    color.g = current->unknown00.g;
    color.b = current->unknown00.b;
    value = current->unknown0c;
    rate = current->unknown10;
  }
  color *= value * scale;
}

} // namespace ml
