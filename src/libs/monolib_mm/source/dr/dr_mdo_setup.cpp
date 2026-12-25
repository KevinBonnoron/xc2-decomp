#include "dr/dr_mdo_setup.h"
#include "dr/dr_res_bit_tbl.h"

#include <math.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_ini_sys.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdo_mat.h"
#include "dr/dr_mdo_shd_set.h"
#include "dr/dr_pixl_deferred.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_obj_cube_map_ibl.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_res_mdo_mat.h"
#include "dr/dr_res_mdo_uniform_block.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_lgt_clustered.h"
#include "dr/dr_shd_lgt_hybrid.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_man.h"
#include "dr/dr_shd_mdo_dec_ext_tbl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_ctl_texture.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_one_uniform_block.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/cglib_tri_uniform_block.h"
#include "grlib/cglib_uniform_array.h"
#include "grlib/cglib_vtx_stm_out.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"

namespace ml {

// 0x71007f0c10, 65 instructions: DrMdoAnim's constructor (DrMdoNode, DrMdoMat) inlined, then the vtable of DrMdoSetup.
DrMdoSetup::DrMdoSetup(int viewNum) : DrMdoAnim(viewNum) {}

void DrMdoSetup::changeShader(bool isChange) {
  if (isChange) {
    unknown178 |= 1;
  } else {
    unknown178 &= ~1;
  }
}

void DrMdoSetup::beginMatInfo() { unknown001(); }

void DrMdoSetup::changeSeamMatInfo() {
  unknown17c = 0xffff;
  unknown17e = 0xffff;
  unknown179 = 0;
  unknown178 |= 0x10;
}

void DrMdoSetup::changeShaderMat(bool isChange) {
  if (isChange) {
    unknown178 |= 0x10;
  } else {
    unknown178 &= ~0x10;
  }
}

void DrMdoSetup::changeShaderPos() { unknown178 |= 2; }

void DrMdoSetup::setShader(DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatTechnique *technique, u32 matIndex, int mdlIndex, u32 bufferIndex) {
  if (unknown178 & 0x10) {
    setupMaterial(header);
  }
  const MdsMatValShaderCate *cate = reinterpret_cast<const MdsMatValShaderCate *>(unknown30->unknown78 + technique->unknown20);
  s16 passIndex = unknownf4;
  for (int i = 0; i < technique->unknown24; i++, cate++) {
    (this->*s_pUniBkMat[cate->unknown00])(cate, i, mdlIndex, matIndex, passIndex != 5, bufferIndex);
  }
  if (unknown178 & 0x11) {
    MdoWrkMatRes *matRes = unknown30;
    if (matRes->unknowne8 != nullptr) {
      if ((header->unknown04 & 0x84) == 0 || unknownf2 == 0 || unknownf2 == 2 || unknownf2 == 7) {
        m_drShdMdoDecExtTbl->setTextureList(reinterpret_cast<const MdsMatTextureInfo *>(matRes->unknown10 + header->unknown20), matRes->unknowne8, matRes->m_drResMdoSampler);
      } else {
        m_drShdMdoDecExtTbl->setTextureList(reinterpret_cast<const MdsMatTextureInfo *>(matRes->unknown10 + header->unknown5c), matRes->unknowne8, matRes->m_drResMdoSampler);
      }
    }
    int blockNum = technique->unknown24;
    if (technique->unknown1c != 0) {
      const u16 *textures = reinterpret_cast<const u16 *>(unknown30->unknown78 + technique->unknown18);
      for (int i = 0; i < technique->unknown1c; i++) {
        u32 location = m_drShdMdoDecExtTbl->getValGlobalParam(blockNum + i);
        (this->*s_pStaticTexture[textures[i]])(header, location, bufferIndex);
      }
    }
    // The game reloads the block count after the texture loop (0x71007f1854), keeps the texture count that the loop test reloaded in w8 and adds both in the preheader of the
    // image loop, after its pointer loads (0x71007f1878): both are locals loaded before the guard and summed in the loop. A sum written before the guard
    // (technique->unknown1c + technique->unknown24) is sunk to the top of the preheader instead.
    int textureNum = technique->unknown1c;
    int imageBase = technique->unknown24;
    if (technique->unknown38 != 0) {
      const u16 *images = reinterpret_cast<const u16 *>(unknown30->unknown78 + technique->unknown34);
      for (int i = 0; i < technique->unknown38; i++) {
        u32 location = m_drShdMdoDecExtTbl->getValGlobalParam(imageBase + textureNum + i);
        (this->*s_pStaticImage[images[i]])(header, location, 0);
      }
    }
  }
}

// Measured forms (1.0.0: 0x71007f1dcc, 66 instructions; the game also inlines it into partsDefRender). The order of the cases is free in the source and decides which machine
// blocks BranchFolding merges: the numeric order gives 68 instructions (the game shares `orr w4, wzr, #3` of case 1 with cases 4 and 5). A scratch search over the order of the six
// case groups {1}, {2, 3}, {4, 5}, {6, 7}, {8}, {9, 10} (720 orders) found 250 that give the game's 66; this order, the numeric one with case 8 last, is one of them. One
// setupDepthStencil call after a switch that assigns the arguments to locals gives 65 or 67 instructions (without or with a default), and the `| 0x20` cases falling through to the
// plain ones give 69: none matches.
void DrMdoSetup::setupPartsMaterial(const MdsMatInfoHeader *header, int mode) {
  MdoWrkMatSetupArg arg;
  getSetupMaterial(arg, header, mode);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->depthBegin();
  switch (mode) {
  case 1:
    apCache->setupDepthStencil(arg.unknown14, arg.unknown10, 0, 3);
    break;
  case 2:
  case 11:
    apCache->setupDepthStencil(arg.unknown14, 1, 1, 2);
    break;
  case 3:
  case 12:
    apCache->setupDepthStencil(arg.unknown14 | 0x20, 1, 1, 2);
    break;
  case 4:
    apCache->setupDepthStencil(arg.unknown14, 5, 0, 3);
    break;
  case 5:
    apCache->setupDepthStencil(arg.unknown14 | 0x20, 5, 0, 3);
    break;
  case 6:
    apCache->setupDepthStencil(arg.unknown14, 5, 0, 1);
    break;
  case 7:
    apCache->setupDepthStencil(arg.unknown14 | 0x20, 5, 0, 1);
    break;
  case 9:
    apCache->setupDepthStencil(arg.unknown14, 1, 0, 2);
    break;
  case 10:
    apCache->setupDepthStencil(arg.unknown14 | 0x20, 1, 0, 2);
    break;
  case 8:
    apCache->setupDepthStencil(arg.unknown14, arg.unknown10, arg.unknown04 != 0, arg.unknown08);
    break;
  }
}

// Measured forms (1.0.0: 0x71007f6d28, 73 instructions): the same switch as setupPartsMaterial, with its own jump table (0x7100f83cc0, that of setupPartsMaterial is 0x7100f83c90), after
// the depth write is forced on and the depth test follows the stencil (7 selects 3, the other values 2; read by mode 8 only). The switch is written out in both functions because a
// shared static helper (apCache, arg, mode) stays an out-of-line call in each of them (20 and 27 instructions against 66 and 73), and the same case order matches here too (the numeric
// order gives 75 instructions).
void DrMdoSetup::setupZPrePassPartsMaterial(const MdsMatInfoHeader *header, int mode) {
  MdoWrkMatSetupArg arg;
  getSetupMaterial(arg, header, mode);
  arg.unknown04 = 1;
  arg.unknown08 = arg.unknown10 == 7 ? 3 : 2;
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->depthBegin();
  switch (mode) {
  case 1:
    apCache->setupDepthStencil(arg.unknown14, arg.unknown10, 0, 3);
    break;
  case 2:
  case 11:
    apCache->setupDepthStencil(arg.unknown14, 1, 1, 2);
    break;
  case 3:
  case 12:
    apCache->setupDepthStencil(arg.unknown14 | 0x20, 1, 1, 2);
    break;
  case 4:
    apCache->setupDepthStencil(arg.unknown14, 5, 0, 3);
    break;
  case 5:
    apCache->setupDepthStencil(arg.unknown14 | 0x20, 5, 0, 3);
    break;
  case 6:
    apCache->setupDepthStencil(arg.unknown14, 5, 0, 1);
    break;
  case 7:
    apCache->setupDepthStencil(arg.unknown14 | 0x20, 5, 0, 1);
    break;
  case 9:
    apCache->setupDepthStencil(arg.unknown14, 1, 0, 2);
    break;
  case 10:
    apCache->setupDepthStencil(arg.unknown14 | 0x20, 1, 0, 2);
    break;
  case 8:
    apCache->setupDepthStencil(arg.unknown14, arg.unknown10, arg.unknown04 != 0, arg.unknown08);
    break;
  }
}

void DrMdoSetup::setupMaterial(const MdsMatInfoHeader *header) {
  MdoWrkMatSetupArg arg;
  getSetupMaterial(arg, header, 0);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->setupDepthStencil(arg.unknown14, arg.unknown10, arg.unknown04 != 0, arg.unknown08);
  if (!(unknown168 & 0x100)) {
    apCache->setupCulling(static_cast<DrApCullType>(header->unknown2a));
  } else {
    switch (static_cast<u16>(unknownf2)) {
    case 1:
    case 4:
    case 7:
    case 8:
      apCache->setupCulling(DR_AP_CULL_TYPE_UNKNOWN_2);
      break;
    default:
      apCache->setupCulling(static_cast<DrApCullType>(header->unknown2a));
      break;
    }
  }
  switch (static_cast<u16>(unknownf2)) {
  case 0:
  case 6:
    if (!(header->unknown04 & 0x80)) {
      u16 mask = 0x1f;
      if (header->unknown08 & 0x800) {
        mask |= 0x20;
      }
      if (header->unknown08 & 0x1000) {
        m_drMan->m_drMdlMan->unknown230->unknown0a = true;
        mask |= 0x40;
      }
      if (header->unknown08 & 0x2000) {
        m_drMan->m_drMdlMan->unknown230->unknown0b = true;
        mask |= 0x80;
      }
      if (header->unknown08 & 0x4000) {
        mask |= 0x400;
      }
      m_drMan->m_drPixlMan->selectGBuffRenderTarget(mask);
      apCache->setGBuffRender(0x77777777);
    }
    break;
  case 7:
    if (header->unknown04 & 0x400000) {
      if (arg.unknown00 == 11) {
        static const u32 targets[] = {1, 4, 2, 2, 2, 2, 4};
        u32 mask = 0;
        for (int i = 0; i < 7; i++) {
          if (header->unknown68 & (1 << i)) {
            mask |= targets[i];
          }
        }
        m_drMan->m_drPixlMan->selectGBuffRenderTarget(mask);
        apCache->setMrtGBuffRender(header->unknown68, mask);
      } else {
        apCache->setGBuffRender(0x77777777);
      }
    }
    break;
  case 8:
    if (!(header->unknown05 & 4)) {
      apCache->setRefractionRender();
    } else {
      apCache->endRefractionRender();
    }
    // fall through
  case 1:
  case 4: {
    u32 target;
    if (header->unknown04 & 0x200000) {
      switch (arg.unknown00) {
      case 2:
        target = 0xc0;
        break;
      case 3:
        target = 0x80;
        break;
      case 4:
        target = 0x140;
        break;
      default:
        target = 0x100;
        break;
      }
    } else if ((header->unknown04 & 0x400) && unknownf2 == 8) {
      target = 0x1f;
    } else if (header->unknown04 & 0x200) {
      target = 0x200;
    } else {
      target = 0x40;
    }
    m_drMan->m_drPixlMan->selectGBuffRenderTarget(target);
    break;
  }
  }
  apCache->setupAlphaBlend(arg.unknown0c);
}

void DrMdoSetup::createUniformBlock(const MdsMatInfoHeader *header, DrResMdoMat *mat) {
  MdoWrkMatRes *matRes = unknown30;
  const MdsMatShaderTbl *shader = reinterpret_cast<const MdsMatShaderTbl *>(matRes->unknown10 + header->unknown4c);
  const MdsMatTechnique *technique = &matRes->m_mdsMatTechnique[shader->unknown00];
  if (technique->unknown14 == 0) {
    return;
  }
  switch (shader->unknown04) {
  case 0:
  case 7:
  case 8:
    unknownf4 = 0;
    break;
  default:
    unknownf4 = 4;
    break;
  }
  int variableNum = technique->unknown14;
  const MdsMatVariableTbl *variable = reinterpret_cast<const MdsMatVariableTbl *>(matRes->unknown78 + technique->unknown10);
  grlib::CGLibDblUniformBlock &block = (*matRes->unknown90)[shader->unknown06];
  f32 *work = static_cast<f32 *>(block.getBuff());
  for (int i = 0; i < variableNum; i++, variable++) {
    work += (this->*s_pStockMaterial[variable->unknown00])(work, mat, header, variable);
  }
  block.updateData();
}

void DrMdoSetup::updateUniformBlock(const u32 *flags) {
  MdoWrkMatRes *matRes = unknown30;
  int matNum = matRes->unknown30;
  const MdsMatInfoHeader *header = matRes->unknown28;
  DrResMdoMat *mat = matRes->m_materialRes;
  for (int i = 0; i < matNum; i++, header++, mat++) {
    if (ML_BIT_TEST(flags, i)) {
      createUniformBlock(header, mat);
    }
  }
}

void DrMdoSetup::createMpfMatUniformBlock(const MdsMpfMatExtData *data, int index) {
  grlib::CGLibDblUniformBlock &block = (*unknown30->unknown90)[index];
  f32 *buff = static_cast<f32 *>(block.getBuff());
  unknown002 work;
  work.unknown00[0] = data->unknown00[0];
  work.unknown00[1] = data->unknown00[1];
  work.unknown00[2] = data->unknown00[2];
  work.unknown0c = data->unknown0c | data->unknown24 << 4;
  work.unknown10 = data->unknown10;
  work.unknown14 = data->unknown14;
  work.unknown18 = 0.0f;
  work.unknown1c = 0.0f;
  f32 start = data->unknown18;
  f32 end = data->unknown1c;
  f32 ratio = data->unknown20;
  if (start == 0.0f && end == 0.0f && ratio == 0.0f) {
    start = 7000.0f;
    end = 8000.0f;
    ratio = 1.0f;
  }
  work.unknown20 = start;
  work.unknown24 = 1.0f / (end - start + 1e-06f);
  work.unknown28 = ratio;
  work.unknown2c = 0.0f;
  grlib::ShdF32SetF32Array(buff, &work.unknown00[0], 12);
  block.updateData();
}

void DrMdoSetup::updateMpfMatUniformBlock() {
  const u8 *resource = unknown30->unknown10;
  const unknown003 *header = reinterpret_cast<const unknown003 *>(resource);
  const MdsMpfMatExtData *data = reinterpret_cast<const MdsMpfMatExtData *>(resource + header->unknown10);
  for (int i = 0; i < header->unknown14; i++, data++) {
    createMpfMatUniformBlock(data, i);
  }
}

void DrMdoSetup::getSetupMaterial(MdoWrkMatSetupArg &arg, const MdsMatInfoHeader *header, int mode) {
  arg.unknown00 = header->unknown2f;
  arg.unknown04 = header->unknown04 & 1;
  arg.unknown08 = header->unknown2e;
  arg.unknown0c = header->unknown29;
  arg.unknown10 = header->unknown2d;
  arg.unknown14 = header->unknown2c;
  // The game loads unknownf2 with ldrh here (0x710082dd18) while getShdIdx sign-extends it, so the switch takes the unsigned value.
  switch (static_cast<u16>(unknownf2)) {
  case 1:
    if (arg.unknown00 == 0) {
      arg.unknown0c = 1;
      arg.unknown00 = 1;
    }
    arg.unknown10 = 0;
    arg.unknown14 = 0;
    break;
  default:
    if (unknownf2 == 4) {
      arg.unknown04 = 0;
      arg.unknown10 = 0;
      arg.unknown14 = 0;
      if ((header->unknown04 & MdsMatInfoHeader::unknown015_26) || unknowne0 < 1.0f) {
        arg.unknown08 = 3;
        arg.unknown0c = 0;
      }
    } else {
      arg.unknown0c = 0;
      if (header->unknown04 & MdsMatInfoHeader::unknown015_2) {
        // Two arms storing 1 (0x710082de44 tests the byte at +0xfa, then bit 25 of the flags): one condition with || makes clang merge both tests into one branch.
        if (unknownf8 & unknown028_23) {
          arg.unknown04 = 1;
        } else if (header->unknown04 & MdsMatInfoHeader::unknown015_25) {
          arg.unknown04 = 1;
        } else {
          arg.unknown04 = 0;
          arg.unknown08 = 3;
        }
      } else if (!(header->unknown08 & MdsMatInfoHeader::unknown030_9) && (unknownfc & unknown027_11) && header->unknown28 == 0 &&
                 !(header->unknown04 & (MdsMatInfoHeader::unknown015_6 | MdsMatInfoHeader::unknown015_25)) && mode != 8) {
        arg.unknown04 = 0;
        arg.unknown08 = 3;
      } else {
        arg.unknown04 = 1;
      }
      if ((arg.unknown14 & 8) == 0) {
        arg.unknown14 |= 8;
      } else {
        arg.unknown14 &= ~8;
      }
      // Ruling 8: the two tests of unknown08 (and the unknown027_24 test after them) are written out in the default, case 7 and case 8 arms, as the game holds them
      // in each (0x710082de7c, 0x710082ddcc, 0x710082de0c; 0x710082de9c, 0x710082de34). A file-local helper over `arg` is inlined into other code (case 8 keeps its
      // constant 8 out of the select the game folds into lsr/and, 0x710082de10), and one taking and returning the flags by value merges the two tests into a single
      // load and mask, because the game stores arg.unknown14 and reloads unknown08 between them (0x710082de88, 0x710082de8c).
      if (header->unknown08 & MdsMatInfoHeader::unknown030_12) {
        arg.unknown14 |= 0x40;
      }
      if (header->unknown08 & MdsMatInfoHeader::unknown030_13) {
        arg.unknown14 |= 0x80;
      }
      if (!(unknownfc & unknown027_24)) {
        arg.unknown14 |= 2;
      }
    }
    if (unknownfc & unknown027_4) {
      arg.unknown10 = 1;
      arg.unknown14 |= 0x80;
    }
    break;
  case 7:
    arg.unknown04 = 0;
    if (header->unknown08 & MdsMatInfoHeader::unknown030_12) {
      arg.unknown14 |= 0x40;
    }
    if (header->unknown08 & MdsMatInfoHeader::unknown030_13) {
      arg.unknown14 |= 0x80;
    }
    break;
  case 8:
    arg.unknown0c = (header->unknown04 & MdsMatInfoHeader::unknown015_10) == 0 ? 7 : 0;
    arg.unknown10 = 1;
    arg.unknown14 = 8;
    if (header->unknown08 & MdsMatInfoHeader::unknown030_12) {
      arg.unknown14 |= 0x40;
    }
    if (header->unknown08 & MdsMatInfoHeader::unknown030_13) {
      arg.unknown14 |= 0x80;
    }
    if (!(unknownfc & unknown027_24)) {
      arg.unknown14 |= 2;
    }
    break;
  }
  arg.unknown14 &= ~0x20;
}

void DrMdoSetup::setupPrePassShader(int index, const MdsMatInfoHeader *header, int uniformIndex, int unused) {
  DrMdoShdSetPrePass shdSet;
  shdSet.m_drMdoSetup = this;
  shdSet.m_mdoWrkMatRes = unknown30;
  DrShdDataList *list = m_drMan->m_drShdMan->m_drShdDataList;
  (shdSet.*DrMdoShdSetPrePass::s_pPreMaterial[index])(index, header, uniformIndex, unused, list, DrMdoShdSetPrePass::PRE_PASS_TYPE_UNKNOWN_1);
}

void DrMdoSetup::setupThicknessShader(int index, const MdsMatInfoHeader *header, int uniformIndex, int unused, bool isFirst) {
  DrMdoShdSetPrePass shdSet;
  shdSet.m_drMdoSetup = this;
  shdSet.m_mdoWrkMatRes = unknown30;
  DrShdDataList *list = m_drMan->m_drShdMan->m_drShdDataList;
  DrMdoShdSetPrePass::PrePassType type;
  if (isFirst) {
    type = DrMdoShdSetPrePass::PRE_PASS_TYPE_UNKNOWN_2;
  } else {
    type = DrMdoShdSetPrePass::PRE_PASS_TYPE_UNKNOWN_3;
  }
  (shdSet.*DrMdoShdSetPrePass::s_pPreMaterial[index])(index, header, uniformIndex, unused, list, type);
}

void DrMdoSetup::setupShadowShader(DrShdDataList *list, int index, const MdsMatInfoHeader *header, int uniformIndex, int unused) {
  DrMdoShdSetShadow shdSet;
  shdSet.m_drMdoSetup = this;
  (shdSet.*DrMdoShdSetShadow::s_pShwMaterial[index])(index, header, uniformIndex, unused, list);
}

void DrMdoSetup::setupMpfShader(DrShdDataList *list, int index, const MdsMpfMatInfoHeader *header, const DrResMpfSampler *sampler, bool isPre) {
  DrMdoShdSetMpf shdSet;
  shdSet.m_drMdoSetup = this;
  shdSet.m_mdoWrkMatRes = unknown30;
  (shdSet.*DrMdoShdSetMpf::s_pMpfMaterial[index])(list->getMpfObj(index), list, header, sampler, isPre);
}

void DrMdoSetup::setupCharAvatarUniform() {}

void DrMdoSetup::setupDollAvatarUniform() {}

void DrMdoSetup::uniformBlock_Static(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  m_drMan->m_drCalcMan->m_drCalcViewWork->unknown7b0.setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_Material(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  (*unknown30->unknown90)[matIndex].setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_Light(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  m_drMan->m_drCalcMan->m_drCalcViewWork->unknown8c8.setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_Mdl(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  (*unknown30->unknowna0)[mdlIndex].setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_Bone(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  m_drMan->m_drShdMan->m_drShdDataList->unknown958.setStorageBuffer(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_OldMdl(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  grlib::CGLibTriUniformBlock &block = (*unknown30->unknowna0)[mdlIndex];
  u32 index = m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex);
  if (unknown168 & 0x200) {
    block.setUniformBlock(index);
  } else {
    block.setOldUniformBlock(index);
  }
}

void DrMdoSetup::uniformBlock_OldBone(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  DrShdDataList *dataList = m_drMan->m_drShdMan->m_drShdDataList;
  u32 index = m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex);
  if (unknown168 & 0x200) {
    dataList->unknown958.setStorageBuffer(index);
  } else {
    dataList->unknown980.setStorageBuffer(index);
  }
}

void DrMdoSetup::uniformBlock_no(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {}

void DrMdoSetup::uniformBlock_AvatarChar(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  unknown30->unknown110->unknown40->setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_AvatarDoll(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  unknown30->unknown110->unknown48->setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_Fog(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  m_drMan->m_drCalcMan->m_drCalcViewWork->unknown820.setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_Toon(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  m_drMan->m_drCalcMan->m_drCalcViewWork->unknown858.setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_VolTexCalc(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  (*unknown30->unknownb0)[bufferIndex].setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_GlobalIBL(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->m_drPixlPostObjCubeMapIBL->setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_ClusterParam(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  DrShdLgtClustered *clustered = m_drMan->m_drShdMan->m_drShdLgtMan->getHybridLight()->m_drShdLgtClustered;
  u32 index = m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex);
  if (cate->unknown03 & MdsMatValShaderCate::FLAG_UNKNOWN_0) {
    clustered->setParamStorageBuffer(m_drMan->unknown1c98, index);
  } else {
    clustered->setParamUniformBlock(m_drMan->unknown1c98, index);
  }
}

void DrMdoSetup::uniformBlock_ClusterPntList(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  DrShdLgtClustered *clustered = m_drMan->m_drShdMan->m_drShdLgtMan->getHybridLight()->m_drShdLgtClustered;
  u32 index = m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex);
  if (cate->unknown03 & MdsMatValShaderCate::FLAG_UNKNOWN_0) {
    clustered->setPntLightStorageBuffer(m_drMan->unknown1c98, index);
  } else {
    clustered->setPntLightUniformBlock(m_drMan->unknown1c98, index);
  }
}

void DrMdoSetup::uniformBlock_ClusterSptList(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  DrShdLgtClustered *clustered = m_drMan->m_drShdMan->m_drShdLgtMan->getHybridLight()->m_drShdLgtClustered;
  u32 index = m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex);
  if (cate->unknown03 & MdsMatValShaderCate::FLAG_UNKNOWN_0) {
    clustered->setSptLightStorageBuffer(m_drMan->unknown1c98, index);
  } else {
    clustered->setSptLightUniformBlock(m_drMan->unknown1c98, index);
  }
}

void DrMdoSetup::uniformBlock_ClusterIdxList(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  DrShdLgtClustered *clustered = m_drMan->m_drShdMan->m_drShdLgtMan->getHybridLight()->m_drShdLgtClustered;
  u32 index = m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex);
  if (cate->unknown03 & MdsMatValShaderCate::FLAG_UNKNOWN_0) {
    clustered->setLightListStorageBuffer(m_drMan->unknown1c98, index);
  } else {
    clustered->setLightListUniformBlock(m_drMan->unknown1c98, index);
  }
}

void DrMdoSetup::uniformBlock_ClusterAddressList(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  DrShdLgtClustered *clustered = m_drMan->m_drShdMan->m_drShdLgtMan->getHybridLight()->m_drShdLgtClustered;
  u32 index = m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex);
  if (cate->unknown03 & MdsMatValShaderCate::FLAG_UNKNOWN_0) {
    clustered->setPointerListStorageBuffer(m_drMan->unknown1c98, index);
  } else {
    clustered->setPointerListUniformBlock(m_drMan->unknown1c98, index);
  }
}

void DrMdoSetup::uniformBlock_RimBloomCalc(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  (*unknown30->unknownb8)[mdlIndex].setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

void DrMdoSetup::uniformBlock_Toon2(const MdsMatValShaderCate *cate, int paramIndex, int mdlIndex, int matIndex, bool isJitter, u32 bufferIndex) {
  m_drMan->m_drCalcMan->m_drCalcViewWork->unknown890.setUniformBlock(m_drShdMdoDecExtTbl->getValGlobalParam(paramIndex));
}

int DrMdoSetup::unimate_matColor(f32 *work, DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatVariableTbl *variable) {
  if (unknownf4 == 0 && (header->unknown04 & 0x80) == 0) {
    work[0] = mat->unknown08.r;
    work[1] = mat->unknown08.g;
    work[2] = mat->unknown08.b;
  } else {
    f32 gamma = m_drMan->m_drPixlMan->unknown00;
    work[0] = powf(mat->unknown08.r, gamma);
    work[1] = powf(mat->unknown08.g, gamma);
    work[2] = powf(mat->unknown08.b, gamma);
  }
  f32 alpha = mat->unknown08.a;
  if ((header->unknown08 & MdsMatInfoHeader::unknown030_8) == 0) {
    alpha *= unknowne0;
  }
  work[3] = alpha;
  return DrResMdoUniformBlock::s_nVarSizeTbl[DrResMdoUniformBlock::VAR_TYPE_UNKNOWN_24];
}

int DrMdoSetup::unimate_depthRatio(f32 *work, DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatVariableTbl *variable) {
  // The game computes the ratio before the four stores (0x710082e838 to 0x710082e848, fabs/fcsel ahead of `stp s2, s2`); stored in source order (value, value, 1.0f, ratio) the function has 16
  // differing rows (the register of the work pointer), `work[3]` first matches 20=20.
  f32 value = unknown30->unknownf8[header->unknown40 + variable->unknown02];
  f32 magnitude = fabsf(value);
  work[3] = magnitude < 1.0f ? 1.0f - magnitude : 0.0f;
  work[0] = value;
  work[1] = value;
  work[2] = 1.0f;
  return DrResMdoUniformBlock::s_nVarSizeTbl[DrResMdoUniformBlock::VAR_TYPE_UNKNOWN_9];
}

int DrMdoSetup::unimate_alphaInfo(f32 *work, DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatVariableTbl *variable) {
  work[0] = 1.0f;
  work[1] = mat->unknown18;
  f32 alpha = mat->unknown08.a;
  if ((header->unknown08 & MdsMatInfoHeader::unknown030_8) == 0) {
    alpha *= unknowne0;
  }
  work[2] = alpha;
  work[3] = m_bloom;
  return DrResMdoUniformBlock::s_nVarSizeTbl[DrResMdoUniformBlock::VAR_TYPE_UNKNOWN_23];
}

int DrMdoSetup::unimate_AvatarMapWrk(f32 *work, DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatVariableTbl *variable) {
  const u8 *indices = &unknown30->unknown48[header->unknown56 * 4];
  const mm::Col3 &color0 = m_avatarMapColor[indices[0]];
  const mm::Col3 &color1 = m_avatarMapColor[indices[1]];
  const mm::Col3 &color2 = m_avatarMapColor[indices[2]];
  work[0] = color0.r;
  work[1] = color0.g;
  work[2] = color0.b;
  work[3] = 0.0f;
  work[4] = color1.r;
  work[5] = color1.g;
  work[6] = color1.b;
  work[7] = 0.0f;
  work[8] = color2.r;
  work[9] = color2.g;
  work[10] = color2.b;
  work[11] = 0.0f;
  return DrResMdoUniformBlock::s_nVarSizeTbl[DrResMdoUniformBlock::VAR_TYPE_UNKNOWN_51];
}

int DrMdoSetup::unimate_texMatrix(f32 *work, DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatVariableTbl *variable) {
  MdoWrkMatRes *matRes = unknown30;
  grlib::ShdF32SetF32Array(work, &matRes->unknownf8[header->unknown40 + variable->unknown02], variable->unknown06 * 8);
  return DrResMdoUniformBlock::s_nVarSizeTbl[DrResMdoUniformBlock::VAR_TYPE_UNKNOWN_17] * variable->unknown06;
}

int DrMdoSetup::unimate_workFloat4(f32 *work, DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatVariableTbl *variable) {
  MdoWrkMatRes *matRes = unknown30;
  grlib::ShdF32SetF32Array(work, &matRes->unknownf8[header->unknown40 + variable->unknown02], variable->unknown06 * 4);
  return DrResMdoUniformBlock::s_nVarSizeTbl[DrResMdoUniformBlock::VAR_TYPE_UNKNOWN_18] * variable->unknown06;
}

int DrMdoSetup::unimate_workColor(f32 *work, DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatVariableTbl *variable) {
  MdoWrkMatRes *matRes = unknown30;
  grlib::ShdF32SetF32Array(work, &matRes->unknownf8[header->unknown40 + variable->unknown02], variable->unknown06 * 4);
  return DrResMdoUniformBlock::s_nVarSizeTbl[DrResMdoUniformBlock::VAR_TYPE_UNKNOWN_19] * variable->unknown06;
}

int DrMdoSetup::unimate_ProjectionMat(f32 *work, DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatVariableTbl *variable) {
  MdoWrkMatRes *matRes = unknown30;
  const f32 *values = &matRes->unknownf8[header->unknown40 + variable->unknown02];
  for (int i = 0; i < variable->unknown06; i++, work += 12) {
    grlib::ShdF32TransposeMat34(work, &values[i * 16]);
  }
  return DrResMdoUniformBlock::s_nVarSizeTbl[DrResMdoUniformBlock::VAR_TYPE_UNKNOWN_20] * variable->unknown06;
}

int DrMdoSetup::unimate_NomProjectionMat(f32 *work, DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatVariableTbl *variable) {
  MdoWrkMatRes *matRes = unknown30;
  const f32 *values = &matRes->unknownf8[header->unknown40 + variable->unknown02];
  for (int i = 0; i < variable->unknown06; i++, work += 12) {
    grlib::ShdF32TransposeMat34(work, &values[i * 16]);
  }
  return DrResMdoUniformBlock::s_nVarSizeTbl[DrResMdoUniformBlock::VAR_TYPE_UNKNOWN_50] * variable->unknown06;
}

int DrMdoSetup::unimate_DollTexWork(f32 *work, DrResMdoMat *mat, const MdsMatInfoHeader *header, const MdsMatVariableTbl *variable) {
  MdoWrkMatRes *matRes = unknown30;
  const MdsMatTextureInfo *infos = reinterpret_cast<const MdsMatTextureInfo *>(matRes->unknown10 + header->unknown20);
  grlib::CGLibTextureBuffer *texture = matRes->unknowne8[infos[variable->unknown02].unknown00];
  f32 width = texture->getWidth();
  f32 height = texture->getHeight();
  work[0] = 1.0f / width;
  work[1] = 1.0f / height;
  work[2] = width;
  work[3] = height;
  // The two products are computed before both stores (game 0x710082ec04: fmul s2, fmul s0, then the stp at 0x710082ec10): with the stores written directly
  // the second fmul follows the first store in the IR after InstCombine (measured with -print-after-all) and lands in s1 instead of the game's s0 (2 rows).
  f32 halfWidth = work[0] * 0.5f;
  f32 halfHeight = work[1] * 0.5f;
  work[4] = halfWidth;
  work[5] = halfHeight;
  return DrResMdoUniformBlock::s_nVarSizeTbl[DrResMdoUniformBlock::VAR_TYPE_UNKNOWN_10];
}

void DrMdoSetup::varStTex_ColorTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 0);
  cache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(0)->unknown70, location);
}

void DrMdoSetup::varStTex_NormalTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 0);
  cache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(2)->unknown70, location);
}

void DrMdoSetup::varStTex_LightTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  grlib::CGLibCtlShader::setMemoryBarrierBit(4);
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 0);
  cache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(15)->unknown70, location);
}

