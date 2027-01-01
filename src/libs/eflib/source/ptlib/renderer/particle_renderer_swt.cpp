#include "ptlib/renderer/particle_renderer_swt.h"

#include <stddef.h>

#include "eflib/effect_callback.h"
#include "mm_math/mm_vec3.h"

namespace ptlib {
namespace renderer {

namespace {

// Inferred role: header of a locus point followed by its frames of four s16 values; original name unknown.
struct unknown001 {
  u8 _00[0x26 - 0x00];
  s16 unknown26[]; // Inferred role: x, y, z (in thousandths) and padding of each frame; original member name unknown.
};

static_assert(offsetof(unknown001, unknown26) == 0x26, "");

// Inferred role: subentry whose name starts at byte 0, with its frame count at 0x20 and its frames from 0x24: four
// s16 values per frame, padding then x, y and z in thousandths; original names unknown.
struct unknown002 {
  u8 _00[0x20 - 0x00];
  u32 unknown20;
  s16 unknown24[];
};

static_assert(offsetof(unknown002, unknown20) == 0x20, "");
static_assert(offsetof(unknown002, unknown24) == 0x24, "");

} // namespace

bool getSwtPos(const u32 *data, f32 frame, mm::Vec3 &position, bool &isFound) {
  const unknown001 *locus = reinterpret_cast<const unknown001 *>(data);
  u32 index = static_cast<u32>(frame) << 2;
  const s16 *values = &locus->unknown26[index];
  s16 y = values[1];
  s16 z = values[2];
  position.x = values[0] / 1000.0f;
  position.y = y / 1000.0f;
  position.z = z / 1000.0f;
  return true;
}

namespace {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: calcFrame (0x710093c1b4). Returns the index of the first subentry whose name holds the first name of the type, or count, and reads its frame into position.
// calcFrame has 105 instructions with this helper and calcSecondPos. Measured without them: both loops written out 104; both helpers returning the index, 101, or 105 (other registers, the second
// result threaded) when calcFrame compares each result in turn; both taking an index parameter, 101; the first loop written out and the second in a helper, 105 with the first result folded to a
// constant.
inline u32 calcFirstPos(const unknown002 *entry, u32 count, const char *const *names, s16 type, f32 frame, mm::Vec3 &position, bool &isFound) {
  u32 i = 0;
  for (; i < count; i++) {
    if (strstr(reinterpret_cast<const char *>(entry), names[type * 2]) != nullptr) {
      getSwtPos(reinterpret_cast<const u32 *>(entry), frame, position, isFound);
      break;
    }
    entry = reinterpret_cast<const unknown002 *>(&entry->unknown24[entry->unknown20 << 2]);
  }
  return i;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: calcFrame (0x710093c1b4). The same search for the second name of the type; the index comes back through index (see calcFirstPos for the forms tried).
inline void calcSecondPos(const unknown002 *entry, u32 count, const char *const *names, s16 type, f32 frame, mm::Vec3 &position, bool &isFound, u32 &index) {
  for (; index < count; index++) {
    if (strstr(reinterpret_cast<const char *>(entry), names[type * 2 + 1]) != nullptr) {
      getSwtPos(reinterpret_cast<const u32 *>(entry), frame, position, isFound);
      break;
    }
    entry = reinterpret_cast<const unknown002 *>(&entry->unknown24[entry->unknown20 << 2]);
  }
}

} // namespace

// Calculates the positions of the two locus points of the type (arm or foot) from the subentries of the data.
bool calcFrame(const SwtData &data, f32 frame, mm::Vec3 &first, mm::Vec3 &second, s16 type) {
  static const char *pArrayName[8] = {
      "locusPoint_armR_00", "locusPoint_armR_01", "locusPoint_armL_00", "locusPoint_armL_01", "locusPoint_footR_01", "locusPoint_footR_00", "locusPoint_footL_01", "locusPoint_footL_00"};
  const u32 *group = data.unknown00;
  const u32 count = group[0];
  const unknown002 *entry = reinterpret_cast<const unknown002 *>(group + 3);
  bool isFound;
  const bool found1 = calcFirstPos(entry, count, pArrayName, type, frame, first, isFound) < count;
  u32 index = 0;
  calcSecondPos(entry, count, pArrayName, type, frame, second, isFound, index);
  return found1 && index < count;
}

// Finds the bind data of the callback's current state and calculates both positions of a frame from it.
bool getFramePos(mm::Vec3 &first, mm::Vec3 &second, f32 frame, effect::IEffectCallBack *callback, s16 type) {
  u32 size;
  const u32 *data = static_cast<const u32 *>(callback->getBindData(size));
  if (data != nullptr) {
    SwtPackData pack(data, size);
    SwtData swtData = pack.findByName(frame, callback->getStateName() + 2, type);
    if (swtData.unknown00 != nullptr) {
      return calcFrame(swtData, frame, first, second, type);
    }
  }
  return false;
}

// Inferred pack layout: unknown00 points to a word array whose first word is the entry count, followed by
// count 0x80-byte name entries; the u32 offset table starts at word 1 + count * 32. Each offset points to a
// group header: [0] subentry count, [1] group index, [2] group limit, then subentries at word 3. Each
// subentry has its frame count at word 8 and its frames after word 9 (two words per frame).
SwtData SwtPackData::getAddr(f32 &frame, u32 index, s16 type) {
  if (index >= unknown08) {
    return SwtData();
  }
  const u32 *offsetTable = unknown00 + 1 + unknown08 * 32;
  const u32 *entry = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(unknown00) + offsetTable[index]);
  u32 entry04 = entry[1];
  u32 entry08 = entry[2];
  f32 frameSize = static_cast<f32>(calcFrameSize(entry, type));
  if (frameSize <= frame) {
    if (entry04 + 1 >= entry08) {
      return SwtData();
    }
    frame -= frameSize;
    index += 1;
  } else if (frame < 0.0f) {
    if (entry04 == 0) {
      return SwtData();
    }
    index -= 1;
    const u32 *prev = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(unknown00) + offsetTable[index]);
    f32 prevSize = static_cast<f32>(calcFrameSize(prev, type));
    frame = prevSize + frame - 1.0f;
  }
  SwtData result;
  result.unknown00 = reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(unknown00) + offsetTable[index]);
  return result;
}

} // namespace renderer
} // namespace ptlib
