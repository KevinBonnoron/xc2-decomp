#pragma once
#include <stddef.h>

#include "dr/dr_res_mdo_seam_res.h"
#include "mm_math/mm_vec3_na.h"
#include "types.h"

namespace grlib {
class CGLibTriUniformArray;
} // namespace grlib

namespace mm {
struct Vec3;
} // namespace mm

namespace mtl {
class ALLOC_HANDLE;
} // namespace mtl

namespace ml {
class DrCalcClipMan;
struct DrResBitTbl;
class DrCalcViewWork;
class DrResMdoAlpTbl;
struct unknown504;
struct MdoWrkMatRes;
struct MdsMdlInfoHeader;

// Inferred layout of the low map resource header (game symbol MdsSeamLowMapHead, members unknown); offsets are relative to the header.
struct MdsSeamLowMapHead {
  u8 _00[0x08];
  u32 unknown08; // Inferred role: model data offset; original member name unknown.
  u32 unknown0c; // Inferred role: material data offset; original member name unknown.
  u32 unknown10; // Inferred role: fixed animation data offset, 0 when there is none; original member name unknown.
  u8 _14[0x18 - 0x14];
  u32 unknown18; // Inferred role: vertex data offset; original member name unknown.
  u32 unknown1c; // Inferred role: texture data offset; original member name unknown.
  u32 unknown20; // Inferred role: shader data offset; original member name unknown.
  u32 unknown24; // Inferred role: offset of the alpha table index of each model entry; original member name unknown.
  u8 _28[0x2c - 0x28];
  u32 unknown2c; // Inferred role: alpha table entry count, 0 for the model count of the material work; original member name unknown.
};

static_assert(offsetof(MdsSeamLowMapHead, unknown08) == 0x08, "");
static_assert(offsetof(MdsSeamLowMapHead, unknown10) == 0x10, "");
static_assert(offsetof(MdsSeamLowMapHead, unknown20) == 0x20, "");
static_assert(offsetof(MdsSeamLowMapHead, unknown24) == 0x24, "");

// Inferred layout of the low map data (game symbol MdsSeamLowData, members unknown); also the entry of the low map table of the seam
// resource (stride 0x48, read by DrMdoCtlSeamRead::callLowMdlStream at 0x71008261bc and DrMdoCtlSeamLowMap::readLowMapCheck).
struct MdsSeamLowData {
  f32 unknown00[3];     // Inferred role: maximum position of the area; original member name unknown.
  f32 unknown0c[3];     // Inferred role: minimum position of the area; original member name unknown.
  mm::Vec3NA unknown18; // Inferred role: center of the map sphere; original member name unknown.
  f32 unknown24;        // Inferred role: radius of the map sphere; original member name unknown.
  u32 unknown28;        // Inferred role: data offset in the seam file; original member name unknown.
  u32 unknown2c;        // Inferred role: memory size; original member name unknown.
  u16 unknown30;        // Inferred role: global index that hides the map, zero for none; original member name unknown.
  u16 unknown32;        // Inferred role: base map index of the base map that the low map is drawn with (updateLowMapRenderList 0x7100824fa8); original member name unknown.
  u8 _34[0x48 - 0x34];
};

static_assert(offsetof(MdsSeamLowData, unknown0c) == 0x0c, "");
static_assert(offsetof(MdsSeamLowData, unknown18) == 0x18, "");
static_assert(offsetof(MdsSeamLowData, unknown24) == 0x24, "");
static_assert(offsetof(MdsSeamLowData, unknown28) == 0x28, "");
static_assert(offsetof(MdsSeamLowData, unknown2c) == 0x2c, "");
static_assert(offsetof(MdsSeamLowData, unknown30) == 0x30, "");
static_assert(sizeof(MdsSeamLowData) == 0x48, "");

class DrResMdoSeamWrkLow : public unknown133<DrResMdoSeamWrkLow> {
public:
  DrResMdoSeamWrkLow();
  virtual ~DrResMdoSeamWrkLow();
  void release();
  void changeMemCall();
  void setupWork(MdoWrkMatRes *matRes, grlib::CGLibTriUniformArray *uniforms, mtl::ALLOC_HANDLE handle, const MdsSeamLowMapHead *head, const MdsSeamLowData *data, u32 max);
  bool update(DrCalcViewWork *view, const mm::Vec3 &position, const u32 *hideBits, bool isOpen);
  bool updateRenderList(DrCalcViewWork *view, DrCalcClipMan *clip, const DrResBitTbl &bits, const u32 *baseBits, const DrResMdoAlpTbl *alpha);
  void callRenderListLowMap(const MdsMdlInfoHeader *info, u32 offset, int index, bool isFade);
  void stockRenderListLowMap(int base, u32 kind, u32 offset, int index, bool isAlpha);

