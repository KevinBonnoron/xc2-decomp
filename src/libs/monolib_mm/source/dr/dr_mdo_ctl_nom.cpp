#include "dr/dr_mdo_ctl_nom.h"

#include <math.h>
#include <new>
#include <string.h>

#include "cloud/cloud_man.h"
#include "cloud/cloud_mdl_data_obj.h"
#include "cloud/cloud_obj_man.h"
#include "dr/dr_ap_cache.h"
#include "dr/dr_calc_clip_man.h"
#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_stm_list_obj.h"
#include "dr/dr_calc_tex_stream_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_base.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdo_ctl.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_mdo_nom_after_image.h"
#include "dr/dr_mdo_sml_shadow_man.h"
#include "dr/dr_mdo_texture_man.h"
#include "dr/dr_mdo_vertex_man.h"
#include "dr/dr_mdo_zsort.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_occ_query.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_shadow_cache_man.h"
#include "dr/dr_pixl_shadow_cache_obj.h"
#include "dr/dr_pixl_shadow_man.h"
#include "dr/dr_pixl_shadow_obj.h"
#include "dr/dr_res_bit_tbl.h"
#include "dr/dr_res_clip.h"
#include "dr/dr_res_etc_params.h"
#include "dr/dr_res_mdo_alp_tbl.h"
#include "dr/dr_res_mdo_light.h"
#include "dr/dr_res_mdo_lod_obj.h"
#include "dr/dr_res_mdo_lod_parts.h"
#include "dr/dr_res_mdo_mat.h"
#include "dr/dr_res_mdo_mesh_obj.h"
#include "dr/dr_res_mdo_morp_obj.h"
#include "dr/dr_res_mdo_shd_obj.h"
#include "dr/dr_res_mdo_sort.h"
#include "dr/dr_res_mdo_tex_list.h"
#include "dr/dr_res_mdo_vertex.h"
#include "dr/dr_res_mdo_vtx_mesh_obj.h"
#include "dr/dr_res_query_acc.h"
#include "dr/dr_shd_man.h"
#include "dr/dr_shd_mdo_ext_tbl_obj.h"
#include "dr/dr_shd_mdo_man.h"
#include "dr/dr_shd_uniform_block_man.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_tri_uniform_block.h"
#include "grlib/cglib_uniform_array.h"
#include "grlib/shd_util.h"
#include "ml/align.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "mtl/mem_release.h"

namespace ml {

// Inferred role: weight vertex render type of each render type; original name unknown.
static const u8 unknown135[] = {0, 3, 2, 4, 1, 1};

// 0x710080384c, 114 instructions. The members are set in the body in the order of their offsets (type, the zero pointers 0x1a8..0x230, then the manager, the data and the path): the
// stores are independent and the scheduler's order follows the IR order, an initialiser list (declaration order, the clip and etc pam pointers before 0x210) gives 6 differing rows.
// The texture data pointer is null only when the model has no texture offset and no stream (the game branches on the offset in that arm only, the stream arm adds it unconditionally).
DrMdoCtlNom::DrMdoCtlNom(const void *data, const char *path, DrMan *drMan, int viewNum) : DrMdlObj(viewNum) {
  unknown1c = unknown037_0;
  unknown1a8 = nullptr;
  unknown1b8 = nullptr;
  m_drResMdoAlpTbl = nullptr;
  m_drResMdoMorpObj = nullptr;
  m_drResMdoShdObj = nullptr;
  m_drResMdoVtxMeshObj = nullptr;
  m_drResMdoLight = nullptr;
  m_drResMdoMeshObj = nullptr;
  m_drResClip = nullptr;
  m_drResEtcPamObj = nullptr;
  unknown210 = nullptr;
  unknown218 = nullptr;
  unknown220[0] = nullptr;
  unknown220[1] = nullptr;
  unknown230 = 0;
  m_drMan = drMan;
  unknown50 = data;
  unknown238 = path;
  const u8 *bytes = static_cast<const u8 *>(data);
  const unknown021 *header = static_cast<const unknown021 *>(data);
  if (path != nullptr && header->unknown24 != 0 && path[0] != '\0') {
    unknownfc |= unknown027_1;
  }
  const u8 *texData = nullptr;
  if (!(unknownfc & unknown027_1)) {
    m_drCalcStmListObj = nullptr;
    if (header->unknown1c != 0) {
      texData = bytes + header->unknown1c;
    }
  } else {
    m_drCalcStmListObj = DrMan::get()->m_drCalcTexStreamMan->createTexStmListObj(unknown238, static_cast<const u8 *>(unknown50) + header->unknown24);
    const u8 *stmBytes = static_cast<const u8 *>(unknown50) + header->unknown24;
    const unknown139 *stm = reinterpret_cast<const unknown139 *>(stmBytes);
    if (stm->unknown00 == 0x1001) {
      texData = stmBytes + stm->unknown3c;
    } else {
      texData = bytes + header->unknown1c;
    }
  }
  initMaterial(bytes + header->unknown0c, bytes + header->unknown14, bytes + header->unknown08, texData, false);
  if ((unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_0) && unknown30->unknown20->unknown60 == 0) {
    unknownfc |= unknown027_8;
  }
  if (!(unknownfc & unknown027_8) && !(unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_8)) {
    unknownfc |= unknown027_9;
  }
  setupWorkMdl();
  if (header->unknown10 != 0) {
    setupFixAnim(bytes + header->unknown10);
  }
}

// Sums the size of the work area of the model, allocates it and carves the parts out of it in the order of the sizes (0x71008044c8, 653 instructions).
// Measured forms: `(0x10 - x % 0x10) % 0x10` folds the repeated aligns of an aligned offset (`-x & 0xf` does not); the three list sizes are the
// signed one-bit masks `(s32)(flags << n) >> 31 & count * 8` (a select gives csel); `new (p) CGLibOneUniformArray;` without `()` (a value
// initialisation adds a memset).
void DrMdoCtlNom::setupWorkMdl() {
  u32 sortSize = 0x20;
  if (unknown30->unknown20->unknown00 & (unknown022::FLAG_UNKNOWN_4 | unknown022::FLAG_UNKNOWN_7 | unknown022::FLAG_UNKNOWN_20)) {
    u32 flags = unknown30->unknown20->unknown00;
    sortSize = ((flags >> 4 & 1) << 5) | 0x50;
    if (flags & unknown022::FLAG_UNKNOWN_7) {
      sortSize += 0x20;
    }
    if (flags & unknown022::FLAG_UNKNOWN_20) {
      sortSize += 0x20;
    }
  }
  u32 size = sortSize + 0x18;
  if (unknown30->unknown20->unknown68 != 0) {
    size = unknown990<16>(size);
    size += DrResMdoMeshObj::calcWorkSize(unknown30->unknown18);
  }
  if (unknown30->unknown20->unknown54 != 0) {
    s32 count = unknown30->unknown170;
    u32 flags = unknown30->unknown20->unknown00;
    // The game computes the size of the last alpha list (bit 4) before it adds `count * 0x40`: its shift sequence (0x7100804584) sits between the
    // adds of `unknown54 * 4` and of `count * 0x40`, and the add of the second and third list follows the shifts of the second (the same sequence
    // without the local, in one left to right sum, computes all three shifts before the first add).
    u32 lastListSize = static_cast<s32>(flags << 27) >> 31 & count * 8;
    size = size + unknown30->unknown20->unknown54 * 4 + count * 0x40 + lastListSize + (static_cast<s32>(flags << 24) >> 31 & count * 8) + (static_cast<s32>(flags << 11) >> 31 & count * 8);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_11) {
    size += DrResEtcPamObj::calcWorkSize(unknown30->unknown18);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_18) {
    size += DrResMdoAlpTbl::calcWorkSize(unknown30->unknown18);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_10) {
    size += DrResMdoMorpObj::calcWorkSize(unknown30->unknown18);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_13) {
    size = unknown990<16>(size);
    size += getVanishEffectMax() * sizeof(MdoWrkVanishEffect) * 3;
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_14) {
    size += 0x60;
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_12) {
    size += DrResMdoShdObj::calcWorkSize(unknown30->unknown18);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_19) {
    size += DrResMdoVtxMeshObj::calcWorkSize(unknown30->unknown18);
  }
  size = unknown990<16>(size);
  size += DrResMdoLodObj::calcWorkSize(unknown30->unknown18);
  size = unknown990<16>(size);
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_15) {
    nodeInfoSetup(size);
    if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_16) {
      size += DrResMdoLight::calcWorkSize(unknown30->unknown18);
    }
  }
  size += (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_10) == 0 ? 0x28 : 0x50;
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_13) {
    size += 0x28;
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_14) {
    size += 0x28;
  }
  unknown1a8 = mtl::MemManager::allocate(m_drMan->unknown14, size, 0x10, false, "no name", 0);
  if (unknown1a8 == nullptr) {
    unknown1a8 = mtl::MemManager::allocate(m_drMan->unknown20, size, 0x10, false, "no name", 0);
  }
  u32 offset = 0;
  m_drResMdoSortNom = static_cast<DrResMdoSortNom *>(unknown1a8);
  new (m_drResMdoSortNom) DrResMdoSortNom(this);
  offset += 0x20;
  if (unknown30->unknown20->unknown00 & (unknown022::FLAG_UNKNOWN_4 | unknown022::FLAG_UNKNOWN_7 | unknown022::FLAG_UNKNOWN_20)) {
    unknown1b8 = static_cast<unknown099 *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += 0x30;
    unknown1b8->m_drResMdoSortNomFastApha = nullptr;
    unknown1b8->m_drResMdoSortNomLastApha = nullptr;
    unknown1b8->m_drResMdoSortNomCldBackApha = nullptr;
    if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_4) {
      unknown1b8->m_drResMdoSortNomLastApha = static_cast<DrResMdoSortNomLastApha *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
      new (unknown1b8->m_drResMdoSortNomLastApha) DrResMdoSortNomLastApha(this);
      offset += 0x20;
    }
    if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_7) {
      unknown1b8->m_drResMdoSortNomFastApha = static_cast<DrResMdoSortNomFastApha *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
      new (unknown1b8->m_drResMdoSortNomFastApha) DrResMdoSortNomFastApha(this);
      offset += 0x20;
    }
    if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_20) {
      unknown1b8->m_drResMdoSortNomCldBackApha = static_cast<DrResMdoSortNomCldBackApha *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
      new (unknown1b8->m_drResMdoSortNomCldBackApha) DrResMdoSortNomCldBackApha(this);
      offset += 0x20;
    }
  }
  m_drResClip = static_cast<DrResClip *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
  new (m_drResClip) DrResClip();
  offset += 0x18;
  if (unknown30->unknown20->unknown68 != 0) {
    offset = unknown990<16>(offset);
    m_drResMdoMeshObj = static_cast<DrResMdoMeshObj *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += DrResMdoMeshObj::create(static_cast<u8 *>(unknown1a8) + offset, unknown30->unknown18);
  }
  if (unknown30->unknown20->unknown54 != 0) {
    unknown198 = static_cast<DrResChkList *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    unknown190 = static_cast<DrResChkList **>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + (offset + unknown30->unknown20->unknown54 * sizeof(DrResChkList))));
    offset += unknown30->unknown20->unknown54 * 4 + unknown30->unknown170 * 0x40;
    if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_4) {
      unknown1b8->unknown20 = static_cast<DrResChkList **>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
      offset += unknown30->unknown170 * 8;
    }
    if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_7) {
      unknown1b8->unknown18 = static_cast<DrResChkList **>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
      offset += unknown30->unknown170 * 8;
    }
    if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_20) {
      unknown1b8->unknown28 = static_cast<DrResChkList **>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
      offset += unknown30->unknown170 * 8;
    }
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_11) {
    m_drResEtcPamObj = static_cast<DrResEtcPamObj *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += DrResEtcPamObj::create(static_cast<u8 *>(unknown1a8) + offset, unknown30->unknown18);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_10) {
    m_drResMdoMorpObj = static_cast<DrResMdoMorpObj *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += DrResMdoMorpObj::create(static_cast<u8 *>(unknown1a8) + offset, unknown30->unknown18);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_18) {
    m_drResMdoAlpTbl = static_cast<DrResMdoAlpTbl *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += DrResMdoAlpTbl::create(static_cast<u8 *>(unknown1a8) + offset, unknown30->unknown18);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_12) {
    m_drResMdoShdObj = static_cast<DrResMdoShdObj *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += DrResMdoShdObj::create(static_cast<u8 *>(unknown1a8) + offset, unknown30->unknown18);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_19) {
    m_drResMdoVtxMeshObj = static_cast<DrResMdoVtxMeshObj *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += DrResMdoVtxMeshObj::create(static_cast<u8 *>(unknown1a8) + offset, unknown30->unknown18);
  }
  offset = unknown990<16>(offset);
  m_drResMdoLodObj = static_cast<DrResMdoLodObj *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
  offset += DrResMdoLodObj::create(static_cast<u8 *>(unknown1a8) + offset, unknown30->unknown18);
  offset += (0x10 - offset % 0x10) % 0x10;
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_13) {
    offset += (0x10 - offset % 0x10) % 0x10;
    u32 vanishMax = getVanishEffectMax();
    MdoWrkVanishEffect *effects = static_cast<MdoWrkVanishEffect *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += vanishMax * sizeof(MdoWrkVanishEffect) * 3;
    unknown30->m_mdoWrkVanishEffect = effects;
    MdoWrkVanishEffect *effectPtr = effects;
    for (u32 i = 0; i < vanishMax * 3; i++, effectPtr++) {
      MdoWrkVanishEffect &effect = *effectPtr;
      effect.unknown40 = mm::Vec3(1.0f, 1.0f, 1.0f);
      effect.unknown50 = mm::Vec3::zero;
      effect.unknown00[0] = mm::Col3(0.0f, 0.0f, 0.0f);
      effect.unknown00[1] = mm::Col3(1.0f, 0.0f, 0.0f);
      effect.unknown00[2] = mm::Col3(1.0f, 1.0f, 0.5f);
      effect.unknown00[3] = mm::Col3(1.0f, 0.0f, 0.0f);
      effect.unknown00[4] = mm::Col3(0.05f, 0.05f, 0.05f);
      // The game's `stp` of unknown74[4] and unknown88[0] (0x7100804bbc) comes right after the zero of unknown50, before the stores of unknown60:
      // written in address order (unknown88[0] after unknown74[4]) clang puts that pair after the store of unknown74[3].
      effect.unknown88[0] = 0.0f;
      effect.unknown60[0] = 0.01f;
      effect.unknown60[1] = 0.02f;
      effect.unknown60[2] = 0.03f;
      effect.unknown60[3] = 0.04f;
      effect.unknown60[4] = 0.05f;
      effect.unknown74[0] = 0.06f;
      effect.unknown74[1] = 0.07f;
      effect.unknown74[2] = 0.08f;
      effect.unknown74[3] = 0.09f;
      effect.unknown74[4] = 0.1f;
      effect.unknown88[1] = 1.0f;
      effect.unknown88[2] = 1.0f;
      effect.unknown88[3] = 1.0f;
      effect.unknown88[4] = 0.0f;
      effect.unknown9c = 1.0f;
      effect.unknowna0 = 0.5f;
      effect.unknowna4 = 0.0f;
      effect.unknownd0 = 0.0f;
      effect.unknowncc = m_drResMdoShdObj->getDecShdIdx("DECL_VOLTEX_CALC");
      effect.unknowna8 = 0;
      effect.unknownd4 = 0;
    }
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_14) {
    unknown091 *rimBloom = static_cast<unknown091 *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += 0x60;
    for (int i = 0; i < 3; i++) {
      rimBloom[i].unknown00 = mm::Col3::orange;
      rimBloom[i].unknown14 = 0.0f;
      rimBloom[i].unknown0c = 0.3f;
      rimBloom[i].unknown10 = 0.0f;
      rimBloom[i].unknown18 = m_drResMdoShdObj->getDecShdIdx("DECL_RIM_BLOOM_CALC");
      rimBloom[i].unknown1c = 0;
    }
    unknown30->unknown158 = rimBloom;
  }
  if (m_nodeMax != 0) {
    nodeInfoWorkSetup(static_cast<u8 *>(unknown1a8), offset);
    if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_16) {
      m_drResMdoLight = static_cast<DrResMdoLight *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
      offset += DrResMdoLight::create(static_cast<u8 *>(unknown1a8) + offset, unknown30->unknown18, static_cast<const u8 *>(unknown50));
    }
  }
  unknown30->unknowna0 = static_cast<grlib::CGLibTriUniformArray *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
  offset += 0x28;
  DrShdUniformBlockMan::createUniformMdlObj(unknown30->unknowna0, unknown30->unknown20->unknown70 + 1);
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_10) {
    unknown30->unknowna8 = static_cast<grlib::CGLibOneUniformArray *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += 0x28;
    new (unknown30->unknowna8) grlib::CGLibOneUniformArray;
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_13) {
    u32 vanishMax = getVanishEffectMax();
    unknown30->unknownb0 = static_cast<grlib::CGLibDblUniformArray *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += 0x28;
    DrShdUniformBlockMan::createUniformVolTexCalcObj(unknown30->unknownb0, vanishMax);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_14) {
    unknown30->unknownb8 = static_cast<grlib::CGLibDblUniformArray *>(static_cast<void *>(static_cast<u8 *>(unknown1a8) + offset));
    offset += 0x28;
    DrShdUniformBlockMan::createUniformRimBloomCalcObj(unknown30->unknownb8);
  }
  if (unknown30->unknown20->unknown00 & unknown022::FLAG_UNKNOWN_6) {
    m_drMdoSmlShadowObj = m_drMan->m_drMdlMan->m_drMdoSmlShadowMan->createObj(unknown1a, unknown30->unknown18 + unknown30->unknown20->unknown7c);
    unknownfc |= unknown027_10;
  }
}

