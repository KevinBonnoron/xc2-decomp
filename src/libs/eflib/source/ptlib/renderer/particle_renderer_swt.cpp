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

// Finds the bind data of the callback's current state and calculates both positions of a frame from it.
bool getFramePos(mm::Vec3 &first, mm::Vec3 &second, f32 frame, effect::IEffectCallBack *callback, s16 type) {
  u32 count;
  const u32 *data = static_cast<const u32 *>(callback->getBindData(count));
  if (data != nullptr) {
    SwtPackData pack(data, count);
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
