#pragma once
#include <stddef.h>

#include "dr/dr_mdo_node.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace ml {
class DrResMdoInstPartsObj;
class DrResEtcPamObj;
class DrResMdoMat;
struct MdoWrkMatRes;
struct MdsFixAnmInf;
struct MdsMatInfoHeader;
struct unknown016;

struct MdsFixAnmCate {
  u8 _00[0x02 - 0x00];
  u16 unknown02; // Inferred role: first anim info; original member name unknown.
  u16 unknown04; // Inferred role: anim info num; original member name unknown.
  u16 unknown06; // Inferred role: work offset; original member name unknown.
  u32 unknown08; // Inferred role: offset of the default values in the fixed anim arrays; original member name unknown.
};

static_assert(offsetof(MdsFixAnmCate, unknown02) == 0x02, "");
static_assert(offsetof(MdsFixAnmCate, unknown04) == 0x04, "");
static_assert(offsetof(MdsFixAnmCate, unknown06) == 0x06, "");
static_assert(sizeof(MdsFixAnmCate) == 0x0c, "");

struct MdsMdlNodeAnmInfo {
  u16 unknown00; // Inferred role: parameter index in s_pCallAnmNode; original member name unknown.
  u8 _02[0x04 - 0x02];
  s32 unknown04; // Inferred role: start frame; original member name unknown.
  s32 unknown08; // Inferred role: end frame; original member name unknown.
  u32 unknown0c; // Inferred role: key offset; original member name unknown.
  s32 unknown10; // Inferred role: key num; original member name unknown.
};

static_assert(offsetof(MdsMdlNodeAnmInfo, unknown04) == 0x04, "");
static_assert(offsetof(MdsMdlNodeAnmInfo, unknown0c) == 0x0c, "");
static_assert(offsetof(MdsMdlNodeAnmInfo, unknown10) == 0x10, "");

// Inferred role: node animation hermite key; original type name unknown.
struct unknown014 {
  f32 unknown00; // Inferred role: out slope; original member name unknown.
  f32 unknown04; // Inferred role: in slope; original member name unknown.
  f32 unknown08; // Inferred role: value; original member name unknown.
  u16 unknown0c; // Inferred role: frame; original member name unknown.
  u8 _0e;
  u8 unknown0f; // Inferred role: flags, bit 0 is a step key; original member name unknown.
};

static_assert(offsetof(unknown014, unknown0c) == 0x0c, "");
static_assert(offsetof(unknown014, unknown0f) == 0x0f, "");
static_assert(sizeof(unknown014) == 0x10, "");

// Inferred role: model node animation list header; original member names unknown.
struct MdsMdlNodeAnmList {
  u8 _00[0x04 - 0x00];
  s32 unknown04; // Inferred role: node num; original member name unknown.
  u32 unknown08; // Inferred role: offset of the nodes; original member name unknown.
  s32 unknown0c; // Inferred role: matrix index num; original member name unknown.
  u32 unknown10; // Inferred role: offset of the matrix indices; original member name unknown.
  u8 _14[0x2c - 0x14];
};

static_assert(sizeof(MdsMdlNodeAnmList) == 0x2c, "");
static_assert(offsetof(MdsMdlNodeAnmList, unknown04) == 0x04, "");
static_assert(offsetof(MdsMdlNodeAnmList, unknown08) == 0x08, "");
static_assert(offsetof(MdsMdlNodeAnmList, unknown0c) == 0x0c, "");
static_assert(offsetof(MdsMdlNodeAnmList, unknown10) == 0x10, "");

// Inferred role: model node animation node; original type name unknown.
struct unknown026 {
  mm::Vec3 unknown00;  // Inferred role: translation; original member name unknown.
  mm::Vec3 unknown10;  // Inferred role: rotation; original member name unknown.
  mm::Vec3 unknown20;  // Inferred role: scale; original member name unknown.
  mm::Vec3 unknown30;  // Inferred role: pivot; original member name unknown.
  mm::Mat44 unknown40; // Inferred role: matrix applied after the transform; original member name unknown.
  s16 unknown80;       // Inferred role: parent matrix index; original member name unknown.
  u16 unknown82;       // Inferred role: flags; original member name unknown.
  u32 unknown84;       // Inferred role: offset of the animation infos; original member name unknown.
  s32 unknown88;       // Inferred role: animation info num; original member name unknown.
  u8 _8c[0x90 - 0x8c];
};