void DrMdoCtlNom::updateOffsetInfo() {
  unknownc0 = mm::Vec3(m_matrix.rows[3][0], m_matrix.rows[3][1], m_matrix.rows[3][2]);
  if (m_offsetPos.x != 0.0f || m_offsetPos.y != 0.0f || m_offsetPos.z != 0.0f) {
    mm::Vec3 pos = m_offsetPos + unknownc0;
    m_matrix.setTrans(pos);
  }
}

DrMdoCtlNom::~DrMdoCtlNom() {
  if ((unknownfc & unknown027_8) && unknown1a == 0) {
    m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->delShadowCacheUpdate();
  }
  releaseNom();
}

void DrMdoCtlNom::releaseNom() {
  MTL_SAFE_DELETE(unknown218);
  MTL_SAFE_DELETE(unknown220[0]);
  MTL_SAFE_DELETE(unknown220[1]);
  if (m_drMdoSmlShadowObj != nullptr) {
    m_drMdoSmlShadowObj->unknown28 |= DrMdoSmlShadowObj::FLAG_UNKNOWN_14 << DrMan::s_nDblStockIdx;
    m_drMdoSmlShadowObj = nullptr;
  }
  if (unknown210 != nullptr) {
    unknown210->release();
    unknown210 = nullptr;
  }
  DrResMdoLight::release(m_drResMdoLight);
  DrResMdoVtxMeshObj::release(m_drResMdoVtxMeshObj);
  DrResMdoAlpTbl::release(m_drResMdoAlpTbl);
  DrResMdoMorpObj::release(m_drResMdoMorpObj);
  DrResMdoMeshObj::release(m_drResMdoMeshObj);
  DrResMdoLodObj::release(m_drResMdoLodObj);
  DrResEtcPamObj::release(m_drResEtcPamObj);
  if (m_drResClip != nullptr) {
    m_drResClip->~DrResClip();
    m_drResClip = nullptr;
  }
  m_drResMdoSortNom->~DrResMdoSortNom();
  if (unknown1b8 != nullptr) {
    if (unknown1b8->m_drResMdoSortNomLastApha != nullptr) {
      unknown1b8->m_drResMdoSortNomLastApha->~DrResMdoSortNomLastApha();
    }
    if (unknown1b8->m_drResMdoSortNomFastApha != nullptr) {
      unknown1b8->m_drResMdoSortNomFastApha->~DrResMdoSortNomFastApha();
    }
    if (unknown1b8->m_drResMdoSortNomCldBackApha != nullptr) {
      unknown1b8->m_drResMdoSortNomCldBackApha->~DrResMdoSortNomCldBackApha();
    }
    unknown1b8 = nullptr;
  }
  releaseMat();
  if (m_drCalcStmListObj != nullptr) {
    m_drCalcStmListObj->release();
    m_drCalcStmListObj = nullptr;
  }
  MTL_SAFE_FREE(unknown1a8);
}

void DrMdoCtlNom::setDeleteCall(int deleteCall) {
  DrMdlBase::setDeleteCall(deleteCall);
  if (unknown210 != nullptr) {
    unknown210->setCallDisp(false);
  }
  if (m_drResMdoLight != nullptr) {
    m_drResMdoLight->setDisp(false);
  }
}

void DrMdoCtlNom::setDisp(bool isDisp) {
  DrMdlBase::setDisp(isDisp);
  if (m_drResMdoLight != nullptr) {
    m_drResMdoLight->setDisp(isDisp);
  }
}

void DrMdoCtlNom::callShadowCacheUpdate(u64 flags) { unknown230 &= ~flags; }

bool DrMdoCtlNom::shadowCacheRender(DrPixlShadowCacheObj &cache) {
  if (unknownfc & unknown027_8) {
    if (!(unknownfc & unknown027_0)) {
      return false;
    }
    if ((unknown230 & cache.unknown8e8) == 0 && unknown1a == 0) {
      if (cache.unknown808 & 0x10) {
        unknown168 |= 0x80;
      }
      unknownf4 = 6;
      unknownf2 = 0;
      beginSetup();
      mm::Mat44 matrix;
      matrix.unknown009(m_matrix, cache.unknown850);
      grlib::CGLibEtcUniformBlock block;
      grlib::ShdMat44TransposeMat44(reinterpret_cast<f32 *>(block.getBuff()), matrix);
      block.updateData(sizeof(mm::Mat44));
      unknown170 = &block;
      const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
      for (int i = 0; i < unknown30->unknown170; i++, top++) {
        partsPosShadowRender(top);
      }
      top = unknown30->m_mdsMdlTopHeader;
      for (int i = 0; i < unknown30->unknown170; i++, top++) {
        partsPosNukiShadowRender(top);
      }
      unknown230 |= cache.unknown8e8;
      unknown168 &= ~0x80;
    }
  }
  return true;
}

void DrMdoCtlNom::occRender() {
  if (unknown168 & 2) {
    m_drMan->m_drPixlMan->m_drPixlOccQuery->occRenderAABB(m_drResClip, m_center, unknown140);
  }
  if (unknown168 & 4) {
    unknown724 *pos = unknown30->unknown160;
    m_drMan->m_drPixlMan->m_drPixlOccQuery->occRenderPosAABB(pos->m_drResQueryAcc, pos->unknown20, pos->unknown30, pos->unknown18);
  }
}

