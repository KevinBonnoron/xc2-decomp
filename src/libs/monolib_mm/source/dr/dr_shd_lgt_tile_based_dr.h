#pragma once
#include <stddef.h>

#include "dr/dr_shd_lgt_dynamic.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_uniform_array.h"
#include "types.h"

namespace ml {
class DrMan;

class DrShdLgtTileBasedDr : public DrShdLgtDynamic {
public:
  // Inferred role: view info; original type name unknown.
  struct unknown001 {
    grlib::CGLibDblUniformBlock unknown00;                           // Inferred role: pnt light; original member name unknown.
    grlib::CGLibDblUniformBlock unknown38;                           // Inferred role: spt light; original member name unknown.
    grlib::CGLibDblUniformBlock unknown70;                           // Inferred role: param; original member name unknown.
    grlib::CGLibUniformArray<grlib::CGLibDblUniformBlock> unknowna8; // Inferred role: tile uniforms; original member name unknown.
    s32 unknownd0;                                                   // Inferred role: pnt light count; original member name unknown.
    s32 unknownd4;                                                   // Inferred role: spt light count; original member name unknown.
  };

  // Inferred role: pnt light entry of the light buffer; original type name unknown.
  struct unknown002 {
    f32 unknown00; // Inferred role: color r; original member name unknown.
    f32 unknown04; // Inferred role: color g; original member name unknown.
    f32 unknown08; // Inferred role: color b; original member name unknown.
    f32 unknown0c; // Inferred role: spot param 0; original member name unknown.
    f32 unknown10; // Inferred role: view position x; original member name unknown.
    f32 unknown14; // Inferred role: view position y; original member name unknown.
    f32 unknown18; // Inferred role: view position z; original member name unknown.
    f32 unknown1c; // Inferred role: size; original member name unknown.
    f32 unknown20; // Inferred role: reciprocal size; original member name unknown.
    f32 unknown24; // Inferred role: cleared; original member name unknown.
    u32 unknown28; // Inferred role: spot param 1 scaled to 0..255 and spe enable in bit 31; original member name unknown.
    f32 unknown2c; // Inferred role: intensity; original member name unknown.
  };

  // Inferred role: spt light entry of the light buffer; original type name unknown.
  struct unknown003 {
    f32 unknown00; // Inferred role: color r; original member name unknown.
    f32 unknown04; // Inferred role: color g; original member name unknown.
    f32 unknown08; // Inferred role: color b; original member name unknown.
    f32 unknown0c; // Inferred role: light value; original member name unknown.
    f32 unknown10; // Inferred role: view position x; original member name unknown.
    f32 unknown14; // Inferred role: view position y; original member name unknown.
    f32 unknown18; // Inferred role: view position z; original member name unknown.
    f32 unknown1c; // Inferred role: size; original member name unknown.
    f32 unknown20; // Inferred role: cosine of the half angle; original member name unknown.
    f32 unknown24; // Inferred role: reciprocal of the cosine difference; original member name unknown.
    u32 unknown28; // Inferred role: light value scaled to 0..255 and spe enable in bit 31; original member name unknown.
    f32 unknown2c; // Inferred role: color intensity; original member name unknown.
    f32 unknown30; // Inferred role: view direction x; original member name unknown.
    f32 unknown34; // Inferred role: view direction y; original member name unknown.
    f32 unknown38; // Inferred role: view direction z; original member name unknown.
    f32 unknown3c; // Inferred role: reciprocal size; original member name unknown.
  };

