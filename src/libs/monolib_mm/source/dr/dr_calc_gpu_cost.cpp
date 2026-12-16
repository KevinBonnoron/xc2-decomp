#include "dr/dr_calc_gpu_cost.h"

#include "dr/dr_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "ml/dev_graph.h"

namespace ml {

DrCalcGpuCost::DrCalcGpuCost() {
  // The game's constructor holds the folded result of setupParms(1.0f, 1.0f) (0x71008aa144, 32 instructions: stores 0x04, 0x30, 0x34, 0x10 to 0x1c, 0x38, the
  // two flags, then the call of setupParms).
  unknown04 = 95.0f;
  unknown30 = 0.1f;
  unknown34 = 0;
  unknown10 = 0.94f;
  unknown14 = 1.0f;
  unknown18 = 0.6f;
  unknown1c = 0.84f;
  unknown38 = 0;
  m_autoReduction = false;
  unknown3c = false;
  setupParms(1.0f, 1.0f);
}

void DrCalcGpuCost::setupParms(f32 scaleX, f32 scaleY) {
  f32 maxX = unknown10 * scaleX;
  f32 maxY = unknown14 * scaleY;
  f32 minX = unknown18 * scaleX;
  f32 minY = unknown1c * scaleY;
  unknown08 = unknown04 * 0.95f;
  unknown0c = unknown04 * 0.89f;
  unknown28 = (maxX - minX) / 5.0f;
  unknown2c = (maxY - minY) / 5.0f;
  // Both rounded values are s32 locals declared before either scale is stored (ruling 4, measured as the only matching order): the game converts both before the first store
  // (0x71008aa22c, 54 = 54 instructions, `fcvtzs w8` and `fcvtzs w9` ahead of `stp s1, s5, [x0, #0x28]` and the scale stores). With the conversions written inside the stores the
  // schedule has both fmul before both fcvtzs (20 differing lines); with each local declared right before its own store there is no match either.
  s32 hundredthsX = static_cast<s32>((maxX - unknown28 * static_cast<f32>(unknown34)) * 100.0f);
  s32 hundredthsY = static_cast<s32>((maxY - unknown2c * static_cast<f32>(unknown34)) * 100.0f);
  unknown20 = static_cast<f32>(hundredthsX) * 0.01f;
  unknown24 = static_cast<f32>(hundredthsY) * 0.01f;
  if (minX > unknown20) {
    unknown20 = minX;
  } else if (maxX < unknown20) {
    unknown20 = maxX;
  }
  if (minY > unknown24) {
    unknown24 = minY;
  } else if (maxY < unknown24) {
    unknown24 = maxY;
  }
}

// 1.0.0: 0x71008aa2a0 (164 instructions; setupParms is inlined twice). The level test is written positive first (`unknown34 > 0`, then the zero level in the else arm): the game keeps
// `subs w9, w8, #1; b.lt` with the lowered level in the compare block, which the `unknown34 < 1`, `<= 0` and `u32 lowered` forms do not give (`sub; tbnz`, 1011 or 2 differing rows).
void DrCalcGpuCost::update(const DrPixlPostParm *parm) {
  f32 cost = DevGraph::getCost();
  if (!unknown3c) {
    if (unknown04 <= cost) {
      unknown38 += unknown38 < -1 ? 6 : 2;
      if (unknown38 > 4) {
        unknown38 = 0;
        if (unknown34 < 5) {
          unknown34++;
        }
      }
    } else {
      if (unknown34 > 0) {
        if (unknown08 > cost) {
          unknown38--;
          if (unknown38 < -90) {
            unknown38 = 0;
            if (unknown0c > cost) {
              unknown34 = unknown34 < 2 ? 0 : unknown34 - 2;
            } else {
              unknown34 = unknown34 - 1;
            }
          }
        } else if (unknown38 > 0) {
          unknown38--;
        } else {
          unknown38++;
        }
      } else {
        unknown34 = 0;
        unknown38 = unknown38 < 1 ? 0 : unknown38 - 1;
      }
    }
  }

  if (DrMan::get()->unknown1c60 == 0) {
    setupParms(parm->unknownfcc, parm->unknownfd0);
  } else {
    setupParms(1.0f, 1.0f);
  }
}

DrCalcGpuCost::~DrCalcGpuCost() {}

} // namespace ml