void DrMdoSetup::varStTex_DepthTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 0);
  cache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(4)->unknown70, location);
}

void DrMdoSetup::varStTex_RefTex(const MdsMatInfoHeader *header, u32 location, u32 index) {}

void DrMdoSetup::varStTex_ShadowMap(const MdsMatInfoHeader *header, u32 location, u32 index) {
  grlib::CGLibTextureBuffer *texture = m_drMan->m_drPixlMan->unknown7f0->m_drPixlDeferred->getShadowMapTexture();
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  cache->setTexture(*texture, location);
}

void DrMdoSetup::varStTex_AvatarFaceMap1(const MdsMatInfoHeader *header, u32 location, u32 index) {
  m_drMan->m_drPixlMan->unknown7f0->m_drPixlDeferred->getShadowMapTexture();
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  cache->setTexture(*unknown30->unknown110->unknown08[0], location);
}

void DrMdoSetup::varStTex_Capture1(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrAPCache *cache = m_drMan->m_drAPCache;
  grlib::CGLibRenderTarget *target = pixlMan->unknown10[1].unknown1d0;
  cache->beginTexSampling(2, 1);
  cache->setTexture(target != nullptr ? *pixlMan->unknown10[1].unknown1d0->unknown70 : *pixlMan->getDammyTexObj(), location);
}

