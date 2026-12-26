#include "dr/dr_mdo_ctl.h"

#include <math.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdo_ctl_mpf_work.h"
#include "dr/dr_mdo_ctl_nom.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_mdo_shd_set.h"
#include "dr/dr_mdo_vertex_man.h"
#include "dr/dr_pixl_occ_query.h"
#include "dr/dr_res_bit_tbl.h"
#include "dr/dr_res_etc_uniform_obj.h"
#include "dr/dr_res_mdo_alp_tbl.h"
#include "dr/dr_res_mdo_inst_anm_obj.h"
#include "dr/dr_res_mdo_pos.h"
#include "dr/dr_res_mdo_vertex.h"
#include "dr/dr_res_mpf_sampler.h"
#include "dr/dr_res_occ_uniform_obj.h"
#include "dr/dr_res_query_acc.h"
#include "dr/dr_res_shd.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_man.h"
#include "dr/dr_shd_mdo_dec_ext_tbl.h"
#include "dr/dr_shd_mdo_ext_tbl_obj.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_one_uniform_block.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_tri_uniform_block.h"
#include "grlib/cglib_uniform_array.h"
#include "grlib/cglib_vtx_stm_out.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"

namespace grlib {
class CGLibVtxVertex;
} // namespace grlib

namespace ml {

// 0x71007f0b0c, 65 instructions: DrMdoSetup's constructor (DrMdoAnim, DrMdoNode, DrMdoMat) inlined, then the vtable of DrMdoCtl.
DrMdoCtl::DrMdoCtl(int viewNum) : DrMdoSetup(viewNum) {}

inline void DrMdoCtl::unknown004(int index) { m_drShdMdoDecExtTbl = unknown30->m_drShdMdoExtTblObj->m_drShdMdoDecExtTbl + index; }

inline void DrMdoCtl::unknown005(const MdsMdlInfoHeader *info) {
  if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_13) {
    unknown30->m_drResMdoVertex->render(info->unknown0c);
  } else {
    unknown30->m_drResMdoVertex->render(info->unknown0a);
  }
}

void DrMdoCtl::bindShader(int index) {
  if (unknown17c == index) {
    unknown178 &= ~1;
    return;
  }
  unknown17c = index;
  unknown178 |= 1;
  unknown004(index);
  m_drShdMdoDecExtTbl->bindShader();
}

u32 DrMdoCtl::getShdIdx(u32 &uniformIndex, const MdsMatShaderTbl *table, int count) {
  uniformIndex = table->unknown06;
  u32 index = table->unknown00;
  const MdsMatShaderTbl *entry = table;
  for (int i = 0; i < count; i++, entry++) {
    if (unknownf2 == entry->unknown04) {
      uniformIndex = entry->unknown06;
      return entry->unknown00;
    }
  }
  return index;
}

void DrMdoCtl::updateMdl() {
  if (unknown168 & 8) {
    unknownfc |= 0x4000000;
  } else {
    unknownfc &= ~0x4000000;
  }
  unknownf8 = 0;
  unknown168 = 0;
  updateMdlPos();
}

void DrMdoCtl::beginSetup() {
  unknown001();
  unknown30->m_drResMdoVertex->beginVertexSetup();
}

void DrMdoCtl::beginSeamSetup() { beginMatInfo(); }

void DrMdoCtl::changeSeamBaseMapMdlInfo() {
  changeSeamMatInfo();
  unknown30->m_drResMdoVertex->beginVertexSetup();
}

DrResChkList *DrMdoCtl::stockRenderList(DrResChkList *&head, DrResChkList *prev, u32 mdlIndex) {
  DrResChkList *entry = &unknown198[unknown1a0];
  if (prev != nullptr) {
    prev->unknown02 = unknown1a0 + 1;
  }
  if (head == nullptr) {
    head = entry;
  }
  entry->unknown00 = mdlIndex;
  entry->unknown02 = 0;
  unknown1a0++;
  return entry;
}

void DrMdoCtl::partsBaseMdlRender(const MdsMdlInfoHeader *header) {
  unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
  unknown30->m_drResMdoVertex->render(header->unknown0a);
}

const mm::Mat44 &DrMdoCtl::getMatrix() const { return m_matrix; }

void DrMdoCtl::setMatrix(const mm::Mat44 &matrix) { m_matrix = matrix; }

void DrMdoCtl::setOffsetPos(const mm::Vec3 &position) { m_offsetPos = position; }

void DrMdoCtl::partsInstanceThicknessBillRender(const MdoInstancePrePassArg &) {}

// Inferred role: selects the shadow shader index of a material from its flags and the shadow kind (shaderParam1), and clears shaderParam0 for the kinds that take no parameter; shared by
// partsShadowRender and partsShadowDirRender, whose selection is the same (1.0.0: 0x71007f4138, 100 instructions, and 0x71007f4324, 96); original name unknown. Written out in each function both
// match as well (100 and 96 instructions), and so do they with this helper, the form used (P4; ruling 8 needs a failed call form). The index of the plain material arm is built `index = 0; if (bit 13)
// index += 0xc;`, which gives the game's `sbfx; and #0xc` (0x71007f4204) where `bit ? 0xc : 0` gives tst/csel. The flag of bit 3 is read once in the arm of bit 2 (`and w9, w8, #8` before the test
// of shaderParam1, 0x71007f41ec): the two arms below it share the and, as written with a local; without it the arms test the bit separately (tbnz, ubfx).
static int unknown071(u32 flags, int &shaderParam0, int shaderParam1) {
  int index;
  if (!(flags & MdsMatInfoHeader::unknown015_2)) {
    if (shaderParam1 == 0) {
      index = 0;
      if (flags & MdsMatInfoHeader::unknown015_13) {
        index += 0xc;
      }
    } else {
      shaderParam0 = 0;
      index = 6;
    }
  } else {
    u32 bit3 = flags & MdsMatInfoHeader::unknown015_3;
    if (shaderParam1 == 0) {
      if (!bit3) {
        index = (flags & MdsMatInfoHeader::unknown015_13) ? 0xd : 1;
      } else {
        index = (flags & MdsMatInfoHeader::unknown015_13) ? 0xe : 2;
      }
    } else {
      shaderParam0 = 0;
      index = (bit3 >> 3) + 7;
    }
  }
  return index;
}

// 1.0.0: 0x71007f4138, 100 instructions. The shader list is read before the flags (0x71007f41b8).
void DrMdoCtl::partsShadowRender(const MdsMdlInfoHeader *header, int shaderParam0, int shaderParam1, int shaderParam2) {
  const MdsMatInfoHeader *mat = unknown30->unknown28 + header->unknown0e;
  unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
  if (unknown17e != header->unknown0e) {
    DrAPCache *apCache = m_drMan->m_drAPCache;
    unknown17e = header->unknown0e;
    apCache->setupCulling(static_cast<DrApCullType>(mat->unknown2a));
  }
  DrShdDataList *list = m_drMan->m_drShdMan->m_drShdDataList;
  int index = unknown071(mat->unknown04, shaderParam0, shaderParam1);
  setupShadowShader(list, index + shaderParam2, mat, shaderParam0, header->unknown0e);
  if (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_24) {
    unknown30->m_drResMdoVertex->setMofBlendVertexBind(unknown30->unknowna8, header->unknown08, 2);
  }
  unknown005(header);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// DrMdoSetup::setupShadowShader with an unsigned index; user DrMdoCtl::partsShadowDirRender (1.0.0: 0x71007f4324), whose table lookup is zero extended (uxtw), against the sign extension
// of setupShadowShader (0x71007f42c8, sxtw). Forms tried: setupShadowShader(list, index, ...) with an int or u32 index (96 instructions, sxtw); the body written out in the function (96, the
// header's 0x0e load after the table load, the game's before).
inline void setupShadowShaderUnsigned(DrMdoSetup *setup, DrShdDataList *list, u32 index, const MdsMatInfoHeader *header, int uniformIndex, int unused) {
  DrMdoShdSetShadow shdSet;
  shdSet.m_drMdoSetup = setup;
  (shdSet.*DrMdoShdSetShadow::s_pShwMaterial[index])(index, header, uniformIndex, unused, list);
}

void DrMdoCtl::partsShadowDirRender(const MdsMdlInfoHeader *header, int shaderParam0, int shaderParam1) {
  const MdsMatInfoHeader *mat = unknown30->unknown28 + header->unknown0e;
  unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
  if (unknown17e != header->unknown0e) {
    DrAPCache *apCache = m_drMan->m_drAPCache;
    unknown17e = header->unknown0e;
    apCache->setupCulling(static_cast<DrApCullType>(mat->unknown2a));
  }
  DrShdDataList *list = m_drMan->m_drShdMan->m_drShdDataList;
  int index = unknown071(mat->unknown04, shaderParam0, shaderParam1);
  setupShadowShaderUnsigned(this, list, index, mat, shaderParam0, header->unknown0e);
  if (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_24) {
    unknown30->m_drResMdoVertex->setMofBlendVertexBind(unknown30->unknowna8, header->unknown08, 2);
  }
  unknown005(header);
}

void DrMdoCtl::partsShadowBaseRender(const MdsMdlTopHeader *top) {
  const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
  DrShdDataList *shaderList = m_drMan->m_drShdMan->m_drShdDataList;
  int count = top->unknown04;
  for (int i = 0; i < count; i++, info++) {
    if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_14) && !(info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17)) {
      const MdsMatInfoHeader *mat = unknown30->unknown28 + info->unknown0e;
      if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_2)) {
        unknown30->m_drResMdoVertex->setVertexBind(info->unknown08);
        setupShadowShader(shaderList, 3, mat, 0, info->unknown0e);
        unknown005(info);
      }
    }
  }
}

