#include "dr/dr_mdo_ctl_pos.h"
#include "dr/dr_res_bit_tbl.h"
#include "mtl/mem_release.h"

#include <new>
#include <string.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_calc_clip_man.h"
#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_cp_plane_obj.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_base.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdo_anim.h"
#include "dr/dr_mdo_ctl.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_mdo_texture_man.h"
#include "dr/dr_mdo_vertex_man.h"
#include "dr/dr_mdo_zsort.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_occ_query.h"
#include "dr/dr_pixl_shadow_cache_man.h"
#include "dr/dr_pixl_shadow_cache_obj.h"
#include "dr/dr_pixl_shadow_obj.h"
#include "dr/dr_res_etc_uniform_obj.h"
#include "dr/dr_res_mdo_inst_anm_obj.h"
#include "dr/dr_res_mdo_inst_mdl_info.h"
#include "dr/dr_res_mdo_mat.h"
#include "dr/dr_res_mdo_pnt_alpha.h"
#include "dr/dr_res_mdo_pos.h"
#include "dr/dr_res_mdo_pos_add_list.h"
#include "dr/dr_res_mdo_sort.h"
#include "dr/dr_res_mdo_tex_list.h"
#include "dr/dr_res_mdo_vertex.h"
#include "dr/dr_res_occ_uniform_obj.h"
#include "dr/dr_res_wrk_clip_list.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_vtx_instans.h"
#include "grlib/shd_util.h"
#include "ml/align.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

DrMdoCtlPos::DrMdoCtlPos(const void *data, const char *path, DrMan *drMan, int viewNum)
    : DrMdlObj(viewNum), m_mdsPosKeepData(nullptr), unknown1d8(0), unknown1e0(nullptr), m_drResMdoInstAnmObj(), m_drResWrkClipList(nullptr), unknown220(nullptr), unknown230(nullptr), unknown238(0),
      unknown24c(0), m_drResMdoPosAddList(nullptr), m_drResMdoInstMdlInfo(nullptr), m_drResMdoSortPos(nullptr), unknown2c0(nullptr), unknown2d8(0), m_drCalcCpPlaneObj(nullptr), unknown368(0),
      unknown370(0), unknown378(0) {
  unknown1c = unknown037_1;
  m_drMan = drMan;
  unknown50 = data;
  const u8 *bytes = static_cast<const u8 *>(data);
  const unknown021 *header = static_cast<const unknown021 *>(data);
  // Two calls, one per branch, as DrMdoCtlSeamBaseMap::initBaseMapParts: the game's branches set x4 and the same call follows (clang merges the identical calls, 0x7100810344 to 0x7100810364);
  // a conditional argument gives a csel and 80 instructions against the game's 83.
  if (header->unknown1c == 0) {
    initMaterial(bytes + header->unknown0c, bytes + header->unknown14, bytes + header->unknown08, nullptr, true);
  } else {
    initMaterial(bytes + header->unknown0c, bytes + header->unknown14, bytes + header->unknown08, bytes + header->unknown1c, true);
  }
  setupPos(bytes + header->unknown20, path);
  if (header->unknown10 != 0) {
    setupFixAnim(bytes + header->unknown10);
  }
}

DrMdoCtlPos::~DrMdoCtlPos() { releasePos(); }

void DrMdoCtlPos::releasePos() {
  m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->delShadowCacheUpdate();
  for (int i = 0; i < unknown1d8; i++) {
    unknown1e0[i].~DrResMdoPos();
  }
  unknown1d8 = 0;
  m_drResMdoInstAnmObj.release();
  if (m_drResMdoPosAddList != nullptr) {
    m_drResMdoPosAddList->release();
    m_drResMdoPosAddList = nullptr;
  }
  if (m_drResMdoInstMdlInfo != nullptr) {
    DrResMdoInstMdlInfo::release(m_drResMdoInstMdlInfo);
  }
  m_drResMdoSortPos->~DrResMdoSortPos();
  for (int i = 0; i < unknown238; i++) {
    MTL_SAFE_FREE(unknown228[i]);
  }
  MTL_SAFE_FREE(unknown230);
  MTL_SAFE_FREE(unknown220);
  releaseMat();
}

// Measured forms (1.0.0: 0x71008103dc, 391 instructions). The work block is sized in a first pass (int `size`, the pads `(32 - x % 32) % 32` of the game's signed remainder) and carved in a
// second pass (int `offset`) in the same order. Every product of a count with a size is unsigned (`unknown1d8 * 0x28u`, `unknown30->unknown170 * 8u`, as beginRenderListPos does with 0x42u):
// the game keeps the offset a 32 bit chain (`add w8, w8, w13, lsl #3`, one sxtw per pointer, 0x710081086c ...), while with signed products clang widens it to 64 bit (397
// instructions) and merges `n * 0x30 + n * 2` into `n * 50` (390). The sort object size 0x20 is added before the count of blocks is stored (0x71008104d4: add w8, w8, #0x20 before the
// compare with 500); written after the `if` it is reassociated to the end of the sum. The pad of the last size is computed before the count of the flags size is loaded (0x71008105fc, 0x7100810614).
void DrMdoCtlPos::setupPos(const u8 *data, const char *path) {
  MTL_SAFE_FREE(unknown220);
  const unknown017 *header = reinterpret_cast<const unknown017 *>(data);
  unknown1a8 = header;
  unknown1d8 = header->unknown14;
  m_mdsPosKeepData = reinterpret_cast<const MdsPosKeepData *>(data + header->unknown18);
  m_mdsPosRangeTreeData = reinterpret_cast<const MdsPosRangeTreeData *>(data + header->unknown28);
  unknown1b0 = reinterpret_cast<const unknown018 *>(data + header->unknown08);
  unknown1b8 = reinterpret_cast<const unknown019 *>(data + header->unknown10);
  unknown1c0 = reinterpret_cast<const u32 *>(data + header->unknown20);
  int size = unknown1d8 * 0x28;
  if (header->unknown40 != 0) {
    size = unknown990<16>(size);
    size += DrResMdoInstAnmObj::getWorkSize(data + header->unknown40);
  }
  size += 0x20;
  unknown238 = static_cast<u32>(unknown30->unknown30) / 500;
  if (static_cast<u32>(unknown30->unknown30) % 500 != 0) {
    unknown238++;
  }
  size += unknown238 * 8;
  size += DrResMdoPntAlphaMan::getWrkSize(0xf);
  if (header->unknown54 == 0) {
    m_drResWrkClipList = nullptr;
  } else {
    size += 0x20;
    size = unknown990<32>(size);
    size += DrResWrkClipList::calcWorkSize(data, header->unknown54);
  }
  if (header->unknown68 != 0) {
    size += DrResMdoInstMdlInfo::calcWorkSize(data + header->unknown68);
  }
  size += DrResMdoPosAddList::createBuffSize();
  size += 0x10;
  size = unknown990<32>(size);
  size += unknown30->unknown170 * 0x30u;
  size += unknown30->unknown170 * 2u;
  size = unknown990<32>(size);
  size += unknown30->unknown170 * (sizeof(unknown020) + sizeof(unknown020 *));
  size = unknown990<32>(size);
  int flagsSize = unknown30->unknown30 / 16 * 4 + 4;
  flagsSize = unknown990<32>(flagsSize);
  int total = size + flagsSize;
  unknown220 = static_cast<u8 *>(mtl::MemManager::allocate(m_drMan->unknown14, total, 0x20, false, "no name", 0));
  unknown1e0 = reinterpret_cast<DrResMdoPos *>(unknown220);
  int offset = unknown1d8 * 0x28u;
  if (header->unknown40 != 0) {
    offset = unknown990<16>(offset);
    offset += m_drResMdoInstAnmObj.setup(unknown220 + offset, reinterpret_cast<const u8 *>(unknown1a8) + header->unknown40);
  }
  m_drResMdoSortPos = reinterpret_cast<DrResMdoSortPos *>(unknown220 + offset);
  offset += 0x20;
  unknown228 = reinterpret_cast<void **>(unknown220 + offset);
  offset += unknown238 * 8;
  for (int i = 0; i < unknown238; i++) {
    unknown228[i] = nullptr;
  }
  offset += DrResMdoPntAlphaMan::setWrk(m_drResMdoPntAlphaMan, 0xf, unknown220 + offset);
  if (header->unknown54 != 0) {
    m_drResWrkClipList = reinterpret_cast<DrResWrkClipList *>(unknown220 + offset);
    offset += 0x20;
    offset = unknown990<32>(offset);
    offset += m_drResWrkClipList->setupWork(unknown220 + offset, data, header->unknown54);
  }
  if (header->unknown68 != 0) {
    offset += DrResMdoInstMdlInfo::create(unknown220 + offset, m_drResMdoInstMdlInfo, data + header->unknown68, path);
  }
  m_drResMdoPosAddList = reinterpret_cast<DrResMdoPosAddList *>(unknown220 + offset);
  offset += 0x10;
  offset += m_drResMdoPosAddList->setupBuff(unknown220 + offset);
  offset = unknown990<32>(offset);
  for (int i = 0; i < 3; i++) {
    unknown270[i] = reinterpret_cast<DrResMdoPos **>(unknown220 + offset);
    offset += unknown30->unknown170 * 8u;
    unknown288[i] = reinterpret_cast<DrResMdoPos **>(unknown220 + offset);
    offset += unknown30->unknown170 * 8u;
  }
  unknown2a0 = reinterpret_cast<u16 *>(unknown220 + offset);
  offset += unknown30->unknown170 * 2u;
  offset = unknown990<32>(offset);
  unknown2b0 = reinterpret_cast<unknown020 *>(unknown220 + offset);
  offset += unknown30->unknown170 * 0x20u;
  unknown2b8 = reinterpret_cast<unknown020 **>(unknown220 + offset);
  offset += unknown30->unknown170 * 8u;
  offset = unknown990<32>(offset);
  unknown240 = reinterpret_cast<u32 *>(unknown220 + offset);
  memset(unknown240, 0, flagsSize);
  for (int i = 0; i < unknown1d8; i++) {
    new (&unknown1e0[i]) DrResMdoPos(&m_mdsPosKeepData[i]);
  }
  m_drResMdoInstAnmObj.setupLink(unknown1e0);
  new (m_drResMdoSortPos) DrResMdoSortPos(this);
  m_drCalcClipMan = m_drMan->m_drCalcMan->m_drCalcClipMan;
  if (header->unknown6c != 0) {
    m_drCalcCpPlaneObj = m_drCalcClipMan->createCpPlaneObj(data + header->unknown6c);
  }
}