void DrMdoSetup::varStTex_Capture2(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  cache->beginTexSampling(2, 1);
  grlib::CGLibRenderTarget *target = pixlMan->unknown10[2].unknown1d0;
  cache->setTexture(target != nullptr ? *target->unknown70 : *pixlMan->getDammyTexObj(), location);
}

void DrMdoSetup::varStTex_Capture3(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  cache->beginTexSampling(2, 1);
  grlib::CGLibRenderTarget *target = pixlMan->unknown10[3].unknown1d0;
  cache->setTexture(target != nullptr ? *target->unknown70 : *pixlMan->getDammyTexObj(), location);
}

void DrMdoSetup::varStTex_RefractionMap(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrAPCache *cache = m_drMan->m_drAPCache;
  grlib::CGLibRenderTarget *target = pixlMan->unknown7f0->m_drPixlPostMan->unknownd0;
  cache->beginTexSampling(2, 1);
  cache->setTexture(target != nullptr ? *target->unknown70 : *pixlMan->getDammyTexObj(), location);
}

void DrMdoSetup::varStTex_ColorDepTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 0);
  cache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(0)->unknown70, location);
}

void DrMdoSetup::varStTex_AvatarFaceMap2(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  cache->setTexture(*unknown30->unknown110->unknown08[1], location);
}