void DrMdoCtlNom::resourceInit() {
  bool isStm = m_drCalcStmListObj != nullptr && (m_drCalcStmListObj->unknown80 & 0x80) != 0;
  setupResource(isStm);
  if (m_drResMdoLight != nullptr) {
    m_drResMdoLight->lgtCreate();
  }
  const unknown021 *header = static_cast<const unknown021 *>(unknown50);
  if (header->unknown2c != 0) {
    unknown210 = cloud::CloudMan::get()->unknown50->createMdlData(static_cast<const u8 *>(unknown50) + header->unknown2c);
  }
  if (!isStm && unknown30->unknown00 != nullptr) {
    if (unknown30->unknownf0 != 0) {
      DrMdoTextureMan *textureMan = m_drMan->m_drMdlMan->m_drMdoTextureMan;
      DrResMdoTexList *list;
      if (!(unknownfc & unknown027_1)) {
        list = textureMan->createTextureObj(unknown30->unknown08);
      } else {
        const u8 *stmBytes = static_cast<const u8 *>(unknown50) + static_cast<const unknown021 *>(unknown50)->unknown24;
        const unknown139 *stm = reinterpret_cast<const unknown139 *>(stmBytes);
        if (stm->unknown00 == 0x1001) {
          const u8 *texData = stmBytes + stm->unknown3c;
          list = textureMan->createTextureObj(unknown30->unknown08, m_drCalcStmListObj, texData, reinterpret_cast<const u16 *>(stmBytes + stm->unknown38));
        } else {
          const u8 *texHeader = unknown30->unknown08;
          const MdsTexHeader *stmHeader = reinterpret_cast<const MdsTexHeader *>(stmBytes + stm->unknown08);
          list = textureMan->createTextureObj(texHeader, m_drCalcStmListObj, texHeader, stmHeader);
        }
      }
      unknown30->m_drResMdoTexList = list;
      for (int i = 0; i < unknown30->m_drResMdoTexList->unknown68; i++) {
        unknown30->unknowne8[i] = unknown30->m_drResMdoTexList->getTexObj(i);
      }
      oneTextureStream();
      unknown30->m_drResMdoTexList->update();
    }
    if (reinterpret_cast<const unknown055 *>(unknown30->unknown00)->unknown28 != 0) {
      DrShdUniformBlockMan::createMotionBlendObj(unknown30->unknowna8, unknown30->unknown00, unknown30->m_drResMdoVertex);
    }
    if (m_drResMdoVtxMeshObj != nullptr) {
      m_drResMdoVtxMeshObj->resourceInit(unknown30->m_drResMdoVertex);
    }
    if (m_drResMdoShdObj != nullptr) {
      m_drResMdoShdObj->bindShader(unknown30->m_drShdMdoExtTblObj);
    }
  }
  if ((unknownfc & unknown027_8) && unknown1a == 0) {
    m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->addShadowCacheUpdate(false);
  }
  const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, top++) {
    int count = top->unknown04;
    const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
    for (int j = 0; j < count; j++, info++) {
      if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_0) {
        unknown100 |= unknown029_0;
      }
      if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_1) {
        unknown100 |= unknown029_1;
      }
      if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_13) {
        unknown100 |= unknown029_4;
      }
      if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_3) {
        unknown100 |= unknown029_3;
      }
      if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_2) {
        unknown100 |= unknown029_2;
      }
      if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_15) {
        unknown100 |= unknown029_5;
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_15) {
        unknownfc |= unknown027_12;
      }
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the texture list of a stream. Forms tried without it in stmResSetup (0x7100806528): the call written in place, and with a local for the texture
// manager: 6 different rows each (the manager is loaded before the arguments instead of after).
inline DrResMdoTexList *DrMdoCtlNom::createStmTextureObj(const u8 *texHeader, DrCalcStmListObj *stmList, const u8 *texData, const u16 *stmTexIdx) {
  return m_drMan->m_drMdlMan->m_drMdoTextureMan->createTextureObj(texHeader, stmList, texData, stmTexIdx);
}

bool DrMdoCtlNom::stmResSetup() {
  if (m_drResMdoLight != nullptr) {
    m_drResMdoLight->lgtCreate();
  }
  if (m_drCalcStmListObj != nullptr && (m_drCalcStmListObj->unknown80 & 0x80)) {
    if (!m_drCalcStmListObj->isResSub()) {
      if (unknownfc & unknown027_8) {
        m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->callSelectShadowCacheUpdate(-1);
      }
      return true;
    }
    unknownfc |= unknown027_0;
    u32 flags = m_drCalcStmListObj->unknown80;
    if ((flags & 0x400) && unknown30->m_drResMdoTexList == nullptr) {
      unknown035 *lowTex = m_drCalcStmListObj->getResLowTexObj();
      const unknown021 *header = static_cast<const unknown021 *>(unknown50);
      const u8 *stmBytes = static_cast<const u8 *>(unknown50) + header->unknown24;
      const unknown139 *stm = reinterpret_cast<const unknown139 *>(stmBytes);
      unknown30->m_drResMdoTexList = createStmTextureObj(stmBytes + stm->unknown3c, m_drCalcStmListObj, lowTex->unknown00, reinterpret_cast<const u16 *>(stmBytes + stm->unknown38));
      for (s32 i = 0; i < unknown30->m_drResMdoTexList->unknown68; i++) {
        unknown30->unknowne8[i] = unknown30->m_drResMdoTexList->getTexObj(i);
      }
      oneTextureStream();
      unknown30->m_drResMdoTexList->update();
      flags = m_drCalcStmListObj->unknown80;
    }
    if (flags & 0x100) {
      if (unknown30->m_drResMdoVertex == nullptr) {
        unknown30->m_drResMdoVertex = m_drMan->m_drMdlMan->m_drMdoVertexMan->createVertexObj(m_drCalcStmListObj);
        const u8 *data = m_drCalcStmListObj->getResVertexObj()->unknown00;
        if (*reinterpret_cast<const s32 *>(data + 0x28) != 0) {
          DrShdUniformBlockMan::createMotionBlendObj(unknown30->unknowna8, data, unknown30->m_drResMdoVertex);
        }
        if (m_drResMdoVtxMeshObj != nullptr) {
          m_drResMdoVtxMeshObj->resourceInit(unknown30->m_drResMdoVertex);
        }
      } else {
        unknown035 *res = m_drCalcStmListObj->getResVertexObj();
        if (res->unknown10 & 1) {
          const u8 *data = res->unknown00;
          if (*reinterpret_cast<const s32 *>(data + 0x28) != 0) {
            DrShdUniformBlockMan::changeMotionBlendObj(unknown30->unknowna8, data, unknown30->m_drResMdoVertex);
          }
        }
      }
    }
    if ((m_drCalcStmListObj->unknown80 & 0x200) && unknown30->m_drShdMdoDecShdObj == nullptr) {
      const u8 *model = unknown30->unknown10;
      unknown035 *shader = m_drCalcStmListObj->getResShaderObj();
      u32 size = DrShdMdoExtTblObj::getDecWorkSize(*reinterpret_cast<const s32 *>(model + 0x08), shader->unknown00) + 0x10;
      unknown30->m_drShdMdoExtTblObj = static_cast<DrShdMdoExtTblObj *>(mtl::MemManager::allocate(m_drMan->unknown14, size, 0x10, false, "no name", 0));
      const MdsMatTechnique *technique = reinterpret_cast<const MdsMatTechnique *>(unknown30->unknown10 + *reinterpret_cast<const u32 *>(model + 0x28));
      unknown30->m_drShdMdoDecShdObj = m_drMan->m_drShdMan->m_drShdMdoMan->createShaderObj(m_drCalcStmListObj, unknown30->unknown10, technique);
      unknown30->m_drShdMdoExtTblObj->setDecObj(unknown30->m_drShdMdoDecShdObj,
                                                static_cast<u8 *>(static_cast<void *>(unknown30->m_drShdMdoExtTblObj)) + 0x10,
                                                unknown30->unknown10,
                                                *reinterpret_cast<const s32 *>(model + 0x08),
                                                technique,
                                                shader->unknown00);
      if (m_drResMdoShdObj != nullptr) {
        m_drResMdoShdObj->bindShader(unknown30->m_drShdMdoExtTblObj);
      }
    }
    return false;
  }
  if (unknown30->unknown00 != nullptr) {
    unknownfc |= unknown027_0;
    return false;
  }
  return true;
}

bool DrMdoCtlNom::cloneMdlObj(DrMdlObj *source) {
  bool isCloned = DrMdoNomClone::cloneMdlObj(static_cast<DrMdoCtlNom *>(source), this);
  if (isCloned) {
    m_disp &= ~(unknown038_5 | unknown038_6);
  }
  return isCloned;
}

