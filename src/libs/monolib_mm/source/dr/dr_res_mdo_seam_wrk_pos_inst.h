#pragma once
#include <stddef.h>

#include "ml/align.h"
#include "types.h"

namespace mm {
struct Vec3;
} // namespace mm

namespace mtl {
class ALLOC_HANDLE;
} // namespace mtl

namespace ml {
class DrResMdoInstAnmObj;
class DrResMdoPos;
class DrResMdoSeamMemObj;
class DrResMdoSeamParmRead;
class DrResMdoSeamTexture;
class DrResMdoSeamVertex;
struct MdsPosKeepData;
struct MdsPosRangeTreeData;

// Inferred role: node of the read tree of the position data; original type name unknown.
// Layout evidence: DrResMdoSeamWrkPosInst::chankReadTreeMdl (1.0.0: 0x710088ca50): the box center at +0x00 and the half extents at +0x10, the offsets of the child index list at +0x0c, of the
// vertex index list at +0x1c and of the texture index list at +0x20, the counts at +0x24, +0x26 and +0x28 and the flags at +0x2a (the texture count and the flags are read with one word load after the
// vertex loop).
struct MdsPosReadTreeData {
  f32 unknown00; // Inferred role: center x; original member name unknown.
  f32 unknown04; // Inferred role: center y; original member name unknown.
  f32 unknown08; // Inferred role: center z; original member name unknown.
  u32 unknown0c; // Inferred role: offset of the child index list; original member name unknown.
  f32 unknown10; // Inferred role: half extent x; original member name unknown.
  f32 unknown14; // Inferred role: half extent y; original member name unknown.
  f32 unknown18; // Inferred role: half extent z; original member name unknown.
  u32 unknown1c; // Inferred role: offset of the vertex index list; original member name unknown.
  u32 unknown20; // Inferred role: offset of the texture index list; original member name unknown.
  u16 unknown24; // Inferred role: child count; original member name unknown.
  u16 unknown26; // Inferred role: vertex index count; original member name unknown.
  u16 unknown28; // Inferred role: texture index count; original member name unknown.
  u16 unknown2a; // Inferred role: read flags; original member name unknown.
  u8 _2c[0x30 - 0x2c];
};

static_assert(offsetof(MdsPosReadTreeData, unknown0c) == 0x0c, "");
static_assert(offsetof(MdsPosReadTreeData, unknown10) == 0x10, "");
static_assert(offsetof(MdsPosReadTreeData, unknown1c) == 0x1c, "");
static_assert(offsetof(MdsPosReadTreeData, unknown20) == 0x20, "");
static_assert(offsetof(MdsPosReadTreeData, unknown24) == 0x24, "");
static_assert(offsetof(MdsPosReadTreeData, unknown26) == 0x26, "");
static_assert(offsetof(MdsPosReadTreeData, unknown2a) == 0x2a, "");
static_assert(sizeof(MdsPosReadTreeData) == 0x30, "");

// Inferred role: header of the base position data of an instance map; original type name unknown.
struct unknown404 {
  u8 _00[0x08];
  u32 unknown08; // Inferred role: offset of the lod range table; original member name unknown.
  u8 _0c[0x10 - 0x0c];
  u32 unknown10; // Inferred role: offset of the lod entries; original member name unknown.
  s32 unknown14; // Inferred role: position num; original member name unknown.
  u32 unknown18; // Inferred role: position keep data offset; original member name unknown.
  u8 _1c[0x20 - 0x1c];
  u32 unknown20; // Inferred role: lod tree index table offset; original member name unknown.
  u8 _24[0x28 - 0x24];
  s32 unknown28; // Inferred role: range tree offset; original member name unknown.
  s32 unknown2c; // Inferred role: root range tree num; original member name unknown.
  u8 _30[0x38 - 0x30];
  u32 unknown38; // Inferred role: offset of the model texture entries; original member name unknown.
  u32 unknown3c; // Inferred role: model count of the position data, sizes the read model bit table; original member name unknown.
  u8 _40[0x44 - 0x40];
  u32 unknown44; // Inferred role: first argument of the link setup of the inst anm objects; original member name unknown.
  u32 unknown48; // Inferred role: second argument of the link setup; original member name unknown.
  u32 unknown4c; // Inferred role: read table offsets offset; original member name unknown.
  u8 _50[0x54 - 0x50];
  u32 unknown54; // Inferred role: tree work offset; original member name unknown.
  u32 unknown58; // Inferred role: first inst anm object index; original member name unknown.
  u32 unknown5c; // Inferred role: inst anm object num; original member name unknown.
  u32 unknown60; // Inferred role: third argument of the link setup; original member name unknown.
  u32 unknown64; // Inferred role: fourth argument of the link setup; original member name unknown.
};

static_assert(offsetof(unknown404, unknown08) == 0x08, "");
static_assert(offsetof(unknown404, unknown10) == 0x10, "");
static_assert(offsetof(unknown404, unknown18) == 0x18, "");
static_assert(offsetof(unknown404, unknown20) == 0x20, "");
static_assert(offsetof(unknown404, unknown28) == 0x28, "");
static_assert(offsetof(unknown404, unknown2c) == 0x2c, "");
static_assert(offsetof(unknown404, unknown38) == 0x38, "");
static_assert(offsetof(unknown404, unknown3c) == 0x3c, "");
static_assert(offsetof(unknown404, unknown4c) == 0x4c, "");
static_assert(offsetof(unknown404, unknown54) == 0x54, "");

// Inferred role: header of the etc position data of an instance map; original type name unknown.
struct unknown405 {
  s32 unknown00; // Inferred role: position num; original member name unknown.
  u32 unknown04; // Inferred role: position keep data offset; original member name unknown.
  u8 _08[0x0c - 0x08];
  u32 unknown0c; // Inferred role: lod tree index table offset; original member name unknown.
  u8 _10[0x14 - 0x10];
  s32 unknown14; // Inferred role: range tree offset; original member name unknown.
  s32 unknown18; // Inferred role: root range tree num; original member name unknown.
  u8 _1c[0x24 - 0x1c];
  u32 unknown24; // Inferred role: first argument of the link setup of the inst anm objects; original member name unknown.
  u32 unknown28; // Inferred role: second argument of the link setup; original member name unknown.
  u32 unknown2c; // Inferred role: read table offsets offset; original member name unknown.
  u8 _30[0x34 - 0x30];
  u32 unknown34; // Inferred role: tree work offset; original member name unknown.
  u32 unknown38; // Inferred role: first inst anm object index; original member name unknown.
  u32 unknown3c; // Inferred role: inst anm object num; original member name unknown.
  u32 unknown40; // Inferred role: third argument of the link setup; original member name unknown.
  u32 unknown44; // Inferred role: fourth argument of the link setup; original member name unknown.
};

static_assert(offsetof(unknown405, unknown04) == 0x04, "");
static_assert(offsetof(unknown405, unknown0c) == 0x0c, "");
static_assert(offsetof(unknown405, unknown14) == 0x14, "");
static_assert(offsetof(unknown405, unknown18) == 0x18, "");
static_assert(offsetof(unknown405, unknown2c) == 0x2c, "");
static_assert(offsetof(unknown405, unknown34) == 0x34, "");

// Inferred role: entry of the position tree, the keys of one position index; original type name unknown.
struct unknown409 {
  u32 unknown00; // Inferred role: offset of the keys in the position data; original member name unknown.
  s32 unknown04; // Inferred role: key count; original member name unknown.
};

static_assert(sizeof(unknown409) == 0x08, "");

// Inferred role: key of a position tree entry, 8 bytes; original type name unknown.
struct unknown410 {
  u16 unknown00; // Inferred role: clip flag index; original member name unknown.
  u16 unknown02; // Inferred role: kind, 0 and 1 are the two results; original member name unknown.
  u16 unknown04; // Inferred role: rank; original member name unknown.
  u8 _06[0x08 - 0x06];
};

static_assert(sizeof(unknown410) == 0x08, "");

class DrResMdoSeamWrkPosInst {
public:
  // Inferred role: shared work of the position tree; original type name unknown.
  struct unknown001 {
    const u8 *unknown00;         // Inferred role: position data; original member name unknown.
    const unknown409 *unknown08; // Inferred role: tree; original member name unknown.
    s32 unknown10;               // Inferred role: tree num; original member name unknown.
    s32 unknown14;               // Inferred role: bit table size; original member name unknown.
    u32 *unknown18;              // Inferred role: bit table; original member name unknown.
    // Inferred role: binds the position tree and its bit table, returns the bit table size; original name unknown.
    s32 unknown982(const u8 *data, u32 treeOffset, u8 *bits) {
      unknown00 = data;
      const unknown409 *tree = reinterpret_cast<const unknown409 *>(data + treeOffset);
      s32 num = tree->unknown04;
      unknown10 = num;
      unknown08 = reinterpret_cast<const unknown409 *>(data + tree->unknown00);
      s32 bitSize = unknown990<32>((num / 32) * 4 + 4);
      unknown18 = reinterpret_cast<u32 *>(bits);
      unknown14 = bitSize;
      return bitSize;
    }
  };