void DrMdoSetup::varStTex_AvatarEyeTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  cache->beginTexSampling(2, 1);
  cache->setMipMapOn(*unknown30->unknown110->unknown28);
  cache->setTexture(*unknown30->unknown110->unknown28, location);
}

void DrMdoSetup::varStTex_CaptureMain(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrAPCache *cache = m_drMan->m_drAPCache;
  grlib::CGLibRenderTarget *target = pixlMan->unknown10[0].unknown1d0;
  cache->beginTexSampling(2, 1);
  cache->setTexture(target != nullptr ? *pixlMan->unknown10[0].unknown1d0->unknown70 : *pixlMan->getDammyTexObj(), location);
}

void DrMdoSetup::varStTex_BaseColorTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 0);
  cache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(0)->unknown70, location);
}

void DrMdoSetup::varStTex_ScreenCapTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrPixlRenderTarget *target = m_drMan->m_drPixlMan->getPixlObj(5);
  if (target != nullptr) {
    DrAPCache *cache = m_drMan->m_drAPCache;
    cache->beginTexSampling(2, 1);
    cache->setTexture(*target->unknown70, location);
  }
}

void DrMdoSetup::varStTex_ToonGradTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  const grlib::CGLibTextureBuffer *texture = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->getToonGradTex();
  if (texture != nullptr) {
    cache->setTexture(*texture, location);
  }
}