// Repeats the model manager flag block of DrMdoCtlPos::update (0x7100810b80) and DrMdoCtlSeamAll::update (0x710081c6e8) (decision 2026-11-13, ruling 8): the
// game's block here has seven tests, without the one of bit 17 (tbz w9, #0x10 at 0x71008069e8 is followed by #0x12 at 0x71008069fc, nothing for #0x11), so
// no helper shared by the three functions gives the game's code, and a helper taking the set of tests would be a parameter the source has no trace of.
void DrMdoCtlNom::update() {
  stmResSetup();
  updateAlphaCall();
  updateNom();
  DrMdlMan *mdlMan = m_drMan->m_drMdlMan;
  if (unknownf8 & unknown028_15) {
    mdlMan->unknown230->unknown00 = true;
  }
  if (unknownf8 & unknown028_16) {
    mdlMan->unknown230->unknown01 = true;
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
  if (unknown210 != nullptr) {
    unknown210->setCallDisp(true);
  }
}

void DrMdoCtlNom::updateEtcMdl() {
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  calcScreenShare(viewWork);
  if (m_drResEtcPamObj != nullptr) {
    m_drResEtcPamObj->update();
  }
  DrResMdlLodArg arg;
  arg.unknown14 = 1.0f;
  arg.unknown10 = unknown168_0 | viewWork->unknown9aa;
  arg.unknown00 = &viewWork->unknown400;
  arg.unknown08 = &m_matrix;
  arg.unknown18 = unknowne4;
  bool isChange = m_drResMdoLodObj->update(arg);
  if (m_drResMdoLight != nullptr) {
    m_drResMdoLight->update(unknown60[DrMan::s_nDblMemIdx], m_matrix, m_drResEtcPamObj, unknowne0);
  }
  updateVanishEffectParams();
  updateRimBloomParams();
  if (m_drResEtcPamObj != nullptr) {
    m_drResEtcPamObj->callback(m_drResMdoMeshObj, unknown30->m_mdoWrkVanishEffect);
  }
  if (m_drResMdoMeshObj != nullptr) {
    isChange |= m_drResMdoMeshObj->updateDisplayCheck((unknown168 & 0x100) || (unknownfc & unknown027_29) != 0);
  }
  if (unknown168 & 0x100) {
    f32 ratio = (unknown184 - 0.5f) * 2.0f;
    ratio = ratio > 1.0f ? 1.0f : ratio;
    ratio = ratio < 0.0f ? 0.0f : ratio;
    m_drResMdoAlpTbl->update(unknowne0 * (1.0f - ratio) + unknowne0 * (ratio * 0.5f), m_drResMdoLodObj, m_drResMdoMeshObj);
  } else {
    m_drResMdoAlpTbl->update(unknowne0, m_drResMdoLodObj, m_drResMdoMeshObj);
  }
  if ((unknownfc & 1) && m_drResMdoVtxMeshObj != nullptr) {
    m_drResMdoVtxMeshObj->update(m_matrix, m_length, m_frameSpd * m_drMan->unknown1c8c);
  }
  if (isChange) {
    m_disp &= ~(unknown038_5 | unknown038_6);
  }
}

void DrMdoCtlNom::updateNom() {
  unknownc0 = m_matrix.unknown004();
  mm::Vec3 offset = m_offsetPos;
  if (offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f) {
    // The member is read again: `unknownc0 + offset` swaps the operands of the three adds (3 rows).
    m_matrix.setTrans(unknownc0 + m_offsetPos);
  }
  if (unknown168 & 8) {
    unknownfc |= unknown027_26;
  } else {
    unknownfc &= ~unknown027_26;
  }
  unknownf8 = 0;
  unknown168 = 0;
  updateMdlPos();
  updateEtcMdl();
  updateMatFstCallBack();
  unknown1a0 = 0;
  bool isRender = createRenderList();
  createShadowRenderList(isRender);
  if (isRender) {
    if (!(unknown168 & 8)) {
      if (m_nodeMax != 0) {
        calcOfsMat();
      }
      updateMdlUniformBlock();
      unknown168 |= 8;
    }
    updateAnimEnd(m_frameSpd * m_drMan->unknown1c8c, unknown30->unknown108, m_drResEtcPamObj);
    updateMatCallBack(unknown30->unknown108);
    updateUniformBlock(unknown30->unknown108);
    updateFlagWaveTbl();
    updateVolTexCalcUniformBlock();
    updateRimBloomCalcUniformBlock();
    updateAvatarTbl();
    updateBillTbl();
    updateDispCall();
    updateShdMdl();
    updateNomOcc();
    unknownfc |= unknown027_22;
    createDisplayList();
  } else {
    if (unknownf8 & unknown028_28) {
      createDisplayList();
    }
    unknownfc &= ~(unknown027_22 | unknown027_23);
  }
  if (m_drResMdoShdObj != nullptr && (unknownfc & unknown027_0)) {
    int index = m_drResMdoShdObj->getDecShdIdx("DECL_CLUSTERED_SHADING");
    if (index >= 0) {
      m_drResMdoShdObj->setDecShdParm(index, 1);
    }
  }
  if (unknownec != 0) {
    DrPixlPostParm *parm = m_drMan->unknown120[m_drMan->unknown1c98];
    f32 area = parm->unknownfc0 * parm->unknownfc4;
    u32 limit = static_cast<u32>(area * static_cast<f32>(m_drMan->unknown1cf8));
    if (limit == 0) {
      limit = 1;
    }
    if (unknownec >= limit) {
      unknown16b = 10;
      m_gpuRender = true;
      updateAfterImage();
      return;
    }
  }
  unknown16b--;
  if (unknown16b < 0) {
    m_gpuRender = false;
    unknown16b = 0;
  }
  updateAfterImage();
}

void DrMdoCtlNom::updateVanishEffectParams() {
  if (getVanishEffectWrk(0, 2) == nullptr) {
    return;
  }
  for (u32 i = 0; i < getVanishEffectMax(); i++) {
    MdoWrkVanishEffect *dst = getVanishEffectWrk(i, 2);
    MdoWrkVanishEffect *src = getVanishEffectWrk(i, DrMan::s_nDblStockIdx);
    if (src->unknownd4 & 1) {
      for (int j = 0; j < 5; j++) {
        dst->unknown00[j] = src->unknown00[j];
      }
    }
    if (src->unknownd4 & (1 << 1)) {
      dst->unknown40 = src->unknown40;
    }
    if (src->unknownd4 & (1 << 2)) {
      dst->unknown50 = src->unknown50;
    }
    if (src->unknownd4 & (1 << 3)) {
      for (int j = 0; j < 5; j++) {
        dst->unknown60[j] = src->unknown60[j];
      }
    }
    if (src->unknownd4 & (1 << 4)) {
      for (int j = 0; j < 5; j++) {
        dst->unknown74[j] = src->unknown74[j];
      }
    }
    if (src->unknownd4 & (1 << 5)) {
      for (int j = 0; j < 5; j++) {
        dst->unknown88[j] = src->unknown88[j];
      }
    }
    if (src->unknownd4 & (1 << 6)) {
      dst->unknown9c = src->unknown9c;
    }
    if (src->unknownd4 & (1 << 7)) {
      dst->unknowna0 = src->unknowna0;
    }
    if (src->unknownd4 & (1 << 8)) {
      dst->unknowna4 = src->unknowna4;
    }
    if (src->unknownd4 & (1 << 9)) {
      dst->unknowna8 = src->unknowna8;
    }
    if (src->unknownd4 & (1 << 10)) {
      for (int j = 0; j < 4; j++) {
        dst->unknownac[j] = src->unknownac[j];
      }
    }
    if (src->unknownd4 & (1 << 11)) {
      for (int j = 0; j < 4; j++) {
        dst->unknownbc[j] = src->unknownbc[j];
      }
    }
    // The game tests bit 8 a second time after the last copy (0x7100807388) and reads unknowna4 again for unknownd0.
    if (src->unknownd4 & (1 << 8)) {
      dst->unknownd0 = src->unknowna4;
    }
    src->unknownd4 = 0;
  }
}

void DrMdoCtlNom::updateRimBloomParams() {
  if (getRimBloomWrk(2) != nullptr) {
    unknown091 *dst = getRimBloomWrk(2);
    unknown091 *src = getRimBloomWrk(DrMan::s_nDblStockIdx);
    if (src->unknown1c & 1) {
      dst->unknown00 = src->unknown00;
    }
    if (src->unknown1c & 2) {
      dst->unknown0c = src->unknown0c;
    }
    if (src->unknown1c & 4) {
      dst->unknown10 = src->unknown10;
    }
    if (src->unknown1c & 8) {
      dst->unknown14 = src->unknown14;
    }
    src->unknown1c = 0;
  }
}

void DrMdoCtlNom::updateRimBloomCalcUniformBlock() {
  unknown091 *rim = getRimBloomWrk(2);
  if (rim == nullptr) {
    return;
  }
  grlib::CGLibDblUniformBlock *block = &(*unknown30->unknownb8)[0];
  bool isBloom = rim->unknown14 > 0.0f || rim->unknown10 > 0.0f;
  mm::Col4 *colors = static_cast<mm::Col4 *>(block->getBuff());
  if (unknown168 & 0x100) {
    f32 ratio = unknown184 + unknown184;
    ratio = ratio < 0.0f ? 0.0f : ratio;
    ratio = ratio > 1.0f ? 1.0f : ratio;
    f32 rest = 1.0f - ratio;
    if (isBloom) {
      colors[0] = mm::Col4(rest * rim->unknown00.r + ratio * 0.1f, rest * rim->unknown00.g + ratio * 0.1f, rest * rim->unknown00.b + ratio * 0.1f, 0.0f);
      colors[1] = mm::Col4(rest * rim->unknown0c + ratio * 2.0f, rest * rim->unknown10 + ratio, rest * rim->unknown14 + ratio, 0.0f);
    } else {
      colors[0] = mm::Col4(rest * 0.0f + ratio * 0.1f, rest * 0.0f + ratio * 0.1f, rest * 0.0f + ratio * 0.1f, 0.0f);
      colors[1] = mm::Col4(rest * 1.0f + ratio * 2.0f, rest * 0.0f + ratio, rest * 0.0f + ratio, 0.0f);
    }
    isBloom = true;
  } else {
    colors[0] = mm::Col4(rim->unknown00.r, rim->unknown00.g, rim->unknown00.b, 0.0f);
    colors[1] = mm::Col4(rim->unknown0c, rim->unknown10, rim->unknown14, 0.0f);
  }
  block->updateData();
  m_drResMdoShdObj->setDecShdParm(rim->unknown18, isBloom ? 1 : 2);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: writes the colors that hold the ratios of the vanish effect. The only user is DrMdoCtlNom::updateVolTexCalcUniformBlock (0x71008090ec). Written in the function,
// two registers of the ratios are exchanged; so are they with the fourth value of the last color passed by value (tried: direct stores, unrolled rows, a named local or a
// reference to it, helpers for the last color alone, about 70 forms).
static inline void setRatioColors(mm::Col4 *colors, const f32 *ratio, f32 size, const f32 &value) {
  for (int j = 0; j < 2; j++) {
    colors[2 + j] = mm::Col4(ratio[j * 4], ratio[j * 4 + 1], ratio[j * 4 + 2], ratio[j * 4 + 3]);
  }
  colors[4] = mm::Col4(ratio[8], ratio[9], size, value);
}

void DrMdoCtlNom::updateVolTexCalcUniformBlock() {
  bool isRatio = false;
  for (u32 i = 0; i < getVanishEffectMax(); i++) {
    MdoWrkVanishEffect *effect = getVanishEffectWrk(i, 2);
    if (effect == nullptr) {
      continue;
    }
    if (!isRatio) {
      isRatio = effect->unknowna4 > 0.0f;
    }
    grlib::CGLibDblUniformBlock &block = (*unknown30->unknownb0)[i];
    mm::Col4 *colors = static_cast<mm::Col4 *>(block.getBuff());
    f32 ratio[10];
    f32 sum = 0.0f;
    for (int j = 0; j < 5; j++) {
      ratio[j * 2] = effect->unknown74[j];
      ratio[j * 2 + 1] = effect->unknown60[j];
      sum += ratio[j * 2 + 1] + ratio[j * 2];
    }
    if (sum > 1.0f) {
      for (int j = 0; j < 10; j++) {
        ratio[j] /= sum;
      }
      sum = 1.0f;
    }
    mm::Vec3 max, min;
    getInitialVertexAABBMax(max, true);
    getInitialVertexAABBMin(min, true);
    mm::Vec3 diagonal = max - min;
    f32 size = effect->unknown9c * diagonal.unknown007();
    colors[0] = mm::Col4(effect->unknown40.x, effect->unknown40.y, effect->unknown40.z, effect->unknowna4);
    colors[1] = mm::Col4(effect->unknown50.x, effect->unknown50.y, effect->unknown50.z, sum);
    setRatioColors(colors, ratio, size, effect->unknowna0);
    colors[5] = mm::Col4(effect->unknown00[0].r, effect->unknown00[0].g, effect->unknown00[0].b, effect->unknown88[0]);
    colors[6] = mm::Col4(effect->unknown00[1].r, effect->unknown00[1].g, effect->unknown00[1].b, effect->unknown88[1]);
    colors[7] = mm::Col4(effect->unknown00[2].r, effect->unknown00[2].g, effect->unknown00[2].b, effect->unknown88[2]);
    colors[8] = mm::Col4(effect->unknown00[3].r, effect->unknown00[3].g, effect->unknown00[3].b, effect->unknown88[3]);
    colors[9] = mm::Col4(effect->unknown00[4].r, effect->unknown00[4].g, effect->unknown00[4].b, effect->unknown88[4]);
    block.updateData();
  }
  if (getVanishEffectMax() != 0) {
    m_drResMdoShdObj->setDecShdParm(unknown30->m_mdoWrkVanishEffect[2].unknowncc, isRatio ? 1 : 2);
  }
}

void DrMdoCtlNom::updateShdMdl() {
  if (m_drResMdoShdObj != nullptr && m_drResMdoShdObj->update(unknown30->m_drShdMdoExtTblObj)) {
    m_disp &= ~(unknown038_5 | unknown038_6);
  }
}

void DrMdoCtlNom::updateNomOcc() {
  unknown724 *occ = unknown30->unknown160;
  if (occ == nullptr) {
    return;
  }
  int count = occ->unknown18;
  if (count <= 0) {
    return;
  }
  mm::Mat44 *world = occ->unknown20;
  const unknown850 *entry = occ->unknown10;
  int visibleCount = 0;
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  u32 index = 0; // Uniform block index; the ratio is read with it as a signed int (sbfiz at 0x710080a9b0).
  for (int i = 0; i != count; i++, index++, world++, entry++) {
    if (entry->unknown42 & 1) {
      world->unknown009(entry->unknown00, unknown60[DrMan::s_nDblMemIdx][entry->unknown48]);
      world->unknown009(*world, m_matrix);
    } else {
      world->unknown009(entry->unknown00, m_matrix);
    }
    f32 distance = world->unknown004().unknown005(viewWork->unknown400);
    f32 alpha = 0.0f;
    bool isVisible = false;
    if (distance <= entry->unknown4c * entry->unknown4c) {
      isVisible = true;
      alpha = occ->unknown28[static_cast<int>(index)];
      if (alpha != 0.0f) {
        f32 length = sqrtf(distance);
        f32 fadeStart = entry->unknown4c * 0.8f;
        if (length >= fadeStart) {
          alpha = alpha * ((length - fadeStart) / (entry->unknown4c * -0.2f) + 1.0f);
        }
      }
      if (entry->unknown42 & 2) {
        mm::Vec3 facing(0.0f, 0.0f, -1.0f);
        mm::Vec3 axis = world->unknown026(facing);
        axis.unknown001();
        f32 cosine = axis.unknown005(viewWork->unknown410);
        if (cosine >= entry->unknown50) {
          f32 angle = mm::acos(cosine);
          f32 fadeAngle = entry->unknown54 * 0.3f;
          if (angle >= fadeAngle) {
            alpha = alpha * ((angle - fadeAngle) / (entry->unknown54 * -0.7f) + 1.0f);
          }
        } else {
          isVisible = false;
        }
      }
    }
    if (isVisible) {
      ML_BIT_SET(occ->unknown30, i);
      visibleCount++;
    } else {
      alpha = 0.0f;
      ML_BIT_CLEAR(occ->unknown30, i);
    }
    f32 *buff = static_cast<f32 *>((*occ->unknown00)[index].getBuff());
    *buff = alpha;
    (*occ->unknown00)[index].updateData();
    world->unknown009(*world, viewWork->unknown200);
  }
  if (visibleCount != 0) {
    unknown168 |= 4;
  }
}

// 0x710080aeb0. Sets the visible flag (bit 0 of unknown1c) of every material from its alpha (above 0.02f) and clears the view state of the model when one changed. `index` is the game's
// `ldr w9, [x9]` of s_nDblNowIdx, read before the shift and the test of m_disp (0x710080af3c: m_disp is the left operand of the `and` and `orr`); without it the shifted bit is the left operand
// (5 differing lines; the two zero movs at the loop entry are in the game's order with `isChange` declared before `i`).
void DrMdoCtlNom::createDisplayList() {
  if (unknown30->unknown30 > 0) {
    bool isChange = false;
    int i = 0;
    DrResMdoMat *mat = unknown30->m_materialRes;
    for (; i < unknown30->unknown30; i++, mat++) {
      if (mat->unknown08.a <= 0.02f) {
        if (mat->unknown1c & 1) {
          mat->unknown1c &= ~1;
          isChange = true;
        }
      } else if (!(mat->unknown1c & 1)) {
        mat->unknown1c |= 1;
        isChange = true;
      }
    }
    if (isChange) {
      m_disp &= ~(unknown038_5 | unknown038_6);
    }
  }
  s32 index = DrMan::s_nDblNowIdx;
  if (!(m_disp & (unknown038_5 << index))) {
    m_disp |= unknown038_5 << index;
  }
}

void DrMdoCtlNom::callZSortLightPrePassRender() {
  if ((unknownf8 & unknown028_3) == 0) {
    return;
  }
  nomCallRender(3);
}

void DrMdoCtlNom::callZSortNomAlphaRender() {
  if ((unknownf8 & unknown028_4) != 0) {
    nomCallRender(4);
  }
  if (m_drResMdoVtxMeshObj != nullptr) {
    m_drResMdoVtxMeshObj->alpRender();
  }
}

void DrMdoCtlNom::callZSortNomSpAlphaRender() {
  if ((unknownf8 & unknown028_5) == 0) {
    return;
  }
  nomCallRender(5);
}

void DrMdoCtlNom::callZSortGBuffRender() {
  if ((unknownf8 & unknown028_1) == 0) {
    return;
  }
  nomCallRender(1);
}

void DrMdoCtlNom::callZSortNomRefractionRender() {
  if ((unknownf8 & unknown028_2) == 0) {
    return;
  }
  nomCallRender(2);
}

void DrMdoCtlNom::callLastAlphaNomRender() {
  if ((unknownf8 & unknown028_25) == 0) {
    return;
  }
  lastAlphaCallRender();
}

void DrMdoCtlNom::callFastAlphaNomRender() {
  if ((unknownf8 & unknown028_26) == 0) {
    return;
  }
  fastAlphaCallRender();
}

void DrMdoCtlNom::callCldBackAlphaNomRender() {
  if ((unknownf8 & unknown028_27) == 0) {
    return;
  }
  cldBackAlphaCallRender();
}

void DrMdoCtlNom::nomCallRender(int pass) {
  if (m_nodeMax != 0) {
    grlib::CGLibCtlShader::setMemoryBarrierBit(1);
    if (pass == 0) {
      u32 lodFlags = m_drResMdoLodObj->unknown1c;
      if (m_drResMdoVtxMeshObj != nullptr) {
        lodFlags |= m_drResMdoVtxMeshObj->isRender();
      }
      createWeightVtx(0, unknown100, lodFlags, false);
      createWeightVtx(0, unknown100, lodFlags, true);
    } else {
      createWeightVtx(unknown135[pass], unknown100, m_drResMdoLodObj->unknown1c, false);
    }
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x21);
  }
  if (pass == 0 && (unknownf8 & unknown028_21) == 0) {
    DrAPCache *cache = m_drMan->m_drAPCache;
    beginSetup();
    cache->beginMdlZRender();
    zPrePassRender();
    cache->endMdlZRender();
  }
  unknownf4 = pass;
  unknownf2 = unknown098[pass];
  beginSetup();
  const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, top++) {
    DrResChkList **lists = &unknown190[i * 8];
    DrResChkList *list = lists[unknownf4];
    if (list != nullptr) {
      nomRender(top, list);
    }
  }
}

