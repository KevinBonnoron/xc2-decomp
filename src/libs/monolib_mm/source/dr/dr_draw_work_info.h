#pragma once
#include <stddef.h>

#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace grlib {
class CGLibDepthBuffer;
class CGLibDepthTarget;
class CGLibTextureBuffer;
} // namespace grlib

namespace ml {
class DrPixlRenderTarget;

class IDrDrawWorkInfo {
public:
  // Inferred role: the red, green and blue sh matrices of one light probe, handed out as a list from the red one; original type and member names unknown. Evidence:
  // DrShdLgtGlobalIBL::updateView (1.0.0: 0x710089428c) clears the red one apart (stp, 0x7100894b4c) and the other two with one memset of 0x80 (0x7100894b68): the list is
  // pointer arithmetic from the first of three members. An array clears all 0xc0 bytes at once, and we get 677 instructions against 682 for: an array member (indexed, through
  // a pointer or a reference, as row 1 of a [2][3] array or elements 3 to 5 of a [6] array), an array inside this type with operator[] or a pointer accessor, a function or
  // member function taking `Mat44 *` or the three members, and the three members or a by-index switch passed directly. `(&unknown00)[i]` gives one wrong branch target.
  struct unknown001 {
    mm::Mat44 unknown00;
    mm::Mat44 unknown40;
    mm::Mat44 unknown80;

    mm::Mat44 *unknown002() { return &unknown00; }
  };