void DrMdoCtlPos::update() {
  updateAlphaCall();
  updatePos();
  DrMdlMan *mdlMan = m_drMan->m_drMdlMan;
  if (unknownf8 & unknown028_15) {
    mdlMan->unknown230->unknown00 = true;
  }
  if (unknownf8 & unknown028_16) {
    mdlMan->unknown230->unknown01 = true;
  }
  if (unknownf8 & unknown028_17) {
    mdlMan->unknown230->unknown02 = true;
  }
  if (unknownf8 & unknown028_18) {
    mdlMan->unknown230->unknown07 = true;
  }
  if (unknownf8 & unknown028_3) {
    mdlMan->unknown230->unknown03 = true;
  }
  if (unknownf8 & unknown028_2) {
    mdlMan->unknown230->unknown04 = true;
  }
  if (unknownf8 & unknown028_8) {
    mdlMan->unknown230->unknown08 = true;
  }
  if (unknownf8 & unknown028_9) {
    mdlMan->unknown230->unknown09 = true;
  }
}

void DrMdoCtlPos::setDeleteCall(int deleteCall) {
  DrMdlBase::setDeleteCall(deleteCall);
  if (m_drResMdoInstMdlInfo != nullptr) {
    m_drResMdoInstMdlInfo->releaseCall();
  }
  if (m_drCalcCpPlaneObj != nullptr) {
    m_drCalcCpPlaneObj->release();
    m_drCalcCpPlaneObj = nullptr;
  }
}

void DrMdoCtlPos::callShadowCacheUpdate(u64 flags) {
  unknown368 &= ~flags;
  if (unknown370 & flags) {
    unknown370 = 0;
    unknown378 = 0;
  }
}

void DrMdoCtlPos::beginRenderListPos() {
  unknown1a0 = 0;
  unknown360 = 0;
  unknown2c0 = nullptr;
  unknown260 = 0;
  unknown262 = 0;
  m_drResMdoPosAddList->begin();
  unknown248 = DrMan::s_nDblIdx * INS_RENDERBUFF_SIZE;
  unknown2d8 = 0;
  for (int i = 0; i < 6; i++) {
    unknown2e0[i] = 0;
  }
  unknown340 = 0;
  int size = unknown30->unknown170 * 0x42u;
  size = unknown990<32>(size);
  memset(unknown270[0], 0, size);
  m_drResMdoPntAlphaMan->update(m_drMan->unknown1c8c);
  if (m_drResWrkClipList != nullptr) {
    m_drResWrkClipList->update(m_drMan->m_drCalcMan->m_drCalcClipMan);
  }
  if (m_drResMdoInstMdlInfo != nullptr) {
    DrResMdlInstMdlArg arg;
    arg.unknown00 = &m_drCalcViewWork->unknown400;
    arg.unknown10 = true;
    arg.unknown14 = unknown1a;
    arg.unknown08 = nullptr;
    arg.unknown18 = m_frameSpd;
    m_drResMdoInstMdlInfo->update(arg);
  }
}

bool DrMdoCtlPos::chankRenderMdl(const MdsPosRangeTreeData *tree, MdoArgInst &arg) {
  DrCalcViewWork *viewWork = m_drCalcViewWork;
  f32 x = viewWork->unknown400.x - tree->unknown00[0];
  f32 y = viewWork->unknown400.y - tree->unknown00[1];
  f32 z = viewWork->unknown400.z - tree->unknown00[2];
  if (x * x + y * y + z * z > tree->unknown10) {
    return false;
  }
  if (!viewWork->m_drCalcClipWorkViewPlane.clipTest(*reinterpret_cast<const mm::Vec3 *>(tree->unknown00), tree->unknown0c)) {
    return false;
  }
  bool isRender = false;
  u32 count = tree->unknown1c;
  if (count != 0) {
    const u16 *child = reinterpret_cast<const u16 *>(reinterpret_cast<const u8 *>(unknown1a8) + tree->unknown14);
    for (u32 i = 0; i < count; i++) {
      isRender |= chankRenderMdl(m_mdsPosRangeTreeData + *child++, arg);
    }
  }
  if (tree->unknown1e != 0) {
    isRender |= clipRenderMdl(tree, arg);
  }
  return isRender;
}

// Inferred role: the indices of the positions of a tree node; original name unknown.
inline const u32 *DrMdoCtlPos::unknown805(const MdsPosRangeTreeData *tree) const { return reinterpret_cast<const u32 *>(reinterpret_cast<const u8 *>(unknown1a8) + tree->unknown18); }

// Inferred role: renders the shadow and the no shadow parts of the mdl entry of a lod; original name unknown.
inline void DrMdoCtlPos::unknown804(const u32 &mdl) {
  unknown178 |= 2;
  partsPosShadowRender(unknown30->m_mdsMdlTopHeader + mdl);
  partsPosNukiShadowRender(unknown30->m_mdsMdlTopHeader + mdl);
}

bool DrMdoCtlPos::clipRenderMdl(const MdsPosRangeTreeData *tree, MdoArgInst &arg) {
  bool isRender = false;
  u32 count = tree->unknown1e;
  const u32 *index = unknown805(tree);
  for (u32 i = 0; i < count; i++, index++) {
    const MdsPosKeepData *keep = m_mdsPosKeepData + *index;
    if (keep->unknown66 != 0) {
      u32 *clipTbl = m_drResWrkClipList->unknown18;
      s32 clip = keep->unknown66 - 1;
      if (ML_BIT_TEST(clipTbl, clip)) {
        continue;
      }
    }
    u32 gbl = keep->unknown62;
    if (gbl == 0) {
      isRender |= objPartsRenderMdl(keep, &unknown1e0[*index], arg);
      continue;
    }
    if (!m_drMan->isGblIdx(gbl)) {
      DrResMdoPos *pos = &unknown1e0[*index];
      f32 objAlpha = m_drResMdoInstAnmObj.unknown001(pos->unknown18);
      if (objAlpha > 0.0f) {
        s32 alpha = arg.unknown00;
        if (objAlpha < 1.0f) {
          arg.unknown00 = objAlpha * 255.0f;
        }
        isRender |= objPartsRenderMdl(keep, pos, arg);
        arg.unknown00 = alpha;
      }
    }
  }
  return isRender;
}

