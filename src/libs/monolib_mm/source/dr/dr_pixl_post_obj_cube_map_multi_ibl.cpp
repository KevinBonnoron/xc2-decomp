#include "dr/dr_pixl_post_obj_cube_map_multi_ibl.h"

#include <string.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_fog_man.h"
#include "dr/dr_light_man.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_cube_map_mip_map.h"
#include "dr/dr_requet_ibl.h"
#include "dr/dr_shd_cube_cap_filter.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_lgt_global_ibl.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_render_array.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/cglib_uni_base_utility.h"
#include "grlib/cglib_util_sh.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"

// Spherical harmonics helpers of the unit (second order, 9 coefficients). The game keeps them in the namespace
// _cubemap_multi_ibl_ (_ZN19_cubemap_multi_ibl_5shMulEPff).
namespace _cubemap_multi_ibl_ {

void shMul(f32 *sh, f32 scale) {
  for (int i = 0; i < 9; i++) {
    sh[i] = sh[i] * scale;
  }
}

void shMulAdd(f32 *sh, const f32 *add, f32 scale) {
  for (u32 i = 0; i < 9; i++) {
    sh[i] += add[i] * scale;
  }
}

void shLerp(f32 *sh, const f32 *a, const f32 *b, f32 t) {
  f32 inverse = 1.0f - t;
  for (int i = 0; i < 9; i++) {
    sh[i] = inverse * a[i] + b[i] * t;
  }
}

} // namespace _cubemap_multi_ibl_

