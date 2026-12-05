#include "layer/layer_filter_obj.h"

#include <math.h>

#include "layer/layer_manager.h"
#include "layer/layer_obj.h"
#include "layer/layer_obj_util.h"
#include "layer/layer_render_view.h"
#include "layer/layer_res_view_port_info.h"
#include "layer/layer_shd_manager.h"
#include "layer/layer_view_port.h"
#include "mm_math/mm_vec3.h"

namespace layer {

LayerFilterObj::LayerFilterObj() : unknown08(0), unknown0c(3), m_filterType(0) {}

void LayerFilterObj::render() {}

void LayerFilterObj::releaseCall() { unknown08 |= 1 << LayerManager::s_nStkIdx; }

u32 LayerFilterObj::isReleaseCall() const { return unknown08 & (1 << LayerManager::s_nDebIdx); }

void LayerFilterObj::calcFilterUvParam(f32 *param, const LayerRenderView *view) {
  const LayerResViewPortInfo *viewPort = view->m_layerResViewPortInfo;
  if (viewPort != nullptr && viewPort->unknown10 != nullptr) {
    f32 x = viewPort->m_layerViewPort.unknown00;
    LayerShdManager *shader = LayerManager::get()->m_layerShdManager;
    f32 scale = shader->unknown558;
    f32 screenWidth = shader->m_screenWidth;
    f32 scaledX = x * scale;
    f32 scaledY = scale * viewPort->m_layerViewPort.unknown04;
    f32 scaledWidth = scale * viewPort->m_layerViewPort.unknown08;
    f32 scaledHeight = scale * viewPort->m_layerViewPort.unknown0c;
    f32 screenHeight = shader->m_screenHeight;
    param[2] = scaledX / screenWidth;
    param[0] = screenWidth / scaledWidth;
    param[1] = screenHeight / scaledHeight;
    param[3] = scaledY / screenHeight;
  } else {
    param[0] = 1.0f;
    param[1] = 1.0f;
    param[2] = 0.0f;
    param[3] = 0.0f;
  }
}

// 0x7100915960. The six products are named: with and without the locals the IR and every machine pass up to the A57 FP anti-dependency breaker are
// identical (`-mllvm -print-after-all`, debug values, locations and vreg numbers normalised, from SROA on); under -g the DBG_VALUE between each fmul
// and its store makes the breaker keep the game's s0 chain (without them param[1] is `fmul s3`), decisions 44 and 57. Of the 64 subsets of the six
// locals two match: all six and the five without the first (x); x is named like the others, the game cannot tell the two apart. The two zero stores
// come last, as in calcMatInvert (earlier they move above the param[5] product).
void LayerFilterObj::calcMatDef(f32 *param, const LayerResMatrix &matrix) {
  LayerShdManager *shader = LayerManager::get()->m_layerShdManager;
  f32 scale = shader->unknown558;
  f32 x = scale * matrix.unknown08;
  param[0] = x;
  f32 y = scale * matrix.unknown14;
  param[1] = y;
  f32 z = scale * matrix.unknown00;
  param[3] = z;
  f32 inverse = 1.0f / shader->m_screenRatioHeight;
  f32 sx = scale * (matrix.unknown10 * inverse);
  param[4] = sx;
  f32 sy = scale * (inverse * matrix.unknown0c);
  param[5] = sy;
  f32 sz = scale * (inverse * matrix.unknown04);
  param[7] = sz;
  param[2] = 0.0f;
  param[6] = 0.0f;
}

void LayerFilterObj::calcMatInvert(f32 *param, const LayerResMatrix &matrix) {
  mm::Vec3 pos;
  mm::Vec3 scl;
  LayerObjUtil::calcLayerInvertMatrix(pos, scl, matrix);
  param[0] = pos.x;
  param[1] = pos.y;
  param[3] = pos.z;
  param[4] = scl.x;
  param[5] = scl.y;
  param[7] = scl.z;
  param[6] = 0.0f;
  param[2] = 0.0f;
}

void LayerFilterObj::calcMatRotParam(f32 *param, const LayerResMatrix &matrix) {
  f32 invX = 1.0f / sqrtf(matrix.unknown08 * matrix.unknown08 + matrix.unknown14 * matrix.unknown14);
  f32 invY = 1.0f / sqrtf(matrix.unknown10 * matrix.unknown10 + matrix.unknown0c * matrix.unknown0c);
  param[0] = invX * matrix.unknown08;
  param[1] = invX * matrix.unknown14;
  param[2] = invY * matrix.unknown10;
  param[3] = invY * matrix.unknown0c;
}

f32 LayerFilterObj::gaussianDistribution(f32 x, f32 y, f32 rho) const {
  f32 g = 1.0f / sqrtf(rho * 6.2831855f * rho);
  g *= expf((x * x + y * y) / (rho * -2.0f * rho));
  return g;
}

// Defined `inline` under its real name (decision 41): the game inlines this body three times into LayerFilterGsBlurObj::update (0x7100916450), which
// matches with it. The standalone copy (0x7100915b6c, 86 instructions) stays a target: this form is 83 instructions out of line (measured 2026-12-05;
// the earlier near miss of oc-dec-sweepml3-layer2 was 86/86 with 4 rows, its draft was not kept).
// `y` is the debug-value case of decision 57: with and without the local the IR and every machine pass up to "A57 FP Anti-dependency breaker" are identical
// (`-mllvm -print-after-all`, debug values, locations and vreg numbers normalised, from Early CSE on; 195 pass dumps compared); the breaker keeps the game's
// s0 for the second product when the DBG_VALUE of `y` sits between the fmul and its store (0x7100916648), and gives it s3 without it.
inline void LayerFilterObj::getSampleOffsets_GaussBlur_Horizontally(f32 width, f32 height, s32 count, const f32 *direction, f32 *samples, f32 scale, f32 rho) const {
  f32 total = 0.0f;
  s32 num = 0;
  for (s32 i = -count; i <= count; i++) {
    f32 offset = (1.0f / width) * i;
    samples[num * 4] = offset * direction[0];
    f32 y = offset * direction[2];
    samples[num * 4 + 1] = y;
    f32 weight = gaussianDistribution(i, 0.0f, rho);
    total += weight;
    samples[num * 4 + 2] = weight;
    num++;
  }
  for (s32 i = 0; i < num; i++) {
    samples[i * 4 + 2] = samples[i * 4 + 2] / total * scale;
    samples[i * 4 + 3] = 0.0f;
  }
}

// Defined `inline` under its real name (decision 41), as getSampleOffsets_GaussBlur_Horizontally: inlined into LayerFilterGsBlurObj::update for the
// second pass; the standalone copy (0x7100915cc4, 86 instructions) stays a target (this form is 83 instructions out of line). The columns of
// `direction` are 1 and 3, the size is `height`.
inline void LayerFilterObj::getSampleOffsets_GaussBlur_Verticaly(f32 width, f32 height, s32 count, const f32 *direction, f32 *samples, f32 scale, f32 rho) const {
  f32 total = 0.0f;
  s32 num = 0;
  for (s32 i = -count; i <= count; i++) {
    f32 offset = (1.0f / height) * i;
    samples[num * 4] = offset * direction[1];
    f32 y = offset * direction[3];
    samples[num * 4 + 1] = y;
    f32 weight = gaussianDistribution(i, 0.0f, rho);
    total += weight;
    samples[num * 4 + 2] = weight;
    num++;
  }
  for (s32 i = 0; i < num; i++) {
    samples[i * 4 + 2] = samples[i * 4 + 2] / total * scale;
    samples[i * 4 + 3] = 0.0f;
  }
}

} // namespace layer

// The game builds these files in one unit with this one, in this order.
// clang-format off
#include "layer_filter_flow_map_obj.cpp"
#include "layer_filter_gs_blur_obj.cpp"
// clang-format on