void DrMdoCtl::partsShadowNukiBaseRender(const MdsMdlTopHeader *top) {
  const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
  DrShdDataList *shaderList = m_drMan->m_drShdMan->m_drShdDataList;
  int count = top->unknown04;
  for (int i = 0; i < count; i++, info++) {
    if ((info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_14) && !(info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17)) {
      const MdsMatInfoHeader *mat = unknown30->unknown28 + info->unknown0e;
      if (mat->unknown04 & MdsMatInfoHeader::unknown015_2) {
        unknown30->m_drResMdoVertex->setVertexBind(info->unknown08);
        if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_3)) {
          setupShadowShader(shaderList, 4, mat, 0, info->unknown0e);
        } else {
          setupShadowShader(shaderList, 5, mat, 0, info->unknown0e);
        }
        unknown005(info);
      }
    }
  }
}

void DrMdoCtl::partsPosShadowRender(const MdsMdlTopHeader *top) {
  const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
  DrShdDataList *shaderList = m_drMan->m_drShdMan->m_drShdDataList;
  DrAPCache *apCache = m_drMan->m_drAPCache;
  int count = top->unknown04;
  for (int i = 0; i < count; i++, info++) {
    if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_14) {
      const MdsMatInfoHeader *mat = unknown30->unknown28 + info->unknown0e;
      if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_2) && !(info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17)) {
        unknown30->m_drResMdoVertex->setVertexBind(info->unknown08);
        if (unknown168 & 0x80) {
          apCache->setupCulling(DR_AP_CULL_TYPE_UNKNOWN_2);
        } else {
          apCache->setupCulling(static_cast<DrApCullType>(mat->unknown2a));
        }
        setupShadowShader(shaderList, 3, mat, 0, info->unknown0e);
        unknown005(info);
      }
    }
  }
}

void DrMdoCtl::partsPosNukiShadowRender(const MdsMdlTopHeader *top) {
  const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
  DrShdDataList *shaderList = m_drMan->m_drShdMan->m_drShdDataList;
  DrAPCache *apCache = m_drMan->m_drAPCache;
  int count = top->unknown04;
  for (int i = 0; i < count; i++, info++) {
    if (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_14) {
      const MdsMatInfoHeader *mat = unknown30->unknown28 + info->unknown0e;
      if ((mat->unknown04 & MdsMatInfoHeader::unknown015_2) && !(info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17) && unknown30->unknowne8 != nullptr && mat->unknown24 != 0) {
        unknown30->m_drResMdoVertex->setVertexBind(info->unknown08);
        if (unknown168 & 0x80) {
          apCache->setupCulling(DR_AP_CULL_TYPE_UNKNOWN_2);
        } else {
          apCache->setupCulling(static_cast<DrApCullType>(mat->unknown2a));
        }
        setupShadowShader(shaderList, (mat->unknown04 & MdsMatInfoHeader::unknown015_3) ? 5 : 4, mat, 0, info->unknown0e);
        unknown005(info);
      }
    }
  }
}

void DrMdoCtl::partsPosNoamShadowRender(const MdsMdlTopHeader *top, grlib::CGLibVtxInstans *instans, u32 offset, u32 stride, u32 instanceCount) {
  const MdsMdlInfoHeader *info = reinterpret_cast<const MdsMdlInfoHeader *>(unknown30->unknown18 + top->unknown00);
  DrShdDataList *shaderList = m_drMan->m_drShdMan->m_drShdDataList;
  DrAPCache *apCache = m_drMan->m_drAPCache;
  int count = top->unknown04;
  for (int i = 0; i < count; i++, info++) {
    if ((info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17) && (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_14)) {
      const MdsMatInfoHeader *mat = unknown30->unknown28 + info->unknown0e;
      unknown30->m_drResMdoVertex->setVertexBind(info->unknown08);
      apCache->setupCulling(static_cast<DrApCullType>(mat->unknown2a));
      if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_2)) {
        setupShadowShader(shaderList, 9, mat, 0, info->unknown0e);
      } else if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_3)) {
        setupShadowShader(shaderList, 10, mat, 0, info->unknown0e);
      } else {
        setupShadowShader(shaderList, 11, mat, 0, info->unknown0e);
      }
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, stride, offset, 1, 1);
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_13) {
        unknown30->m_drResMdoVertex->renderIns(info->unknown0c, instanceCount);
      } else {
        unknown30->m_drResMdoVertex->renderIns(info->unknown0a, instanceCount);
      }
    }
  }
}

void DrMdoCtl::createMaterialDisplayList(u8 **table, int count, MdoWrkMatRes *matRes) {
  for (int i = 0; i < count; i++) {
    table[i] = nullptr;
  }
}

void DrMdoCtl::createMaterialOneDisplayList(MdoWrkMatRes *, int) {}

void DrMdoCtl::createInstBillPrepass(const MdsMatInfoHeader *header, int index) {
  const MdsMatShaderTbl *shader = reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + header->unknown4c) + 1;
  unknown004(shader->unknown00);
  (*unknown30->unknown120_1->unknown08)[index].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown30]);
}

void DrMdoCtl::createBaseBillPrepass(const MdsMatInfoHeader *header, int index) {
  const MdsMatShaderTbl *shader = reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + header->unknown4c) + 1;
  unknown004(shader->unknown00);
  (*unknown30->unknown120->unknown08)[index].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown30]);
}

// The four material uniform functions below select the table with the same helper as the prepass functions above: the game reads the shader chain before the index, which
// a pointer sum gives (clang evaluates the index of a subscript first), and sign-extends the index (ldrsw) because the helper takes an int.
void DrMdoCtl::createInstBillMate(const MdsMatInfoHeader *header, int index) {
  const MdsMatShaderTbl *shader = reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + header->unknown4c);
  unknown004(shader->unknown00);
  (*unknown30->unknown120_1->unknown08)[index].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown30]);
}

void DrMdoCtl::createBaseBillMate(const MdsMatInfoHeader *header, int index) {
  const MdsMatShaderTbl *shader = reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + header->unknown4c);
  unknown004(shader->unknown00);
  (*unknown30->unknown120->unknown08)[index].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown30]);
}

void DrMdoCtl::createOccMate(const MdsMatInfoHeader *header, int index) {
  const MdsMatShaderTbl *shader = reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + header->unknown4c);
  unknown004(shader->unknown00);
  m_drMan->m_drMdlMan->m_drResEtcUniformObj->setUniformBlock(index, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown31]);
}

void DrMdoCtl::createNodeAnm(const MdsMatInfoHeader *header, int index) {
  const MdsMatShaderTbl *shader = reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + header->unknown4c);
  unknown004(shader->unknown00);
  m_drMan->m_drMdlMan->m_drResEtcUniformObj->setUniformBlock(index, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown32]);
}

void DrMdoCtl::partsMaterialSetup(const MdsMdlInfoHeader *header) {
  const MdsMatInfoHeader *mat = unknown30->unknown28 + header->unknown0e;
  const MdsMatShaderTbl *table = reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + mat->unknown4c);
  u32 uniformIndex;
  int shaderIndex = getShdIdx(uniformIndex, table, mat->unknown50);
  // The game computes the technique before setVertexBind (smaddl at 0x71007f15d0), after the shader index and before the call.
  const MdsMatTechnique *technique = &unknown30->m_mdsMatTechnique[shaderIndex];
  unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
  bindShader(shaderIndex);
  if (unknown17e == header->unknown0e) {
    unknown178 &= ~0x10;
  } else {
    unknown178 |= 0x10;
    unknown17e = header->unknown0e;
  }
  // The game never sets x1 for the setShader tail call (0x71007f1698): setShader, defined in this unit, never reads its first parameter, so the compiler erased the
  // argument (ruling 2026-11-13 #6); the original expression cannot be checked and this function has no material resource, so nullptr is the plausible one.
  setShader(nullptr, mat, technique, uniformIndex, 0, 0);
}