namespace ml {

// Inferred role: the component of a colour by its index; original name unknown.
static inline f32 unknown001(const mm::Col3 &color, u32 index) {
  switch (index) {
  case 0:
    return color.r;
  case 1:
    return color.g;
  case 2:
    return color.b;
  }
  return 0.0f;
}

DrPixlPostObjCubeMapMultiIBL::DrPixlPostObjCubeMapMultiIBL(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan)
    : DrPixlPostObj(drMan, pixlMan, postMan), unknown5dc(false), unknown64c(2), unknown6d8(0) {
  // The two textures are written out twice, not looped: the game keeps two ALLOC_HANDLE stack slots (+0x38 and +0x30
  // at 0x71008b9078 and 0x71008b90d0), one per `new`, and a loop would share a single slot.
  unknown5c8[0] = new (drMan->unknown0c) DrPixlRenderCubeMapMipMap(drMan);
  unknown5c8[0]->setTextureInfo(64.0f, 64.0f, GRL_SURFACE_FORMAT_R11G11B10F, false, 0);
  unknown5c8[1] = new (drMan->unknown0c) DrPixlRenderCubeMapMipMap(drMan);
  unknown5c8[1]->setTextureInfo(64.0f, 64.0f, GRL_SURFACE_FORMAT_R11G11B10F, false, 0);
  m_premMipCount = 5;
  m_cGLibVtxVertex.createVertexBuff(unknown64c * unknown64c * 6 * 16, 16);
  void *buffer;
  u32 size;
  m_cGLibVtxVertex.lock(&buffer, &size);
  for (int face = 0; face < 6; face++) {
    for (u32 y = 0; y < unknown64c; y++) {
      for (u32 x = 0; x < unknown64c; x++) {
        f32 *texel = static_cast<f32 *>(buffer) + ((face * unknown64c + y) * unknown64c + x) * 4;
        mm::Vec3 vector;
        grlib::CGLibUtilSH::TexelCoordToVect(vector, face, y, x, unknown64c);
        texel[0] = vector.x;
        texel[1] = vector.y;
        texel[2] = vector.z;
        texel[3] = grlib::CGLibUtilSH::TexelCoordSolidAngle(face, y, x, unknown64c) * 0.33334f;
      }
    }
  }
  m_cGLibVtxVertex.unlock();
  unknown6e0 = 0x90;
  unknown6dc = unknown64c * unknown64c * 6 * unknown6e0;
  grlib::CGLibVtxAttr attributes[1];
  attributes[0] = {unknown073_46, 0, 0, 0};
  m_cGLibVtxFetch.createFetchObj(attributes, 1);
  unknown678[0].createWorkBuff(unknown6dc);
  unknown678[1].createWorkBuff(unknown6dc);
  m_drShdCubeCapFilter = new (drMan->unknown0c) DrShdCubeCapFilter(drMan);
}

DrPixlPostObjCubeMapMultiIBL::~DrPixlPostObjCubeMapMultiIBL() {
  if (m_drShdCubeCapFilter != nullptr) {
    delete m_drShdCubeCapFilter;
    m_drShdCubeCapFilter = nullptr;
  }
  unknown678[0].release();
  unknown678[1].release();
  m_cGLibVtxFetch.release();
  m_cGLibVtxVertex.release();
  for (s32 i = 0; i < 2; i++) {
    if (unknown5c8[i] != nullptr) {
      delete unknown5c8[i];
      unknown5c8[i] = nullptr;
    }
  }
}

void DrPixlPostObjCubeMapMultiIBL::render() {
  for (mm::mtl::FixedQueue<DrRequetIBL, 30>::iterator it = unknown18.begin(); it != unknown18.end();) {
    u8 state = *(*it).unknown28;
    if (state == 0 || state == 2 || state == 3) {
      it = unknown18.erase(it);
    } else {
      ++it;
    }
  }
  if (m_drMan->isIBLSkip() || !m_drMan->unknown120[m_drMan->unknown1c98]->unknown269) {
    return;
  }
  for (mm::mtl::FixedQueue<DrRequetIBL, 30>::iterator it = unknown18.begin(); it != unknown18.end(); ++it) {
    DrRequetIBL &request = *it;
    if (*request.unknown28 == 1 && request.getVersion() == 2) {
      relightCubeMap2(request);
      generateSH2(request);
      (*request.unknown28)++;
    }
  }
  unknown6d8 ^= 1;
  m_drMan->m_drShdMan->m_drShdLgtMan->m_drShdLgtGlobalIBL->updateUniformBlock(m_drMan->unknown1c98);
}

bool DrPixlPostObjCubeMapMultiIBL::requestIBL(DrRequetIBL &request) {
  if (!m_drMan->unknown120[m_drMan->unknown1c98]->unknown269 || unknown18.full()) {
    return false;
  }

  int count = 0;
  for (mm::mtl::FixedQueue<DrRequetIBL, 30>::iterator it = unknown18.begin(); it != unknown18.end(); ++it) {
    if ((*it).unknown20 == request.unknown20) {
      if (*(*it).unknown28 == 1) {
        return false;
      }
      if (++count == 4) {
        return false;
      }
    }
  }

  *request.unknown28 = 1;
  unknown18.push(request);
  return true;
}

void DrPixlPostObjCubeMapMultiIBL::cancelIBL(u64 id) {
  for (mm::mtl::FixedQueue<DrRequetIBL, 30>::iterator it = unknown18.begin(); it != unknown18.end(); ++it) {
    if ((*it).unknown20 == id) {
      *(*it).unknown28 = 3;
    }
  }
}

void DrPixlPostObjCubeMapMultiIBL::getViewMatrixForFiltering(u32 face, mm::Mat44 &matrix) { unknown904(face, matrix); }

void DrPixlPostObjCubeMapMultiIBL::outputPremToDDS() {}

void DrPixlPostObjCubeMapMultiIBL::update() {}

void DrPixlPostObjCubeMapMultiIBL::debugRender() const {}

u32 DrPixlPostObjCubeMapMultiIBL::getPremMipCount() const { return m_premMipCount; }

void DrPixlPostObjCubeMapMultiIBL::relightCubeMap2(DrRequetIBL &request) {
  grlib::CGLibRenderArrayCubeMap *target = request.unknown08;
  DrAPGxType::setupScreenQuads(false);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrFogMan *fogMan = m_drMan->m_drFogMan;
  bool isFogOn = fogMan->isFogOn();
  u32 textureNum = request.getTextureNum();
  u32 staticIndex = (textureNum >= 7 && m_drMan->unknown1d76 != 0) ? 1 : 2;
  DrShdDataObj *shader = shdList->getPostShdObj(0x3c);
  u32 fogIndex = isFogOn ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_FOG"), fogIndex);
  shader->setDeclarationIdx(shader->getDeclarationOfs("ENABLE_STATIC"), staticIndex);
  shdList->bindQuadsTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_CMN");
  grlib::CGLibUniformEtcUtility passUniform(shader);
  passUniform.setUseUniformBlock("U_PASS");
  u32 lightOffset = uniform.unknown001("gLgt[0]");
  u32 parmOffset = uniform.unknown001("gParm[0]");
  u32 matrixOffset = passUniform.unknown001("gmat");
  u32 lodOffset = passUniform.unknown001("glod");
  static const char *textureNames[7] = {"gTWhiteDir", "gTWhiteDirWithShadow", "gTFogSky", "gTFogSun", "gTFogSide", "gTAmbient", "gTStatic"};
  int locations[7];
  for (u32 i = 0; i < textureNum; i++) {
    const char *name = textureNames[i];
    locations[i] = (shader->unknown38 + shader->unknown58)->getTextureLocation(name);
  }
  apCache->beginCubeTextureSampling(true);
  for (u32 i = 0; i < textureNum; i++) {
    apCache->setTexture(*request.getTexture(i), locations[i]);
  }
  DrLightMan *lightMan = m_drMan->unknown588;
  {
    mm::Col3 ambient = lightMan->unknown12c;
    const f32 *additional = request.getAdditionalAmbient();
    ambient = ambient + mm::Col3(additional[0], additional[1], additional[2]);
    f32 lights[20];
    lights[0] = ambient.r;
    lights[1] = ambient.g;
    lights[2] = ambient.b;
    u32 count = lightMan->unknown168;
    for (size_t i = 0; i < 2; i++) {
      mm::Col3 color;
      mm::Vec3 direction;
      color = i < count ? lightMan->unknown16c[i] : mm::Col3(0.0f, 0.0f, 0.0f);
      direction = i < count ? lightMan->unknown190[i] : mm::Vec3(0.0f, 0.0f, 1.0f);
      lights[i * 8 + 4] = color.r;
      lights[i * 8 + 5] = color.g;
      lights[i * 8 + 6] = color.b;
      lights[i * 8 + 8] = -direction.x;
      lights[i * 8 + 9] = -direction.y;
      lights[i * 8 + 10] = -direction.z;
    }
    lights[3] = 0.31830987f;
    lights[7] = lightMan->unknown160;
    lights[11] = 1.0f;
    lights[15] = m_drMan->m_drPixlMan->unknown00;
    lights[19] = 0.0f;
    uniform.setF32SetVec4Array(lightOffset, lights, 5);
    if (isFogOn) {
      memcpy(lights, fogMan->unknown60, sizeof(lights));
      f32 scale = lights[3];
      lights[0] = 0.0f;
      lights[1] = 1.0f;
      lights[2] = 0.0f;
      lights[3] = scale * request.getSkyIntensity();
      lights[4] = -lightMan->unknown110.x;
      lights[5] = -lightMan->unknown110.y;
      lights[6] = -lightMan->unknown110.z;
      uniform.setF32SetVec4Array(parmOffset, lights, 5);
    }
  }
  uniform.updateData();
  uniform.setUniformBlock();
  bool isRebuild = false;
  for (int face = 0; face < 6; face++) {
    for (u32 mip = 0; mip <= m_premMipCount; mip++) {
      if (isRebuild) {
        passUniform.unknown20.Rebuilding();
        static_cast<grlib::CGLibUniBaseUtility &>(passUniform).setMoveMem();
      }
      isRebuild = true;
      mm::Mat44 matrix;
      unknown906(face, matrix);
      passUniform.setF32SetMat44(matrixOffset, &matrix.rows[0][0]);
      f32 lod[4];
      lod[0] = static_cast<f32>(mip);
      lod[1] = 0.0f;
      lod[2] = 0.0f;
      lod[3] = 0.0f;
      passUniform.setF32SetVec4(lodOffset, lod);
      target->setMipmapRenderTarget(static_cast<grlib::GrlCubeMapFace>(face), request.unknown00, mip);
      passUniform.updateData();
      passUniform.setUniformBlock();
      shdList->renderQuads();
      target->setColorInvalidate();
    }
  }
}

void DrPixlPostObjCubeMapMultiIBL::generateSH2(DrRequetIBL &request) {
  DrFogMan *fogMan = m_drMan->m_drFogMan;
  bool isFogOn = fogMan->isFogOn();
  u32 textureNum = request.getTextureNum();
  bool useStatic = textureNum >= 7 && m_drMan->unknown1d76 != 0;
  DrLightMan *lightMan = m_drMan->unknown588;
  f32 shadow = lightMan->unknown160;
  f32 inverse = 1.0f - shadow;
  for (u32 i = 0; i < 3; i++) {
    memset(&request.unknown10[i], 0, sizeof(mm::Mat44));
    f32 color = unknown001(lightMan->unknown16c[0], i);
    request.unknown10[i] = (*request.getSHMatrix(0, i) * inverse + *request.getSHMatrix(1, i) * shadow) * color * request.getDirLightIntensity();
    f32 ambient = unknown001(lightMan->unknown12c, i);
    request.unknown10[i] += *request.getSHMatrix(5, i) * (ambient + request.getAdditionalAmbient()[i]);
    if (useStatic) {
      request.unknown10[i] += *request.getSHMatrix(6, i);
    }
    if (isFogOn) {
      mm::Mat44 fog = *request.getSHMatrix(2, i) * fogMan->unknown60[3] * fogMan->unknown60[8 + i] * request.getSkyIntensity() + *request.getSHMatrix(4, i) * fogMan->unknown60[12 + i] +
                      *request.getSHMatrix(3, i) * fogMan->unknown60[16 + i];
      request.unknown10[i] += fog * fogMan->unknown60[23];
    }
  }
}

} // namespace ml
