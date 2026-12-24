#include "dr/dr_shd_cube_cap_filter.h"

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_render_cube_map_mip_map.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_render_array.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "mm_math/mm_vec4.h"

namespace ml {

DrShdCubeCapFilter::DrShdCubeCapFilter(DrMan *man) : m_drMan(man) {}

DrShdCubeCapFilter::~DrShdCubeCapFilter() {}

void DrShdCubeCapFilter::getViewMatrixForFiltering(u32 face, mm::Mat44 &matrix) { unknown904(face, matrix); }

void DrShdCubeCapFilter::applyBoxFiltering(DrPixlRenderCubeMapMipMap *source, DrPixlRenderCubeMapMipMap *dest) {
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrAPGxType::setupScreenQuads(false);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getDebugShdObj(9);
  shdList->bindShdVertex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 matOffset = uniform.unknown001("gmat");
  u32 calcOffset = uniform.unknown001("calc[0]");
  u32 lodOffset = uniform.unknown001("lod");
  int location = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTex");
  int mipCount = source->unknown187c;
  mm::Mat44 matrix;
  for (size_t i = 0; i < 2; i++) {
    for (int level = 1; level < mipCount; level++) {
      DrPixlRenderCubeMapMipMap *target;
      u32 sourceLevel;
      f32 step;
      if (i == 0) {
        sourceLevel = level - 1;
        apCache->beginCubeTextureSampling(true);
        apCache->setTexture(*source->unknown70, location);
        step = 2.0f / (static_cast<int>(source->unknown1880) >> sourceLevel);
        target = source;
      } else {
        apCache->beginCubeTextureSampling(true);
        apCache->setTexture(*source->unknown70, location);
        step = 1.0f / (static_cast<int>(source->unknown1880) >> level);
        sourceLevel = level;
        target = dest;
      }
      mm::Vec4 direction = mm::Vec4::zero;
      (&direction.x)[i] = 1.0f;
      mm::Vec4 offsets[6];
      int j = -3;
      for (int k = 0; k < 6; k++) {
        offsets[k] = direction * static_cast<f32>(j) * step + mm::Vec4::unitZ * (1.0f / 6.0f);
        if (++j == 0) {
          ++j;
        }
      }
      for (u32 face = 0; face < 6; face++) {
        target->setRenderTarget(static_cast<grlib::GrlCubeMapFace>(face), level);
        getViewMatrixForFiltering(face, matrix);
        uniform.setF32SetF32Array(calcOffset, &offsets[0].x, 24);
        mm::Vec4 lod;
        lod = mm::Vec4::unitX * static_cast<f32>(sourceLevel);
        uniform.setVec4SetVec4(lodOffset, lod);
        uniform.setMat44SetMat44(matOffset, matrix);
        uniform.updateData();
        uniform.setUniformBlock();
        shdList->renderQuads();
        uniform.unknown20.Rebuilding();
        static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
        target->setColorInvalidate();
      }
    }
  }
}

} // namespace ml