void DrMdoSetup::varStTex_RefLightTex(const MdsMatInfoHeader *header, u32 location, u32 index) {}

void DrMdoSetup::varStTex_GlobalIBLIndexTex(const MdsMatInfoHeader *header, u32 location, u32 index) {}

void DrMdoSetup::varStTex_BackFaceDepthTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 0);
  cache->setTexture(*m_drMan->m_drPixlMan->getBackFaceDepthTexture()->unknown70, location);
}

void DrMdoSetup::varStTex_DownDepthTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  cache->setTexture(*m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->getDownDepth()->unknown70, location);
}

void DrMdoSetup::varStTex_DownBaseColorTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  grlib::CGLibTextureBuffer *texture;
  if (pixlMan->unknown7f0->m_drPixlPostMan->unknown108 >= 0.05f) {
    texture = pixlMan->getPixlObj(16)->unknown70;
  } else {
    texture = pixlMan->getDammyTexObj();
  }
  cache->setTexture(*texture, location);
}

void DrMdoSetup::varStTex_SpecularIBLTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  const grlib::CGLibTextureBuffer *texture;
  if (!m_drMan->isIBLSkip()) {
    DrPixlPostObjCubeMapIBL *ibl = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->m_drPixlPostObjCubeMapIBL;
    cache->beginCubeTextureSampling(true);
    texture = ibl->getPremTexture();
  } else {
    cache->beginCubeTextureSampling(true);
    texture = &m_drMan->m_drIniSys->unknown98[12];
  }
  cache->setTexture(*texture, location);
}