void DrMdoCtlPos::chankShadowRenderMdl(const MdsPosRangeTreeData *tree, DrPixlShadowCacheObj &cache) {
  if (!cache.clipTest(*reinterpret_cast<const mm::Vec3 *>(tree->unknown00), tree->unknown0c)) {
    return;
  }
  u32 count = tree->unknown1c;
  if (count != 0) {
    const u16 *child = reinterpret_cast<const u16 *>(reinterpret_cast<const u8 *>(unknown1a8) + tree->unknown14);
    for (u32 i = 0; i < count; i++) {
      chankShadowRenderMdl(m_mdsPosRangeTreeData + *child++, cache);
    }
  }
  if (tree->unknown1e != 0) {
    clipShadowRenderMdl(tree, cache);
  }
}

void DrMdoCtlPos::clipShadowRenderMdl(const MdsPosRangeTreeData *tree, DrPixlShadowCacheObj &cache) {
  u32 count = tree->unknown1e;
  const u32 *index = unknown805(tree);
  for (u32 i = 0; i < count; i++, index++) {
    const MdsPosKeepData *keep = m_mdsPosKeepData + *index;
    const mm::Mat44 &world = keep->unknown00;
    if (unknown37c >= keep->unknown4c) {
      continue;
    }
    const unknown018 *range = unknown1b0 + keep->unknown5c;
    const unknown019 *lod = unknown1b8 + (range->unknown00 & 0xfffffff);
    if (cache.unknown8f0 > 1) {
      if (cache.unknown8f0 == 3) {
        if (range->unknown04 > 1u) {
          lod += 1;
        }
      } else {
        lod += range->unknown04 - 1u;
      }
    }
    s32 renderIndex = lod->unknown08;
    bool isVisible = cache.clipTest(*reinterpret_cast<const mm::Vec3 *>(keep->unknown50), lod->unknown00);
    if (renderIndex < 0) {
      if (isVisible) {
        f32 checkRange = unknown37c;
        unknown37c = cache.unknown8f0 >= 1 ? 0.5f : 0.0f;
        chankShadowRenderMdl(unknown1c0[keep->unknown60] + m_mdsPosRangeTreeData, cache);
        unknown37c = checkRange;
      }
    } else if (isVisible) {
      mm::Mat44 matrix;
      matrix.unknown009(world, cache.unknown850);
      grlib::CGLibEtcUniformBlock uniform;
      unknown167(uniform, matrix);
      unknown804(lod->unknown08);
    }
  }
}

void DrMdoCtlPos::createMdlList() {
  m_drCalcViewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  beginRenderListPos();
  m_drResMdoInstAnmObj.update();
  const unknown017 *header = unknown1a8;
  {
    MdoArgInst arg;
    arg.unknown00 = 0;
    arg.unknown04 = true;
    arg.unknown08 = 999999.0f;
    arg.unknown0c = m_drMan->unknown1cd0[m_drMan->unknown1ccc];
    arg.unknown0c = arg.unknown0c * arg.unknown0c;
    for (s32 i = 0; i < header->unknown2c; i++) {
      chankRenderMdl(m_mdsPosRangeTreeData + i, arg);
    }
    for (int i = 0; i < (m_drResMdoInstAnmObj.unknown00 != nullptr ? m_drResMdoInstAnmObj.unknown00->unknown18 : 0); i++) {
      DrResMdoInstPartsAnm *anm = m_drResMdoInstAnmObj.unknown002(i);
      if (anm->m_drResMdoPosInstAnm == nullptr || (anm->m_drResMdoPosInstAnm->unknown150 & 4)) {
        DrResMdoPos *pos = anm->m_drResMdoPos;
        u32 gbl = pos->m_mdsPosKeepData->unknown62;
        if (gbl == 0 || !m_drMan->isGblIdx(gbl)) {
          f32 alpha = m_drResMdoInstAnmObj.unknown001(pos->unknown18);
          if (alpha > 0.0f) {
            arg.unknown00 = alpha < 1.0f ? static_cast<s32>(alpha * 255.0f) : 0;
            objPartsRenderMdl(pos->m_mdsPosKeepData, pos, arg);
          }
        }
      }
    }
  }
  createPosRenderList();
}

// Inferred role: appends a position to one of the three render lists; original name unknown.
inline void DrMdoCtlPos::unknown801(int list, DrResMdoPos *pos, const u32 &index) {
  if (unknown270[list][index] == nullptr) {
    unknown270[list][index] = pos;
  } else {
    unknown288[list][index]->m_drResMdoPos = pos;
  }
  unknown288[list][index] = pos;
  unknown2a0[index]++;
  pos->m_drResMdoPos = nullptr;
  unknown360++;
}

// Inferred role: sets the per-lod values of a sub model argument; original name unknown.
static void unknown945(MdoArgInst &sub, s32 alpha, bool render, f32 range) {
  sub.unknown00 = alpha;
  sub.unknown04 = render;
  sub.unknown08 = range;
}