  // Inferred role: offsets of the position read tables; original type name unknown.
  struct unknown003 {
    u32 unknown00; // Inferred role: vertex index table offset; original member name unknown.
    u8 _04[0x08 - 0x04];
    u32 unknown08; // Inferred role: texture index table offset; original member name unknown.
    u8 _0c[0x10 - 0x0c];
    u32 unknown10; // Inferred role: read tree offset; original member name unknown.
    u8 _14[0x18 - 0x14];
    s32 unknown18; // Inferred role: read tree num; original member name unknown.
  };

  DrResMdoSeamWrkPosInst();
  ~DrResMdoSeamWrkPosInst();
  void releaseBaseInstPos();
  void setupBaseInstPos(const u8 *data, mtl::ALLOC_HANDLE handle, const DrResMdoInstAnmObj *anm);
  void changeMemBaseInstPos(const u8 *data);
  static void seachCalcTbl(u16 *vertexTbl, u16 *textureTbl, DrResMdoSeamVertex *seamVertex, DrResMdoSeamTexture *seamTexture, DrResMdoSeamParmRead *parmRead);
  void seachReadTreeMdl(u32 flags);
  void delCall();
  void changeMemEtcInstPos();
  void update();
  u32 getDataSize() const;
  u32 clipCheck(u32 index);
  u32 *getShwBitTbl(u32 index);
  void setupEtcInstPos(int index, DrResMdoSeamMemObj *memObj, mtl::ALLOC_HANDLE handle, const DrResMdoInstAnmObj *anm);
  void clearShwBitTbl(u32 index);
  void clearAllShwBitTbl();
  void chankReadTreeMdl(const MdsPosReadTreeData *tree, const mm::Vec3 &position);
  void chankReadTreeTextureOnly(const MdsPosReadTreeData *tree, const mm::Vec3 &position);
  void chankReadTreeMdlOnly(const MdsPosReadTreeData *tree, const mm::Vec3 &position);
  void chankReadTreeMdlRangeOnly(const MdsPosReadTreeData *tree, const mm::Vec3 &position, f32 range);
  void chankReadTreeTextureRangeOnly(const MdsPosReadTreeData *tree, const mm::Vec3 &position, f32 range);