// Inferred macro name; macros leave no trace in the binary.
// Inferred role: calls `setup` with the shader of a material, `base` + 0 for an opaque one and + 1 to + 4 for the kinds of alpha test material; used by partsThicknessRender and
// partsZPrePassRender. As a member with the five calls it is not inlined (138 instructions against 556, 193 against 745), and a function which returns the offset gives one call where
// the game has five (224 and 290 instructions).
#define ML_SETUP_ALPHA_TEST_SHADER(setup, base, mat, ...)                                                                                                                                              \
  do {                                                                                                                                                                                                 \
    if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_2)) {                                                                                                                                          \
      setup(base, mat, __VA_ARGS__);                                                                                                                                                                   \
    } else if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_11)) {                                                                                                                                  \
      if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_3)) {                                                                                                                                        \
        setup((base) + 1, mat, __VA_ARGS__);                                                                                                                                                           \
      } else {                                                                                                                                                                                         \
        setup((base) + 2, mat, __VA_ARGS__);                                                                                                                                                           \
      }                                                                                                                                                                                                \
    } else if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_3)) {                                                                                                                                   \
      setup((base) + 3, mat, __VA_ARGS__);                                                                                                                                                             \
    } else {                                                                                                                                                                                           \
      setup((base) + 4, mat, __VA_ARGS__);                                                                                                                                                             \
    }                                                                                                                                                                                                  \
  } while (0)

void DrMdoCtl::partsThicknessRender(const MdsMdlInfoHeader *header, int shaderParam0, int shaderParam1, DrResMdoAlpTbl *alpTbl, u32 alpIndex, bool isFirst) {
  const MdsMatInfoHeader *mat = unknown30->unknown28 + header->unknown0e;
  if (!(mat->unknown08 & MdsMatInfoHeader::unknown030_9)) {
    DrAPCache *apCache = m_drMan->m_drAPCache;
    apCache->setupCulling(static_cast<DrApCullType>(isFirst));
    unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
    u16 matIndex = header->unknown0e;
    bool isZRender = false;
    if (alpTbl != nullptr && alpTbl->unknown004(alpIndex) < 1.0f) {
      if (ML_BIT_TEST(alpTbl->unknown38, alpIndex)) {
        unknownf8 |= 0x20000000;
        MdoWrkMatSetupArg arg;
        getSetupMaterial(arg, mat, 3);
        DrAPCache *cache = m_drMan->m_drAPCache;
        cache->depthBegin();
        isZRender = true;
        cache->setupDepthStencil(arg.unknown14 | 0x20, 1, 1, 2);
      } else {
        unknownf8 &= ~0x20000000;
      }
      if (shaderParam1 != 0) {
        ML_SETUP_ALPHA_TEST_SHADER(setupThicknessShader, 18, mat, 0, matIndex, isFirst);
      } else {
        ML_SETUP_ALPHA_TEST_SHADER(setupThicknessShader, 13, mat, shaderParam0, matIndex, isFirst);
      }
      grlib::CGLibCtlVertex::setInstanceVertex(*alpTbl, 4, alpIndex << 2, 1, 1);
    } else {
      if (shaderParam1 != 0) {
        ML_SETUP_ALPHA_TEST_SHADER(setupThicknessShader, 5, mat, 0, matIndex, isFirst);
      } else {
        ML_SETUP_ALPHA_TEST_SHADER(setupThicknessShader, 0, mat, shaderParam0, matIndex, isFirst);
      }
    }
    if (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_24) {
      unknown30->m_drResMdoVertex->setMofBlendVertexBind(unknown30->unknowna8, header->unknown08, 2);
    }
    if (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_13) {
      unknown30->m_drResMdoVertex->render(header->unknown0c);
    } else {
      unknown30->m_drResMdoVertex->render(header->unknown0a);
    }
    if (isZRender) {
      apCache->beginZRender();
    }
  }
}

// Measured forms (1.0.0: 0x71007f1930, 295 instructions): the first part is the body of partsMaterialSetup with the two shader parameters of the caller instead of 0 (the game's copy
// keeps the material in a stack slot, 0x71007f1978). The four depth stencil sequences are setupPartsMaterial (0x71007f1dcc) with the constant modes 5, 8, 8 and 1, folded by the inliner.
// The test of the second pass id writes the flag first, `(flags & bit 31) && id == 1`: with `id == 1 && flag` SimplifyCFG folds the two compares of the id into a switch (compare with 1
// first, byte loads of the flags, 296 instructions) while the game keeps the if chain, id 4 first, with one word load of the flags. The fur table is read through unknown138 twice, without
// a local: a `fur` local gives the registers x9/w10 against the game's x10/w9.
void DrMdoCtl::partsDefRender(const MdsMdlInfoHeader *header, int shaderParam0, int shaderParam1, bool isDepthStencil) {
  const MdsMatInfoHeader *mat = unknown30->unknown28 + header->unknown0e;
  const MdsMatShaderTbl *table = reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + mat->unknown4c);
  u32 uniformIndex;
  int shaderIndex = getShdIdx(uniformIndex, table, mat->unknown50);
  const MdsMatTechnique *technique = &unknown30->m_mdsMatTechnique[shaderIndex];
  unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
  bindShader(shaderIndex);
  if (unknown17e == header->unknown0e) {
    unknown178 &= ~0x10;
  } else {
    unknown178 |= 0x10;
    unknown17e = header->unknown0e;
  }
  setShader(nullptr, mat, technique, uniformIndex, shaderParam0, shaderParam1);
  if (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_4) {
    (*unknown30->unknown120->unknown08)[0].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown30]);
  }
  if (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_2) {
    (*unknown30->unknown160->unknown00)[header->unknown12].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown31]);
  }
  if (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_23) {
    unknown30->m_drResMdoVertex->setEtcVertexBind(header->unknown08, 1);
  }
  if (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_24) {
    unknown30->m_drResMdoVertex->setMofBlendVertexBind(unknown30->unknowna8, header->unknown08, 2);
  }
  if (mat->unknown04 & MdsMatInfoHeader::unknown015_13) {
    unknown009 *flagWaves = unknown30->unknown140;
    u16 waveIndex = flagWaves->unknown00[header->unknown0e];
    (*flagWaves->unknown18)[waveIndex].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown33]);
    (*unknown30->unknown140->unknown18)[waveIndex].setOldUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown34]);
  }
  if (isDepthStencil) {
    setupPartsMaterial(mat, 5);
  }
  if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_27)) {
    unknown30->m_drResMdoVertex->render(header->unknown0a);
    if (unknownf2 == 4) {
      if ((mat->unknown04 & MdsMatInfoHeader::unknown015_26) || unknowne0 < 1.0f) {
        DrAPCache *apCache = m_drMan->m_drAPCache;
        apCache->setupDepthStencil(0, 0, 0, 2);
        apCache->setupAlphaBlend(1);
        unknown30->m_drResMdoVertex->render(header->unknown0a);
        setupPartsMaterial(mat, 8);
      }
    } else if ((mat->unknown04 & MdsMatInfoHeader::unknown015_31) && unknownf2 == 1) {
      m_drMan->m_drAPCache->setupDepthStencil(0, 0, 1, 2);
      DrAPGxType::beginColorOff();
      unknown30->m_drResMdoVertex->render(header->unknown0a);
      setupPartsMaterial(mat, 8);
      DrAPGxType::endColorOff();
    }
  } else if (!(unknown168 & 0x100)) {
    const unknown006 &entry = unknown30->unknown138->unknown10[unknown30->unknown138->unknown00[header->unknown0e]];
    if (entry.unknown04 != 0) {
      unknown30->m_drResMdoVertex->renderIns(header->unknown0a, entry.unknown04);
    }
  }
  if (isDepthStencil) {
    setupPartsMaterial(mat, 1);
  }
}

