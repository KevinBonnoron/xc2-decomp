#pragma once
#include <stddef.h>

#include "mm_math/mm_col4.h"
#include "types.h"

namespace mm {
struct Mat44;
} // namespace mm

namespace ml {

class DrLightObj;
class DrResEtcParams;
class DrResEtcPamObj;

class DrResMdoLight {
public:
  // Inferred role: resource header holding the offset of the light table; original type name unknown.
  struct unknown001 {
    u8 _00[0x2c];
    u32 unknown2c; // Inferred role: offset of the light table; original member name unknown.
  };

  // Inferred role: light table; original type name unknown.
  struct unknown002 {
    s32 unknown00; // Inferred role: light count; original member name unknown.
    u32 unknown04; // Inferred role: offset of the light animations; original member name unknown.
    u8 _08[0x0c - 0x08];
    u32 unknown0c; // Inferred role: offset of the light callbacks; original member name unknown.
  };

  // Inferred role: animation of one light; original type name unknown.
  struct unknown006 {
    u16 unknown00; // Inferred role: model matrix index; original member name unknown.
    u16 unknown02; // Inferred role: callback count; original member name unknown.
    u16 unknown04; // Inferred role: first callback; original member name unknown.
    u8 _06[0x18 - 0x06];
  };

  // Inferred role: light callback; original type name unknown.
  struct unknown007 {
    u16 unknown00; // Inferred role: parameter index; original member name unknown.
    u8 unknown02;  // Inferred role: index into s_pCallLgtVal; original member name unknown.
    u8 _03[0x08 - 0x03];
  };

  // Inferred role: resource header holding the offset of the light data; original type name unknown.
  struct unknown003 {
    u8 _00[0x30];
    u32 unknown30; // Inferred role: offset of the light data; original member name unknown.
  };

  // Inferred role: header of the light data (offsets relative to it); original type name unknown.
  struct unknown004 {
    u8 _00[0x04];
    s32 unknown04; // Inferred role: light count; original member name unknown.
    u32 unknown08; // Inferred role: offset of the light entries; original member name unknown.
    u32 unknown0c; // Inferred role: offset of the light matrices; original member name unknown.
  };

  // Inferred role: light entry of the light data; original type name unknown.
  struct unknown005 {
    u8 _00[0x04];
    u8 unknown04; // Inferred role: flags, bit 1 subtracts the light; original member name unknown.
    u8 _05;
    u16 unknown06;      // Inferred role: light type, 0 is a point light; original member name unknown.
    mm::Col4 unknown08; // Inferred role: color, the alpha is the color scale; original member name unknown.
    f32 unknown18;      // Inferred role: second spot or point parameter; original member name unknown.
    f32 unknown1c;      // Inferred role: first spot or point parameter; original member name unknown.
    f32 unknown20;      // Inferred role: color intensity, 0 for 1; original member name unknown.
    f32 unknown24;      // Inferred role: spot parameter; original member name unknown.
    f32 unknown28;      // Inferred role: spot angle; original member name unknown.
    f32 unknown2c;      // Inferred role: size, 0 keeps the default; original member name unknown.
    u8 _30[0x4c - 0x30];
  };

  DrResMdoLight();
  ~DrResMdoLight();
  static void release(DrResMdoLight *&light);
  void release();
  void lgtCreate();
  int setup(u8 *work, const u8 *resource, const u8 *lightResource);
  static int create(u8 *work, const u8 *resource, const u8 *lightResource);
  void update(const mm::Mat44 *prevMatrix, const mm::Mat44 &matrix, DrResEtcPamObj *pamObj, f32 ratio);
  static int calcWorkSize(const u8 *resource);
  void setDisp(bool isDisp);
  static void lgtCall_col_r(f32 *color, DrResEtcParams *params);
  static void lgtCall_col_g(f32 *color, DrResEtcParams *params);
  static void lgtCall_col_b(f32 *color, DrResEtcParams *params);
  static void lgtCall_col_inv(f32 *color, DrResEtcParams *params);

  static void (*s_pCallLgtVal[4])(f32 *color, DrResEtcParams *params);

  DrLightObj **unknown00;      // Inferred role: lights; original member name unknown.
  const unknown002 *unknown08; // Inferred role: light table; original member name unknown.
  const u8 *unknown10;         // Inferred role: light data; original member name unknown.
  s16 unknown18;               // Inferred role: light count; original member name unknown.
  u16 unknown1a;               // Inferred role: flags, bit 1 is display; original member name unknown.
  u8 _1c[0x20 - 0x1c];
};

static_assert(offsetof(DrResMdoLight::unknown005, unknown08) == 0x08, "");
static_assert(offsetof(DrResMdoLight::unknown005, unknown2c) == 0x2c, "");
static_assert(sizeof(DrResMdoLight::unknown005) == 0x4c, "");
static_assert(offsetof(DrResMdoLight, unknown08) == 0x08, "");
static_assert(offsetof(DrResMdoLight, unknown10) == 0x10, "");
static_assert(offsetof(DrResMdoLight, unknown18) == 0x18, "");
static_assert(offsetof(DrResMdoLight, unknown1a) == 0x1a, "");
static_assert(sizeof(DrResMdoLight) == 0x20, "");

} // namespace ml