bool DrMdoCtlPos::objPartsRenderMdl(const MdsPosKeepData *keep, DrResMdoPos *pos, const MdoArgInst &arg) {
  const unknown018 *range = unknown1b0 + keep->unknown5c;
  const unknown019 *lods = unknown1b8 + (range->unknown00 & 0xfffffff);
  s32 count = range->unknown04;
  if (count > 0) {
    DrCalcViewWork *viewWork = m_drCalcViewWork;
    const unknown019 *lod = lods;
    f32 dx = viewWork->unknown400.x - keep->unknown00.rows[3][0];
    f32 dy = viewWork->unknown400.y - keep->unknown00.rows[3][1];
    f32 dz = viewWork->unknown400.z - keep->unknown00.rows[3][2];
    f32 distance = dx * dx + dy * dy + dz * dz;
    for (s32 i = 0; i < count; i++, lod++) {
      f32 limit = lod->unknown04;
      if (!(distance <= limit * limit)) {
        continue;
      }
      s32 renderIndex = lod->unknown08;
      bool isVisible = pos->clipTest(viewWork, *reinterpret_cast<const mm::Vec3 *>(keep->unknown50), keep->unknown4c);
      if (renderIndex < 0) {
        if (!isVisible) {
          pos->unknown21 = 0xff;
          pos->unknown22 = i;
          pos->unknown1e &= ~0x300;
          return true;
        }
        MdoArgInst sub;
        u32 flags = pos->unknown1e;
        if (!(flags & 0x200) || m_drCalcViewWork->unknown9aa) {
          pos->unknown22 = i;
        } else if (!(flags & 0x100) && pos->unknown22 != i) {
          flags |= 0x100;
          pos->unknown1e = flags;
          pos->unknown21 = 0;
        }
        s32 alpha = 0;
        bool isFade = false;
        if (flags & 0x100) {
          if (m_drCalcViewWork->unknown9aa) {
            pos->setAddAlphaCnt(0xff);
          } else {
            pos->setAddAlphaCnt(0xf);
          }
          if (pos->unknown21 == 0xff) {
            alpha = 0;
          } else {
            isFade = true;
            alpha = pos->unknown21;
          }
        }
        unknown945(sub, alpha, true, limit);
        sub.unknown0c = arg.unknown0c;
        chankRenderMdl(unknown1c0[keep->unknown60] + m_mdsPosRangeTreeData, sub);
        if (isFade) {
          const unknown019 *entry = (unknown1b8 + range->unknown00) + pos->unknown22;
          pos->unknown1c = entry->unknown08;
          pos->unknown1e &= ~0x400;
          if (unknown270[0][entry->unknown08] == nullptr) {
            unknown270[0][entry->unknown08] = pos;
          } else {
            unknown288[0][entry->unknown08]->m_drResMdoPos = pos;
          }
          unknown288[0][entry->unknown08] = pos;
          unknown2a0[entry->unknown08]++;
          pos->m_drResMdoPos = nullptr;
        } else {
          pos->unknown22 = i;
          pos->unknown1e &= ~0x100;
          pos->unknown21 = 0xff;
        }
        pos->unknown1e |= 0x200;
        return true;
      }
      if (isVisible && m_drCalcClipMan->testPlaneClip(*reinterpret_cast<const mm::Vec3 *>(keep->unknown50), keep->unknown4c)) {
        bool isFull = true;
        if (count - 1 == i && arg.unknown00 == 0) {
          if (arg.unknown08 > limit) {
            if (distance <= unknown949(limit) * unknown949(limit)) {
              pos->setAddAlphaCnt(0xf);
              isFull = pos->unknown21 == 0xff;
            } else if (pos->setSubAlphaCnt(0xf) && !m_drCalcViewWork->unknown9aa) {
              isFull = false;
            } else {
              pos->unknown1e &= ~0x300;
              return true;
            }
          }
        }
        u32 flags = pos->unknown1e;
        if (arg.unknown00 == 0 && (flags & 0x200) && !m_drCalcViewWork->unknown9aa) {
          if (!(flags & 0x100) && pos->unknown22 != i) {
            flags |= 0x100;
            pos->unknown1e = flags;
            pos->unknown21 = 0;
          }
        } else {
          flags &= ~0x100;
          pos->unknown22 = i;
          pos->unknown1e = flags;
        }
        bool isSet = true;
        if (flags & 0x100) {
          if (m_drCalcViewWork->unknown9aa) {
            pos->setAddAlphaCnt(0xff);
          } else {
            pos->setAddAlphaCnt(0xf);
          }
          if (pos->unknown21 == 0xff) {
            flags = pos->unknown1e & ~0x100;
            pos->unknown1e = flags;
            pos->unknown22 = i;
            pos->unknown1c = lod->unknown08;
          } else {
            s32 last = pos->unknown22;
            pos->unknown1c = lod->unknown08;
            flags = pos->unknown1e;
            if (last == -1) {
              isFull = false;
            } else {
              isSet = false;
              pos->unknown1e = flags | 0x400;
              const unknown019 *entry = lods + last;
              bool isRelease = false;
              if (static_cast<s32>(entry->unknown08) < 0) {
                MdoArgInst sub;
                unknown945(sub, pos->unknown21, false, entry->unknown04);
                sub.unknown0c = arg.unknown0c;
                isFull = false;
                if (!chankRenderMdl(unknown1c0[keep->unknown60] + m_mdsPosRangeTreeData, sub)) {
                  isRelease = true;
                }
              } else {
                DrResMdoPos *add = m_drResMdoPosAddList->createAdd();
                if (add == nullptr) {
                  isRelease = true;
                } else {
                  add->copy(pos);
                  add->unknown1c = entry->unknown08;
                  unknown801(0, add, entry->unknown08);
                  isFull = false;
                  add->unknown1e = (add->unknown1e & 0xf9ff) | 0x200;
                }
              }
              if (isRelease) {
                pos->unknown1e &= ~0x500;
                pos->unknown22 = i;
                pos->unknown21 = 0xff;
                isFull = true;
              }
            }
          }
        } else {
          pos->unknown22 = i;
          if (isFull) {
            pos->unknown21 = 0xff;
          }
          pos->unknown1c = lod->unknown08;
        }
        if (isSet) {
          pos->unknown1e = flags & ~0x400;
        }
        s32 list;
        if (arg.unknown00 == 0) {
          list = !isFull || !(arg.unknown0c >= distance) ? 1 : 2;
        } else {
          if (arg.unknown04) {
            list = 2;
          } else {
            list = 0;
          }
          pos->unknown21 = arg.unknown00;
        }
        unknown801(list, pos, lod->unknown08);
        pos->unknown1e |= 0x200;
        return true;
      }
      if (arg.unknown00 == 0) {
        if (count - 1 == i && !(distance <= unknown949(limit) * unknown949(limit))) {
          pos->unknown21 = 0;
        } else {
          pos->unknown21 = 0xff;
        }
      } else {
        pos->unknown21 = 0xff;
      }
      pos->unknown22 = i;
      pos->unknown1e &= ~0x300;
      return true;
    }
  }
  pos->unknown21 = 0;
  pos->unknown1e &= ~0x300;
  pos->unknown22 = -1;
  return false;
}

void DrMdoCtlPos::updatePos() {
  updateMdl();
  createMdlList();
}

void DrMdoCtlPos::dispOffUpdate() {
  if (m_drResMdoInstMdlInfo != nullptr) {
    DrResMdlInstMdlArg arg;
    m_drCalcViewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
    arg.unknown00 = &m_drCalcViewWork->unknown400;
    arg.unknown10 = false;
    arg.unknown14 = unknown1a;
    arg.unknown08 = nullptr;
    arg.unknown18 = m_frameSpd;
    m_drResMdoInstMdlInfo->update(arg);
  }
}

void DrMdoCtlPos::resourceInit() {
  setupResource(false);
  if (unknown30->unknownf0 != 0) {
    unknown30->m_drResMdoTexList = m_drMan->m_drMdlMan->m_drMdoTextureMan->createTextureObj(unknown30->unknown08);
    for (int i = 0; i < unknown30->m_drResMdoTexList->unknown68; i++) {
      unknown30->unknowne8[i] = unknown30->m_drResMdoTexList->getTexObj(i);
    }
  }
  m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->addShadowCacheUpdate(false);
  unknown24c = 0;
}

void DrMdoCtlPos::createRenderDisplayList(const MdsMdlInfoHeader *, int, _MdoInstanceWork *, grlib::CGLibVtxInstans *, int) {}

void DrMdoCtlPos::createThicknessRenderFirstDisplayList() { createThicknessRenderDisplayListSub(true); }

void DrMdoCtlPos::createThicknessRenderSecondDisplayList() { createThicknessRenderDisplayListSub(false); }

// The header count is read before the header pointer is built (the game loads both with one `ldp` at 0x7100817244).
void DrMdoCtlPos::createThicknessRenderDisplayListSub(bool isFirst) {
  if (unknown260 == 0) {
    return;
  }
  unknownf8 = (unknownf8 & ~0x40000040) | unknown028_6;
  unknown17a = -1;
  unknown001();
  unknown30->m_drResMdoVertex->beginVertexSetup();
  unknownf2 = 0;
  unknownf4 = 0;
  m_drMan->m_drAPCache->setupCulling(static_cast<DrApCullType>(isFirst));
  MdoInstancePrePassArg arg;
  arg.unknown21 = isFirst;
  u32 count = unknown260;
  for (u32 i = 0; i < count; i++) {
    const unknown020 &list = unknown2b0[i];
    int instanceCount = list.unknown00 - list.unknown02;
    if (instanceCount == 0) {
      continue;
    }
    const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader + list.unknown0c;
    arg.unknown20 = false;
    if (list.unknown08 & 1) {
      arg.unknown20 = true;
    }
    arg.unknown08 = list.unknown14 + list.unknown02 * 0x34;
    arg.unknown10 = instanceCount - list.unknown04;
    arg.unknown14 = list.unknown04;
    arg.unknown18 = list.unknown06;
    int headerCount = top->unknown04;
    arg.m_mdsMdlInfoHeader = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
    for (int j = 0; j < headerCount; j++, arg.m_mdsMdlInfoHeader++) {
      if ((arg.m_mdsMdlInfoHeader->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_15) && (arg.m_mdsMdlInfoHeader->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_14) &&
          !(arg.m_mdsMdlInfoHeader->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17)) {
        partsInstanceThicknessRender(arg);
      }
    }
  }
}