void DrMdoSetup::varStTex_ClusterIdxListTex(const MdsMatInfoHeader *header, u32 location, u32 index) {}

void DrMdoSetup::varStTex_VelocityTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 0);
  cache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(3)->unknown70, location);
}

void DrMdoSetup::varStTex_RefractionAfterTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrAPCache *cache = m_drMan->m_drAPCache;
  grlib::CGLibRenderTarget *target = pixlMan->unknown7f0->m_drPixlPostMan->unknownd0;
  cache->beginTexSampling(2, 1);
  cache->setTexture(target != nullptr ? *target->unknown70 : *pixlMan->getDammyTexObj(), location);
}

void DrMdoSetup::varStTex_DiffuseIBL(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  cache->setTexture(*m_drMan->m_drPixlMan->getDiffIBLObj()->unknown70, location);
}

void DrMdoSetup::varStTex_AOTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 0);
  cache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(2)->unknown70, location);
}

void DrMdoSetup::varStTex_EtcTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 0);
  cache->setTexture(*m_drMan->m_drPixlMan->getPixlObj(1)->unknown70, location);
}

void DrMdoSetup::varStTex_ToonDarkGradTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  const grlib::CGLibTextureBuffer *texture = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan->getToonDarkGradTex();
  if (texture != nullptr) {
    cache->setTexture(*texture, location);
  }
}