static_assert(offsetof(unknown026, unknown10) == 0x10, "");
static_assert(offsetof(unknown026, unknown20) == 0x20, "");
static_assert(offsetof(unknown026, unknown30) == 0x30, "");
static_assert(offsetof(unknown026, unknown40) == 0x40, "");
static_assert(offsetof(unknown026, unknown80) == 0x80, "");
static_assert(offsetof(unknown026, unknown82) == 0x82, "");
static_assert(offsetof(unknown026, unknown84) == 0x84, "");
static_assert(offsetof(unknown026, unknown88) == 0x88, "");
static_assert(sizeof(unknown026) == 0x90, "");

class DrMdoAnim : public DrMdoNode {
public:
  DrMdoAnim(int viewNum);

  void setMatAnmFrme(f32 frame);
  void changeMemFixAnim(MdoWrkMatRes *matRes, const void *data);
  void setupFixAnim(const void *data);
  void updateAnim(f32 frame, const u32 *flags, DrResEtcPamObj *pamObj);
  void updateAnimFast(f32 frame, DrResEtcPamObj *pamObj);
  void updateAnimEnd(f32 frame, const u32 *flags, DrResEtcPamObj *pamObj);
  void calcPlaneMatrix(mm::Mat44 *matrix, const f32 *work);
  void calcAnim(const MdsFixAnmCate *cate, DrResMdoMat *mat, DrResEtcPamObj *pamObj, f32 *work, f32 frame);
  f32 getHermiteAttr(const MdsFixAnmInf *inf, f32 frame);
  void calcAnimFrameOnly(const MdsFixAnmCate *cate, f32 frame);
  void setMatAnimFrame(const MdsFixAnmCate *cate, f32 frame);
  f32 getNodeAnmHermiteAttr(const MdsMdlNodeAnmInfo *info, f32 frame);
  void calcNodeAnim(DrResMdoInstPartsObj *parts, mm::Mat44 *matrices, f32 *work, const MdsMdlNodeAnmList *list, bool isOld);
  static void animcall_UV_Scr_U(DrResMdoMat *mat, f32 *work, f32 value);
  static void animcall_UV_Scr_V(DrResMdoMat *mat, f32 *work, f32 value);
  static void animcall_UV_Trans_U(DrResMdoMat *mat, f32 *work, f32 value);
  static void animcall_UV_Trans_V(DrResMdoMat *mat, f32 *work, f32 value);
  static void animcall_UV_Rot(DrResMdoMat *mat, f32 *work, f32 value);
  static void animcall_WorkFloat1(DrResMdoMat *mat, f32 *work, f32 value);
  static void animcall_MatAlpha(DrResMdoMat *mat, f32 *work, f32 value);
  static void animcall_MatColorR(DrResMdoMat *mat, f32 *work, f32 value);
  static void animcall_MatColorG(DrResMdoMat *mat, f32 *work, f32 value);
  static void animcall_MatColorB(DrResMdoMat *mat, f32 *work, f32 value);
  static void anmNodeParm_TranX(mm::Vec3 *transform, f32 value);
  static void anmNodeParm_TranY(mm::Vec3 *transform, f32 value);
  static void anmNodeParm_TranZ(mm::Vec3 *transform, f32 value);
  static void anmNodeParm_RotX(mm::Vec3 *transform, f32 value);
  static void anmNodeParm_RotY(mm::Vec3 *transform, f32 value);
  static void anmNodeParm_RotZ(mm::Vec3 *transform, f32 value);
  static void anmNodeParm_SclX(mm::Vec3 *transform, f32 value);
  static void anmNodeParm_SclY(mm::Vec3 *transform, f32 value);
  static void anmNodeParm_SclZ(mm::Vec3 *transform, f32 value);

  static void (*s_pCallAnim[])(DrResMdoMat *mat, f32 *work, f32 value);
  static void (*s_pCallAnmNode[])(mm::Vec3 *transform, f32 value);

private:
  void unknown074(const unknown016 &range, const MdsFixAnmCate *cates, int matIndex, DrResEtcPamObj *pamObj, f32 *values, f32 frame);
  void unknown075(const unknown016 &range, const MdsFixAnmCate *cates, const MdsMatInfoHeader *matInfo, int matIndex, DrResEtcPamObj *pamObj, f32 *values, f32 frame);
  void unknown076(const unknown016 &range, const MdsFixAnmCate *cates, int matIndex, DrResEtcPamObj *pamObj, f32 *values, f32 frame);
  void unknown077(const unknown016 &range, const MdsFixAnmCate *cates, f32 frame);
};

static_assert(sizeof(DrMdoAnim) == 0x190, "");

} // namespace ml