void DrMdoCtlPos::callPosRender(u32 renderType) {
  u32 count = unknown260;
  if (count == 0) {
    return;
  }
  MdoInstanceDrawArg arg;
  for (u32 i = 0; i < count; i++) {
    const unknown020 &list = unknown2b0[i];
    // The game loads the table pointer before the index (0x71008173a8): pointer arithmetic gives that order, the subscript operator loads the index first.
    const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader + list.unknown0c;
    s32 mode = (list.unknown08 & 1) + 1;
    if (renderType == 8) {
      mode = 2;
    }
    arg.unknown08 = list.unknown14;
    arg.unknown20 = list.unknown10;
    if ((top->unknown08 & 4) != 0) {
      unknown30->unknown148->unknown20 = list.unknown12;
      arg.unknown24 = list.unknown12;
    }
    if ((top->unknown08 & 0x20) != 0) {
      arg.unknown2c = list.unknown0a;
    }
    s32 infoCount = top->unknown04;
    arg.m_mdsMdlInfoHeader = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
    if (renderType == 1 || renderType == 8 || renderType == 0x20) {
      arg.unknown10 = list.unknown00;
      for (s32 j = 0; j < infoCount; j++, arg.m_mdsMdlInfoHeader++) {
        // Same order for the material (0x7100817350, 0x7100817460): table pointer first, then the index; the subscript form changes the register of the table.
        if ((arg.m_mdsMdlInfoHeader->unknown04 & renderType) != 0 && (unknown30->m_materialRes + arg.m_mdsMdlInfoHeader->unknown0e)->unknown08.a > 0.0f) {
          if ((arg.m_mdsMdlInfoHeader->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17) == 0 && (arg.m_mdsMdlInfoHeader->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_15) == 0) {
            arg.unknown14 = list.unknown02;
            arg.unknown18 = list.unknown04;
            arg.unknown1c = list.unknown06;
            arg.unknown28 = mode;
          } else {
            arg.unknown14 = list.unknown00;
            arg.unknown18 = 0;
            arg.unknown1c = 0;
            arg.unknown28 = 0;
          }
          partsInstanceDefRender(arg);
        }
      }
    } else {
      s32 instanceCount = list.unknown00 - list.unknown06;
      if (instanceCount != 0) {
        // The game stores unknown28 twice here (0x7100817318 and 0x7100817330), the second one after unknown14.
        arg.unknown28 = 0;
        arg.unknown10 = instanceCount;
        arg.unknown14 = list.unknown02;
        arg.unknown18 = list.unknown04 - list.unknown06;
        arg.unknown28 = 0;
        arg.unknown1c = 0;
        for (s32 j = 0; j < infoCount; j++, arg.m_mdsMdlInfoHeader++) {
          if ((arg.m_mdsMdlInfoHeader->unknown04 & renderType) != 0 && (unknown30->m_materialRes + arg.m_mdsMdlInfoHeader->unknown0e)->unknown08.a > 0.0f) {
            partsInstanceDefRender(arg);
          }
        }
      }
    }
  }
}

void DrMdoCtlPos::callZpreePassRenderPosAll() {
  if ((unknownf8 & unknown028_20) == 0) {
    return;
  }
  createZBuffRenderDisplayList();
}

// 0x7100816f94. Measured: the game reads unknown260 twice (test before the flag update, count after setupCulling); `arg.unknown14 != 0` (not list.unknown04) gives its stack reload and
// and chain in the billboard test (100 instructions, matches); unknownf2 then unknownf4 stores merge into the game's one `stur wzr, [x19, #0xf2]`.
void DrMdoCtlPos::createZBuffRenderDisplayList() {
  if (unknown260 == 0) {
    return;
  }
  unknownf8 = (unknownf8 & ~0x40100000) | unknown028_20;
  unknown17a = -1;
  unknown001();
  unknown30->m_drResMdoVertex->beginVertexSetup();
  unknownf2 = 0;
  unknownf4 = 0;
  m_drMan->m_drAPCache->setupCulling(DR_AP_CULL_TYPE_UNKNOWN_2);
  MdoInstancePrePassArg arg;
  u32 count = unknown260;
  for (u32 i = 0; i < count; i++) {
    const unknown020 &list = unknown2b0[i];
    int instanceCount = list.unknown00 - list.unknown02;
    if (instanceCount == 0) {
      continue;
    }
    const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader + list.unknown0c;
    int headerCount = top->unknown04;
    arg.m_mdsMdlInfoHeader = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
    arg.unknown08 = list.unknown14 + list.unknown02 * 0x34;
    arg.unknown10 = instanceCount - list.unknown04;
    arg.unknown14 = list.unknown04;
    arg.unknown18 = list.unknown06;
    arg.unknown20 = false;
    if (list.unknown08 & 1) {
      arg.unknown20 = true;
    }
    for (int j = 0; j < headerCount; j++, arg.m_mdsMdlInfoHeader++) {
      if (!(arg.m_mdsMdlInfoHeader->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_15)) {
        if (!(arg.m_mdsMdlInfoHeader->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_14)) {
          if ((arg.m_mdsMdlInfoHeader->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_4) && arg.unknown14 != 0 && (arg.m_mdsMdlInfoHeader->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_0) &&
              !(arg.m_mdsMdlInfoHeader->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17)) {
            partsInstanceZPrepassBillRender(arg);
          }
        } else if (!(arg.m_mdsMdlInfoHeader->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17)) {
          partsInstanceZPrepassRender(arg);
        }
      }
    }
  }
}

void DrMdoCtlPos::callThicknessRenderFirstPosAll() {
  if ((unknownf8 & unknown028_6) == 0) {
    return;
  }
  createThicknessRenderDisplayListSub(true);
}

void DrMdoCtlPos::callThicknessRenderSecondPosAll() {
  if ((unknownf8 & unknown028_6) == 0) {
    return;
  }
  createThicknessRenderDisplayListSub(false);
}

void DrMdoCtlPos::callGBuffRenderPosAll() {
  if ((unknownf8 & unknown028_1) == 0) {
    return;
  }
  unknownf4 = 1;
  unknownf2 = 7;
  beginSetup();
  callPosRender(8);
}

void DrMdoCtlPos::callRenderPosAll() {
  if ((unknownf8 & unknown028_0) == 0) {
    return;
  }
  unknownf4 = 0;
  unknownf2 = 0;
  beginSetup();
  callPosRender(1);
}

void DrMdoCtlPos::callRefractionRenderPosAll() {
  if ((unknownf8 & unknown028_2) == 0) {
    return;
  }
  unknownf4 = 2;
  unknownf2 = 8;
  beginSetup();
  callPosRender(4);
}

void DrMdoCtlPos::callLightPrePassRenderPosAll() {
  if ((unknownf8 & unknown028_3) == 0) {
    return;
  }
  unknownf4 = 3;
  unknownf2 = 4;
  beginSetup();
  callPosRender(0x20);
}

void DrMdoCtlPos::callAlphaRenderPosAll() {
  if ((unknownf8 & unknown028_4) == 0) {
    return;
  }
  unknownf4 = 4;
  unknownf2 = 1;
  beginSetup();
  callPosRender(2);
}

void DrMdoCtlPos::callSpAlphaRenderPosAll() {
  if ((unknownf8 & unknown028_5) == 0) {
    return;
  }
  unknownf4 = 5;
  unknownf2 = 1;
  beginSetup();
  callPosRender(0x40);
}

// 0x710081828c. Same body as DrResMdoSeamWrkInst::occRender (0x71008896d0), which holds the two render lists unrolled by Clang 3.9.1 as well.
void DrMdoCtlPos::occRender() {
  if (unknown2c0 != nullptr) {
    DrPixlOccQuery *query = m_drMan->m_drPixlMan->m_drPixlOccQuery;
    DrResOccUniformObj *uniform = m_drMan->m_drMdlMan->m_drResOccUniformObj;
    for (unknown020 *info = unknown2c0; info != nullptr; info = info->unknown18) {
      u32 index = info->unknown0c;
      const s16 *posNum = &unknown30->m_mdsMdlTopHeader[index].unknown28;
      for (int type = 1; type < 3; type++) {
        for (DrResMdoPos *pos = unknown270[type][index]; pos != nullptr; pos = pos->m_drResMdoPos) {
          u16 flags = pos->unknown1e;
          if ((flags & 0xf) != 0) {
            u32 bits = 0;
            int count = 0;
            for (int i = 0; i < *posNum; i++) {
              if ((1 << i) & flags) {
                bits |= 1 << i;
                count++;
              }
            }
            query->occRenderPosAABB(&pos->unknown00_1, uniform->getMatTbl(pos->unknown20), &bits, count);
          }
        }
      }
    }
  }
}