  void unknown983(const u8 *data, u32 readOffset);
  static void unknown984(u32 &size, const u8 *data, u32 treeOffset);
  void unknown986(u32 &size);
  void unknown987(u32 offset);

  static u16 *s_pVertexTbl;
  static u16 *s_pTextureTbl;
  static DrResMdoSeamVertex *s_pSeamVertex;
  static DrResMdoSeamTexture *s_pSeamTexture;
  static DrResMdoSeamParmRead *s_pParmRead;

  const u8 *unknown00;                              // Inferred role: position data; original member name unknown.
  const MdsPosKeepData *m_mdsPosKeepData;           // Inferred role: position keep data; original member name unknown.
  const u32 *unknown10;                             // Inferred role: range tree indices of the lod trees; original member name unknown.
  const MdsPosRangeTreeData *m_mdsPosRangeTreeData; // Inferred role: range trees; original member name unknown.
  const unknown003 *unknown20;                      // Inferred role: read table offsets; original member name unknown.
  const MdsPosReadTreeData *m_mdsPosReadTreeData;   // Inferred role: read trees; original member name unknown.
  const u16 *unknown30;                             // Inferred role: vertex index table; original member name unknown.
  const u16 *unknown38;                             // Inferred role: texture index table; original member name unknown.
  unknown001 *unknown40;
  DrResMdoPos *m_drResMdoPos;               // Inferred role: positions; original member name unknown.
  DrResMdoSeamMemObj *m_drResMdoSeamMemObj; // Inferred role: memory object; original member name unknown.
  u32 **unknown58;                          // Inferred role: shadow bit tables; original member name unknown.
  u32 unknown60;                            // Inferred role: shadow bit table size; original member name unknown.
  u32 unknown64;                            // Inferred role: first inst anm object index; original member name unknown.
  s32 unknown68;                            // Inferred role: inst anm object num; original member name unknown.
  s32 unknown6c;                            // Inferred role: position num; original member name unknown.
  s32 unknown70;                            // Inferred role: index of the etc position data; original member name unknown.
  u32 unknown74;                            // Inferred role: state flags; original member name unknown.
  void *unknown78;                          // Inferred role: allocated work; original member name unknown.
};

static_assert(offsetof(DrResMdoSeamWrkPosInst, unknown40) == 0x40, "");
static_assert(offsetof(DrResMdoSeamWrkPosInst, m_drResMdoPos) == 0x48, "");
static_assert(offsetof(DrResMdoSeamWrkPosInst, m_drResMdoSeamMemObj) == 0x50, "");
static_assert(offsetof(DrResMdoSeamWrkPosInst, unknown58) == 0x58, "");
static_assert(offsetof(DrResMdoSeamWrkPosInst, unknown60) == 0x60, "");
static_assert(offsetof(DrResMdoSeamWrkPosInst, unknown64) == 0x64, "");
static_assert(offsetof(DrResMdoSeamWrkPosInst, unknown68) == 0x68, "");
static_assert(offsetof(DrResMdoSeamWrkPosInst, unknown6c) == 0x6c, "");
static_assert(offsetof(DrResMdoSeamWrkPosInst, unknown74) == 0x74, "");
static_assert(offsetof(DrResMdoSeamWrkPosInst, unknown78) == 0x78, "");
static_assert(sizeof(DrResMdoSeamWrkPosInst) == 0x80, "");

} // namespace ml
