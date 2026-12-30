#include "rcha/rcha_node.h"

#include <stddef.h>
#include <string.h>

#include "ml/edian_util.h"
#include "mm_mtl/fixstr.h"

namespace {
// Inferred role: resource header; original name unknown. setup (0x710069f6e0) reads four signed
// halfwords at 0x48..0x4e, tests and sets the word at 0x50, then uses three tables starting at 0x54.
struct unknown001 {
  u8 _00[0x48];
  s16 unknown48; // Inferred role: track count; original name unknown.
  s16 unknown4a; // Inferred role: frame count; original name unknown.
  s16 unknown4c; // Inferred role: copied to RchaNode::unknown1994; original name unknown.
  s16 unknown4e; // Inferred role: copied to RchaNode::unknown1998; original name unknown.
  u32 unknown50; // Inferred role: tracks already converted to host endian; original name unknown.
};
static_assert(sizeof(unknown001) == 0x54, "");
static_assert(sizeof(RchaAnm::unknown002) == sizeof(u32), "");
static_assert(alignof(RchaAnm::unknown002) == alignof(u32), "");
} // namespace

RchaNode::RchaNode() : unknown1990(0), unknown1994(0), unknown1998(0), unknown199c(0) {}

u32 RchaNode::hashStr(const char *name) const {
  if (name == nullptr || *name == '\0') {
    return 0;
  }
  u32 hash = 0x811c9dc5;
  const char *position = name;
  int length = 0;
  while (*position != '\0' && length < 128) {
    hash = (hash * 0x1000193) ^ static_cast<u8>(*position);
    position++;
    length++;
  }
  return hash;
}

void RchaNode::clear() {
  unknown1994 = 0;
  unknown1998 = 0;
  unknown199c = 0;
  for (int i = 0; i < TRACK_UNKNOWN_48; i++) {
    RchaAnm &anm = m_rchaAnm[i];
    anm.unknown001();
    anm.unknown00 = "";
    anm.unknown80 = false;
    anm.unknown70 = 0.0f;
    anm.unknown74 = 0;
    anm.unknown78 = nullptr;
  }
  unknown1990 = 0;
}

bool RchaNode::setup(mtl::ALLOC_HANDLE handle, const void *data) {
  m_ALLOC_HANDLE = handle;
  clear();
  auto *bytes = static_cast<u8 *>(const_cast<void *>(data));
  auto *header = reinterpret_cast<unknown001 *>(bytes);
  unknown1994 = ml::EdianUtil::read(header->unknown4c);
  unknown1998 = ml::EdianUtil::read(header->unknown4e);
  unknown199c = ml::EdianUtil::read(header->unknown4a);
  s16 countField = header->unknown48;
  s16 count = ml::EdianUtil::read(countField);
  if (count != 0) {
    u32 num = count;
    const auto *flags = reinterpret_cast<const u32 *>(bytes + sizeof(*header));
    const u32 *offsets = flags + num;
    const u32 *hashes = offsets + num;
    size_t i = 0;
    do {
      u32 offset = ml::EdianUtil::read(offsets[i]);
      u8 *track = bytes + offset;
      auto *values = reinterpret_cast<RchaAnm::unknown002 *>(track);
      RchaAnm &anm = m_rchaAnm[unknown1990++];
      anm.unknown84 = ml::EdianUtil::read(hashes[i]);

      auto readValue = [track](size_t position) {
        const auto &word = *reinterpret_cast<const RchaAnm::unknown002 *>(track + position);
        u32 bits = ml::EdianUtil::read(word.unknown00);
        f32 value;
        memcpy(&value, &bits, sizeof(value));
        return value;
      };
      if (ml::EdianUtil::read(flags[i]) & 1) {
        f32 value = readValue(0);
        anm.unknown001();
        anm.unknown70 = value;
      } else {
        if (header->unknown50 == 0 && !(ml::EdianUtil::read(flags[i]) & 2)) {
          // At 0x710069f804 the source advances by four bytes, but the store indexes the track by frame.
          auto convertFrame = [values, readValue](size_t position) { values[position / sizeof(*values)].unknown01 = readValue(position); };
          for (int j = 0; j < unknown199c; ++j) {
            convertFrame(j * sizeof(u32));
          }
        }
        int frames = unknown199c;
        u32 flag = ml::EdianUtil::read(flags[i]);
        anm.unknown001();
        anm.unknown74 = frames;
        anm.unknown78 = values;
        anm.unknown80 = (flag >> 1) & 1;
      }
    } while (++i < num);
  }
  if (header->unknown50 == 0) {
    header->unknown50 = 1;
  }
  return true;
}