void DrMdoCtlNom::lastAlphaCallRender() {
  unknown002();
  const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, top++) {
    DrResChkList *list = unknown1b8->unknown20[i];
    if (list != nullptr) {
      nomRender(top, list);
    }
  }
}

void DrMdoCtlNom::fastAlphaCallRender() {
  unknown002();
  const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, top++) {
    DrResChkList *list = unknown1b8->unknown18[i];
    if (list != nullptr) {
      nomRender(top, list);
    }
  }
}

void DrMdoCtlNom::cldBackAlphaCallRender() {
  unknown002();
  const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, top++) {
    DrResChkList *list = unknown1b8->unknown28[i];
    if (list != nullptr) {
      nomRender(top, list);
    }
  }
}

void DrMdoCtlNom::callNomSetupRender() {
  if ((unknownfc & unknown027_0) && m_drResMdoMorpObj != nullptr && (m_drResMdoLodObj->unknown18 & 2)) {
    m_drResMdoMorpObj->update(unknown30, m_drResEtcPamObj);
  }
}

void DrMdoCtlNom::callZSortNomZpreePassRender() {
  if ((unknownf8 & (unknown028_20 | unknown028_21)) != (unknown028_20 | unknown028_21)) {
    return;
  }
  unknown001();
  unknown30->m_drResMdoVertex->beginVertexSetup();
  if (m_nodeMax != 0) {
    grlib::CGLibCtlShader::setMemoryBarrierBit(1);
    createWeightVtx(6, unknown100, m_drResMdoLodObj->unknown1c, false);
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x21);
  }
  zPrePassRender();
}

void DrMdoCtlNom::callZSortThicknessRenderFirst() {
  if ((unknownf8 & unknown028_6) == 0) {
    return;
  }
  unknown001();
  unknown30->m_drResMdoVertex->beginVertexSetup();
  if (m_nodeMax != 0) {
    grlib::CGLibCtlShader::setMemoryBarrierBit(1);
    createWeightVtx(5, unknown100, m_drResMdoLodObj->unknown1c, false);
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x21);
  }
  thicknessRender(true);
}

void DrMdoCtlNom::callZSortThicknessRenderSecond() {
  if ((unknownf8 & unknown028_6) == 0) {
    return;
  }
  unknown001();
  unknown30->m_drResMdoVertex->beginVertexSetup();
  if (m_nodeMax != 0) {
    grlib::CGLibCtlShader::setMemoryBarrierBit(1);
    createWeightVtx(5, unknown100, m_drResMdoLodObj->unknown1c, false);
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x21);
  }
  thicknessRender(false);
}

void DrMdoCtlNom::callZSortNomRender() {
  if ((unknownf8 & unknown028_0) == 0) {
    return;
  }
  nomCallRender(0);
  if (m_drResMdoVtxMeshObj != nullptr) {
    m_drResMdoVtxMeshObj->stmRender(m_nodeMax != 0);
  }
  if ((unknownf8 & (unknown028_11 | unknown028_12 | unknown028_13)) != 0 && unknown1a == 0 && !m_drMan->unknown1d7a) {
    DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
    if ((unknownf8 & unknown028_31) == 0 || !pixlMan->unknown7f0->m_drPixlShadowMan->clipDirShadowChk(m_center, m_length, true)) {
      pixlMan->shadowDirBegin();
      if (unknownf8 & unknown028_11) {
        pixlMan->setShadowDirRenderTarget(0);
        shadowMapDirRender(0);
      }
      if (unknownf8 & unknown028_12) {
        pixlMan->setShadowDirRenderTarget(1);
        shadowMapDirRender(1);
      }
      if (unknownf8 & unknown028_13) {
        pixlMan->setShadowDirRenderTarget(2);
        shadowMapDirRender(2);
      }
      pixlMan->shadowDirEnd();
    }
  }
}

