#pragma once
#include "types.h"

namespace mm {
struct Col4;
} // namespace mm

// The original enumerator names are unknown.
enum GrlBlendFunc {
  GRL_BLEND_FUNC_UNKNOWN_1 = 1, // Inferred role: zero.
  GRL_BLEND_FUNC_UNKNOWN_2 = 2, // Inferred role: one.
  GRL_BLEND_FUNC_UNKNOWN_3 = 3, // Inferred role: source color.
  GRL_BLEND_FUNC_UNKNOWN_4 = 4, // Inferred role: one minus source color.
  GRL_BLEND_FUNC_UNKNOWN_5 = 5, // Inferred role: source alpha.
  GRL_BLEND_FUNC_UNKNOWN_6 = 6, // Inferred role: one minus source alpha.
  GRL_BLEND_FUNC_UNKNOWN_7 = 7,
  GRL_BLEND_FUNC_UNKNOWN_8 = 8,
  GRL_BLEND_FUNC_UNKNOWN_9 = 9,
  GRL_BLEND_FUNC_UNKNOWN_10 = 10, // Inferred role: one minus destination color.
  GRL_BLEND_FUNC_UNKNOWN_11 = 11,
};

// The original enumerator names are unknown.
enum GrlBlendCombine {
  GRL_BLEND_COMBINE_UNKNOWN_1 = 1, // Inferred role: add.
  GRL_BLEND_COMBINE_UNKNOWN_2 = 2, // Inferred role: subtract.
  GRL_BLEND_COMBINE_UNKNOWN_3 = 3,
  GRL_BLEND_COMBINE_UNKNOWN_4 = 4, // Inferred role: minimum.
  GRL_BLEND_COMBINE_UNKNOWN_5 = 5, // Inferred role: maximum.
};

// The original enumerator names are unknown.
enum GrlLogicType {
  GRL_LOGIC_TYPE_UNKNOWN_3 = 3, // Inferred role: copy.
  GRL_LOGIC_TYPE_UNKNOWN_7 = 7, // Inferred role: or.
};

namespace grlib {

// The original enumerator names are unknown.
enum GrlMrtType {
  GRL_MRT_TYPE_UNKNOWN_0, // Inferred role: color target 0.
  GRL_MRT_TYPE_UNKNOWN_1, // Inferred role: color target 1.
  GRL_MRT_TYPE_UNKNOWN_2, // Inferred role: color target 2.
  GRL_MRT_TYPE_UNKNOWN_3,
  GRL_MRT_TYPE_UNKNOWN_4,
};

class CGLibColorCtl {
public:
  static void setBlendControl(GrlBlendFunc source, GrlBlendFunc destination, GrlBlendCombine combine, GrlLogicType logic);
  static void setBlendControl(GrlBlendFunc source, GrlBlendFunc destination, GrlBlendCombine combine, GrlBlendFunc alphaSource, GrlBlendFunc alphaDestination, GrlBlendCombine alphaCombine,
                              GrlLogicType logic);
  static void setMrtBlendControl(GrlMrtType mrt, GrlBlendFunc source, GrlBlendFunc destination, GrlBlendCombine combine);
  static void setMrtBlendControl(GrlMrtType mrt, GrlBlendFunc source, GrlBlendFunc destination, GrlBlendCombine combine, GrlBlendFunc alphaSource, GrlBlendFunc alphaDestination,
                                 GrlBlendCombine alphaCombine);
  static void setBlendOffControl(GrlLogicType logic);
  static void setMrtBlend(u8 mask, GrlLogicType logic);
  static void setBlendColor(const mm::Col4 &color);
  static void setColorBufferOn();
  static void setColorBufferOff();
  static void setColorChannelMask(GrlMrtType mrt, u8 red, u8 green, u8 blue, u8 alpha);
  static void setColorChannelMask(u8 red, u8 green, u8 blue, u8 alpha);
  static void clearMainFrameBuffer(const mm::Col4 &color);
};

} // namespace grlib