// Measured forms (1.0.0: 0x71007f2fd4, 449 instructions): the game inlines setupPrePassShader with a constant index (10/0x17, 11/0x18, 12/0x19) and setupPartsMaterial with the modes 2 and 3 of the
// depth stencil. `matIndex` is the material index of the model info read a second time after the culling and vertex bind calls (ldrh w24 at 0x71007f3048), the fourth argument of
// setupPrePassShader; the game keeps it in a register for the nine shader setups, while written as `header->unknown0e` at each call clang reloads it before each one (same instruction count, the
// loads differ). The render index (mesh parts or default, ldrh w25) is chosen once for the first cull type only, the other two use unknown0a. The three cull type variants are three copies in the
// game, each with its own constant shader indexes; tail merging joins the end of their last ranges (the first variant branches to 0x71007f369c, the second into the third at 0x71007f3650). They
// stay written out (ruling 8, by measure): the three ranges moved into a file-local helper that takes the shader indexes and the render index are not inlined (called three times, scratch
// compile: 66 instructions against 449).
void DrMdoCtl::partsInstanceZPrepassRender(const MdoInstancePrePassArg &arg) {
  const MdsMdlInfoHeader *header = arg.m_mdsMdlInfoHeader;
  const MdsMatInfoHeader *mat = unknown30->unknown28 + header->unknown0e;
  m_drMan->m_drAPCache->setupCulling(static_cast<DrApCullType>(mat->unknown2a));
  unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
  grlib::CGLibVtxInstans *instans = m_drMan->m_drMdlMan->m_drMdoVertexMan->unknown10;
  int rest = arg.unknown14 - arg.unknown18;
  u16 matIndex = header->unknown0e;
  if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_2)) {
    u16 renderIndex = (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_13) ? header->unknown0c : header->unknown0a;
    if (arg.unknown20) {
      setupPartsMaterial(mat, 2);
    }
    if (arg.unknown10 != 0) {
      setupPrePassShader(10, mat, 0, matIndex);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(renderIndex, arg.unknown10);
    }
    if (rest != 0) {
      setupPrePassShader(0x17, mat, 0, matIndex);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + arg.unknown10 * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(renderIndex, rest);
    }
    if (arg.unknown18 != 0) {
      setupPartsMaterial(mat, 3);
      unknownf8 |= 0x20000000;
      setupPrePassShader(0x17, mat, 0, matIndex);
      unknownf8 &= ~0x20000000;
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + (arg.unknown10 + rest) * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(header->unknown0a, arg.unknown18);
    }
  } else if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_3)) {
    if (arg.unknown20) {
      setupPartsMaterial(mat, 2);
    }
    if (arg.unknown10 != 0) {
      setupPrePassShader(11, mat, 0, matIndex);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(header->unknown0a, arg.unknown10);
    }
    if (rest != 0) {
      setupPrePassShader(0x18, mat, 0, matIndex);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + arg.unknown10 * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(header->unknown0a, rest);
    }
    if (arg.unknown18 != 0) {
      setupPartsMaterial(mat, 3);
      unknownf8 |= 0x20000000;
      setupPrePassShader(0x18, mat, 0, matIndex);
      unknownf8 &= ~0x20000000;
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + (arg.unknown10 + rest) * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(header->unknown0a, arg.unknown18);
    }
  } else {
    if (arg.unknown20) {
      setupPartsMaterial(mat, 2);
    }
    if (arg.unknown10 != 0) {
      setupPrePassShader(12, mat, 0, matIndex);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(header->unknown0a, arg.unknown10);
    }
    if (rest != 0) {
      setupPrePassShader(0x19, mat, 0, matIndex);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + arg.unknown10 * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(header->unknown0a, rest);
    }
    if (arg.unknown18 != 0) {
      setupPartsMaterial(mat, 3);
      unknownf8 |= 0x20000000;
      setupPrePassShader(0x19, mat, 0, matIndex);
      unknownf8 &= ~0x20000000;
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + (arg.unknown10 + rest) * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(header->unknown0a, arg.unknown18);
    }
  }
  if (arg.unknown20 || arg.unknown18 != 0) {
    DrAPGxType::setupStencilPrePassReset();
  }
}

void DrMdoCtl::partsInstanceZPrepassBillRender(const MdoInstancePrePassArg &arg) {
  const MdsMdlInfoHeader *info = arg.m_mdsMdlInfoHeader;
  const MdsMatInfoHeader *mat = unknown30->unknown28 + info->unknown0e;
  m_drMan->m_drAPCache->setupCulling(static_cast<DrApCullType>(mat->unknown2a));
  unknown30->m_drResMdoVertex->setVertexBind(info->unknown08);
  grlib::CGLibVtxInstans *instans = m_drMan->m_drMdlMan->m_drMdoVertexMan->unknown10;
  // The two locals are loaded after setVertexBind (ldrh w26 and w24 at 0x71007f37ac/0x71007f37b0, the material index a second time after the first at 0x71007f3768) and the second render reloads
  // the render index from the mdl info (0x71007f39e4): without either local the function has 182 instructions, without both 181, and the second render through `renderIndex` keeps 184 but
  // allocates x26 for x25 (all measured 2026-11-21).
  u16 renderIndex = info->unknown0a;
  u16 materialIndex = info->unknown0e;
  int firstCount = arg.unknown14 - arg.unknown18;
  // The alpha test condition is written in both arms as the game does (0x71007f37cc, 0x71007f380c): one `bool` local for the two gives 178 instructions.
  int shaderIndex;
  if (!(info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_20)) {
    shaderIndex = 0x1a;
    if ((info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_9) && unknown30->unknowne8 != nullptr && mat->unknown24 != 0) {
      shaderIndex = (mat->unknown04 & MdsMatInfoHeader::unknown015_3) ? 0x1c : 0x1b;
    }
  } else {
    shaderIndex = 0x1d;
    if ((info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_9) && unknown30->unknowne8 != nullptr && mat->unknown24 != 0) {
      shaderIndex = (mat->unknown04 & MdsMatInfoHeader::unknown015_3) ? 0x1f : 0x1e;
    }
  }
  if (firstCount != 0) {
    setupPartsMaterial(mat, 2);
    setupPrePassShader(shaderIndex, mat, info->unknown14, materialIndex);
    grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + arg.unknown10 * arg.unknown0c, 1, 1);
    unknown30->m_drResMdoVertex->renderIns(renderIndex, firstCount);
  }
  if (arg.unknown18 != 0) {
    setupPartsMaterial(mat, 3);
    unknownf8 |= 0x20000000;
    setupPrePassShader(shaderIndex, mat, info->unknown14, materialIndex);
    unknownf8 &= ~0x20000000;
    grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + (arg.unknown10 + firstCount) * arg.unknown0c, 1, 1);
    unknown30->m_drResMdoVertex->renderIns(info->unknown0a, arg.unknown18);
    DrAPGxType::setupStencilPrePassReset();
  }
}

// Measured forms (1.0.0: 0x71007f3a14, 430 instructions): the same three arms as partsInstanceZPrepassRender (see its comment) with the thickness shader setup, the isFirst flag read from the
// argument (ldrh of the two flag bytes at 0x71007f3aa0, `cmp w8, #0xff` for the second) and no culling. They stay written out (ruling 8, by measure, 2026-11-21): the three arms moved into a
// member helper taking the two shader indices and the render index are not inlined (one call per arm, 60 instructions against 430 for the function). `materialIndex` (ldrh w24 at 0x71007f3a78)
// and `renderIndex` are needed: without the first the info pointer moves from x25 to x26, with the render index expression written in the two `renderIns` calls the function has 414 instructions.
void DrMdoCtl::partsInstanceThicknessRender(const MdoInstancePrePassArg &arg) {
  const MdsMdlInfoHeader *info = arg.m_mdsMdlInfoHeader;
  const MdsMatInfoHeader *mat = unknown30->unknown28 + info->unknown0e;
  unknown30->m_drResMdoVertex->setVertexBind(info->unknown08);
  grlib::CGLibVtxInstans *instans = m_drMan->m_drMdlMan->m_drMdoVertexMan->unknown10;
  int firstCount = arg.unknown14 - arg.unknown18;
  u16 materialIndex = info->unknown0e;
  if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_2)) {
    u16 renderIndex = (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_13) ? info->unknown0c : info->unknown0a;
    if (arg.unknown20) {
      setupPartsMaterial(mat, arg.unknown21 ? 9 : 0xb);
    }
    if (arg.unknown10 != 0) {
      setupThicknessShader(10, mat, 0, materialIndex, arg.unknown21);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(renderIndex, arg.unknown10);
    }
    if (firstCount != 0) {
      setupThicknessShader(0x17, mat, 0, materialIndex, arg.unknown21);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + arg.unknown10 * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(renderIndex, firstCount);
    }
    if (arg.unknown18 != 0) {
      setupPartsMaterial(mat, arg.unknown21 ? 10 : 0xc);
      unknownf8 |= 0x20000000;
      setupThicknessShader(0x17, mat, 0, materialIndex, arg.unknown21);
      unknownf8 &= ~0x20000000;
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + (arg.unknown10 + firstCount) * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(info->unknown0a, arg.unknown18);
    }
  } else if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_3)) {
    if (arg.unknown20) {
      setupPartsMaterial(mat, arg.unknown21 ? 9 : 0xb);
    }
    if (arg.unknown10 != 0) {
      setupThicknessShader(0xb, mat, 0, materialIndex, arg.unknown21);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(info->unknown0a, arg.unknown10);
    }
    if (firstCount != 0) {
      setupThicknessShader(0x18, mat, 0, materialIndex, arg.unknown21);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + arg.unknown10 * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(info->unknown0a, firstCount);
    }
    if (arg.unknown18 != 0) {
      setupPartsMaterial(mat, arg.unknown21 ? 10 : 0xc);
      unknownf8 |= 0x20000000;
      setupThicknessShader(0x18, mat, 0, materialIndex, arg.unknown21);
      unknownf8 &= ~0x20000000;
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + (arg.unknown10 + firstCount) * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(info->unknown0a, arg.unknown18);
    }
  } else {
    if (arg.unknown20) {
      setupPartsMaterial(mat, arg.unknown21 ? 9 : 0xb);
    }
    if (arg.unknown10 != 0) {
      setupThicknessShader(0xc, mat, 0, materialIndex, arg.unknown21);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(info->unknown0a, arg.unknown10);
    }
    if (firstCount != 0) {
      setupThicknessShader(0x19, mat, 0, materialIndex, arg.unknown21);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + arg.unknown10 * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(info->unknown0a, firstCount);
    }
    if (arg.unknown18 != 0) {
      setupPartsMaterial(mat, arg.unknown21 ? 10 : 0xc);
      unknownf8 |= 0x20000000;
      setupThicknessShader(0x19, mat, 0, materialIndex, arg.unknown21);
      unknownf8 &= ~0x20000000;
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + (arg.unknown10 + firstCount) * arg.unknown0c, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(info->unknown0a, arg.unknown18);
    }
  }
  if (arg.unknown20 || arg.unknown18 != 0) {
    DrAPGxType::setupStencilPrePassReset();
  }
}