void DrMdoCtlNom::calcMdlUniformBlock() {
  if ((unknown168 & 8) == 0) {
    if (m_nodeMax != 0) {
      calcOfsMat();
    }
    updateMdlUniformBlock();
    unknown168 |= 8;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// True when the clip test must test every plane; user DrMdoCtlNom::createRenderList (0x71008079a8), two calls. Forms tried: the expression written as the argument (1041 instructions
// against 1036), in a local before the call (1044 and 1039), and both helpers removed (1040).
static inline bool isClipForced(u32 flags, u8 isForce) { return flags != 0 || isForce != 0; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// The clip test with the plane choice evaluated first; user DrMdoCtlNom::createRenderList (0x71008079a8), two calls. Forms tried: DrResClip::clipChk called directly (1035
// instructions against 1036), with the choice in a local (1039, 1044).
static inline bool checkClip(bool isAll, DrResClip *clip, DrCalcViewWork *viewWork, const mm::Vec3 &center, const mm::Vec3 &size, f32 length) {
  return clip->clipChk(viewWork, center, size, length, isAll);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// True when a translucency flag is not set; user DrMdoCtlNom::createRenderList (0x71008079a8), two calls. Forms tried: `!isNone && ...`, `hasBit14 && ...`, the two tests nested
// under `if (hasBit14)` and `!(isNone || ...)` written out (1033 instructions against 1036).
static inline bool isSkipped(bool isNone, bool isOpaque) { return isNone || isOpaque; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// True when the value is under the limit, with the limit read first; user DrMdoCtlNom::createRenderList (0x71008079a8). Forms tried: the comparison written out in both directions
// and negated (1036 instructions, one or two blocks differ) and a local for the limit (41 rows in other registers).
static inline bool isBelow(u32 limit, u32 value) { return value < limit; }

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Sets or clears a flag; user DrMdoCtlNom::createRenderList (0x71008079a8). Forms tried: the if / else written out and the ternary (1036 instructions, one and two blocks in another
// order).
static inline void setFlag(u32 &flags, u32 bit, bool isOn) {
  if (isOn) {
    flags |= bit;
  } else {
    flags &= ~bit;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// The flags which every mdl info adds; user DrMdoCtlNom::createRenderList (0x71008079a8). The material table and the index by reference keep the first tail of the render lists in the
// game's register. Forms tried: the block written out at its call (1036 instructions with 41 rows in other registers, after about 400 forms of the locals, their scopes and the
// conditions), parameters by value and a reference to the material (41 rows each), an inline member function, which clang leaves out of line (953 instructions).
static inline void setInfoFlags(DrMdoCtlNom &ctl, const MdsMdlInfoHeader &info, const MdsMatInfoHeader *const &mats, const int &matIndex, bool isTransparent) {
  if ((info.unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_3) != 0) {
    if (isTransparent) {
      ctl.unknownf8 |= DrMdoCtlNom::unknown028_16;
    } else {
      ctl.unknownf8 |= DrMdoCtlNom::unknown028_15;
    }
  }
  if ((info.unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_5) != 0) {
    ctl.unknownf8 |= DrMdoCtlNom::unknown028_17;
    const unknown739 *volume = reinterpret_cast<const unknown739 *>(ctl.unknown30->unknown178) + info.unknown1a;
    mm::Vec3 position;
    ctl.m_matrix.unknown031(position, mm::Vec3(volume->unknown04));
    ctl.m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->setVolumePos(position);
    ctl.m_drMan->m_drMdlMan->unknown230->unknown02 = true;
  }
  if ((info.unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_25) != 0) {
    ctl.unknownf8 |= DrMdoCtlNom::unknown028_18;
  }
  if ((mats[matIndex].unknown08 & MdsMatInfoHeader::unknown030_14) != 0) {
    ctl.unknownf8 |= DrMdoCtlNom::unknown028_19;
  }
  if ((mats[matIndex].unknown04 & MdsMatInfoHeader::unknown015_23) != 0) {
    if ((info.unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_6) == 0) {
      ctl.unknownf8 |= DrMdoCtlNom::unknown028_8;
    } else {
      ctl.unknownf8 |= DrMdoCtlNom::unknown028_9;
    }
  }
}

bool DrMdoCtlNom::createRenderList() {
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  unknown724 *query = unknown30->unknown160;
  int queryCount = query != nullptr ? query->unknown18 : 0;
  if (queryCount > 0) {
    DrResQueryObj *obj = query->m_drResQueryAcc->m_drResQueryObj;
    u32 index = 0;
    for (int i = 0; i != queryCount; i++, index++) {
      f32 ratio = 0.0f;
      if (obj != nullptr && (query->unknown30[i >> 5] & (1 << (i & 0x1f))) != 0) {
        int pass = obj->getOccZPassCount();
        DrResQueryObj *next = obj->unknown30;
        obj = nullptr;
        if (next != nullptr) {
          int total = next->getOccZPassCount();
          obj = next->unknown30;
          if (pass != 0) {
            ratio = static_cast<f32>(total) / static_cast<f32>(pass);
          }
        }
      }
      query->unknown28[static_cast<int>(index)] = ratio;
    }
  }
  unknown023 *avatar = unknown30->unknown110;
  if (avatar != nullptr) {
    if ((avatar->unknown00 & 0x30000) != 0) {
      if ((avatar->unknown00 & (1 << 16)) != 0 && (avatar->unknown18[0]->unknown8c & 1) != 0) {
        avatar->unknown08[0] = &avatar->unknown18[0]->m_cGLibTextureBuffer;
        avatar->unknown00 &= ~(1 << 16);
        m_disp &= ~0x60;
      }
      if ((avatar->unknown00 & (1 << 17)) != 0 && (avatar->unknown18[1]->unknown8c & 1) != 0) {
        avatar->unknown08[1] = &avatar->unknown18[1]->m_cGLibTextureBuffer;
        avatar->unknown00 &= ~(1 << 17);
        m_disp &= ~0x60;
      }
    }
    if ((avatar->unknown00 & (1 << 18)) != 0 && (avatar->unknown30->unknown8c & 1) != 0) {
      avatar->unknown28 = &avatar->unknown30->m_cGLibTextureBuffer;
      avatar->unknown00 &= ~(1 << 18);
      m_disp &= ~0x60;
    }
  }
  if ((unknownfc & (unknown027_27 | unknown027_8)) == 0 && m_drMan->m_drCalcMan->m_drCalcClipMan->testObjectClip(m_center, m_length)) {
    unknown168 |= 0x10;
  }
  updateAnimFast(m_frameSpd * m_drMan->unknown1c8c, m_drResEtcPamObj);
  updateTimerCalc();
  int bitBytes = unknown990<32>((unknown30->unknown30 / 32) * 4 + 4);
  memset(unknown30->unknown108, 0, bitBytes);
  bool hasBit14 = false;
  bool hasWeakBit14 = false;
  bool isStocked = false;
  bool hasCldBackAlpha = false;
  bool hasLastAlpha = false;
  bool hasFastAlpha = false;
  const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, top++) {
    DrResChkList **lists = &unknown190[i << 3];
    for (int k = 0; k < 8; k++) {
      lists[k] = nullptr;
    }
    if (unknown1b8 != nullptr) {
      if (unknown1b8->m_drResMdoSortNomLastApha != nullptr) {
        unknown1b8->unknown20[i] = nullptr;
      }
      if (unknown1b8->m_drResMdoSortNomFastApha != nullptr) {
        unknown1b8->unknown18[i] = nullptr;
      }
      if (unknown1b8->m_drResMdoSortNomCldBackApha != nullptr) {
        unknown1b8->unknown28[i] = nullptr;
      }
    }
    if (unknowne0 > 0.02f && top->unknown04 > 0) {
      const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
      DrResChkList *tails[8] = {};
      DrResChkList *fastTail = nullptr;
      DrResChkList *lastTail = nullptr;
      DrResChkList *cldBackTail = nullptr;
      int infoNum = top->unknown04;
      for (int j = 0; j < infoNum; j++, info++) {
        int matIndex = info->unknown0e;
        f32 materialAlpha = unknown30->m_materialRes[matIndex].unknown08.a;
        f32 alpha = m_drResMdoAlpTbl->unknown30[info->unknown20];
        if (materialAlpha * alpha <= 0.001f) {
          continue;
        }
        const MdsMatInfoHeader *mats = unknown30->unknown28;
        f32 vanish = 0.0f;
        if (unknown30->m_mdoWrkVanishEffect != nullptr) {
          u32 effect = 0;
          if ((info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_8) != 0) {
            effect = m_drResMdoMeshObj->getParts(info->unknown16)->m_extVolumeFadeEffect;
          }
          vanish = getVanishEffectWrk(effect, 2)->unknowna4;
        }
        const bool isInvertedAlpha = m_drResMdoAlpTbl->unknown006(info->unknown20);
        bool isTransparent;
        if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_0) != 0) {
          unknownf8 |= unknown028_0;
          tails[0] = stockRenderList(lists[0], tails[0], j);
          if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_13) != 0) {
            if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_1) != 0) {
              tails[4] = stockRenderList(lists[4], tails[4], j);
              unknownf8 |= unknown028_4;
            }
          } else if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_15) != 0) {
            tails[7] = stockRenderList(lists[7], tails[7], j);
            unknownf8 |= unknown028_6;
          }
          isStocked = true;
          bool isFade = (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_14) != 0;
          bool isGlow = (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_14) != 0;
          isTransparent = false;
          if (alpha <= 0.99f && isFade) {
            hasWeakBit14 = true;
          }
          if (isFade) {
            hasBit14 = true;
          }
          if (!isInvertedAlpha && isGlow) {
            if (unknowne0 >= 0.5f && vanish < 0.5f) {
              unknown168 |= 0x20;
              tails[6] = stockRenderList(lists[6], tails[6], j);
            }
          }
        } else {
          if (isInvertedAlpha) {
            continue;
          }
          if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_3) != 0) {
            unknownf8 |= unknown028_1;
            tails[1] = stockRenderList(lists[1], tails[1], j);
            isTransparent = false;
            isStocked = true;
          } else if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_1) != 0) {
            if ((info->unknown00 & 0x4480000) == 0) {
              tails[4] = stockRenderList(lists[4], tails[4], j);
              unknownf8 |= unknown028_4;
              isStocked = true;
            } else if ((info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_19) == 0) {
              if ((info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_22) == 0) {
                cldBackTail = stockRenderList(unknown1b8->unknown28[i], cldBackTail, j);
                hasCldBackAlpha = true;
                unknownf8 |= unknown028_27;
              } else {
                fastTail = stockRenderList(unknown1b8->unknown18[i], fastTail, j);
                hasFastAlpha = true;
                unknownf8 |= unknown028_26;
              }
            } else {
              lastTail = stockRenderList(unknown1b8->unknown20[i], lastTail, j);
              hasLastAlpha = true;
              unknownf8 |= unknown028_25;
            }
            isTransparent = true;
          } else {
            isTransparent = false;
            if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_6) != 0) {
              tails[5] = stockRenderList(lists[5], tails[5], j);
              unknownf8 |= unknown028_5;
              isStocked = true;
              isTransparent = true;
            }
          }
        }
        ML_BIT_SET(unknown30->unknown108, info->unknown0e);
        if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_5) != 0) {
          unknownf8 |= unknown028_3;
          tails[3] = stockRenderList(lists[3], tails[3], j);
          isStocked = true;
        }
        if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_2) != 0) {
          unknownf8 |= unknown028_2;
          tails[2] = stockRenderList(lists[2], tails[2], j);
          isStocked = true;
        }
        setInfoFlags(*this, *info, mats, matIndex, isTransparent);
      }
    }
  }
  DrMdoSmlShadowObj *shadow = m_drMdoSmlShadowObj;
  if (shadow != nullptr) {
    if (unknowne0 <= 0.2f || (unknownfc & unknown027_10) == 0) {
      shadow->unknown28 &= ~DrMdoSmlShadowObj::FLAG_UNKNOWN_0;
    } else {
      shadow->setNodeInfo(unknowne0, unknown60[DrMan::s_nDblMemIdx], hasBit14, m_matrix, viewWork);
    }
  }
  bool isVisible = true;
  u32 occOff = unknownfc & unknown027_18;
  if ((m_disp & 2) == 0) {
    if (!occOff) {
      if (checkClip(isClipForced(unknownfc & unknown027_23, viewWork->unknown9aa), m_drResClip, viewWork, m_center, unknown140, m_length)) {
        if ((m_drResClip->unknown08 & 0x80) != 0) {
          unknownec = 0;
          isVisible = false;
        } else {
          unknownec = m_drResClip->unknown10;
          if ((m_drResClip->unknown08 & 1) != 0) {
            unknown168 |= 2;
          }
        }
      } else if ((m_drResClip->unknown08 & 1) != 0) {
        unknownec = m_drResClip->unknown10;
        unknown168 |= 2;
      } else {
        unknownec = 80000000;
      }
    } else {
      if (m_drResClip->clipChkOccOff(viewWork, m_center, m_length)) {
        unknownec = 0;
        isVisible = false;
      } else {
        unknownec = 80000000;
      }
    }
  } else if (occOff) {
    if (m_drResClip->clipChkOccOff(viewWork, m_center, m_length)) {
      unknownec = 0;
      isVisible = false;
    } else {
      unknownec = 80000000;
    }
  } else {
    if (checkClip(isClipForced(unknownfc & unknown027_23, viewWork->unknown9aa), m_drResClip, viewWork, m_center, unknown140, m_length)) {
      unknownec = 0;
      isVisible = false;
      if ((m_drResClip->unknown08 & 0x80) == 0) {
        if ((m_drResClip->unknown08 & 1) != 0) {
          unknown168 |= 2;
        }
        isVisible = (unknownfc & unknown027_16) != 0;
      }
      if (!isVisible) {
        m_gpuRender = false;
        unknown16b = 0;
      }
    } else if ((m_drResClip->unknown08 & 1) != 0) {
      unknownec = m_drResClip->unknown10;
      unknown168 |= 2;
    } else {
      unknownec = 80000000;
    }
  }
  oneTextureStream();
  if (!isVisible) {
    return false;
  }
  if (unknowne0 <= 0.02f || (unknown168 & 0x10) != 0 || (unknownfc & unknown027_0) == 0) {
    return false;
  }
  setFlag(unknownfc, unknown027_23, viewWork->unknown9aa);
  const bool isNone = !hasBit14;
  if (!isSkipped(isNone, !((unknowne0 < 1.0f) || hasWeakBit14))) {
    unknownf8 |= unknown028_24;
  }
  if (!isSkipped(isNone, (unknownfc & unknown027_8) != 0)) {
    if (isBelow(static_cast<u32>(m_drMan->unknown1ce0[m_drMan->unknown1ccc] * 1000), unknownec) || !m_drMan->unknown1cc2) {
      if ((unknownf8 & unknown028_24) != 0) {
        unknownf8 |= unknown028_22;
      }
    } else {
      unknownf8 |= unknown028_21 | unknown028_22;
    }
  }
  if (unknown30->m_mdoWrkVanishEffect != nullptr) {
    for (u32 i = 0; i < getVanishEffectMax(); i++) {
      if (getVanishEffectWrk(i, 2)->unknowna4 > 0.0f) {
        unknownf8 &= ~unknown028_22;
        break;
      }
    }
  }
  if ((unknownfc & unknown027_22) == 0) {
    unknown168 |= 0x200;
  }
  if ((unknownfc & unknown027_12) != 0) {
    unknownf8 |= unknown028_20;
  }
  if ((unknownf8 & unknown028_22) == 0) {
    if ((unknownfc & unknown027_11) != 0) {
      m_disp &= ~0x60;
    }
    unknownfc &= ~unknown027_11;
  } else {
    unknownf8 |= unknown028_20;
    if ((unknownfc & unknown027_11) == 0) {
      m_disp &= ~0x60;
    }
    unknownfc |= unknown027_11;
  }
  if ((unknownf8 & unknown028_24) == 0) {
    if ((unknownfc & unknown027_19) != 0) {
      m_disp &= ~0x60;
      unknownfc &= ~unknown027_19;
    }
  } else if ((unknownfc & unknown027_19) == 0) {
    m_disp &= ~0x60;
    unknownfc |= unknown027_19;
  }
  bool isChanged = false;
  if (isStocked) {
    unknownf8 |= unknown028_7;
    if ((m_disp & 4) == 0) {
      DrMdoZSortMan *zSortMan = m_drMan->m_drMdlMan->unknown218;
      if ((unknownfc & unknown027_8) != 0) {
        zSortMan->setViewLast(m_drResMdoSortNom);
      } else {
        zSortMan->setViewWorldPos(m_drResMdoSortNom, m_center);
      }
    }
    isChanged = true;
  }
  if (hasLastAlpha) {
    m_drMan->m_drMdlMan->unknown218->setViewWorldPosLastAlpha(unknown1b8->m_drResMdoSortNomLastApha, m_center);
    isChanged = true;
  }
  if (hasFastAlpha) {
    m_drMan->m_drMdlMan->unknown218->setViewWorldPosFastAlpha(unknown1b8->m_drResMdoSortNomFastApha, m_center);
    isChanged = true;
  }
  if (hasCldBackAlpha) {
    m_drMan->m_drMdlMan->unknown218->setViewCloudBack(unknown1b8->m_drResMdoSortNomCldBackApha);
    isChanged = true;
  }
  m_drMan->m_drMdlMan->unknown230->unknown0c = isChanged;
  return true;
}

