#pragma once
#include "grlib/cglib_render_target.h"
#include "types.h"

namespace mm {
struct Col4;
} // namespace mm

// The original enumerator names are unknown.
enum GrlCompare {
  GRL_COMPARE_UNKNOWN_0, // Inferred role: never.
  GRL_COMPARE_UNKNOWN_1, // Inferred role: less.
  GRL_COMPARE_UNKNOWN_2, // Inferred role: equal.
  GRL_COMPARE_UNKNOWN_3, // Inferred role: less or equal.
  GRL_COMPARE_UNKNOWN_4, // Inferred role: greater.
  GRL_COMPARE_UNKNOWN_5, // Inferred role: not equal.
  GRL_COMPARE_UNKNOWN_6, // Inferred role: greater or equal.
  GRL_COMPARE_UNKNOWN_7, // Inferred role: always.
};

// The original enumerator names are unknown.
enum GrlStencil {
  GRL_STENCIL_UNKNOWN_1 = 1, // Inferred role: keep.
  GRL_STENCIL_UNKNOWN_2,     // Inferred role: zero.
  GRL_STENCIL_UNKNOWN_3,     // Inferred role: replace.
  GRL_STENCIL_UNKNOWN_4,     // Inferred role: increment, clamped.
  GRL_STENCIL_UNKNOWN_5,     // Inferred role: decrement, clamped.
  GRL_STENCIL_UNKNOWN_6,     // Inferred role: invert.
  GRL_STENCIL_UNKNOWN_7,     // Inferred role: increment with wrap.
  GRL_STENCIL_UNKNOWN_8,     // Inferred role: decrement with wrap.
};

namespace grlib {

class CGLibColorBuffer;
class CGLibDepthBuffer;

class CGLibDepthCtl {
public:
  static void setDepthControl(u8 isTest, u8 isWrite, GrlCompare compare);
  static void setDepthStencilControl(u8 isTest, u8 isWrite, GrlCompare compare, u8 isStencil, GrlCompare stencilCompare, u32 ref, u32 mask, u32 writeMask, GrlStencil fail, GrlStencil depthFail,
                                     GrlStencil pass);
  static void clearDepthBuffer(CGLibDepthBuffer &depthBuffer, bool isClear);
  static void clearValDepthBuffer(CGLibDepthBuffer &depthBuffer, f32 value, bool isClear);
  static void clearColorBuffer(CGLibColorBuffer &colorBuffer, const mm::Col4 &color, GrlClaerMask mask);
  static void clearIntColorBuffer(CGLibColorBuffer &colorBuffer, const int *color, GrlClaerMask mask);
};

} // namespace grlib