void DrMdoCtlPos::callDisplistRender(int param) {}

void DrMdoCtlPos::callDisplistPrePsssRender(int param) {}

void DrMdoCtlPos::shadowRender() {
  unknownf4 = 6;
  unknownf2 = 0;
  DrPixlShadowObj *shadow = m_drMan->m_drPixlMan->m_drPixlShadowObj;
  if (!shadow->m_drLightObj->isInstMapShadow()) {
    return;
  }
  m_drCalcViewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  unknown001();
  unknown30->m_drResMdoVertex->beginVertexSetup();
  const unknown017 *header = unknown1a8;
  for (int i = 0; i < header->unknown2c; i++) {
    nomTreeShadowRenderMdl(&m_mdsPosRangeTreeData[i], shadow);
  }
}

bool DrMdoCtlPos::shadowCacheRender(DrPixlShadowCacheObj &cache) {
  if ((unknown368 & cache.unknown8e8) != 0) {
    return true;
  }
  if (unknown370 == 0) {
    unknown370 = cache.unknown8e8;
    unknown378 = 0;
  } else if ((unknown370 & cache.unknown8e8) == 0) {
    unknown370 = cache.unknown8e8;
    unknown378 = 0;
    return true;
  }
  if (unknown30->m_drResMdoVertex != nullptr) {
    unknown001();
    unknown30->m_drResMdoVertex->beginVertexSetup();
    unknownf4 = 6;
    unknownf2 = 0;
    if (cache.unknown808 & 0x10) {
      unknown168 |= 0x80;
    }
    // The game zero-extends the signed id (ldrsh, uxtw) for the table index, as DrResMdoSeamWrkInst::seachShadowInstMapRender does with its u32 local.
    u32 id = cache.unknown8f0;
    unknown37c = DrPixlShadowCacheMan::SHADOW_CHECK_RANGE_TBL[id];
    const unknown017 *header = unknown1a8;
    for (int i = 0; i < header->unknown2c; i++) {
      chankShadowRenderMdl(&m_mdsPosRangeTreeData[i], cache);
    }
    unknown168 &= ~0x80;
  }
  unknown378 = 0;
  unknown370 = 0;
  if ((cache.unknown808 & 8) == 0) {
    unknown368 |= cache.unknown8e8;
  }
  return true;
}

void DrMdoCtlPos::shadowCacheAddRender(int index) {
  if ((m_disp & unknown038_0) == 0 || (unknown262 == 0 && (m_drResMdoInstAnmObj.unknown00 == nullptr || m_drResMdoInstAnmObj.unknown00->unknown08 == 0))) {
    return;
  }
  // The game zero-extends the index for the table, as shadowCacheRender does with its id.
  u32 id = index;
  unknown37c = DrPixlShadowCacheMan::SHADOW_CHECK_RANGE_TBL[id];
  m_drMan->m_drPixlMan->setupShadowUnifrom(index);
  unknown001();
  unknown30->m_drResMdoVertex->beginVertexSetup();
  u32 count = unknown262;
  if (count != 0) {
    grlib::CGLibVtxInstans *instans = m_drMan->m_drMdlMan->m_drMdoVertexMan->unknown10;
    for (u32 i = 0; i < count; i++) {
      const unknown020 *list = unknown2b8[i];
      const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader + list->unknown0c;
      if (top->unknown08 & 4) {
        unknown30->unknown148->unknown20 = list->unknown12;
        partsPosNoamShadowRender(top, instans, list->unknown14, 0x34, list->unknown00);
      }
    }
  }
  DrPixlShadowCacheMan *cacheMan = m_drMan->m_drPixlMan->m_drPixlShadowCacheMan;
  // The game reads the global index table once before the loop (isGblIdx written out on this pointer: the member function reloads it per iteration).
  const u32 *gblIdx = m_drMan->m_gblIdx;
  for (int i = 0; i < (m_drResMdoInstAnmObj.unknown00 != nullptr ? m_drResMdoInstAnmObj.unknown00->unknown18 : 0); i++) {
    DrResMdoInstPartsAnm *anm = m_drResMdoInstAnmObj.unknown002(i);
    if (anm->m_drResMdoPosInstAnm == nullptr || (anm->m_drResMdoPosInstAnm->unknown150 & (8 << index)) == 0) {
      continue;
    }
    DrResMdoPos *pos = anm->m_drResMdoPos;
    const MdsPosKeepData *keep = pos->m_mdsPosKeepData;
    u32 gbl = keep->unknown62;
    if (gbl != 0 && ML_BIT_TEST(gblIdx, gbl) != 0) {
      continue;
    }
    if (m_drResMdoInstAnmObj.unknown001(pos->unknown18) > 0.0f) {
      const unknown018 *range = unknown1b0 + keep->unknown5c;
      int lodCount = range->unknown04;
      if (lodCount < 1) {
        continue;
      }
      DrCalcViewWork *viewWork = m_drCalcViewWork;
      f32 x = viewWork->unknown400.x - keep->unknown00.rows[3][0];
      f32 y = viewWork->unknown400.y - keep->unknown00.rows[3][1];
      f32 z = viewWork->unknown400.z - keep->unknown00.rows[3][2];
      f32 distance = x * x + y * y + z * z;
      const unknown019 *lod = unknown1b8 + (range->unknown00 & 0xfffffff);
      for (int j = 0; j < lodCount; j++, lod++) {
        if (distance <= lod->unknown04 * lod->unknown04) {
          mm::Mat44 matrix;
          matrix.unknown009(keep->unknown00, cacheMan->m_SHCACHE_WORK_TBL[cacheMan->unknown187a8].unknown5870);
          grlib::CGLibEtcUniformBlock uniform;
          unknown167(uniform, matrix);
          unknown804(lod->unknown08);
          break;
        }
      }
    }
  }
}

void DrMdoCtlPos::nomTreeShadowRenderMdl(const MdsPosRangeTreeData *tree, DrPixlShadowObj *shadow) {
  DrCalcViewWork *viewWork = m_drCalcViewWork;
  f32 x = viewWork->unknown400.x - tree->unknown00[0];
  f32 y = viewWork->unknown400.y - tree->unknown00[1];
  f32 z = viewWork->unknown400.z - tree->unknown00[2];
  if (x * x + y * y + z * z > tree->unknown10) {
    return;
  }
  if (!shadow->clipTypeChk(*reinterpret_cast<const mm::Vec3 *>(tree->unknown00), tree->unknown0c)) {
    return;
  }
  u32 count = tree->unknown1c;
  if (count != 0) {
    const u16 *child = reinterpret_cast<const u16 *>(reinterpret_cast<const u8 *>(unknown1a8) + tree->unknown14);
    for (u32 i = 0; i < count; i++) {
      nomTreeShadowRenderMdl(m_mdsPosRangeTreeData + *child++, shadow);
    }
  }
  if (tree->unknown1e != 0) {
    nomTreeListShadowRenderMdl(tree, shadow);
  }
}