// Fills the model uniform block (0x710080d468): the model view matrix is the rotation part of the model matrix times the view, with the translation of the model position through the view.
void DrMdoCtlNom::updateMdlUniformBlock() {
  DrCalcViewWork *view = m_drMan->m_drCalcMan->m_drCalcViewWork;
  grlib::CGLibTriUniformBlock *block = &(*unknown30->unknowna0)[0];
  f32 *buff = static_cast<f32 *>(block->getBuff());
  mm::Vec3 position = (unknownc0 - view->unknown400) + m_offsetPos;
  mm::Vec3 translation = view->unknown80.unknown023(position);
  mm::Mat44 matrix(m_matrix);
  matrix.setTrans(mm::Vec3(0.0f, 0.0f, 0.0f));
  mm::Mat44 modelView;
  modelView.unknown009(matrix, view->unknown80);
  modelView.setTrans(translation);
  mm::Mat44 viewProj;
  // The projection is selected through a pointer: `flag ? a : b` and the ternary on references give the game's csel with the other polarity.
  const mm::Mat44 *proj = &view->unknown380;
  if ((unknownf8 & unknown028_19) == 0) {
    proj = &view->unknown180;
  }
  viewProj.unknown009(modelView, *proj);
  f32 params[4] = {0.0f, 0.0f, 0.0f, 0.0f};
  params[0] = unknowne0;
  params[1] = unknowne8;
  grlib::ShdMat44TransposeMat44(buff, viewProj);
  grlib::ShdMat44TransposeMat34(buff + 0x10, m_matrix);
  grlib::ShdMat44TransposeMat34(buff + 0x1c, modelView);
  grlib::ShdF32SetVec4(buff + 0x28, params);
  block->updateData();
  if (!(unknownfc & unknown027_26)) {
    buff = static_cast<f32 *>(block->getOldBuff());
    grlib::ShdMat44TransposeMat44(buff, viewProj);
    grlib::ShdMat44TransposeMat34(buff + 0x10, m_matrix);
    grlib::ShdMat44TransposeMat34(buff + 0x1c, modelView);
    grlib::ShdF32SetVec4(buff + 0x28, params);
    block->updateOldData();
  }
  if (m_drResMdoMeshObj != nullptr) {
    m_drResMdoMeshObj->updateUniforom(unknown30->unknowna0, (unknownfc & unknown027_26) == 0);
  }
}

void DrMdoCtlNom::shadowMapDirRender(int index) {
  m_drMan->m_drPixlMan->setupShadowUnifrom(index);
  unknown001();
  unknown30->m_drResMdoVertex->beginVertexSetup();
  const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, top++) {
    DrResChkList **lists = &unknown190[i * 8];
    DrResChkList *list = lists[6];
    if (list != nullptr) {
      const MdsMdlInfoHeader *infos = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
      s16 nodeMax = m_nodeMax;
      for (;;) {
        const MdsMdlInfoHeader *info = &infos[list->unknown00];
        DrResMdoMeshParts *parts;
        bool isParts = false;
        if ((info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_8) != 0) {
          parts = m_drResMdoMeshObj->getParts(info->unknown16);
          isParts = (parts->unknown28 & DrResMdoMeshParts::FLAG_UNKNOWN_0) != 0;
        }
        if (!isParts) {
          partsShadowDirRender(info, 0, info->unknown1c + (nodeMax != 0));
        } else {
          partsShadowDirRender(info, parts->unknown38, 0);
        }
        u32 next = list->unknown02;
        if (next == 0) {
          break;
        }
        list = &unknown198[next - 1];
      }
    }
  }
}

void DrMdoCtlNom::shadowCacheOnlyRender() {
  if ((unknownf8 & unknown028_28) == 0 || (unknownf8 & (unknown028_11 | unknown028_12 | unknown028_13)) == 0) {
    return;
  }
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  if ((unknownf8 & unknown028_31) != 0 && !pixlMan->unknown7f0->m_drPixlShadowMan->clipDirShadowChk(m_center, m_length, true)) {
    return;
  }
  if (unknown1a != 0 || m_drMan->unknown1d7a) {
    return;
  }
  calcMdlUniformBlock();
  updateFlagWaveTbl();
  if (m_nodeMax != 0) {
    grlib::CGLibCtlShader::setMemoryBarrierBit(1);
    createWeightVtx(0, unknown100, m_drResMdoLodObj->unknown1c, false);
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x21);
  }
  pixlMan->shadowDirBegin();
  if (unknownf8 & unknown028_11) {
    pixlMan->setShadowDirRenderTarget(0);
    shadowMapDirRender(0);
  }
  if (unknownf8 & unknown028_12) {
    pixlMan->setShadowDirRenderTarget(1);
    shadowMapDirRender(1);
  }
  if (unknownf8 & unknown028_13) {
    pixlMan->setShadowDirRenderTarget(2);
    shadowMapDirRender(2);
  }
  pixlMan->shadowDirEnd();
}

void DrMdoCtlNom::shadowRender() {
  if ((unknown168 & 0x20) == 0 || (unknownfc & unknown027_0) == 0) {
    return;
  }
  DrPixlShadowObj *shadow = m_drMan->m_drPixlMan->m_drPixlShadowObj;
  if ((unknown168 & 0x40) == 0 && shadow->unknown4c == 1) {
    return;
  }
  bool isShadow;
  if ((unknownfc & unknown027_8) == 0) {
    isShadow = shadow->m_drLightObj->isCharShadow();
  } else {
    isShadow = shadow->m_drLightObj->isBaseMapShadow();
  }
  if (!isShadow || shadow->clipTypeChk(m_center, m_length) == 0) {
    return;
  }
  calcMdlUniformBlock();
  updateFlagWaveTbl();
  if (m_nodeMax != 0) {
    grlib::CGLibCtlShader::setMemoryBarrierBit(1);
    createWeightVtx(0, unknown100, m_drResMdoLodObj->unknown1c, false);
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x21);
  }
  shadow->renderSetup();
  unknownf4 = 6;
  unknownf2 = 0;
  unknown001();
  unknown30->m_drResMdoVertex->beginVertexSetup();
  if (shadow->unknown4c == 1) {
    unknown178 |= 4;
  }
  const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, top++) {
    DrResChkList **lists = &unknown190[i * 8];
    DrResChkList *list = lists[unknownf4];
    if (list != nullptr) {
      shwRender(top, list);
    }
  }
}

// The mesh parts lookup repeats shwRender and thicknessRender (ruling 8): through a shared static helper those two still match, while this function keeps its 144 instructions with another target
// for the empty list branch (clang then forwards unknown30 to the loop test and skips the reload of 0x710080e4b8).
void DrMdoCtlNom::zPrePassRender() {
  unknown17a = -1;
  unknownf2 = 0;
  int hasNode = m_nodeMax != 0;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  bool isEtcSkip;
  if (!postParm->unknown2c0 || unknowne4 < postParm->unknown2d0) {
    isEtcSkip = true;
  } else {
    isEtcSkip = false;
  }
  const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, top++) {
    DrResChkList *list = unknown190[i * 8];
    if (list != nullptr) {
      const MdsMdlInfoHeader *infos = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
      for (;;) {
        const MdsMdlInfoHeader *info = &infos[list->unknown00];
        bool isTarget = (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_14) && !(info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_15);
        if (isTarget) {
          u32 vanishIndex = 0;
          if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_8) {
            vanishIndex = m_drResMdoMeshObj->getParts(info->unknown16)->m_extVolumeFadeEffect;
          }
          if (!(getVanishEffectMax() > vanishIndex && getVanishEffectWrk(vanishIndex, 2)->unknowna4 > 0.0f)) {
            bool isDraw = (unknownfc & unknown027_11) != 0 || (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_15) != 0;
            if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_23) {
              if (isEtcSkip) {
                isDraw = false;
              } else if (m_drResMdoAlpTbl->unknown004(info->unknown20) < 1.0f) {
                isDraw = false;
              }
            }
            if ((info->unknown00 & (MdsMdlInfoHeader::FLAG_UNKNOWN_15 | MdsMdlInfoHeader::FLAG_UNKNOWN_16)) != MdsMdlInfoHeader::FLAG_UNKNOWN_16 && isDraw) {
              DrResMdoMeshParts *parts = nullptr;
              bool isParts = false;
              if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_8) {
                parts = m_drResMdoMeshObj->getParts(info->unknown16);
                isParts = (parts->unknown28 & DrResMdoMeshParts::FLAG_UNKNOWN_0) != 0;
              }
              if (!isParts) {
                partsZPrePassRender(info, 0, hasNode, m_drResMdoAlpTbl, info->unknown20);
              } else {
                partsZPrePassRender(info, parts->unknown38, 0, m_drResMdoAlpTbl, info->unknown20);
              }
            }
          }
        }
        u32 next = list->unknown02;
        if (next == 0) {
          break;
        }
        list = &unknown198[next - 1];
      }
    }
  }
}

// 0x710080eac4. The shadow pass of one top header: partsShadowRender of every info of the list. The last argument is the game's `sbfx w8, w10, #2, #1; and w21, w8, #0xf` (0x710080eb04) of the
// byte at 0x178: `mask = 0; if (flag) mask += 0xf;` gives it as `index += 0xc` does in DrMdoCtl's shadow index helper (a ternary gives csel). `infos`, `hasNode` and `mask` are declared in the
// order of the game's loads (this->unknown30 and top at 0x710080eadc, the byte at 0x178, the node count at 0x180); the five other orders do not match (6 to 18 differing lines, measured).
void DrMdoCtlNom::shwRender(const MdsMdlTopHeader *top, DrResChkList *list) {
  const MdsMdlInfoHeader *infos = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
  int hasNode = m_nodeMax != 0;
  int mask = 0;
  if (unknown178 & 4) {
    mask += 0xf;
  }
  for (;;) {
    const MdsMdlInfoHeader *info = &infos[list->unknown00];
    DrResMdoMeshParts *parts = nullptr;
    bool isParts = false;
    if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_8) {
      parts = m_drResMdoMeshObj->getParts(info->unknown16);
      isParts = (parts->unknown28 & DrResMdoMeshParts::FLAG_UNKNOWN_0) != 0;
    }
    if (!isParts) {
      partsShadowRender(info, 0, info->unknown1c + hasNode, mask);
    } else {
      partsShadowRender(info, parts->unknown38, 0, mask);
    }
    u32 next = list->unknown02;
    if (next == 0) {
      break;
    }
    list = &unknown198[next - 1];
  }
}

