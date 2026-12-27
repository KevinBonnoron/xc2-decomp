#pragma once
#include <stddef.h>

#include "dr/dr_man.h"
#include "grlib/cglib_texture_buffer.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace ml {

class DrPixlMemMan : public mm::mtl::PtrSingleton<DrPixlMemMan> {
public:
  static u32 s_nResidentArea;
  // Inferred role: memory sizes of one resource category; original type name unknown.
  struct unknown001 {
    u32 unknown000[19][2]; // Inferred role: memory area of each pixl object target, [i][0] and [i][1] (DrPixlMan::calcColorBuffer 0x710083cce4); original member name unknown.
    u32 unknown098[4];     // Inferred role: memory areas of the TMAA targets, [target * 2 + bloom texture] (DrPixlPostObjTMAA::resetColorBuff 0x71008c0298); original member name unknown.
    u32 unknown0a8;        // Inferred role: separate color target memory area; original member name unknown.
    u32 unknown0ac;        // Inferred role: memory area of the target res 0x158; original member name unknown.
    u32 unknown0b0;        // Inferred role: memory area of the target res 0x160; original member name unknown.
    u32 unknown0b4;        // Inferred role: responsive AA mask memory area; original member name unknown.
    u8 _0b8[0x0bc - 0x0b8];
    u32 unknown0bc;    // Inferred role: back face depth memory area; original member name unknown.
    u32 unknown0c0[2]; // Inferred role: depth target memory areas; original member name unknown.
    u32 unknown0c8;    // Inferred role: separate trans depth memory area; original member name unknown.
    u32 unknown0cc;    // Inferred role: light depth memory area; original member name unknown.
    u32 unknown0d0;    // Inferred role: quarter size depth memory area; original member name unknown.
    u32 unknown0d4;    // Inferred role: global IBL fade list memory area; original member name unknown.
    u32 unknown0d8;    // Inferred role: global IBL index mask memory area; original member name unknown.
    u32 unknown0dc;    // Inferred role: global IBL prefiltered cube map array memory area; original member name unknown.
    u8 _0e0[0x0e8 - 0x0e0];
    u32 unknown0e8[3]; // Inferred role: memory areas of the temporal shadow buffers; original member name unknown.
    u32 unknown0f4[2]; // Inferred role: memory areas of the down depth targets (DrPixlPostMan::setupDepthBuff 0x710084da70); original member name unknown.
    u8 _0fc[0x100 - 0x0fc];
    u32 unknown100;       // Inferred role: memory area of the refraction map target; original member name unknown.
    u32 unknown104;       // Inferred role: memory area of the half size refraction map target (DrPixlPostMan::renderRefractionMap 0x7100842dc0); original member name unknown.
    u32 unknown108;       // Inferred role: memory area of the quarter normal target; original member name unknown.
    u32 unknown10c;       // Inferred role: memory area of the tssao depth target; original member name unknown.
    u32 unknown110[3];    // Inferred role: memory areas of the bloom target and of the two light down targets; original member name unknown.
    u32 unknown11c;       // Inferred role: bloom target memory area; original member name unknown.
    u32 unknown120[5][2]; // Inferred role: memory areas of the bloom mip targets; original member name unknown.
    u32 unknown148;       // Inferred role: bloom target memory area; original member name unknown.
    u32 unknown14c;       // Inferred role: bloom target memory area; original member name unknown.
    u32 unknown150[3];    // Inferred role: memory areas of the two volume scale down targets and of the volume target (DrPixlPostObjVolume::calcColorBuff 0x710085ab04); original member name unknown.
    u32 unknown15c[6];    // Inferred role: memory areas of the depth of field targets (DrPixlPostObjDepthofField::resetColorBuff 0x710084e20c); original member name unknown.
    u32 unknown174;       // Inferred role: velocity buffer memory offset; original member name unknown.
    u32 unknown178;       // Inferred role: velocity blur buffer memory offset; original member name unknown.
    u32 unknown17c;       // Inferred role: blur output buffer memory offset; original member name unknown.
    u32 unknown180;       // Inferred role: max velocity per tile buffer memory offset; original member name unknown.
    u32 unknown184;       // Inferred role: max velocity per tile blur buffer memory offset; original member name unknown.
    u32 unknown188;       // Inferred role: blur mask buffer memory offset; original member name unknown.
    u32 unknown18c[4]; // Inferred role: memory areas of the SSR targets, the two reflection textures, then the quarter size ones (DrPixlPostObjSSR::resetColorBuff 0x71008be358); original member name
                       // unknown.
    u32 unknown19c[6]; // Inferred role: scale down target sizes of the tone map; original member name unknown.
    u32 unknown1b4[4]; // Inferred role: ssao work memory areas (targets 0 and 1, then the previous frame ones 2 and 3); original member name unknown.
    u32 unknown1c4;    // Inferred role: ssao render target memory area; original member name unknown.
    u32 unknown1c8;    // Inferred role: ssao render target memory area; original member name unknown.
    u32 unknown1cc;    // Inferred role: ssao render target memory area; original member name unknown.
    u32 unknown1d0;    // Inferred role: ssao half size render target memory area; original member name unknown.
    u32 unknown1d4[2]; // Inferred role: memory areas of the two raytrace shadow history targets; original member name unknown.
    u32 unknown1dc;    // Inferred role: memory area of the raytrace shadow target; original member name unknown.
    u32 unknown1e0;    // Inferred role: memory area of the first blur target of the raytrace shadow; original member name unknown.
    u32 unknown1e4;    // Inferred role: memory area of the second blur target of the raytrace shadow; original member name unknown.
    u32 unknown1e8;    // Inferred role: shadow cache objects memory offset; original member name unknown.
    u32 unknown1ec;    // Inferred role: shadow direction depth target memory offset; original member name unknown.
    u32 unknown1f0;    // Inferred role: memory size of one shadow cache object; original member name unknown.
    u32 unknown1f4;    // Inferred role: last shadow cache objects memory offset; original member name unknown.
    u32 unknown1f8;    // Inferred role: last shadow direction depth target memory offset; original member name unknown.
    u32 unknown1fc;    // Inferred role: memory size of one last shadow cache object; original member name unknown.
    u8 _200[0x210 - 0x200];
  };

