#pragma once
#include "mm/mm_std_base.h"
#include "types.h"

namespace mm {

struct Col3 {
  static const Col3 gray;   // Name from the game symbol _ZN2mm4Col34grayE; also in torna and xc1de.
  static const Col3 black;  // Name from the game symbol _ZN2mm4Col35blackE; also in torna and xc1de.
  static const Col3 red;    // Name from the game symbol _ZN2mm4Col33redE; also in torna and xc1de.
  static const Col3 green;  // Name from the game symbol _ZN2mm4Col35greenE; also in torna and xc1de.
  static const Col3 blue;   // Name from the game symbol _ZN2mm4Col34blueE; also in torna and xc1de.
  static const Col3 cyan;   // Name from the game symbol _ZN2mm4Col34cyanE; also in torna and xc1de.
  static const Col3 yellow; // Name from the game symbol _ZN2mm4Col36yellowE; also in torna and xc1de.
  static const Col3 orange; // Name from the game symbol _ZN2mm4Col36orangeE; also in torna and xc1de.
  static const Col3 salmon; // Name from the game symbol _ZN2mm4Col36salmonE (nm of the 1.0.0 executable).
  static const Col3 white;  // Name from the game symbol _ZN2mm4Col35whiteE (nm of the 1.0.0 executable).

  Col3() {}
  Col3(f32 r, f32 g, f32 b) : r(r), g(g), b(b) {}

  Col3 operator+(const Col3 &color) const { return Col3(r + color.r, g + color.g, b + color.b); }
  Col3 operator-(const Col3 &color) const { return Col3(r - color.r, g - color.g, b - color.b); }

  friend Col3 operator*(f32 scale, const Col3 &color) { return Col3(scale * color.r, scale * color.g, scale * color.b); }
  Col3 operator*(f32 scale) const { return Col3(r * scale, g * scale, b * scale); }
  Col3 &operator*=(f32 scale) {
    r *= scale;
    g *= scale;
    b *= scale;
    return *this;
  }

  f32 r;
  f32 g;
  f32 b;
};

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Its only user is DrPixlToonGrad::render (0x7100868574); the assert names this file and line 664. Forms tried: a returned value (one expression, componentwise,
// accumulated, compound operators, by-value parameters: 9 to 62 differing rows) and a result parameter assigned from the vector expression (9 rows).
#line 663
static inline void lerp(Col3 &result, const Col3 &color0, const Col3 &color1, f32 t) {
  MM_ASSERT(t >= 0.0f && t <= 1.0f);
  result.r = (1.0f - t) * color0.r + t * color1.r;
  result.g = (1.0f - t) * color0.g + t * color1.g;
  result.b = (1.0f - t) * color0.b + t * color1.b;
}

} // namespace mm