  static f32 SEAM_LOWEMAP_READ_CHECK;

  const MdsSeamLowMapHead *m_mdsSeamLowMapHead; // Inferred role: low map header; original member name unknown.
  const MdsSeamLowData *unknown20;              // Inferred role: low map data entry; original member name unknown.
  MdoWrkMatRes *m_mdoWrkMatRes;                 // Inferred role: material work; original member name unknown.
  DrResMdoSeamMemObj *m_drResMdoSeamMemObj;     // Inferred role: memory object; original member name unknown.
  unknown504 *unknown38;                        // Inferred role: render entries; original member name unknown.
  DrResMdoAlpTbl *m_drResMdoAlpTbl;             // Inferred role: alpha table; original member name unknown.
  unknown504 **unknown48;                       // Inferred role: first render entries per material and render type; original member name unknown.
  unknown504 **unknown50;                       // Inferred role: last render entries per material and render type; original member name unknown.
  unknown504 **unknown58;                       // Inferred role: first alpha render entries per material and kind; original member name unknown.
  unknown504 **unknown60;                       // Inferred role: last alpha render entries per material and kind; original member name unknown.
  s32 *unknown68;                               // Inferred role: render entry num per render type; original member name unknown.
  s32 *unknown70;                               // Inferred role: counts per render type, allocated by setupWork; original member name unknown.
  s32 *unknown78;                               // Inferred role: alpha render entry num per kind; original member name unknown.
  s32 *unknown80;                               // Inferred role: counts per kind, allocated by setupWork; original member name unknown.
  void *unknown88;                              // Inferred role: allocated buffer; original member name unknown.
  u32 *unknown90; // Inferred role: material update bit table passed to the material callbacks, animation and uniform block updates by updateLowMapRenderList (0x7100824f44); original member name
                  // unknown.
  s32 unknown98;  // Inferred role: size of the cleared tail of the buffer; original member name unknown.
  u32 unknown9c;  // Inferred role: state flags; original member name unknown.
  u32 unknowna0;  // Inferred role: low map index; original member name unknown.
  s32 unknowna4;  // Inferred role: number of render entries; original member name unknown.
  u32 unknowna8;  // Inferred role: unknown, cleared by the constructor; original member name unknown.
  u32 unknownac;  // Inferred role: passes of the render entries; original member name unknown.
  s32 unknownb0;  // Inferred role: memory size; original member name unknown.
  // update reads +0xb4 with ldrsh (0x710088a264) and sign-extends the fade at +0xb6 before clamping it (0x710088a2f0).
  s16 unknownb4; // Inferred role: hidden frame count; original member name unknown.
  s16 unknownb6; // Inferred role: fade alpha, 0 to 255; original member name unknown.
};

static_assert(offsetof(DrResMdoSeamWrkLow, m_mdsSeamLowMapHead) == 0x18, "");
static_assert(offsetof(DrResMdoSeamWrkLow, m_mdoWrkMatRes) == 0x28, "");
static_assert(offsetof(DrResMdoSeamWrkLow, unknown20) == 0x20, "");
static_assert(offsetof(DrResMdoSeamWrkLow, unknown90) == 0x90, "");
static_assert(offsetof(DrResMdoSeamWrkLow, m_drResMdoSeamMemObj) == 0x30, "");
static_assert(offsetof(DrResMdoSeamWrkLow, unknown38) == 0x38, "");
static_assert(offsetof(DrResMdoSeamWrkLow, m_drResMdoAlpTbl) == 0x40, "");
static_assert(offsetof(DrResMdoSeamWrkLow, unknown58) == 0x58, "");
static_assert(offsetof(DrResMdoSeamWrkLow, unknown78) == 0x78, "");
static_assert(offsetof(DrResMdoSeamWrkLow, unknown88) == 0x88, "");
static_assert(offsetof(DrResMdoSeamWrkLow, unknown9c) == 0x9c, "");
static_assert(offsetof(DrResMdoSeamWrkLow, unknowna0) == 0xa0, "");
static_assert(offsetof(DrResMdoSeamWrkLow, unknownb0) == 0xb0, "");
static_assert(sizeof(DrResMdoSeamWrkLow) == 0xb8, "");

} // namespace ml