  DrPixlMemMan();
  virtual ~DrPixlMemMan();
  void setupMemBuff();
  static u32 getDepthSize(u32 &offset, u32 width, u32 height, GrlDepthFormat format);
  static u32 getImgSize(u32 &offset, u32 width, u32 height, GrlSurfaceFormat format, bool hasMipMap);
  static u32 getCubeMapArrayImgSize(u32 &offset, u32 width, u32 height, u32 slice, GrlSurfaceFormat format, bool hasMipMap);

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: the memory area `index` of the ssao work targets of the current view. Its only user is DrPixlPostObjTSSAO::resetColorBuff (0x71008c188c, four calls). Form tried without the helper,
  // the same expression written in the caller (`(DrPixlMemMan::get()->unknown010 + DrMan::getIns()->unknown1c98)->unknown1b4[static_cast<u32>(DrMan::s_nDblIdx) + 2]`): 208 instructions, the
  // game's 208, but `index + 2` is evaluated before DrPixlMemMan::get() is loaded (first difference at 0x71008c1954). The game loads the instance, then adds 2, then calls DrMan::getIns(), which
  // only a member taking the index gives (object, then argument, then the inlined body): matched.
  u32 getSsaoWorkArea(u32 index) { return (unknown010 + DrMan::getIns()->unknown1c98)->unknown1b4[index]; }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: the memory area `index` of the TMAA targets of the current view. Its only user is DrPixlPostObjTMAA::resetColorBuff (0x71008c0298, four calls). Form tried without the helper: the
  // expression written in the caller (119 instructions, 17 differing lines), which shifts `index << 1` before it loads the instance where the game shifts after it (`lsl w26` at 0x71008c03e4).
  u32 getTmaaArea(u32 index) { return (unknown010 + DrMan::getIns()->unknown1c98)->unknown098[index]; }

  // Inferred role: the memory area `index` of the temporal shadow buffers of the current view; original name unknown. Only the order of the index and the instance loads in
  // DrPixlDeferred::resetColorBuff (0x7100839280, `add w26, w8, #1` ahead of DrMan::getIns()) shows it. The expression written in the caller: 143 instructions, 4 rows.
  u32 unknown900(u32 index) { return (unknown010 + DrMan::getIns()->unknown1c98)->unknown0e8[index]; }

  u8 _008[0x010 - 0x008];
  unknown001 unknown010[2]; // Inferred role: memory sizes per resource category; original member name unknown.
  u32 unknown430;           // Inferred role: memory area of the main render target; original member name unknown. `ldr w3, [x8, #0x430]` in DrPixlMan::resetColorBuff 0x710083ccc8.
  u32 m_mem1AlphaFree;      // Inferred role: mem1 alpha free; named after the game accessor ml::DrMan::getMem1AlphaFree.
  u8 _438[0x440 - 0x438];
};

static_assert(sizeof(DrPixlMemMan::unknown001) == 0x210, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown098) == 0x098, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown0a8) == 0x0a8, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown0bc) == 0x0bc, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown0f4) == 0x0f4, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown100) == 0x100, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown108) == 0x108, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown10c) == 0x10c, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown110) == 0x110, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown11c) == 0x11c, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown148) == 0x148, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown15c) == 0x15c, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown174) == 0x174, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown18c) == 0x18c, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown1b4) == 0x1b4, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown1c4) == 0x1c4, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown1d0) == 0x1d0, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown104) == 0x104, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown0c0) == 0x0c0, "");
static_assert(offsetof(DrPixlMemMan::unknown001, unknown0d8) == 0x0d8, "");
static_assert(offsetof(DrPixlMemMan, unknown010) == 0x010, "");
static_assert(offsetof(DrPixlMemMan, m_mem1AlphaFree) == 0x434, "");
static_assert(sizeof(DrPixlMemMan) == 0x440, "");

} // namespace ml