  // Inferred role: layout of the light uniform block filled by render (unknown70 of the view info, 0x280 bytes); original type name unknown. Evidence: the stores of
  // DrShdLgtTileBasedDr::render (0x710089ee60); the counts at 0x68 and 0x6c and the sizes at 0x60 and 0x64 are copied as integers, so they are not floats.
  struct unknown009 {
    f32 unknown00[16];  // Inferred role: transposed view work matrix; original member name unknown.
    f32 unknown40;      // Inferred role: half texel of the screen width; original member name unknown.
    f32 unknown44;      // Inferred role: half texel of the screen height; original member name unknown.
    f32 unknown48;      // Inferred role: texel of the screen width; original member name unknown.
    f32 unknown4c;      // Inferred role: texel of the screen height; original member name unknown.
    f32 unknown50;      // Inferred role: screen width rounded up to 16; original member name unknown.
    f32 unknown54;      // Inferred role: screen height rounded up to 16; original member name unknown.
    f32 unknown58;      // Inferred role: half texel of the rounded width; original member name unknown.
    f32 unknown5c;      // Inferred role: half texel of the rounded height; original member name unknown.
    u32 unknown60;      // Inferred role: color target width; original member name unknown.
    u32 unknown64;      // Inferred role: color target height; original member name unknown.
    s32 unknown68;      // Inferred role: point light count, zero when skipped; original member name unknown.
    s32 unknown6c;      // Inferred role: spot light count, zero when skipped; original member name unknown.
    f32 unknown70;      // Inferred role: reciprocal of half the target width; original member name unknown.
    f32 unknown74;      // Inferred role: reciprocal of half the target height; original member name unknown.
    f32 unknown78;      // Inferred role: near distance; original member name unknown.
    f32 unknown7c;      // Inferred role: reciprocal of the depth range; original member name unknown.
    f32 unknown80;      // Inferred role: post parameter 0x17c; original member name unknown.
    f32 unknown84;      // Inferred role: cleared; original member name unknown.
    f32 unknown88;      // Inferred role: one minus post parameter 0x190, clamped; original member name unknown.
    f32 unknown8c;      // Inferred role: post parameter 0x184; original member name unknown.
    f32 unknown90;      // Inferred role: first word of the pixl man; original member name unknown.
    f32 unknown94;      // Inferred role: tone map ratio; original member name unknown.
    f32 unknown98;      // Inferred role: cleared; original member name unknown.
    f32 unknown9c;      // Inferred role: cleared; original member name unknown.
    f32 unknowna0;      // Inferred role: tone map scale; original member name unknown.
    f32 unknowna4;      // Inferred role: one minus post parameter 0x198; original member name unknown.
    f32 unknowna8;      // Inferred role: tone map scale; original member name unknown.
    f32 unknownac;      // Inferred role: post parameter 0x18c; original member name unknown.
    f32 unknownb0[16];  // Inferred role: toon directional light parameters; original member name unknown.
    f32 unknownf0[8];   // Inferred role: directional light colors; original member name unknown.
    f32 unknown110[8];  // Inferred role: view space light directions and alphas; original member name unknown.
    f32 unknown130[4];  // Inferred role: shadow color; original member name unknown.
    f32 unknown140[4];  // Inferred role: sun shadow strength; original member name unknown.
    f32 unknown150[4];  // Inferred role: shadow map size; original member name unknown.
    f32 unknown160[16]; // Inferred role: view work matrix; original member name unknown.
    f32 unknown1a0[4];  // Inferred role: light shader mode; original member name unknown.
    f32 unknown1b0[4];  // Inferred role: second row of the view matrix; original member name unknown.
    f32 unknown1c0[4];  // Inferred role: view space sun axis and weight; original member name unknown.
    f32 unknown1d0[8];  // Inferred role: wet surface parameters; original member name unknown.
    f32 unknown1f0[24]; // Inferred role: fog table; original member name unknown.
    f32 unknown250[4];  // Inferred role: rain parameters; original member name unknown.
    u32 unknown260[4];  // Inferred role: shader flags; original member name unknown.
    u8 _270[0x280 - 0x270];
  };

  DrShdLgtTileBasedDr(DrMan *drMan);
  ~DrShdLgtTileBasedDr() override;
  void createWork();
  void stockBegin() override;
  void update() override;
  void addViewInfo(int cate) override;
  void delViewInfo(int cate) override;
  void stockPntList(DrLightObjPnt *light) override;
  void stockSptList(DrLightObjSpt *light) override;
  void render(DrShdLgtMan *shdLgtMan, DrLightMan *lightMan) override;
  void debugRender() override;
  void stockEnd() override;

  DrMan *m_drMan;          // Inferred role: dr man; original member name unknown.
  unknown001 unknown18[4]; // Inferred role: view infos; original member name unknown.
  void *unknown378;        // Inferred role: allocated work, freed by the destructor; original member name unknown.
  u32 unknown380;          // Inferred role: pnt light buffer size; original member name unknown.
  u32 unknown384;          // Inferred role: spt light buffer size; original member name unknown.
  void *unknown388;        // Inferred role: pnt light buffer; original member name unknown.
  void *unknown390;        // Inferred role: spt light buffer; original member name unknown.
};

static_assert(offsetof(DrShdLgtTileBasedDr::unknown001, unknown38) == 0x38, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown001, unknowna8) == 0xa8, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown001, unknownd0) == 0xd0, "");
static_assert(sizeof(DrShdLgtTileBasedDr::unknown001) == 0xd8, "");
static_assert(sizeof(DrShdLgtTileBasedDr::unknown003) == 0x40, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown40) == 0x40, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown44) == 0x44, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown48) == 0x48, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown4c) == 0x4c, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown50) == 0x50, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown54) == 0x54, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown58) == 0x58, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown5c) == 0x5c, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown60) == 0x60, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown64) == 0x64, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown68) == 0x68, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown6c) == 0x6c, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown70) == 0x70, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown74) == 0x74, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown78) == 0x78, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown7c) == 0x7c, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown80) == 0x80, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown84) == 0x84, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown88) == 0x88, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown8c) == 0x8c, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown90) == 0x90, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown94) == 0x94, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown98) == 0x98, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown9c) == 0x9c, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknowna0) == 0xa0, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknowna4) == 0xa4, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknowna8) == 0xa8, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknownac) == 0xac, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknownb0) == 0xb0, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknownf0) == 0xf0, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown110) == 0x110, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown130) == 0x130, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown140) == 0x140, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown150) == 0x150, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown160) == 0x160, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown1a0) == 0x1a0, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown1b0) == 0x1b0, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown1c0) == 0x1c0, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown1d0) == 0x1d0, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown1f0) == 0x1f0, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown250) == 0x250, "");
static_assert(offsetof(DrShdLgtTileBasedDr::unknown009, unknown260) == 0x260, "");
static_assert(sizeof(DrShdLgtTileBasedDr::unknown009) == 0x280, "");
static_assert(offsetof(DrShdLgtTileBasedDr, m_drMan) == 0x10, "");
static_assert(offsetof(DrShdLgtTileBasedDr, unknown18) == 0x18, "");
static_assert(offsetof(DrShdLgtTileBasedDr, unknown380) == 0x380, "");
static_assert(offsetof(DrShdLgtTileBasedDr, unknown388) == 0x388, "");
static_assert(offsetof(DrShdLgtTileBasedDr, unknown390) == 0x390, "");
static_assert(sizeof(DrShdLgtTileBasedDr) == 0x398, "");

} // namespace ml
