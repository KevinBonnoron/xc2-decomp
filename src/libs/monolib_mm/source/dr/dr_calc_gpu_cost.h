#pragma once
#include <stddef.h>

#include "types.h"

namespace ml {

class DrPixlPostParm;

// Layout from the game's accesses: the constructor (0x71008aa144) stores every member, setupParms (0x71008aa1c4) reads and writes them, update (0x71008aa2a0) compares
// the cost of DevGraph::getCost with unknown04, unknown08 and unknown0c and moves the level unknown34 by the counter unknown38.
class DrCalcGpuCost {
public:
  DrCalcGpuCost();
  ~DrCalcGpuCost();
  void setupParms(f32 scaleX, f32 scaleY);
  void update(const DrPixlPostParm *parm);

  bool m_autoReduction;
  f32 unknown04;  // Inferred role: gpu cost limit (95.0f); original member name unknown.
  f32 unknown08;  // Inferred role: unknown04 * 0.95f, the cost under which the counter counts toward lowering the level (update 0x71008aa2d8); original member name unknown.
  f32 unknown0c;  // Inferred role: unknown04 * 0.89f, the cost under which the level is lowered by two instead of one (update 0x71008aa2f8); original member name unknown.
  f32 unknown10;  // Inferred role: upper bound of the scale (x), multiplied by the scale of setupParms, 0.94f at construction; original member name unknown.
  f32 unknown14;  // Inferred role: upper bound of the scale (y), multiplied by the scale of setupParms, 1.0f at construction; original member name unknown.
  f32 unknown18;  // Inferred role: lower bound of the scale (x), multiplied by the scale of setupParms, 0.6f at construction; original member name unknown.
  f32 unknown1c;  // Inferred role: lower bound of the scale (y), multiplied by the scale of setupParms, 0.84f at construction; original member name unknown.
  f32 unknown20;  // Inferred role: current scale (x); original member name unknown.
  f32 unknown24;  // Inferred role: current scale (y); original member name unknown.
  f32 unknown28;  // Inferred role: scale step (x), (unknown10 - unknown18) / 5 scaled; original member name unknown.
  f32 unknown2c;  // Inferred role: scale step (y), (unknown14 - unknown1c) / 5 scaled; original member name unknown.
  f32 unknown30;  // Inferred role: 0.1f at construction, never read by the constructor or setupParms; original member name unknown.
  s32 unknown34;  // Inferred role: reduction level (0 to 5), the number of scale steps below the upper bound; original member name unknown.
  s32 unknown38;  // Inferred role: level change counter (update raises the level at 5 and lowers it at -90); original member name unknown.
  bool unknown3c; // Inferred role: freezes the level when set; original member name unknown.
};

static_assert(offsetof(DrCalcGpuCost, unknown04) == 0x04, "");
static_assert(offsetof(DrCalcGpuCost, unknown08) == 0x08, "");
static_assert(offsetof(DrCalcGpuCost, unknown0c) == 0x0c, "");
static_assert(offsetof(DrCalcGpuCost, unknown10) == 0x10, "");
static_assert(offsetof(DrCalcGpuCost, unknown14) == 0x14, "");
static_assert(offsetof(DrCalcGpuCost, unknown18) == 0x18, "");
static_assert(offsetof(DrCalcGpuCost, unknown1c) == 0x1c, "");
static_assert(offsetof(DrCalcGpuCost, unknown20) == 0x20, "");
static_assert(offsetof(DrCalcGpuCost, unknown24) == 0x24, "");
static_assert(offsetof(DrCalcGpuCost, unknown28) == 0x28, "");
static_assert(offsetof(DrCalcGpuCost, unknown2c) == 0x2c, "");
static_assert(offsetof(DrCalcGpuCost, unknown30) == 0x30, "");
static_assert(offsetof(DrCalcGpuCost, unknown34) == 0x34, "");
static_assert(offsetof(DrCalcGpuCost, unknown38) == 0x38, "");
static_assert(offsetof(DrCalcGpuCost, unknown3c) == 0x3c, "");
static_assert(sizeof(DrCalcGpuCost) == 0x40, "");

} // namespace ml