void DrMdoCtlNom::dispOffUpdate() {
  unknownf8 = 0;
  unknown168 = 0;
  unknownec = 0;
  m_gpuRender = false;
  unknown16b = 0;
  unknowne4 = 0.0f;
  stmResSetup();
  oneTextureStream();
  if (m_drResEtcPamObj != nullptr) {
    m_drResEtcPamObj->update();
  }
  if (m_drResMdoLight != nullptr) {
    m_drResMdoLight->update(unknown60[DrMan::s_nDblMemIdx], m_matrix, m_drResEtcPamObj, 0.0f);
  }
  updateVanishEffectParams();
  updateRimBloomParams();
  if (m_drResEtcPamObj != nullptr) {
    m_drResEtcPamObj->callback(m_drResMdoMeshObj, unknown30->m_mdoWrkVanishEffect);
  }
  if (m_drResMdoMeshObj != nullptr) {
    m_drResMdoMeshObj->updateDisplayCheck(false);
  }
  if (m_drMdoSmlShadowObj != nullptr) {
    m_drMdoSmlShadowObj->unknown28 &= 0xfffe;
  }
  if (unknown210 != nullptr) {
    unknown210->setCallDisp(false);
  }
  m_drResClip->unknown08 = (m_drResClip->unknown08 & 0xffffff81) | 0xe;
  unknownfc &= ~(unknown027_22 | unknown027_23 | unknown027_26);
  updateAfterImage();
}

void DrMdoCtlNom::updateAfterImage() {
  if (unknown218 != nullptr && unknown218->isReleaseCall()) {
    delete unknown218;
    unknown218 = nullptr;
  }
  if (unknown220[DrMan::s_nDblMemIdx] != nullptr) {
    MTL_SAFE_DELETE(unknown218);
    unknown218 = unknown220[DrMan::s_nDblMemIdx];
    unknown220[DrMan::s_nDblMemIdx] = nullptr;
  }
  if (unknown218 != nullptr) {
    unknown218->update(this, m_frameSpd * m_drMan->unknown1c8c);
  }
}

void DrMdoCtlNom::createAfterImage(f32 count, f32 span, f32 fade, const mm::Col3 &headColor, f32 headAlpha, f32 headEmissive, f32 headScale, const mm::Col3 &tailColor, f32 tailAlpha, f32 tailEmissive,
                                   f32 tailScale) {
  if (unknown218 != nullptr) {
    unknown218->releaseCall();
  }
  DrMdoNomAfterImage *image = new (DrMan::getIns()->unknown0c) DrMdoNomAfterImage();
  image->create(this, count, span, fade, headColor, headAlpha, headEmissive, headScale, tailColor, tailAlpha, tailEmissive, tailScale);
  unknown220[DrMan::s_nDblStockIdx] = image;
}

void DrMdoCtlNom::releaseAfterImage() {
  if (unknown218 != nullptr) {
    unknown218->releaseCall();
  }
  if (unknown220[DrMan::s_nDblMemIdx] != nullptr) {
    unknown220[DrMan::s_nDblMemIdx]->releaseCall();
  }
  MTL_SAFE_DELETE(unknown220[DrMan::s_nDblStockIdx]);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: tells whether a mdl info of the thickness pass is not hidden by its vanish effect.
// Its user, thicknessRender (0x710080eb90), has the game's code only with this helper. Written in the loop, GVN moves the reload of unknown30 that ends the outer loop onto the exit edge of the inner
// loop (load PRE), one instruction after the game's, which reloads in the join of both edges. GVN refuses that move when the first predecessor of the block that reads the next list entry is not a
// call; with the helper the inliner and SimplifyCFG create the edge of the not-thickness skip after the edges of the two calls, which makes it the first one. Tried without the helper: the test as one
// condition, nested ifs, an empty else, `!(a || b)`, the locals of the calls declared outside the if, `continue` in a for or do-while loop (adds a null check of the next entry), an `int` flag (ldr
// and ubfx instead of ldrb and lsr), and the vanish effect alone in the helper.
static bool isThicknessVisible(DrMdoCtlNom *mdl, bool isThickness, u32 vanishIndex) {
  return isThickness && !(mdl->getVanishEffectMax() > vanishIndex && mdl->getVanishEffectWrk(vanishIndex, 2)->unknowna4 > 0.43f);
}

void DrMdoCtlNom::thicknessRender(bool isFirst) {
  unknown17a = -1;
  unknownf2 = 0;
  int hasNode = m_nodeMax != 0;
  const MdsMdlTopHeader *top = unknown30->m_mdsMdlTopHeader;
  for (int i = 0; i < unknown30->unknown170; i++, top++) {
    DrResChkList **lists = &unknown190[i * 8];
    DrResChkList *list = lists[7];
    if (list != nullptr) {
      const MdsMdlInfoHeader *infos = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
      for (;;) {
        const MdsMdlInfoHeader *info = &infos[list->unknown00];
        bool isThickness = false;
        if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_14) {
          isThickness = (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_15) != 0;
        }
        u32 vanishIndex = 0;
        if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_8) {
          vanishIndex = m_drResMdoMeshObj->getParts(info->unknown16)->m_extVolumeFadeEffect;
        }
        if (isThicknessVisible(this, isThickness, vanishIndex)) {
          DrResMdoMeshParts *parts = nullptr;
          bool isParts = false;
          if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_8) {
            parts = m_drResMdoMeshObj->getParts(info->unknown16);
            isParts = (parts->unknown28 & DrResMdoMeshParts::FLAG_UNKNOWN_0) != 0;
          }
          if (!isParts) {
            partsThicknessRender(info, 0, hasNode, m_drResMdoAlpTbl, info->unknown20, isFirst);
          } else {
            partsThicknessRender(info, parts->unknown38, 0, m_drResMdoAlpTbl, info->unknown20, isFirst);
          }
        }
        u32 next = list->unknown02;
        if (next == 0) {
          break;
        }
        list = &unknown198[next - 1];
      }
    }
  }
}

void DrMdoCtlNom::createShadowRenderList(bool isFirst) {
  if (unknownfc & unknown027_8) {
    return;
  }
  if ((unknown168 & 0x30) != 0x20) {
    return;
  }
  DrPixlShadowMan *shadowMan = m_drMan->m_drPixlMan->unknown7f0->m_drPixlShadowMan;
  if (!(unknownfc & unknown027_0)) {
    return;
  }
  if (unknowne0 <= 0.2f) {
    return;
  }
  if (unknown1a != 0) {
    shadowMan->setAddObjPos(m_center, m_length);
  } else {
    unknownf8 |= m_drMan->m_drPixlMan->m_drPixlShadowCacheMan->clipDirShadowChk(m_center, m_length, isFirst);
    if (unknownf8 != 0) {
      if (shadowMan->setAddObjPos(m_center, m_length)) {
        unknownf8 |= unknown028_31;
      }
    }
    if (!(unknownfc & unknown027_20)) {
      if (m_length <= 20.0f) {
        unknownf8 &= ~unknown028_13;
      }
      if (m_length <= 2.0f) {
        unknownf8 &= ~unknown028_12;
      }
    } else {
      unknownf8 &= ~(unknown028_12 | unknown028_13);
      if (!isFirst) {
        unknownf8 &= ~(unknown028_11 | unknown028_12 | unknown028_13);
      }
    }
    if ((unknownf8 & (unknown028_11 | unknown028_12 | unknown028_13)) != 0 && !isFirst) {
      unknownf8 |= unknown028_28;
    }
  }
  if (shadowMan->setSptCalcPos(m_center, m_length)) {
    unknown168 |= 0x40;
  }
}

void DrMdoSmlShadowObj::setNodeInfo(f32, const mm::Mat44 *matrices, int, const mm::Mat44 &viewMatrix, const DrCalcViewWork *viewWork) {
  const unknown002 *header = unknown10;
  unknown28 &= ~FLAG_UNKNOWN_0;
  const u32 nodeOfs = header->unknown04;
  // The game reads unknown10 a second time here, after the flag store.
  const unknown964 *node = reinterpret_cast<const unknown964 *>(reinterpret_cast<size_t>(unknown10) + nodeOfs);
  int size = header->unknown00 * 0x30;
  size += (32 - size % 32) % 32;
  memset(unknown18, 0, size);
  for (int i = 0; i < static_cast<s32>(unknown10->unknown00); i++, node++) {
    mm::Vec3 center;
    mm::Mat44 matrix;
    matrix.unknown009(matrices[node->unknown02], viewMatrix);
    mm::Vec3 position = matrix.unknown004();
    mm::Vec3 axis = mm::unknown019(matrix, mm::Vec3(0.0f, 0.0f, 1.0f));
    f32 scale = axis.unknown007();
    f32 radius = scale * node->unknown14;
    f32 offset = scale * (node->unknown10 + node->unknown08);
    mm::Vec3 shift = mm::Vec3(0.0f, -1.0f, 0.0f) * offset;
    center = shift;
    center += position;
    mm::Vec3 delta = center - viewWork->unknown400;
    f32 distance = delta.unknown005(delta);
    f32 extent = scale * node->unknown08;
    if (!(radius * radius < distance) && viewWork->m_drCalcClipWorkViewPlane.clipTest(center, offset)) {
      unknown28 |= DrMdoSmlShadowObj::FLAG_UNKNOWN_0;
      mm::Vec3 relative = position - viewWork->unknown400;
      mm::Vec3 viewPosition = mm::unknown019(viewWork->unknown40, relative);
      mm::Vec3 viewShift = mm::unknown019(viewWork->unknown40, shift);
      f32 inner = radius * 0.85f;
      if (distance > inner * inner) {
        unknown20[i].unknown2c = (1.0f - (sqrtf(distance) - inner) / (radius - inner)) * node->unknown0c;
      } else {
        unknown20[i].unknown2c = node->unknown0c;
      }
      unknown20[i].unknown20 |= 1;
      unknown20[i].unknown24 = extent;
      unknown20[i].unknown28 = offset;
      unknown20[i].unknown00 = viewPosition;
      unknown20[i].unknown10 = viewShift;
    }
  }
}

void DrMdoCtlNom::nomRender(const MdsMdlTopHeader *top, DrResChkList *list) {
  const MdsMdlInfoHeader *infos = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  f32 alpha = unknowne0;
  bool isFar = false;
  if (postParm->unknown2c0) {
    isFar = true;
    if (unknowne4 < postParm->unknown2d0) {
      isFar = false;
    }
  }
  for (;;) {
    const MdsMdlInfoHeader *info = &infos[list->unknown00];
    u32 vanishIndex = 0;
    if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_8) {
      vanishIndex = m_drResMdoMeshObj->getParts(info->unknown16)->m_extVolumeFadeEffect;
    }
    bool isVanish = false;
    if (getVanishEffectMax() > vanishIndex && getVanishEffectWrk(vanishIndex, 2)->unknowna4 > 0.0f) {
      isVanish = true;
    }
    bool isRender = true;
    if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_23) {
      if (!isFar) {
        isRender = false;
      } else {
        f32 ratio = m_drResMdoAlpTbl->unknown004(info->unknown20);
        if (isVanish || ratio < 1.0f) {
          isRender = false;
        }
      }
    }
    if (isRender) {
      bool isAlpha = false;
      if (unknownf4 == 0) {
        isAlpha = m_drResMdoAlpTbl->unknown006(info->unknown20);
      }
      if (isVanish) {
        unknownf8 |= unknown028_23;
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_8) {
        DrResMdoMeshParts *parts = m_drResMdoMeshObj->getParts(info->unknown16);
        if (!(parts->unknown28 & DrResMdoMeshParts::FLAG_UNKNOWN_0)) {
          partsDefRender(info, 0, parts->m_extVolumeFadeEffect, isAlpha);
        } else {
          s16 savedPass = unknownf2;
          unknownf2 = 2;
          partsDefRender(info, parts->unknown38, parts->m_extVolumeFadeEffect, isAlpha);
          unknownf2 = savedPass;
        }
      } else {
        partsDefRender(info, 0, 0, isAlpha);
      }
      if (isVanish) {
        unknownf8 &= ~unknown028_23;
      }
    }
    u32 next = list->unknown02;
    if (next == 0) {
      break;
    }
    list = &unknown198[next - 1];
  }
  unknowne0 = alpha;
}

} // namespace ml
