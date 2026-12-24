#include "dr/dr_pixl_post_obj_cube_map_ibl.h"

#include <math.h>
#include <string.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_cube_map_mip_map.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_lgt_global_ibl.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_render_array.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/cglib_uni_base_utility.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"

namespace ml {

const size_t DrPixlPostObjCubeMapIBL::s_UBElemnentSize[3] = {0xc0, 0x40, 0x10};

void (DrPixlPostObjCubeMapIBL::*const DrPixlPostObjCubeMapIBL::s_FuncUpdateUBTable[3])(u8 *work) = {
    &DrPixlPostObjCubeMapIBL::updateUB_ShMatrixList,
    &DrPixlPostObjCubeMapIBL::updateUB_ToProxySpace,
    &DrPixlPostObjCubeMapIBL::updateUB_IBLPos_WS,
};

DrPixlPostObjCubeMapIBL::DrPixlPostObjCubeMapIBL(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan) : DrPixlPostObj(drMan, pixlMan, postMan), unknown18(true), unknown210(0), unknown214(0) {
  for (int i = 0; i < 2; i++) {
    m_premTexture[i] = new (drMan->unknown0c) DrPixlRenderCubeMapMipMap(drMan);
    m_premTexture[i]->setTextureInfo(64.0f, 64.0f, GRL_SURFACE_FORMAT_R11G11B10F, false, 0);
  }
  m_premMipCount = 5;
  m_uniformBlock = new (drMan->unknown10) grlib::CGLibDblUniformBlock();
  m_uniformBlock->setup(0x110);
  memset(m_shMatrix, 0, sizeof(m_shMatrix));
  unknown1c0 = mm::Mat44::identity;
  unknown200 = mm::Vec3::zero;
}

DrPixlPostObjCubeMapIBL::~DrPixlPostObjCubeMapIBL() {
  if (m_premTexture[0] != nullptr) {
    delete m_premTexture[0];
    m_premTexture[0] = nullptr;
  }
  if (m_premTexture[1] != nullptr) {
    delete m_premTexture[1];
    m_premTexture[1] = nullptr;
  }
  if (m_uniformBlock != nullptr) {
    delete m_uniformBlock;
    m_uniformBlock = nullptr;
  }
}

void DrPixlPostObjCubeMapIBL::update() {}

void DrPixlPostObjCubeMapIBL::setUniformBlock(u32 index) const { m_uniformBlock->setUniformBlock(index); }

void DrPixlPostObjCubeMapIBL::setStorageBuffer(u32 index) const { m_uniformBlock->setStorageBuffer(index); }

u32 DrPixlPostObjCubeMapIBL::getPremMipCount() const { return m_premMipCount; }

grlib::CGLibTextureBuffer *DrPixlPostObjCubeMapIBL::getPremTexture() const { return m_premTexture[unknown214]->unknown70; }

const mm::Mat44 &DrPixlPostObjCubeMapIBL::getSHMatrix(u32 index) const { return m_shMatrix[unknown214][index]; }

void DrPixlPostObjCubeMapIBL::updateUB_ToProxySpace(u8 *work) { grlib::ShdMat44TransposeMat44(reinterpret_cast<f32 *>(work), unknown1c0); }

void DrPixlPostObjCubeMapIBL::updateUB_ShMatrixList(u8 *work) { grlib::ShdMat44TransposeMat44Array(reinterpret_cast<f32 *>(work), &m_shMatrix[unknown214][0], 3); }

void DrPixlPostObjCubeMapIBL::updateUB_IBLPos_WS(u8 *work) {
  // Reopen 2026-11-14 (P2): the game loads the whole IBL position (x and y in one 64-bit load, then z) before it stores the
  // first component of the vector (0x7100836be8); the local copy places the loads there.
  mm::Vec3 iblPosition = unknown200;
  mm::Vec4 position(iblPosition, 1.0f);
  grlib::ShdF32SetVec4(reinterpret_cast<f32 *>(work), &position.x);
}

void DrPixlPostObjCubeMapIBL::debugRender() {
  DrPixlPostParm *parm = m_drMan->unknown120[m_drMan->unknown1c98];
  u32 level = parm->unknown24c < m_premMipCount ? parm->unknown24c : m_premMipCount;
  f32 scale = parm->getToneMapOn() ? m_drMan->m_drPixlMan->unknown7f0->unknown188 : 1.0f;
  for (int face = 0; face < 6; face++) {
    m_drMan->m_drPixlMan->debugRenderCube(*m_premTexture[unknown214]->unknown70, face, level, false, 800 + face * 129, 0, 128, 128, true, scale);
  }
}

void DrPixlPostObjCubeMapIBL::getViewMatrixForFiltering(u32 face, mm::Mat44 &matrix) const {
  switch (face) {
  case 0:
    matrix.rows[0][0] = 0.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = -1.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = 1.0f;
    matrix.rows[1][2] = 0.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = 1.0f;
    matrix.rows[2][1] = 0.0f;
    matrix.rows[2][2] = 0.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  case 1:
    matrix.rows[0][0] = 0.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = 1.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = 1.0f;
    matrix.rows[1][2] = 0.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = -1.0f;
    matrix.rows[2][1] = 0.0f;
    matrix.rows[2][2] = 0.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  case 2:
    matrix.rows[0][0] = 1.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = 0.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = 0.0f;
    matrix.rows[1][2] = 1.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = 0.0f;
    matrix.rows[2][1] = -1.0f;
    matrix.rows[2][2] = 0.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  case 3:
    matrix.rows[0][0] = 1.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = 0.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = 0.0f;
    matrix.rows[1][2] = -1.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = 0.0f;
    matrix.rows[2][1] = 1.0f;
    matrix.rows[2][2] = 0.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  case 4:
    matrix.rows[0][0] = 1.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = 0.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = 1.0f;
    matrix.rows[1][2] = 0.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = 0.0f;
    matrix.rows[2][1] = 0.0f;
    matrix.rows[2][2] = 1.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  case 5:
    matrix.rows[0][0] = -1.0f;
    matrix.rows[0][1] = 0.0f;
    matrix.rows[0][2] = 0.0f;
    matrix.rows[0][3] = 0.0f;
    matrix.rows[1][0] = 0.0f;
    matrix.rows[1][1] = 1.0f;
    matrix.rows[1][2] = 0.0f;
    matrix.rows[1][3] = 0.0f;
    matrix.rows[2][0] = 0.0f;
    matrix.rows[2][1] = 0.0f;
    matrix.rows[2][2] = -1.0f;
    matrix.rows[2][3] = 0.0f;
    matrix.rows[3][0] = 0.0f;
    matrix.rows[3][1] = 0.0f;
    matrix.rows[3][2] = 0.0f;
    matrix.rows[3][3] = 1.0f;
    break;
  }
}

void DrPixlPostObjCubeMapIBL::updateUniformBlock() {
  u8 *buffer = reinterpret_cast<u8 *>(m_uniformBlock->getBuff());
  for (int i = 0; i < 3; i++) {
    (this->*s_FuncUpdateUBTable[i])(buffer);
    buffer += s_UBElemnentSize[i];
  }
  m_uniformBlock->updateData();
}

void DrPixlPostObjCubeMapIBL::render() {
  if (m_drMan->isIBLSkip()) {
    return;
  }
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrShdLgtGlobalIBL *globalIBL = m_drMan->m_drShdMan->m_drShdLgtMan->m_drShdLgtGlobalIBL;
  u32 slot = 0;
  mm::Vec3 iblPosition;
  if (!globalIBL->findSlotByPosition(viewWork->unknown400, slot, m_shMatrix[unknown214][0].unknown00, unknown1c0, iblPosition)) {
    return;
  }
  f32 blend;
  if (unknown18) {
    unknown210 = 0;
    blend = 1.0f;
    unknown18 = false;
  } else if (viewWork->unknown9a9) {
    unknown210 = 0;
    blend = 1.0f;
  } else {
    int frame;
    if (fabsf(iblPosition.x - unknown200.x) <= 1.0e-6f && fabsf(iblPosition.y - unknown200.y) <= 1.0e-6f && fabsf(iblPosition.z - unknown200.z) <= 1.0e-6f) {
      frame = unknown210;
      blend = static_cast<f32>(frame) / -30.0f + 1.0f;
    } else {
      frame = 30;
      blend = 0.0f;
      unknown210 = frame;
    }
    if (frame > 0) {
      unknown210 = frame - 1;
    }
  }
  unknown200 = iblPosition;
  if (blend < 1.0f) {
    f32 inverse = 1.0f - blend;
    for (int k = 0; k < 3; k++) {
      for (int i = 0; i < 16; i++) {
        m_shMatrix[unknown214][k].unknown00[i] = inverse * m_shMatrix[unknown214 ^ 1][k].unknown00[i] + blend * m_shMatrix[unknown214][k].unknown00[i];
      }
    }
  }
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x34);
  u32 blendPrevFrame = blend < 1.0f ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("BLEND_PREV_FRAME"), blendPrevFrame);
  shader->setDeclarationIdx(shader->getDeclarationOfs("USE_CUBE_ARRAY_TEX"), 2);
  shdList->bindQuadsTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_PASS");
  u32 matOffset = uniform.unknown001("gMat");
  u32 passOffset = uniform.unknown001("gPassParm");
  int curLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTCur");
  int prevLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTPrev");
  DrPixlRenderCubeMapMipMap *previous = m_premTexture[unknown214 ^ 1];
  grlib::CGLibRenderArrayCubeMap *current = m_drMan->m_drPixlMan->unknown7f0->unknown1f0;
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginCubeTexturePointSampling(true);
  apCache->setTexture(*current->unknown70, curLocation);
  apCache->setTexture(*previous->unknown70, prevLocation);
  mm::Mat44 matrix;
  mm::Vec4 passParm;
  for (int face = 0; face < 6; face++) {
    for (u32 mip = 0; mip <= m_premMipCount; mip++) {
      DrPixlRenderCubeMapMipMap *target = m_premTexture[unknown214];
      target->setRenderTarget(static_cast<grlib::GrlCubeMapFace>(face), mip);
      passParm = mm::Vec4(static_cast<f32>(mip), static_cast<f32>(slot), blend, 0.0f);
      uniform.setVec4SetVec4(passOffset, passParm);
      switch (face) {
      case 0:
        matrix.setRotY(1.5707964f);
        break;
      case 1:
        matrix.setRotY(-1.5707964f);
        break;
      case 2:
        matrix.unknown016(-1.5707964f);
        break;
      case 3:
        matrix.unknown016(1.5707964f);
        break;
      case 4:
        matrix.setRotY(0.0f);
        break;
      case 5:
        matrix.setRotY(3.1415927f);
        break;
      }
      uniform.setMat44SetMat44(matOffset, matrix);
      uniform.updateData();
      uniform.setUniformBlock();
      shdList->renderQuads();
      uniform.unknown20.Rebuilding();
      static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
      target->setColorInvalidate();
    }
  }
  if (unknown18) {
    unknown18 = false;
  }
  unknown214 ^= 1;
  updateUniformBlock();
}

} // namespace ml