void DrMdoCtl::createInstanceDefRender(const MdsMdlInfoHeader *header, grlib::CGLibVtxInstans *instans, u32 offset, u32 stride, u32 instanceCount) {
  unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
  grlib::CGLibCtlVertex::setInstanceVertex(*instans, stride, offset, 1, 1);
  unknown30->m_drResMdoVertex->renderIns(header->unknown0a, instanceCount);
}

void DrMdoCtl::createMaterialDisplaList(const MdsMatInfoHeader *header, DrResMdoMat *mat) {
  const MdsMatShaderTbl *shader = reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + header->unknown4c);
  unknownf2 = shader->unknown04;
  m_drMan->m_drAPCache->begin();
  unknown004(shader->unknown00);
  m_drShdMdoDecExtTbl->bindShader();
  // The game never sets x1 for the setShader tail call (0x71007f4bcc): setShader, defined in this unit, never reads its first parameter, so the compiler erased the
  // argument (ruling 2026-11-13 #6); the original expression cannot be checked, mat, the parameter of this function, is the plausible one. The technique is a pointer
  // sum: the game loads the technique table before the (zero-extended) index, a subscript loads the index first.
  setShader(mat, header, unknown30->m_mdsMatTechnique + shader->unknown00, shader->unknown06, 0, 0);
}

void DrMdoCtl::createMaterialLgtPrePassDisplaList(const MdsMatInfoHeader *header, DrResMdoMat *mat) {
  const MdsMatShaderTbl *shader = reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + header->unknown4c) + 1;
  unknownf2 = shader->unknown04;
  m_drMan->m_drAPCache->begin();
  unknown004(shader->unknown00);
  m_drShdMdoDecExtTbl->bindShader();
  // The game never sets x1 for the setShader tail call (0x71007f4c8c): same as createMaterialDisplaList.
  setShader(mat, header, unknown30->m_mdsMatTechnique + shader->unknown00, shader->unknown06, 0, 0);
}

// Inferred role: binds the two weight uniform blocks of a stream out shader, the old ones for the pre pass; original name unknown.
static inline void unknown923(const MdoWrkMatRes &matRes, const DrResShdStreamOut &shader, bool isPrePass) {
  grlib::CGLibTriUniformBlock *mofBlock = matRes.unknown98;
  grlib::CGLibTriUniformBlock &mdlBlock = (*matRes.unknowna0)[0];
  if (isPrePass) {
    mofBlock->setOldUniformBlock(shader.unknown08[1]);
    mdlBlock.setOldUniformBlock(shader.unknown08[0]);
  } else {
    mofBlock->setUniformBlock(shader.unknown08[1]);
    mdlBlock.setUniformBlock(shader.unknown08[0]);
  }
}

void DrMdoCtl::createWeightVtx(int renderType, u32 alphaFlags, u32 lodFlags, bool isPrePass) {
  DrShdDataList *list = m_drMan->m_drShdMan->m_drShdDataList;
  grlib::CGLibPolygon::setRasterizer(1);
  grlib::CGLibVtxStmOut &streamOut = isPrePass ? list->unknown980 : list->unknown958;
  if (unknown30->m_drResMdoVertex->unknown40 != nullptr) {
    DrResShdStreamOut *shader = list->getStmOutObj(4);
    grlib::CGLibVtxVertex *vertex = unknown30->m_drResMdoVertex->getWeightVertex();
    int types[2] = {renderType, 0};
    int count = 1;
    if (renderType == 0) {
      if (!(alphaFlags & 1)) {
        types[0] = 4;
      } else if (alphaFlags & 0x30) {
        types[1] = 4;
        count = 2;
      }
    } else if (renderType == 4 || renderType == 5) {
      types[0] = 4;
    } else if (renderType == 6) {
      types[0] = 0;
    }
    grlib::CGLibTriUniformBlock *mofBlock = unknown30->unknown98;
    grlib::CGLibTriUniformBlock &mdlBlock = (*unknown30->unknowna0)[0];
    int decNum = -1;
    for (int i = 0; i < count; i++) {
      // The binding is written out here although unknown923 does the same (ruling 8, by measure): calling it in this loop gives 294 of 295 instructions.
      for (int pass = 0; pass < 4; pass++) {
        if (lodFlags & (1 << pass)) {
          const unknown054 *info = unknown30->m_drResMdoVertex->getWeightVertexInfo(types[i], pass);
          if (info != nullptr) {
            int num = info->unknown1e;
            if (decNum != num) {
              shader->setDecNum(num);
              shader->setupStreamShader(0);
              if (decNum == -1) {
                if (isPrePass) {
                  mofBlock->setOldUniformBlock(shader->unknown08[1]);
                  mdlBlock.setOldUniformBlock(shader->unknown08[0]);
                } else {
                  mofBlock->setUniformBlock(shader->unknown08[1]);
                  mdlBlock.setUniformBlock(shader->unknown08[0]);
                }
              }
              decNum = num;
            }
            grlib::CGLibCtlVertex::setVertex(*vertex, info->unknown04 * 0xc);
            int offset = info->unknown00 * 0x30;
            streamOut.setStorageBuffer(0, offset, streamOut.getSize() - offset);
            list->renderPoint(info->unknown08);
          }
        }
      }
    }
  } else {
    DrResShdStreamOut *shader = list->getStmOutObj(0);
    if (renderType == 4) {
      u32 count = unknown30->m_drResMdoVertex->setWeightVertexBind(4);
      shader->setupStreamShader(0);
      unknown923(*unknown30, *shader, isPrePass);
      streamOut.setStorageBuffer(2, 0, streamOut.getSize());
      list->renderPoint(count);
    } else {
      bool isSecond = false;
      u32 type;
      if (renderType == 0) {
        if (alphaFlags & 1) {
          u32 lod = alphaFlags & 0x10;
          isSecond = lod != 0;
          type = lod >> 2;
        } else {
          type = 4;
        }
      } else if (renderType == 5 || renderType == 6) {
        type = 0;
      } else {
        type = renderType;
      }
      u32 count = unknown30->m_drResMdoVertex->setWeightVertexBind(type);
      shader->setupStreamShader(0);
      unknown923(*unknown30, *shader, isPrePass);
      streamOut.setStorageBuffer(2, 0, streamOut.getSize());
      list->renderPoint(count);
      if (isSecond) {
        u32 secondCount = unknown30->m_drResMdoVertex->setWeightVertexBind(renderType);
        if (secondCount != 0) {
          streamOut.setStorageBuffer(2, count * 0x30, streamOut.getSize());
          list->renderPoint(secondCount);
        }
      }
    }
  }
  grlib::CGLibPolygon::setRasterizer(0);
}

void DrMdoCtl::waitWeightVtx() { grlib::CGLibCtlShader::setMemoryBarrierBit(0x21); }

void DrMdoCtl::waitBeginWeightVtx() { grlib::CGLibCtlShader::setMemoryBarrierBit(1); }