void DrMdoCtlPos::nomTreeListShadowRenderMdl(const MdsPosRangeTreeData *tree, DrPixlShadowObj *shadow) {
  u32 count = tree->unknown1e;
  const u32 *index = unknown805(tree);
  for (u32 i = 0; i < count; i++, index++) {
    const MdsPosKeepData *keep = m_mdsPosKeepData + *index;
    const mm::Mat44 &world = keep->unknown00;
    u32 gbl = keep->unknown62;
    if (gbl == 0 || !m_drMan->isGblIdx(gbl)) {
      const unknown018 *range = unknown1b0 + keep->unknown5c;
      u32 shadowFlags = shadow->unknown50;
      u32 first = range->unknown00;
      if ((shadowFlags & 4) == 0 || static_cast<s32>(first) < 0) {
        DrCalcViewWork *viewWork = m_drCalcViewWork;
        const f32 *position = world.rows[3];
        f32 x = viewWork->unknown400.x - position[0];
        f32 y = viewWork->unknown400.y - position[1];
        f32 z = viewWork->unknown400.z - position[2];
        f32 distance = x * x + y * y + z * z;
        s32 lodCount = range->unknown04;
        if (lodCount > 0) {
          const unknown019 *lod = unknown1b8 + (first & 0xfffffff);
          for (s32 j = 0; j < lodCount; j++, lod++) {
            if (distance <= lod->unknown04 * lod->unknown04) {
              if (shadow->clipTypeChk(*reinterpret_cast<const mm::Vec3 *>(keep->unknown50), keep->unknown4c)) {
                if (static_cast<s32>(lod->unknown08) < 0) {
                  nomTreeShadowRenderMdl(unknown1c0[keep->unknown60] + m_mdsPosRangeTreeData, shadow);
                } else {
                  shadow->renderSetup();
                  mm::Mat44 matrix;
                  matrix.unknown009(world, shadow->unknowna0);
                  grlib::CGLibEtcUniformBlock uniform;
                  unknown167(uniform, matrix);
                  unknown804(lod->unknown08);
                }
              }
              break;
            }
          }
        }
      }
    }
  }
}

void DrMdoCtlPos::updateInstPosDispCall(const u32 *flags) {
  unknown703 *dispCall = unknown30->unknown130;
  if (dispCall != nullptr && dispCall->unknown00 > 0) {
    _MdoWrkDispCallTemp *temp = dispCall->m_mdoWrkDispCallTemp;
    const MdsMatDispCCData *data = dispCall->m_mdsMatDispCCData;
    for (s32 i = 0; i < dispCall->unknown00; i++, data++, temp++) {
      if (ML_BIT_TEST(flags, data->unknown04) && checkCallBackParam(temp, data)) {
        unknown240[data->unknown04 >> 4] |= 1 << ((data->unknown04 & 0xf) << 1);
        unknown240[data->unknown04 >> 4] |= 1 << (((data->unknown04 & 0xf) << 1) | 1);
      }
    }
  }
}

void DrMdoCtlPos::createInstUniformBlock(const u32 *flags) {
  updateAnim(m_frameSpd * m_drMan->unknown1c8c, flags, nullptr);
  updateMatFstCallBack();
  updateMatCallBack(flags);
  updateTimerCalc(flags);
  s32 matNum = unknown30->unknown30;
  updateUniformBlock(flags);
  updateInstPosDispCall(flags);
  s32 nowIdx = DrMan::s_nDblNowIdx;
  for (s32 i = 0; i < matNum; i++) {
    s32 bit = nowIdx + i * 2;
    if (ML_BIT_TEST(flags, i)) {
      if (ML_BIT_TEST(unknown240, bit)) {
        ML_BIT_CLEAR(unknown240, bit);
      }
    }
  }
}

// Inferred role: the instance counts of a render list after the positions of one of its lists; original name unknown.
static inline void unknown906(DrMdoCtlPos::unknown020 *list, int type, int count) {
  switch (type) {
  case 0:
    list->unknown06 = count;
    break;
  case 1:
    list->unknown02 = count - list->unknown04;
    break;
  }
}

// Inferred role: writes the matrix of a position which keeps its alpha; original name unknown.
static inline void unknown913(DrMdoCtlPos::unknown020 *list, DrResMdoPos *pos, const mm::Mat44 &matrix, f32 *&posWork, f32 *&alphaWork) {
  if (pos->unknown21 == 0xff) {
    grlib::ShdInstancePosMatrix3x4Set(posWork, matrix, 1.0f);
    posWork += 0xd;
    pos->unknown1e &= ~DrResMdoPos::FLAG_UNKNOWN_11;
  } else {
    alphaWork -= 0xd;
    grlib::ShdInstancePosMatrix3x4Set(alphaWork, matrix, pos->unknown21 * (1.0f / 255.0f));
    list->unknown04++;
    pos->unknown1e |= DrResMdoPos::FLAG_UNKNOWN_11;
  }
}

