#include "dr/dr_pixl_post_obj_cube_map_multi_ibl.h"

#include <string.h>

#include "dr/dr_fog_man.h"
#include "dr/dr_light_man.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_cube_map_mip_map.h"
#include "dr/dr_requet_ibl.h"
#include "dr/dr_shd_cube_cap_filter.h"
#include "dr/dr_shd_lgt_global_ibl.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_texture_buffer.h"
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