// Inferred role: culling of an mpf material, from its extension data; original name unknown.
static inline void unknown920(DrMdoCtl &ctl, const MdsMpfMatInfoHeader *mat) {
  u32 cull = DR_AP_CULL_TYPE_UNKNOWN_2;
  if (mat->unknown04 & 0x100) {
    const u8 *resource = ctl.unknown30->unknown10;
    const MdsMpfMatExtData *data = reinterpret_cast<const MdsMpfMatExtData *>(resource + reinterpret_cast<const DrMdoSetup::unknown003 *>(resource)->unknown10) + mat->unknown12;
    if (data->unknown24 & 2) {
      cull = data->unknown26;
    }
  }
  ctl.m_drMan->m_drAPCache->setupCulling(static_cast<DrApCullType>(cull));
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: whether partsZPrePassRender (0x71007f6184) writes the stencil for this material. The two bytes are read through references: read in place, or through an inline member
// of MdsMatInfoHeader, the game's two tests become one ldrh (or `and #0xfe; cmp #6`, or one instruction goes).
static bool isStencilMaterial(const u8 &flags, const u8 &type) { return (flags & 4) || type == 6 || type == 7; }

void DrMdoCtl::partsZPrePassRender(const MdsMdlInfoHeader *header, int shaderParam0, int shaderParam1, DrResMdoAlpTbl *alpTbl, u32 alpIndex) {
  const MdsMatInfoHeader *mat = unknown30->unknown28 + header->unknown0e;
  if (!(mat->unknown08 & MdsMatInfoHeader::unknown030_9)) {
    DrAPCache *apCache = m_drMan->m_drAPCache;
    if (unknown168 & 0x100) {
      apCache->setupCulling(static_cast<DrApCullType>(2));
    } else {
      apCache->setupCulling(static_cast<DrApCullType>(mat->unknown2a));
    }
    unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
    bool isZRender = false;
    if (isStencilMaterial(mat->unknown2c, mat->unknown2d)) {
      setupZPrePassPartsMaterial(mat, 8);
      isZRender = true;
    }
    f32 alpha = alpTbl != nullptr ? alpTbl->unknown004(alpIndex) : 1.0f;
    s32 matIndex = header->unknown0e;
    if (alpha < 1.0f) {
      if (ML_BIT_TEST(alpTbl->unknown38, alpIndex)) {
        unknownf8 |= 0x20000000;
        setupPartsMaterial(mat, 3);
        isZRender = true;
      } else {
        unknownf8 &= ~0x20000000;
      }
      if (shaderParam1 != 0) {
        ML_SETUP_ALPHA_TEST_SHADER(setupPrePassShader, 18, mat, 0, matIndex);
      } else if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_13)) {
        ML_SETUP_ALPHA_TEST_SHADER(setupPrePassShader, 13, mat, shaderParam0, matIndex);
      } else {
        ML_SETUP_ALPHA_TEST_SHADER(setupPrePassShader, 37, mat, shaderParam0, matIndex);
      }
      grlib::CGLibCtlVertex::setInstanceVertex(*alpTbl, 4, alpIndex << 2, 1, 1);
    } else {
      if (shaderParam1 != 0) {
        ML_SETUP_ALPHA_TEST_SHADER(setupPrePassShader, 5, mat, 0, matIndex);
      } else if (!(mat->unknown04 & MdsMatInfoHeader::unknown015_13)) {
        ML_SETUP_ALPHA_TEST_SHADER(setupPrePassShader, 0, mat, shaderParam0, matIndex);
      } else {
        ML_SETUP_ALPHA_TEST_SHADER(setupPrePassShader, 32, mat, shaderParam0, matIndex);
      }
    }
    if (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_24) {
      unknown30->m_drResMdoVertex->setMofBlendVertexBind(unknown30->unknowna8, header->unknown08, 2);
    }
    if (header->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_13) {
      unknown30->m_drResMdoVertex->render(header->unknown0c);
    } else {
      unknown30->m_drResMdoVertex->render(header->unknown0a);
    }
    if (isZRender) {
      apCache->beginZRender();
    }
  }
}

void DrMdoCtl::mpfZPrePassRender(int index, const MdsMdlInfoHeader *header, DrMdoCtlMpfWork *work, grlib::CGLibVtxInstans *instans) {
  DrShdDataList *list = m_drMan->m_drShdMan->m_drShdDataList;
  const MdsMpfMatInfoHeader *mat = unknown30->unknown28_1 + header->unknown0e;
  const DrResMpfSampler *sampler = unknown30->m_drResMpfSampler + header->unknown0e;
  unknown30->m_drResMdoVertex->beginVertexSetup();
  unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
  int vertexMax = unknown30->m_drResMdoVertex->getVertexMax(header->unknown08);
  const _wkMpfObjSelect *select = &work->m_wkMpfObjSelect[index];
  int instStride = (mat->unknown04 & 0x40) ? 0x18 : 0x38;
  unknown920(*this, mat);
  unknown30->m_drResMdoVertex->beginVertexSetup();
  unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
  if (mat->unknown04 & 0x10000) {
    setupMpfShader(list, mat->unknown0e, mat, sampler, false);
    for (int i = 0; i < select->unknown26; i++) {
      if (select->unknown00[i] != 0) {
        grlib::CGLibCtlVertex::setInstanceVertex(*instans, instStride, select->unknown08[i], 1, 1);
        unknown30->m_drResMdoVertex->renderIns(header->unknown0a, select->unknown00[i]);
      }
    }
    if (select->unknown22 & 8) {
      setupMpfShader(list, mat->unknown0e, mat, sampler, true);
      for (int i = 0; i < select->unknown26; i++) {
        if (select->unknown10[i] != 0) {
          grlib::CGLibCtlVertex::setInstanceVertex(*instans, instStride, select->unknown18[i], 1, 1);
          unknown30->m_drResMdoVertex->renderIns(header->unknown0a, select->unknown10[i]);
        }
      }
    }
  } else {
    setupMpfShader(list, mat->unknown0c, mat, sampler, false);
    if (select->unknown2c != 0) {
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, select->unknown2e, select->unknown28, 1, 1);
    }
    int stride = mat->unknown0c == 0x17 ? 0x34 : 0x18;
    list->unknown958.begin(stride);
    list->renderPoint(vertexMax, select->unknown26);
    list->unknown958.end(select->unknown26 * vertexMax);
    setupMpfShader(list, mat->unknown0e, mat, sampler, false);
    for (int i = 0; i < select->unknown26; i++) {
      if (select->unknown00[i] != 0) {
        grlib::CGLibCtlVertex::setStreamOutVertex(list->unknown958, stride, stride * vertexMax * i, 1, 0);
        grlib::CGLibCtlVertex::setInstanceVertex(*instans, instStride, select->unknown08[i], 2, 1);
        unknown30->m_drResMdoVertex->renderIns(header->unknown0a, select->unknown00[i]);
      }
    }
    if (select->unknown22 & 8) {
      setupMpfShader(list, mat->unknown0e, mat, sampler, true);
      for (int i = 0; i < select->unknown26; i++) {
        if (select->unknown10[i] != 0) {
          grlib::CGLibCtlVertex::setStreamOutVertex(list->unknown958, stride, stride * vertexMax * i, 1, 0);
          grlib::CGLibCtlVertex::setInstanceVertex(*instans, instStride, select->unknown18[i], 2, 1);
          unknown30->m_drResMdoVertex->renderIns(header->unknown0a, select->unknown10[i]);
        }
      }
    }
  }
}

void DrMdoCtl::mpfDrawRender(int index, const MdsMdlInfoHeader *header, DrMdoCtlMpfWork *work, grlib::CGLibVtxInstans *instans) {
  DrShdDataList *list = m_drMan->m_drShdMan->m_drShdDataList;
  const MdsMpfMatInfoHeader *mat = unknown30->unknown28_1 + header->unknown0e;
  const DrResMpfSampler *sampler = unknown30->m_drResMpfSampler + header->unknown0e;
  unknown30->m_drResMdoVertex->beginVertexSetup();
  unknown30->m_drResMdoVertex->setVertexBind(header->unknown08);
  int vertexMax = unknown30->m_drResMdoVertex->getVertexMax(header->unknown08);
  const _wkMpfObjSelect *select = &work->m_wkMpfObjSelect[index];
  int instStride = (mat->unknown04 & 0x40) ? 0x18 : 0x38;
  unknown920(*this, mat);
  if (mat->unknown04 & 0x10000) {
    setupMpfShader(list, mat->unknown10, mat, sampler, false);
    for (int i = 0; i < select->unknown26; i++) {
      if (select->unknown00[i] != 0) {
        grlib::CGLibCtlVertex::setInstanceVertex(*instans, instStride, select->unknown08[i], 1, 1);
        unknown30->m_drResMdoVertex->renderIns(header->unknown0a, select->unknown00[i]);
      }
      if (select->unknown10[i] != 0) {
        grlib::CGLibCtlVertex::setInstanceVertex(*instans, instStride, select->unknown18[i], 1, 1);
        unknown30->m_drResMdoVertex->renderIns(header->unknown0a, select->unknown10[i]);
      }
    }
  } else {
    grlib::CGLibVtxStmOut &streamOut = list->unknown958;
    setupMpfShader(list, mat->unknown0c, mat, sampler, false);
    if (select->unknown2c != 0) {
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, select->unknown2e, select->unknown28, 1, 1);
    }
    int stride = mat->unknown0c == 0x17 ? 0x34 : 0x18;
    streamOut.begin(stride);
    list->renderPoint(vertexMax, select->unknown26);
    streamOut.end(select->unknown26 * vertexMax);
    setupMpfShader(list, mat->unknown10, mat, sampler, false);
    for (int i = 0; i < select->unknown26; i++) {
      grlib::CGLibCtlVertex::setStreamOutVertex(streamOut, stride, stride * vertexMax * i, 1, 0);
      if (select->unknown00[i] != 0) {
        grlib::CGLibCtlVertex::setInstanceVertex(*instans, instStride, select->unknown08[i], 2, 1);
        unknown30->m_drResMdoVertex->renderIns(header->unknown0a, select->unknown00[i]);
      }
      if (select->unknown10[i] != 0) {
        grlib::CGLibCtlVertex::setInstanceVertex(*instans, instStride, select->unknown18[i], 2, 1);
        unknown30->m_drResMdoVertex->renderIns(header->unknown0a, select->unknown10[i]);
      }
    }
  }
}