void DrMdoSetup::varStTex_AmbBRDFTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  cache->setTexture(m_drMan->m_drIniSys->unknown98[3], location);
}

void DrMdoSetup::varStTex_ToonRimTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(2, 1);
  cache->setTexture(m_drMan->m_drIniSys->unknown98[6], location);
}

void DrMdoSetup::varStTex_VolumeTex00(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->begin3DTextureWarpSampling();
  MdoWrkVanishEffect *effect = getVanishEffectWrk(index, 2);
  int slot = 7;
  if (effect != nullptr) {
    slot = effect->unknowna8 + 7;
  }
  cache->setTexture(m_drMan->m_drIniSys->unknown98[slot], location);
}

void DrMdoSetup::varStTex_VolumeTex01(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->begin3DTextureWarpSampling();
  cache->setTexture(m_drMan->m_drIniSys->unknown98[7], location);
}

void DrMdoSetup::varStTex_OrientationTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(0, 0);
  cache->setTexture(m_drMan->m_drIniSys->unknown98[15], location);
}

void DrMdoSetup::varStTex_FlagWaveTex0(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(0, 1);
  cache->setTexture(m_drMan->m_drIniSys->unknown98[16], location);
}

void DrMdoSetup::varStTex_FlagWaveTex1(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  cache->beginTexSampling(0, 1);
  cache->setTexture(m_drMan->m_drIniSys->unknown98[17], location);
}