  // The members up to m_shadowTex are set by DrPixlMan::beforUpdate (1.0.0: 0x710083e3f0) from the render targets of the pixel manager.
  DrPixlRenderTarget *unknown00;        // Inferred role: render target 5; original member name unknown.
  grlib::CGLibDepthTarget *unknown08;   // Inferred role: main depth target; original member name unknown.
  grlib::CGLibDepthBuffer *unknown10;   // Inferred role: depth buffer of the main depth target; original member name unknown.
  DrPixlRenderTarget *unknown18;        // Inferred role: down depth; original member name unknown.
  DrPixlRenderTarget *unknown20;        // Inferred role: render target 4; original member name unknown.
  DrPixlRenderTarget *unknown28;        // Inferred role: render target 0; original member name unknown.
  DrPixlRenderTarget *unknown30;        // Inferred role: render target 2; original member name unknown.
  const void *unknown38;                // Inferred role: velocity map; original member name unknown.
  DrPixlRenderTarget *unknown40;        // Inferred role: render target 6; original member name unknown.
  DrPixlRenderTarget *unknown48;        // Inferred role: bloom render target, null without bloom; original member name unknown.
  grlib::CGLibTextureBuffer *unknown50; // Inferred role: shadow map; original member name unknown.
  DrPixlRenderTarget *unknown58;        // Inferred role: TMAA render target, null without TMAA; original member name unknown.
  DrPixlRenderTarget *unknown60;        // Inferred role: refraction map; original member name unknown.
  DrPixlRenderTarget *unknown68;        // Inferred role: copy of wkPixlManRes::unknown150; original member name unknown.
  DrPixlRenderTarget *unknown70;        // Inferred role: copy of wkPixlManRes::unknown158; original member name unknown.
  DrPixlRenderTarget *unknown78;        // Inferred role: copy of wkPixlManRes::unknown160; original member name unknown.
  DrPixlRenderTarget *unknown80;        // Inferred role: copy of wkPixlManRes::unknown168, null without TMAA; original member name unknown.
  grlib::CGLibDepthTarget *unknown88;   // Inferred role: depth target of the separate translucent pass; original member name unknown.
  void *m_shadowTex[4];                 // Name from CloudCalcParams::getShadowTex; original member name unknown.
  mm::Vec3 unknownb0;                   // Inferred role: camera position; original member name unknown.
  mm::Vec3 unknownc0;                   // Inferred role: view direction, copied from DrCalcViewWork::unknown410 by DrCalcViewWork::begin (1.0.0: 0x71008ad8a8); original member name unknown.
  mm::Mat44 unknownd0;                  // Inferred role: inverse view matrix, copied from DrCalcViewWork::unknown00 (0x71008ad880); original member name unknown.
  mm::Mat44 unknown110;                 // Inferred role: view matrix, copied from DrCalcViewWork::unknown40 (0x71008ad894); original member name unknown.
  mm::Mat44 unknown150; // Inferred role: projection matrix, copied from DrCalcViewWork::unknown180 (0x71008ad8a0); the former member unknown170 (cloud density) lies inside it and is removed; original
                        // member name unknown.
  mm::Mat44 unknown190; // Inferred role: projection matrix without jitter, copied from DrCalcViewWork::unknown380 (0x71008ad8ac); original member name unknown.
  u32 unknown1d0;       // Inferred role: free size of the alpha memory; original member name unknown.
  f32 m_fogTbl[27];     // Name from CloudCalcParams::getFogTbl; original member name unknown.
  u8 _240[0x244 - 0x240];
  mm::Col3 unknown244; // Inferred role: ambient light color, copied from DrLightMan::unknown12c by DrLightMan::stockDirList (1.0.0: 0x71007e5c94); original member name unknown.
  mm::Col3 unknown250; // Inferred role: sun light color, copied from DrLightMan::unknown120; original member name unknown.
  u8 _25c[0x260 - 0x25c];
  mm::Vec3 unknown260;    // Inferred role: sun light direction, copied from DrLightMan::unknown110; original member name unknown.
  mm::Vec3 unknown270;    // Inferred role: view space direction, copied from DrLightMan::unknown140; original member name unknown.
  mm::Col3 unknown280[2]; // Inferred role: cloud plane colors; original member name unknown.
  u8 _298[0x2a0 - 0x298];
  mm::Mat44 unknown2a0[3];     // Inferred role: spherical harmonics matrices; original member name unknown.
  unknown001 unknown360;       // Inferred role: sh matrices of the lowest priority global IBL, written by DrShdLgtGlobalIBL::updateView; original member name unknown.
  mm::Mat44 m_shadowMatrix[3]; // Name from CloudCalcParams::getShadowMatrix; original member name unknown.
  f32 m_shadowOfs[3];          // Name from CloudCalcParams::getShadowOfs; original member name unknown.
  f32 unknown4ec;              // Role unknown; original member name unknown.
  mm::Mat44 unknown4f0;        // Inferred role: shadow matrix of the fourth shadow cache; original member name unknown.
  f32 unknown530;              // Inferred role: third area parameter; original member name unknown.
  f32 unknown534;              // Inferred role: aspect, copied from DrCalcViewWork::unknown4c0 by DrCalcViewWork::begin (1.0.0: 0x71008ad8c8); original member name unknown.
  // DrCalcViewWork::begin and CloudCalcParams::apply (0x71007b6d60) use the same three values in Mat44::unknown022.
  f32 unknown538;  // Inferred role: vertical field of view in radians; original member name unknown.
  f32 unknown53c;  // Inferred role: near clip distance; original member name unknown.
  f32 unknown540;  // Inferred role: far clip distance; original member name unknown.
  f32 unknown544;  // Inferred role: tone strength; original member name unknown.
  f32 unknown548;  // Inferred role: border bloom sub scaled by the tone strength; original member name unknown.
  bool unknown54c; // Inferred role: motion blur 2; original member name unknown.
  u8 _54d[0x550 - 0x54d];
  u32 unknown550;  // Inferred role: screen width; original member name unknown.
  u32 unknown554;  // Inferred role: screen height; original member name unknown.
  u32 unknown558;  // Inferred role: render width, copied by DrCalcViewWork::begin (1.0.0: 0x71008ad930); original member name unknown.
  u32 unknown55c;  // Inferred role: render height, copied by DrCalcViewWork::begin (1.0.0: 0x71008ad93c); original member name unknown.
  int unknown560;  // Inferred role: loop; original member name unknown.
  u32 unknown564;  // Inferred role: render spec mode; original member name unknown.
  bool unknown568; // Inferred role: copy of DrMan::unknown1d62; original member name unknown.
  u8 _569[0x570 - 0x569];
  bool *unknown570; // Inferred role: flag of the pixel manager resource; original member name unknown.
  u8 _578[0x580 - 0x578];
};

static_assert(offsetof(IDrDrawWorkInfo, m_shadowTex) == 0x90, "");
static_assert(offsetof(IDrDrawWorkInfo, unknownb0) == 0xb0, "");
static_assert(offsetof(IDrDrawWorkInfo, unknownc0) == 0xc0, "");
static_assert(offsetof(IDrDrawWorkInfo, unknownd0) == 0xd0, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown110) == 0x110, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown150) == 0x150, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown190) == 0x190, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown244) == 0x244, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown250) == 0x250, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown260) == 0x260, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown270) == 0x270, "");
static_assert(offsetof(IDrDrawWorkInfo, m_fogTbl) == 0x1d4, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown360) == 0x360, "");
static_assert(sizeof(IDrDrawWorkInfo::unknown001) == 0xc0, "");
static_assert(offsetof(IDrDrawWorkInfo, m_shadowMatrix) == 0x420, "");
static_assert(offsetof(IDrDrawWorkInfo, m_shadowOfs) == 0x4e0, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown4ec) == 0x4ec, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown538) == 0x538, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown53c) == 0x53c, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown540) == 0x540, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown534) == 0x534, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown550) == 0x550, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown554) == 0x554, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown558) == 0x558, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown55c) == 0x55c, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown560) == 0x560, "");
static_assert(offsetof(IDrDrawWorkInfo, unknown568) == 0x568, "");
static_assert(sizeof(IDrDrawWorkInfo) == 0x580, "");

} // namespace ml
