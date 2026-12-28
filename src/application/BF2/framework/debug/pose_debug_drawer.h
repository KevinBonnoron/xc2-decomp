#pragma once
#include <stddef.h>

#include "mm_mtl/bitflag.h"
#include "types.h"

namespace anm {
struct Pose;
} // namespace anm
namespace ml {
class Scn;
} // namespace ml
namespace mm {
struct Mat44;
} // namespace mm

namespace fw {

class PoseDebugDrawer {
public:
  static const u32 FLAG_UNKNOWN_0 = 1 << 0; // Inferred role: draw the bones; original name unknown.
  static const u32 FLAG_UNKNOWN_1 = 1 << 1; // Inferred role: draw the bone names; original name unknown.
  static const u32 FLAG_UNKNOWN_2 = 1 << 2; // Inferred role: draw the bone axes; original name unknown.

  PoseDebugDrawer();

  void draw(const mm::Mat44 &world, anm::Pose &pose, ml::Scn *scn);

  u32 unknown00;                      // Inferred role: flags; original member name unknown.
  mm::mtl::unknown027<256> unknown04; // Inferred role: bones to draw; original member name unknown.
  f32 unknown24;                      // Inferred role: scale; original member name unknown.
};

static_assert(offsetof(PoseDebugDrawer, unknown04) == 0x04, "");
static_assert(offsetof(PoseDebugDrawer, unknown24) == 0x24, "");

} // namespace fw
