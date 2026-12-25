#include "dr/dr_mdo_sml_shadow_man.h"

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

DrMdoSmlShadowObj::DrMdoSmlShadowObj(int viewNum, const u8 *data, DrMan *man) {
  unknown28 = 0;
  unknown00 = nullptr;
  unknown08 = nullptr;
  unknown10 = reinterpret_cast<const unknown002 *>(data);
  unknown18 = nullptr;
  unknown2a = viewNum;
  int size = unknown10->unknown00 * 0x30;
  size += (32 - size % 32) % 32;
  unknown18 = mtl::MemManager::allocate(man->unknown14, size, 0x20, false, "no name", 0);
  unknown20 = static_cast<unknown960 *>(unknown18);
}

DrMdoSmlShadowObj::~DrMdoSmlShadowObj() {
  if (unknown18 != nullptr) {
    mtl::MemManager::deallocate(unknown18, 0, false);
    unknown18 = nullptr;
  }
}

void DrMdoSmlShadowObj::renderNode(DrShdDataList *shdList, u32 modelOfs, u32 parmOfs, grlib::CGLibUniformEtcUtility &uniform) {
  if (unknown28 & FLAG_UNKNOWN_0) {
    for (int i = 0; i < static_cast<int>(unknown10->unknown00); i++) {
      if (unknown20[i].unknown20 & 1) {
        mm::Mat44 matrix;
        matrix.unknown010(unknown20[i].unknown24, unknown20[i].unknown24 + unknown20[i].unknown28, unknown20[i].unknown24);
        mm::Vec3 axis = unknown20[i].unknown10;
        axis.unknown001();
        mm::Quat rotation;
        mm::unknown005(rotation, mm::Vec3(0.0f, -1.0f, 0.0f), axis);
        mm::Mat44 rotate;
        mm::unknown001(rotate, rotation);
        matrix.unknown009(matrix, rotate);
        matrix.setTrans(unknown20[i].unknown00 + unknown20[i].unknown10);
        uniform.setMat44SetMat44(modelOfs, matrix);
        // Decision 62: the game writes parm[0] to parm[8] (sp+0x10 to sp+0x30, 0x71008309b0 to 0x7100830a1c) and nothing writes sp+0x34 to 0x3c, then passes all 12
        // floats to setF32SetF32Array (0x7100830a20), so the last three stay uninitialised. Zero initialising the array gives 339 instructions against 336, storing
        // three zeros 338.
        f32 parm[12];
        parm[0] = unknown20[i].unknown00.x;
        parm[1] = unknown20[i].unknown00.y;
        parm[2] = unknown20[i].unknown00.z;
        parm[3] = 1.0f / unknown20[i].unknown24;
        mm::Vec3 diameter = unknown20[i].unknown10 * 2.0f;
        parm[4] = diameter.x;
        parm[5] = diameter.y;
        parm[6] = diameter.z;
        parm[7] = 1.0f / (diameter.x * diameter.x + diameter.y * diameter.y + diameter.z * diameter.z);
        parm[8] = unknown20[i].unknown2c;
        uniform.setF32SetF32Array(parmOfs, parm, 12);
        uniform.updateData();
        uniform.setUniformBlock();
        shdList->renderBox();
        uniform.unknown20.Rebuilding();
        uniform.setMoveMem();
      }
    }
    unknown28 &= ~FLAG_UNKNOWN_0;
  }
}

DrMdoSmlShadowObj *DrMdoSmlShadowMan::createObj(int viewNum, const u8 *data) {
  DrMdoSmlShadowObj *shadow = new (m_drMan->unknown10) DrMdoSmlShadowObj(viewNum, data, m_drMan);
  unknown50[DrMan::s_nDblStockIdx].unknown004(shadow);
  return shadow;
}

DrMdoSmlShadowMan::DrMdoSmlShadowMan(DrMan *man) : unknown00(0), unknown04(0), m_drMan(man) {
  for (int i = 0; i < 4; i++) {
    unknown10[i].unknown00 = nullptr;
    unknown10[i].unknown08 = nullptr;
  }
  for (int i = 0; i < 2; i++) {
    unknown50[i].unknown00 = nullptr;
    unknown50[i].unknown08 = nullptr;
  }
  unknown70.unknown00 = nullptr;
  unknown70.unknown08 = nullptr;
}

// Inferred helper: deletes the objects of a list and empties it; original name unknown.
static void unknown001(unknown198<DrMdoSmlShadowObj> &list) {
  DrMdoSmlShadowObj *shadow = list.unknown00;
  while (shadow != nullptr) {
    DrMdoSmlShadowObj *next = shadow->unknown08;
    delete shadow;
    shadow = next;
  }
  list.unknown00 = nullptr;
  list.unknown08 = nullptr;
}

DrMdoSmlShadowMan::~DrMdoSmlShadowMan() {
  for (int i = 0; i < 2; i++) {
    unknown001(unknown50[i]);
  }
  unknown001(unknown70);
  for (int i = 0; i < 4; i++) {
    unknown001(unknown10[i]);
  }
}