// Name from the Xenoblade Chronicles DE symbol _ZN2ml8DrMdoCtl20callnstanceDefRenderERKNS_18MdoInstanceDrawArgEjj, a real function there (0x7100792a00)
// that takes the count and the offset and reads the mdl info and the instance buffer itself. Inlined everywhere in XC2; parameters by value give 1089 instructions against 1088.
inline void DrMdoCtl::callnstanceDefRender(const MdoInstanceDrawArg &arg, const MdsMdlInfoHeader *info, grlib::CGLibVtxInstans *instans, const s32 &count, const s32 &offset) {
  if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_27) {
    m_drMan->m_drMdlMan->m_drResEtcUniformObj->setStorageBuffer(arg.unknown2c, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown35], offset << 6);
  }
  grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + offset * 0x34, 1, 1);
  unknown30->m_drResMdoVertex->renderIns(info->unknown0a, count);
}

// Inferred role: callnstanceDefRender for the last range, the offset counted back from the end; original name unknown. The offset is written out (ruling 8, measured):
// as callnstanceDefRender(..., arg.unknown10 - arg.unknown1c) partsInstanceDefRender has 1085 instructions against 1088.
inline void DrMdoCtl::unknown802(const MdoInstanceDrawArg &arg, const MdsMdlInfoHeader *info, grlib::CGLibVtxInstans *instans, const s32 &end, const s32 &count) {
  if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_27) {
    m_drMan->m_drMdlMan->m_drResEtcUniformObj->setStorageBuffer(arg.unknown2c, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown35], (end - count) << 6);
  }
  grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + (end - count) * 0x34, 1, 1);
  unknown30->m_drResMdoVertex->renderIns(info->unknown0a, count);
}

// Inferred role: callnstanceDefRender for a range that follows two others; original name unknown. The sum is taken inside (ruling 8, measured): passed as one value the
// game's two `add` after the storage buffer test become one and the tails of the depth stencil modes 5 and 7 merge (1080 instructions against 1088).
inline void DrMdoCtl::unknown803(const MdoInstanceDrawArg &arg, const MdsMdlInfoHeader *info, grlib::CGLibVtxInstans *instans, const s32 &count, const s32 &base, const s32 &extra) {
  if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_27) {
    m_drMan->m_drMdlMan->m_drResEtcUniformObj->setStorageBuffer(arg.unknown2c, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown35], (base + extra) << 6);
  }
  grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + (base + extra) * 0x34, 1, 1);
  unknown30->m_drResMdoVertex->renderIns(info->unknown0a, count);
}

// 0x71007f1ed4. The four uniform block tests after setShader are written out (ruling 8, measured): as an inline member they are left out of line (729 instructions
// against 1088).
void DrMdoCtl::partsInstanceDefRender(const MdoInstanceDrawArg &arg) {
  const MdsMdlInfoHeader *info = arg.m_mdsMdlInfoHeader;
  const MdsMatInfoHeader *mat = unknown30->unknown28 + info->unknown0e;
  unknown30->m_drResMdoVertex->setVertexBind(info->unknown08);
  grlib::CGLibVtxInstans *instans = m_drMan->m_drMdlMan->m_drMdoVertexMan->unknown10;
  int total = arg.unknown10 - arg.unknown14;
  int rest = total - arg.unknown1c;
  if (mat->unknown04 & MdsMatInfoHeader::unknown015_2) {
    if (total == 0) {
      unknownf2 = 6;
      unknownf8 |= 0x800000;
      u32 uniformIndex;
      int shaderIndex = getShdIdx(uniformIndex, reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + mat->unknown4c), mat->unknown50);
      const MdsMatTechnique *technique1 = &unknown30->m_mdsMatTechnique[shaderIndex];
      bindShader(shaderIndex);
      if (unknown17e == info->unknown0e) {
        unknown178 &= ~0x10;
      } else {
        unknown178 |= 0x10;
        unknown17e = info->unknown0e;
      }
      setShader(nullptr, mat, technique1, uniformIndex, 0, 0);
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_4) {
        (*unknown30->unknown120_1->unknown08)[info->unknown14].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown30]);
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_23) {
        unknown30->m_drResMdoVertex->setEtcVertexBind(info->unknown08, 1);
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_2) {
        m_drMan->m_drMdlMan->m_drResEtcUniformObj->setUniformBlock(arg.unknown20 + info->unknown12, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown31]);
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17) {
        m_drMan->m_drMdlMan->m_drResEtcUniformObj->setUniformBlock(arg.unknown24, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown32]);
      }
      callnstanceDefRender(arg, info, instans, arg.unknown10, 0);
      unknownf2 = 0;
      unknownf8 &= ~0x800000;
    } else {
      u32 uniformIndex;
      int shaderIndex = getShdIdx(uniformIndex, reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + mat->unknown4c), mat->unknown50);
      const MdsMatTechnique *technique2 = &unknown30->m_mdsMatTechnique[shaderIndex];
      bindShader(shaderIndex);
      if (unknown17e == info->unknown0e) {
        unknown178 &= ~0x10;
      } else {
        unknown178 |= 0x10;
        unknown17e = info->unknown0e;
      }
      setShader(nullptr, mat, technique2, uniformIndex, 0, 0);
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_4) {
        (*unknown30->unknown120_1->unknown08)[info->unknown14].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown30]);
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_23) {
        unknown30->m_drResMdoVertex->setEtcVertexBind(info->unknown08, 1);
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_2) {
        m_drMan->m_drMdlMan->m_drResEtcUniformObj->setUniformBlock(arg.unknown20 + info->unknown12, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown31]);
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17) {
        m_drMan->m_drMdlMan->m_drResEtcUniformObj->setUniformBlock(arg.unknown24, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown32]);
      }
      if (rest != 0) {
        if (arg.unknown28 != 0) {
          if (arg.unknown28 == 2) {
            setupPartsMaterial(mat, 4);
          } else {
            setupPartsMaterial(mat, 1);
          }
        }
        callnstanceDefRender(arg, info, instans, rest, arg.unknown14);
      }
      if (arg.unknown1c != 0) {
        setupPartsMaterial(mat, 5);
        unknown802(arg, info, instans, arg.unknown10, arg.unknown1c);
      }
      if (arg.unknown14 == 0) {
        return;
      }
      unknownf8 |= 0x800000;
      unknownf2 = 6;
      u32 lastUniformIndex;
      int lastShaderIndex = getShdIdx(lastUniformIndex, reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + mat->unknown4c), mat->unknown50);
      const MdsMatTechnique *technique3 = &unknown30->m_mdsMatTechnique[lastShaderIndex];
      bindShader(lastShaderIndex);
      unknown178 |= 0x10;
      setShader(nullptr, mat, technique3, lastUniformIndex, 0, 0);
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_4) {
        (*unknown30->unknown120_1->unknown08)[info->unknown14].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown30]);
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_23) {
        unknown30->m_drResMdoVertex->setEtcVertexBind(info->unknown08, 1);
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_2) {
        m_drMan->m_drMdlMan->m_drResEtcUniformObj->setUniformBlock(arg.unknown20 + info->unknown12, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown31]);
      }
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17) {
        m_drMan->m_drMdlMan->m_drResEtcUniformObj->setUniformBlock(arg.unknown24, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown32]);
      }
      callnstanceDefRender(arg, info, instans, arg.unknown14, 0);
      unknownf2 = 0;
      unknown17e = 0xffff;
      unknownf8 &= ~0x800000;
    }
    return;
  }
  u32 uniformIndex;
  int shaderIndex = getShdIdx(uniformIndex, reinterpret_cast<const MdsMatShaderTbl *>(unknown30->unknown10 + mat->unknown4c), mat->unknown50);
  const MdsMatTechnique *technique4 = &unknown30->m_mdsMatTechnique[shaderIndex];
  bindShader(shaderIndex);
  if (unknown17e == info->unknown0e) {
    unknown178 &= ~0x10;
  } else {
    unknown178 |= 0x10;
    unknown17e = info->unknown0e;
  }
  setShader(nullptr, mat, technique4, uniformIndex, 0, 0);
  if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_4) {
    (*unknown30->unknown120_1->unknown08)[info->unknown14].setUniformBlock(m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown30]);
  }
  if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_23) {
    unknown30->m_drResMdoVertex->setEtcVertexBind(info->unknown08, 1);
  }
  if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_2) {
    m_drMan->m_drMdlMan->m_drResEtcUniformObj->setUniformBlock(arg.unknown20 + info->unknown12, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown31]);
  }
  if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_17) {
    m_drMan->m_drMdlMan->m_drResEtcUniformObj->setUniformBlock(arg.unknown24, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown32]);
  }
  if ((info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_14) && total != 0) {
    if (arg.unknown14 != 0) {
      callnstanceDefRender(arg, info, instans, arg.unknown14, 0);
    }
    if (rest != 0) {
      if (arg.unknown28 != 0) {
        if (arg.unknown28 == 2) {
          setupPartsMaterial(mat, 4);
        } else {
          setupPartsMaterial(mat, 1);
        }
      }
      callnstanceDefRender(arg, info, instans, rest, arg.unknown14);
    }
    if (arg.unknown1c != 0) {
      if (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_27) {
        m_drMan->m_drMdlMan->m_drResEtcUniformObj->setStorageBuffer(arg.unknown2c, m_drShdMdoDecExtTbl->m_valGlobalParam[m_drShdMdoDecExtTbl->unknown35], (arg.unknown10 - arg.unknown1c) << 6);
      }
      setupPartsMaterial(mat, 5);
      grlib::CGLibCtlVertex::setInstanceVertex(*instans, arg.unknown0c, arg.unknown08 + (arg.unknown10 - arg.unknown1c) * 0x34, 1, 1);
      unknown30->m_drResMdoVertex->renderIns(info->unknown0a, arg.unknown1c);
    }
    setupPartsMaterial(mat, 2);
    return;
  }
  if (arg.unknown18 != 0) {
    bool isSeparate = (info->unknown00 & MdsMdlInfoHeader::FLAG_UNKNOWN_4) && (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_0);
    if (isSeparate || (info->unknown04 & MdsMdlInfoHeader::PASS_FLAG_UNKNOWN_3)) {
      int isDrawn;
      if (!isSeparate) {
        int first = arg.unknown10 - arg.unknown18;
        if (first != 0) {
          callnstanceDefRender(arg, info, instans, first, 0);
        }
        int second = arg.unknown18 - arg.unknown1c;
        if (second == 0) {
          isDrawn = false;
        } else {
          setupPartsMaterial(mat, 6);
          isDrawn = true;
          callnstanceDefRender(arg, info, instans, second, first);
        }
        if (arg.unknown1c == 0) {
          if (!isDrawn) {
            return;
          }
        } else {
          setupPartsMaterial(mat, 7);
          unknown803(arg, info, instans, arg.unknown1c, second, first);
        }
      } else {
        int first = arg.unknown10 - arg.unknown18;
        if (first != 0) {
          callnstanceDefRender(arg, info, instans, first, 0);
        }
        int second = arg.unknown18 - arg.unknown1c;
        if (second == 0) {
          isDrawn = false;
        } else {
          if (arg.unknown28 == 0) {
            isDrawn = false;
          } else if (arg.unknown28 == 2) {
            setupPartsMaterial(mat, 4);
            isDrawn = true;
          } else {
            isDrawn = true;
            setupPartsMaterial(mat, 1);
          }
          callnstanceDefRender(arg, info, instans, second, first);
        }
        if (arg.unknown1c != 0) {
          setupPartsMaterial(mat, 5);
          unknown803(arg, info, instans, arg.unknown1c, second, first);
        } else if (!isDrawn) {
          return;
        }
      }
      setupPartsMaterial(mat, 8);
      return;
    }
  }
  callnstanceDefRender(arg, info, instans, arg.unknown10, 0);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: clears the pass flags of a query and steps to its sub query. User: DrMdoCtl::createInstanceOccBuff (0x71007f535c).
