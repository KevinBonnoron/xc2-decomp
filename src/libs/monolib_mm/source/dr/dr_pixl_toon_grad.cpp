#include "dr/dr_pixl_toon_grad.h"

#include <math.h>

#include "dr/dr_ap_cache.h"
#include "dr/dr_ini_sys.h"
#include "dr/dr_light_man.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "grlib/cglib_uni_base_utility.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"

namespace ml {

DrPixlToonGrad::DrPixlToonGrad(DrMan *drMan) {
  unknown08 = true;
  m_drMan = drMan;
  for (int i = 0; i < 2; i++) {
    m_gradTex[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
    m_gradTex[i]->setTextureInfo(512.0f, 256.0f, GRL_SURFACE_FORMAT_RGBA8, false, 0);
    m_darkGradTex[i] = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
    m_darkGradTex[i]->setTextureInfo(512.0f, 256.0f, GRL_SURFACE_FORMAT_RGBA8, false, 0);
  }
}

DrPixlToonGrad::~DrPixlToonGrad() {
  for (int i = 0; i < 2; i++) {
    if (m_gradTex[i] != nullptr) {
      delete m_gradTex[i];
      m_gradTex[i] = nullptr;
    }
    if (m_darkGradTex[i] != nullptr) {
      delete m_darkGradTex[i];
      m_darkGradTex[i] = nullptr;
    }
  }
}

// Inferred role: hue of an RGB color, left unchanged for black and gray; original name unknown.
static void unknown001(const mm::Col3 &color, f32 &hue) {
  f32 r = color.r;
  f32 g = color.g;
  f32 b = color.b;
  f32 maxGB = g > b ? g : b;
  f32 minGB = g < b ? g : b;
  f32 maxV = r > maxGB ? r : maxGB;
  f32 minV = mm::min(r, minGB);
  f32 delta = maxV - minV;
  if (maxV <= 0.000001f) {
    return;
  }
  if (delta <= 0.000001f) {
    return;
  }
  f32 scale = 1.0f / delta * 0.1666667f;
  if (r == maxV) {
    hue = (g - b) * scale;
  } else if (g == maxV) {
    hue = (b - r) * scale + 0.3333333f;
  } else {
    hue = (r - g) * scale + 0.6666667f;
  }
  if (hue < 0.0f) {
    hue += 1.0f;
  }
}

// Inferred role: fully saturated color of a hue; original name unknown.
static void unknown002(f32 hue, mm::Col3 &color) {
  f32 h6 = hue * 6.0f;
  mm::clampRef(h6, 0.0f, 5.986111f);
  f32 region = floorf(h6);
  f32 down = 1.0f - (h6 - region);
  f32 up = 1.0f - down;
  if (region < 1.0f) {
    color.r = 1.0f;
    color.g = up;
    color.b = 0.0f;
  } else if (region < 2.0f) {
    color.r = down;
    color.g = 1.0f;
    color.b = 0.0f;
  } else if (region < 3.0f) {
    color.r = 0.0f;
    color.g = 1.0f;
    color.b = up;
  } else if (region < 4.0f) {
    color.r = 0.0f;
    color.g = down;
    color.b = 1.0f;
  } else if (region < 5.0f) {
    color.r = up;
    color.g = 0.0f;
    color.b = 1.0f;
  } else {
    color.r = 1.0f;
    color.g = 0.0f;
    color.b = down;
  }
}

void DrPixlToonGrad::render() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrPixlRenderTarget *gradTex = m_gradTex[DrMan::s_nDblIdx];
  gradTex->setRenderTarget(*m_darkGradTex[DrMan::s_nDblIdx]);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x31);
  u32 clearType = unknown08 ? 1 : 2;
  shader->setDeclarationIdx(shader->getDeclarationOfs("DECL_CLEAR"), clearType);
  int ambientType = m_drMan->unknown1e0c;
  u32 ambientDecl = ambientType + 1;
  const bool isBlend = ambientType == 1;
  shader->setDeclarationIdx(shader->getDeclarationOfs("DECL_AMBIENT_TYPE"), ambientDecl);
  shdList->bindTriangle();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_COPY);
  u32 gParm = uniform.unknown001("gParm[0]");
  int gradA = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTGradA");
  int gradB = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTGradB");
  mm::Vec4 parm[2];
  parm[0].x = 0.0f;
  parm[0].y = 0.1f;
  parm[0].z = 2.0f / static_cast<f32>(gradTex->unknownbc);
  parm[0].w = 0.0f;
  mm::Col3 color = mm::Col3::white;
  f32 t = 1.0f;
  if (ambientType != 0) {
    color = m_drMan->unknown588->unknown12c;
    f32 weight = 1.0f - postParm->unknown1064;
    switch (ambientType) {
    case 1:
    case 2:
    case 3:
      f32 hue = 0.0f;
      unknown001(color, hue);
      unknown002(hue, color);
      break;
    }
    t = mm::min(1.0f, weight);
    if (isBlend) {
      mm::lerp(color, color, mm::Col3::white, t);
    }
  }
  parm[1].x = color.r;
  parm[1].y = color.g;
  parm[1].z = color.b;
  parm[1].w = 1.0f - t;
  uniform.setF32SetF32Array(gParm, &parm[0].x, 8);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->setTexture(m_drMan->m_drIniSys->unknown98[4], gradA);
  apCache->setTexture(m_drMan->m_drIniSys->unknown98[5], gradB);
  if (!unknown08) {
    int curA = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTCurGradA");
    apCache->setTexture(*m_gradTex[DrMan::s_nDblStockIdx]->unknown70, curA);
    int curB = (shader->unknown38 + shader->unknown58)->getTextureLocation("gTCurGradB");
    apCache->setTexture(*m_darkGradTex[DrMan::s_nDblStockIdx]->unknown70, curB);
  }
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderTriangle();
  gradTex->setColorInvalidate();
  if (unknown08) {
    unknown08 = false;
  }
}

void DrPixlToonGrad::update() {}

void DrPixlToonGrad::debugRender() {
  m_gradTex[DrMan::s_nDblIdx]->debugRender(5, 5, m_gradTex[DrMan::s_nDblIdx]->unknownbc, m_gradTex[DrMan::s_nDblIdx]->unknownc0 * 2, false, false, 1.0f, true);
  m_darkGradTex[DrMan::s_nDblIdx]->debugRender(
      m_darkGradTex[DrMan::s_nDblIdx]->unknownbc + 6, 5, m_darkGradTex[DrMan::s_nDblIdx]->unknownbc, m_darkGradTex[DrMan::s_nDblIdx]->unknownc0 * 2, false, false, 1.0f, true);
}

const grlib::CGLibTextureBuffer &DrPixlToonGrad::getGradTex() const { return *m_gradTex[DrMan::s_nDblIdx]->unknown70; }

const grlib::CGLibTextureBuffer &DrPixlToonGrad::getDarkGradTex() const { return *m_darkGradTex[DrMan::s_nDblIdx]->unknown70; }

} // namespace ml