void DrMdoSetup::varStTex_DitherTex(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  const grlib::CGLibTextureBuffer *texture;
  if ((header->unknown08 & MdsMatInfoHeader::unknown030_10) == 0) {
    cache->beginTexSampling(2, 0);
    texture = &m_drMan->m_drIniSys->unknown98[1];
  } else {
    cache->beginTexSampling(0, 1);
    texture = m_drMan->m_drPixlMan->getDammyWhiteTexObj();
  }
  cache->setTexture(*texture, location);
}

void DrMdoSetup::varStTex_Capture4(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrAPCache *cache = m_drMan->m_drAPCache;
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  cache->beginTexSampling(2, 1);
  // Out of range in the game too: there are four resources.
  grlib::CGLibRenderTarget *target = pixlMan->unknown10[4].unknown1d0;
  cache->setTexture(target != nullptr ? *target->unknown70 : *pixlMan->getDammyTexObj(), location);
}

void DrMdoSetup::varStTex_Movie0(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrAPCache *cache = m_drMan->m_drAPCache;
  grlib::CGLibTextureBuffer *texture = pixlMan->unknown808[0];
  if (pixlMan->unknown828[0] != 0) {
    cache->beginTexSampling(2, 1);
  } else {
    cache->beginTexSampling(2, 0);
  }
  if (texture == nullptr) {
    cache->setMipMapOn(*pixlMan->getDammyTexObj());
    cache->setTexture(*pixlMan->getDammyTexObj(), location);
  } else {
    cache->setMipMapOn(*texture);
    cache->setTexture(*texture, location);
  }
}

// Repeats the texture block of varStTex_Movie0, varStTex_Movie2 and varStTex_Movie3 (movie 1): each of the four game functions holds the whole
// block (40 instructions). With the block in one shared helper clang does not inline it and every function shrinks to a call (7 instructions).
void DrMdoSetup::varStTex_Movie1(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrAPCache *cache = m_drMan->m_drAPCache;
  grlib::CGLibTextureBuffer *texture = pixlMan->unknown808[1];
  if (pixlMan->unknown828[1] != 0) {
    cache->beginTexSampling(2, 1);
  } else {
    cache->beginTexSampling(2, 0);
  }
  if (texture == nullptr) {
    cache->setMipMapOn(*pixlMan->getDammyTexObj());
    cache->setTexture(*pixlMan->getDammyTexObj(), location);
  } else {
    cache->setMipMapOn(*texture);
    cache->setTexture(*texture, location);
  }
}

void DrMdoSetup::varStTex_Movie2(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrAPCache *cache = m_drMan->m_drAPCache;
  grlib::CGLibTextureBuffer *texture = pixlMan->unknown808[2];
  if (pixlMan->unknown828[2] != 0) {
    cache->beginTexSampling(2, 1);
  } else {
    cache->beginTexSampling(2, 0);
  }
  if (texture == nullptr) {
    cache->setMipMapOn(*pixlMan->getDammyTexObj());
    cache->setTexture(*pixlMan->getDammyTexObj(), location);
  } else {
    cache->setMipMapOn(*texture);
    cache->setTexture(*texture, location);
  }
}

void DrMdoSetup::varStTex_Movie3(const MdsMatInfoHeader *header, u32 location, u32 index) {
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  DrAPCache *cache = m_drMan->m_drAPCache;
  grlib::CGLibTextureBuffer *texture = pixlMan->unknown808[3];
  if (pixlMan->unknown828[3] != 0) {
    cache->beginTexSampling(2, 1);
  } else {
    cache->beginTexSampling(2, 0);
  }
  if (texture == nullptr) {
    cache->setMipMapOn(*pixlMan->getDammyTexObj());
    cache->setTexture(*pixlMan->getDammyTexObj(), location);
  } else {
    cache->setMipMapOn(*texture);
    cache->setTexture(*texture, location);
  }
}

void DrMdoSetup::varStImg_BaseColor(const MdsMatInfoHeader *header, u32 location, u32 index) { grlib::CGLibCtlTexture::setUAVTexture(*m_drMan->m_drPixlMan->getPixlObj(0)->unknown70, location, 0, 0); }

void DrMdoSetup::varStImg_Etc(const MdsMatInfoHeader *header, u32 location, u32 index) { grlib::CGLibCtlTexture::setUAVTexture(*m_drMan->m_drPixlMan->getPixlObj(1)->unknown70, location, 0, 0); }

void DrMdoSetup::varStImg_Normal(const MdsMatInfoHeader *header, u32 location, u32 index) { grlib::CGLibCtlTexture::setUAVTexture(*m_drMan->m_drPixlMan->getPixlObj(2)->unknown70, location, 0, 0); }

void DrMdoSetup::varStImg_Velocity(const MdsMatInfoHeader *header, u32 location, u32 index) { grlib::CGLibCtlTexture::setUAVTexture(*m_drMan->m_drPixlMan->getPixlObj(3)->unknown70, location, 0, 0); }

void DrMdoSetup::varStImg_ZBuff(const MdsMatInfoHeader *header, u32 location, u32 index) { grlib::CGLibCtlTexture::setUAVTexture(*m_drMan->m_drPixlMan->getPixlObj(4)->unknown70, location, 0, 0); }

} // namespace ml