// Tried without it: 8 spellings of the two steps (one mov out of order); only a local reference alias of the pointer gives the same code.
static inline void resetAndStepQuery(DrResQueryObj *&query) {
  query->unknown38 &= ~0xc;
  query = query->unknown30;
}

// Writes the visibility ratio of each occlusion box of the positions to the etc uniform buffers (0x71007f535c). Returns the range count read before the buffers are created.
int DrMdoCtl::createInstanceOccBuff(const MdsMdlTopHeader *top, int count, DrResMdoPos *pos0, DrResMdoPos *pos1) {
  DrMdlMan *mdlMan = m_drMan->m_drMdlMan;
  DrResOccUniformObj *occUniform = mdlMan->m_drResOccUniformObj;
  DrResEtcUniformObj *etcUniform = mdlMan->m_drResEtcUniformObj;
  DrCalcViewWork *view = m_drMan->m_drCalcMan->m_drCalcViewWork;
  int posNum = top->unknown28;
  const unknown850 *entries = reinterpret_cast<const unknown850 *>(unknown30->unknown160_1->unknown08) + top->unknown2a;
  int result = etcUniform->unknown08;
  f32 *begin[10];
  f32 *end[10];
  for (int i = 0; i < posNum; i++) {
    begin[i] = static_cast<f32 *>(etcUniform->createUniformBuff(count << 4));
    end[i] = begin[i] + (count << 2);
  }
  DrResMdoPos *heads[2] = {pos0, pos1};
  for (int list = 0; list < 2; list++) {
    for (DrResMdoPos *pos = heads[list]; pos != nullptr; pos = pos->m_drResMdoPos) {
      u16 flags = pos->unknown1e;
      pos->unknown1e = flags & 0xfff0;
      pos->unknown20 = occUniform->unknown04;
      if (posNum > 0) {
        bool isUsed = false;
        const unknown850 *entry = entries;
        DrResQueryObj *query = pos->unknown00_1.m_drResQueryObj;
        for (int i = 0; i < posNum; i++, entry++) {
          f32 ratio = 0.0f;
          mm::Mat44 *matTbl = occUniform->getMatTbl();
          bool isVisible = false;
          f32 alpha = 0.0f;
          if (((1 << i) & flags) != 0 && query != nullptr) {
            if (view->unknown9aa != 0) {
              resetAndStepQuery(query);
              if (query != nullptr) {
                resetAndStepQuery(query);
              }
            } else {
              u32 passFirst = query->getOccZPassCount();
              query = query->unknown30;
              if (query == nullptr) {
                alpha = 0.0f;
              } else {
                u32 passSecond = query->getOccZPassCount();
                query = query->unknown30;
                if (passFirst == 0) {
                  alpha = (pos->unknown1e & (0x10 << i)) == 0 ? 0.0f : 1.0f;
                } else {
                  isVisible = passSecond != 0;
                  alpha = static_cast<f32>(passSecond) / static_cast<f32>(passFirst);
                }
              }
            }
          }
          if (matTbl != nullptr) {
            matTbl->unknown009(entry->unknown00, pos->m_mdsPosKeepData->unknown00);
            f32 distance = matTbl->unknown004().unknown005(view->unknown400);
            if (distance <= entry->unknown4c * entry->unknown4c) {
              if (alpha != 0.0f) {
                f32 length = sqrtf(distance);
                f32 start = entry->unknown4c * 0.8f;
                if (length >= start) {
                  alpha = alpha * ((length - start) / (entry->unknown4c * -0.2f) + 1.0f);
                }
              }
              if (entry->unknown42 & 2) {
                mm::Vec3 facing(0.0f, 0.0f, -1.0f);
                mm::Vec3 axis = matTbl->unknown026(facing);
                axis.unknown001();
                f32 dot = axis.unknown005(view->unknown410);
                if (dot >= entry->unknown50) {
                  f32 angle = mm::acos(dot);
                  f32 range = entry->unknown54 * 0.3f;
                  if (angle >= range) {
                    alpha = alpha * ((angle - range) / (entry->unknown54 * -0.7f) + 1.0f);
                  }
                  ratio = alpha;
                  if (isVisible) {
                    pos->unknown1e |= 0x10 << i;
                  }
                  isUsed = true;
                }
              } else {
                ratio = alpha;
                if (isVisible) {
                  pos->unknown1e |= 0x10 << i;
                }
                isUsed = true;
              }
              matTbl->unknown009(*matTbl, view->unknown200);
            }
          }
          if (ratio <= 0.0f) {
            pos->unknown1e &= ~(0x10 << i);
          }
          if ((pos->unknown1e & 0x800) != 0) {
            end[i] -= 4;
            *end[i] = ratio;
          } else {
            *begin[i] = ratio;
            begin[i] += 4;
          }
        }
        if (isUsed) {
          for (int j = 0; j < posNum; j++) {
            pos->unknown1e |= 1 << j;
          }
        }
      }
    }
  }
  return result;
}

} // namespace ml