void DrMdoSmlShadowMan::releaseObj(DrMdoSmlShadowObj *shadow) { shadow->unknown28 |= DrMdoSmlShadowObj::FLAG_UNKNOWN_14 << DrMan::s_nDblStockIdx; }

void DrMdoSmlShadowMan::delObjList() {
  unknown50[DrMan::s_nDblIdx].unknown00 = nullptr;
  unknown50[DrMan::s_nDblIdx].unknown08 = nullptr;
  unknown001(unknown70);
}

bool DrMdoSmlShadowMan::checkDisp() {
  for (DrMdoSmlShadowObj *shadow = unknown10[unknown04].unknown00; shadow != nullptr; shadow = shadow->unknown08) {
    if (shadow->unknown28 & DrMdoSmlShadowObj::FLAG_UNKNOWN_0) {
      return true;
    }
  }
  return false;
}

void DrMdoSmlShadowMan::addObjList(int viewNum) {
  DrMdoSmlShadowObj *shadow = unknown50[DrMan::s_nDblIdx].unknown00;
  while (shadow != nullptr) {
    if (shadow->unknown2a == viewNum) {
      DrMdoSmlShadowObj *next = shadow->unknown08;
      unknown50[DrMan::s_nDblIdx].unknown001(shadow);
      unknown10[viewNum].unknown004(shadow);
      shadow = next;
    } else {
      shadow = shadow->unknown08;
    }
  }
}

void DrMdoSmlShadowMan::updateList() {
  DrMdoSmlShadowObj *shadow = unknown10[unknown04].unknown00;
  u32 index = DrMan::s_nDblIdx;
  while (shadow != nullptr) {
    if (shadow->unknown28 & (DrMdoSmlShadowObj::FLAG_UNKNOWN_14 << index)) {
      DrMdoSmlShadowObj *next = shadow->unknown08;
      unknown10[unknown04].unknown001(shadow);
      unknown70.unknown004(shadow);
      shadow = next;
    } else {
      shadow = shadow->unknown08;
    }
  }
}

void DrMdoSmlShadowMan::changeViewNum(DrMdoSmlShadowObj *shadow, int viewNum) {
  int oldViewNum = shadow->unknown2a;
  if (oldViewNum == viewNum) {
    return;
  }
  unknown10[oldViewNum].unknown001(shadow);
  unknown10[viewNum].unknown004(shadow);
  shadow->unknown2a = viewNum;
}

// Ruling 8: the shader pass block (setupShader, the uniform utility, setUseUniformBlock and the value offset lookups) repeats in the other post passes
// (DrPixlPostObjFxAA, DrPixlPostObjDepthofField, DrPixlPostObjMotionBlur...). The game writes it out in each function (0x7100830334: four
// getUniformBlockValOfs calls at 0x7100830434 to 0x71008304a0, each on the shader's uniform block; no call to a shared helper).
// Counts (2026-12-04): the quality gate finds the preamble (setupShader, the utility, setUseUniformBlock) in 22 other functions of the unit's post
// passes, all written out on main. Two helper forms were measured on this function and both give the game's 145 instructions: a file-local helper
// returning the utility by value (preamble only) and a helper for the four offset lookups. They are not applied here because the other 22 functions keep
// the written-out form (a shared helper for the whole family is a separate change).
void DrMdoSmlShadowMan::shadowRender() {
  if (m_drMan->unknown1d73) {
    return;
  }
  DrPixlPostMan *postMan = m_drMan->m_drPixlMan->unknown7f0->m_drPixlPostMan;
  if (postMan->m_drPixlPostObjTSSAO == nullptr) {
    return;
  }
  DrMdoSmlShadowObj *shadow = unknown10[unknown04].unknown00;
  if (shadow == nullptr) {
    return;
  }
  DrAPGxType::beginSimpleShadow();
  DrAPGxType::setupBlend(2);
  DrAPGxType::setupCullingBack();
  // P2: the single-use local places the getPixlObj call (0x71008303a8) before the view work load (0x71008303ac to 0x71008303b4), which the game takes
  // between it and setRenderTarget (0x71008303bc); `getPixlObj(2)->setRenderTarget()` after the view work load gives 144 instructions against 145.
  DrPixlRenderTarget *target = m_drMan->m_drPixlMan->getPixlObj(2);
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  target->setRenderTarget();
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x18);
  shdList->bindShdBoxVertex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  u32 modelOfs = uniform.unknown001("gMdl");
  u32 projOfs = uniform.unknown001("gProj");
  u32 invOfs = uniform.unknown001("gInv");
  u32 parmOfs = uniform.unknown001("parm[0]");
  int location = (shader->unknown38 + shader->unknown58)->getTextureLocation("dep");
  uniform.setMat44SetMat44(projOfs, viewWork->unknown180);
  uniform.setMat44SetMat44(invOfs, viewWork->unknown1c0);
  apCache->beginTexSampling(2, 0);
  apCache->setTexture(*postMan->getDownDepth()->unknown70, location);
  for (; shadow != nullptr; shadow = shadow->unknown08) {
    shadow->renderNode(shdList, modelOfs, parmOfs, uniform);
  }
  DrAPGxType::setupBlend(0);
  DrAPGxType::endSimpleShadow();
}

} // namespace ml