// The loop over the positions of a model stays written out in the three arms (ruling 8, measured): moved into a file-local helper it is not inlined, 1495 instructions against 2183.
// DrResMdoSeamWrkInst::createRenderList, its twin for the seams, has the same arms.
void DrMdoCtlPos::createPosRenderList() {
  if (unknown360 == 0) {
    return;
  }
  grlib::CGLibVtxInstans *instans = m_drMan->m_drMdlMan->m_drMdoVertexMan->unknown10;
  DrResEtcUniformObj *etc = m_drMan->m_drMdlMan->m_drResEtcUniformObj;
  u8 *buffer = static_cast<u8 *>(instans->getNextInstansBuff());
  u32 offset = instans->unknown08;
  if ((offset & 0x1f) != 0) {
    u32 pad = -offset & 0x1f;
    offset += pad;
    instans->unknown08 = offset;
    buffer += pad;
  }
  int bitSize = unknown30->unknown30 / 32 * 4 + 4;
  bitSize = unknown990<32>(bitSize);
  memset(unknown30->unknown108, 0, bitSize);
  int listSize = unknown30->unknown170 * (sizeof(unknown020) + sizeof(unknown020 *));
  listSize = unknown990<32>(listSize);
  memset(unknown2b0, 0, listSize);
  mm::Mat44 matrix;
  mm::Mat44 hidden(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 10000.0f, 10000.0f, -10000.0f, 1.0f);
  u32 used = 0;
  bool isAlphaList = false;
  int mdlNum = unknown30->unknown170;
  for (int index = 0; index < mdlNum; index++) {
    if (unknown2a0[index] == 0) {
      continue;
    }
    const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader + index;
    int infoNum = top->unknown04;
    const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
    unknown020 *list = &unknown2b0[unknown260];
    list->unknown14 = offset + used * 4;
    list->unknown0c = index;
    f32 *posWork = reinterpret_cast<f32 *>(buffer) + used;
    f32 *alphaWork = posWork + unknown2a0[index] * 0xd;
    int count = 0;
    bool isStencil = false;
    if (top->unknown08 & 4) {
      for (int type = 0; type < 3; type++) {
        DrResMdoPos *pos = unknown270[type][index];
        if (pos == nullptr) {
          continue;
        }
        while (pos != nullptr) {
          matrix.unknown009(pos->m_mdsPosKeepData->unknown00, m_drCalcViewWork->unknown40);
          unknown913(list, pos, matrix, posWork, alphaWork);
          pos = pos->m_drResMdoPos;
          count++;
        }
        unknown906(list, type, count);
      }
      const MdsMdlNodeAnmList *nodeList = reinterpret_cast<const MdsMdlNodeAnmList *>(unknown30->unknown148->unknown18) + top->unknown2c;
      mm::Mat44 *matrixWork = static_cast<mm::Mat44 *>(etc->unknown18);
      list->unknown12 = etc->unknown08;
      s32 nodeNum = nodeList->unknown0c;
      int stride = nodeNum * 0xc;
      u32 size = stride * count;
      f32 *header = static_cast<f32 *>(etc->createUniformBuff((size >> 2) << 5 | 0x10));
      header[0] = nodeList->unknown0c;
      header[1] = nodeList->unknown0c * count;
      f32 *work = header + 4;
      f32 *alpha = work + static_cast<int>(size);
      f32 *oldWork = alpha;
      f32 *oldAlpha = work + static_cast<int>(size) * 2;
      for (int type = 0; type < 3; type++) {
        DrResMdoPos *pos = unknown270[type][index];
        if (pos == nullptr) {
          continue;
        }
        while (pos != nullptr) {
          if (pos->unknown21 == 0xff) {
            calcNodeAnim(m_drResMdoInstAnmObj.unknown002(pos->unknown18), matrixWork, work, nodeList, false);
            work += stride;
            calcNodeAnim(m_drResMdoInstAnmObj.unknown002(pos->unknown18), matrixWork, oldWork, nodeList, true);
            oldWork += stride;
          } else {
            alpha -= stride;
            calcNodeAnim(m_drResMdoInstAnmObj.unknown002(pos->unknown18), matrixWork, alpha, nodeList, false);
            oldAlpha -= stride;
            calcNodeAnim(m_drResMdoInstAnmObj.unknown002(pos->unknown18), matrixWork, oldAlpha, nodeList, true);
          }
          pos = pos->m_drResMdoPos;
        }
      }
      unknown2b8[unknown262] = list;
      unknown262++;
    } else if (top->unknown08 & 8) {
      f32 radius = top->unknown30;
      f32 range = radius * 1.3f;
      f32 inner = radius * 0.5f;
      f32 radiusSq = radius * radius;
      f32 rangeSq = range * range;
      f32 innerSq = inner * inner;
      for (int type = 0; type < 3; type++) {
        DrResMdoPos *pos = unknown270[type][index];
        if (pos == nullptr) {
          continue;
        }
        while (pos != nullptr) {
          const MdsPosKeepData *keep = pos->m_mdsPosKeepData;
          matrix.unknown009(keep->unknown00, m_drCalcViewWork->unknown40);
          const DrCalcViewWork *view = m_drCalcViewWork;
          f32 x = view->unknown400.x - keep->unknown50[0];
          f32 z = view->unknown400.z - keep->unknown50[2];
          f32 distance = x * x + z * z;
          if (distance <= rangeSq) {
            if (keep->unknown001(view->unknown400)) {
              f32 rate;
              if (distance <= radiusSq) {
                if (view->unknown9aa) {
                  m_drResMdoPntAlphaMan->setAlphaReset(pos->m_mdsPosKeepData, false);
                  rate = 0.0f;
                } else {
                  rate = m_drResMdoPntAlphaMan->getAlphaObj(pos->m_mdsPosKeepData, false);
                }
                if (distance <= innerSq) {
                  rate = 0.0f;
                }
              } else if (view->unknown9aa) {
                m_drResMdoPntAlphaMan->setAlphaReset(pos->m_mdsPosKeepData, true);
                rate = 1.0f;
              } else {
                rate = m_drResMdoPntAlphaMan->getAlphaObj(pos->m_mdsPosKeepData, true);
              }
              rate *= pos->unknown21 * (1.0f / 255.0f);
              alphaWork -= 0xd;
              if (rate != 0.0f) {
                grlib::ShdInstancePosMatrix3x4Set(alphaWork, matrix, rate);
              } else {
                grlib::ShdInstancePosMatrix3x4Set(alphaWork, hidden, rate);
              }
              list->unknown04++;
              pos->unknown1e |= DrResMdoPos::FLAG_UNKNOWN_11;
            } else {
              unknown913(list, pos, matrix, posWork, alphaWork);
            }
          } else {
            unknown913(list, pos, matrix, posWork, alphaWork);
          }
          count++;
          if (pos->unknown1e & DrResMdoPos::FLAG_UNKNOWN_10) {
            isStencil = true;
          }
          pos = pos->m_drResMdoPos;
        }
        unknown906(list, type, count);
      }
    } else {
      for (int type = 0; type < 3; type++) {
        DrResMdoPos *pos = unknown270[type][index];
        if (pos == nullptr) {
          continue;
        }
        while (pos != nullptr) {
          matrix.unknown009(pos->m_mdsPosKeepData->unknown00, m_drCalcViewWork->unknown40);
          unknown913(list, pos, matrix, posWork, alphaWork);
          if (pos->unknown1e & DrResMdoPos::FLAG_UNKNOWN_10) {
            isStencil = true;
          }
          pos = pos->m_drResMdoPos;
          count++;
        }
        unknown906(list, type, count);
      }
    }
    list->unknown00 = count;
    if (top->unknown08 & 0x20) {
      list->unknown0a = etc->unknown08;
      u32 matFloats = count << 4;
      f32 *work = static_cast<f32 *>(etc->createUniformBuff(count << 6));
      f32 *alpha = work + matFloats;
      if (top->unknown08 & 8) {
        f32 range = top->unknown30 * 1.3f;
        const MdsPosKeepData *keep;
        for (int type = 0; type < 3; type++) {
          for (DrResMdoPos *pos = unknown270[type][index]; pos != nullptr;) {
            keep = pos->m_mdsPosKeepData;
            matrix.unknown009(keep->unknown00, m_drCalcViewWork->unknown40);
            if (keep->unknown002(m_drCalcViewWork->unknown400, range)) {
              alpha -= 0x10;
              m_drResMdoInstAnmObj.getUniformOldMat(alpha, pos, m_drCalcViewWork->unknown280);
              pos = pos->m_drResMdoPos;
              continue;
            }
            if (pos->unknown21 != 0xff) {
              alpha -= 0x10;
              m_drResMdoInstAnmObj.getUniformOldMat(alpha, pos, m_drCalcViewWork->unknown280);
            } else {
              m_drResMdoInstAnmObj.getUniformOldMat(work, pos, m_drCalcViewWork->unknown280);
              work += 0x10;
            }
            pos = pos->m_drResMdoPos;
          }
        }
      } else {
        for (int type = 0; type < 3; type++) {
          for (DrResMdoPos *pos = unknown270[type][index]; pos != nullptr; pos = pos->m_drResMdoPos) {
            if (pos->unknown21 == 0xff) {
              m_drResMdoInstAnmObj.getUniformOldMat(work, pos, m_drCalcViewWork->unknown280);
              work += 0x10;
            } else {
              alpha -= 0x10;
              m_drResMdoInstAnmObj.getUniformOldMat(alpha, pos, m_drCalcViewWork->unknown280);
            }
          }
        }
      }
    }
    if (m_drMan->unknown1cc2 && (list->unknown02 != list->unknown00 || list->unknown04 != 0)) {
      isAlphaList = true;
    }
    if (isStencil) {
      list->unknown08 |= 1;
    }
    used += count * 0xd;
    unknown260++;
    if (top->unknown28 != 0) {
      if (unknown2c0 == nullptr) {
        unknown2c0 = list;
      } else {
        unknown2c8->unknown18 = list;
      }
      list->unknown18 = nullptr;
      unknown2c8 = list;
      list->unknown10 = createInstanceOccBuff(top, list->unknown00 - list->unknown06, unknown270[1][index], unknown270[2][index]);
    }
    for (int i = 0; i < infoNum; i++, info++) {
      ML_BIT_SET(unknown30->unknown108, info->unknown0e);
      const MdsMatInfoHeader *mat = unknown30->unknown28 + info->unknown0e;
      bool isBlend = false;
      if (info->unknown04 & 1) {
        unknownf8 |= 1;
        if (info->unknown04 & 2) {
          unknownf8 |= 0x10;
          isBlend = true;
        }
      } else if (info->unknown04 & 2) {
        unknownf8 |= 0x10;
        isBlend = true;
      } else if (info->unknown04 & 0x40) {
        unknownf8 |= 0x20;
        isBlend = true;
      }
      if (info->unknown04 & 8) {
        unknownf8 |= 2;
      }
      if (info->unknown04 & 4) {
        unknownf8 |= 4;
      }
      if (info->unknown04 & 0x20) {
        unknownf8 |= 8;
      }
      if (info->unknown00 & 8) {
        if (isBlend) {
          unknownf8 |= 0x10000;
        } else {
          unknownf8 |= 0x8000;
        }
      }
      if (info->unknown04 & 0x8000) {
        unknownf8 |= 0x40;
      }
      if (info->unknown00 & 0x2000000) {
        unknownf8 |= 0x40000;
      }
      if (mat->unknown08 & 0x4000) {
        unknownf8 |= 0x80000;
      }
      if (mat->unknown04 & 0x800000) {
        if (info->unknown04 & 0x40) {
          unknownf8 |= 0x200;
        } else {
          unknownf8 |= 0x100;
        }
      }
    }
  }
  if (used != 0) {
    instans->unknown08 += used * 4;
  }
  if (isAlphaList && unknown260 != 0) {
    unknownf8 |= 0x100000;
  }
  createInstUniformBlock(unknown30->unknown108);
  m_drMan->m_drMdlMan->unknown218->setViewLast(m_drResMdoSortPos);
  m_drMan->m_drMdlMan->unknown230->unknown0c = true;
}

} // namespace ml
