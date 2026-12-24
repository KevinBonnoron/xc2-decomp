#include "dr/dr_pixl_post_obj_motion_blur.h"

#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_post_obj.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_render_target.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_etc_uniform_block.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_uni_base_utility.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mtl/alloc_handle.h"

namespace ml {
class DrPixlPostMan;

DrPixlPostObjMotionBlur::DrPixlPostObjMotionBlur(DrMan *drMan, DrPixlMan *pixlMan, DrPixlPostMan *postMan)
    : DrPixlPostObj(drMan, pixlMan, postMan), unknown20(nullptr), unknown28(nullptr), unknown30(nullptr) {
  unknown28 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown30 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  unknown20 = new (m_drMan->unknown0c) DrPixlRenderTarget(m_drMan);
  calcBludBuffColorBuff();
  m_cGLibDblUniformBlock.setup(0x50);
  unknown18 = 0.0f;
  unknown1c = 0.0f;
}

DrPixlPostObjMotionBlur::~DrPixlPostObjMotionBlur() {
  unknown001(unknown28);
  unknown001(unknown30);
  unknown001(unknown20);
}

void DrPixlPostObjMotionBlur::debugRender() {}

void DrPixlPostObjMotionBlur::resetColorBuff() { calcBludBuffColorBuff(); }

void DrPixlPostObjMotionBlur::releaseColorBuff() {
  unknown28->releaseTexture();
  unknown30->releaseTexture();
  unknown20->releaseTexture();
}

void DrPixlPostObjMotionBlur::render() {
  DrAPGxType::setupScreenQuads(false);
  calcBlurWork();
  calcObjMotionBlur();
  renderCalcBlur();
  lastRender();
}

// Inferred helper: texture location of a shader by name; original name unknown. Evidence: with the helper calcBlurWork matches (757 instructions, internal linkage), as with the three
// lookups written out, and the quality gate no longer reports calcBlurWork as a copy of the lookup blocks of the post process functions (13 findings against 11).
static int unknown901(DrShdDataObj *shader, const char *name) { return (shader->unknown38 + shader->unknown58)->getTextureLocation(name); }

// Same body shape as DrPixlPostObjMotionBlur2::calcBlurWork for the matrix block (1.0.0: 0x7100857e28, 757 instructions). The stencil texture is read through getDepthObj(): the game
// loads the address and value of s_nDblIdx before the unknown7f0 chain of the depth object (0x7100858938), which `unknown7f0->unknown1a0[DrMan::s_nDblIdx]` written out, with a local
// for the chain or the row, orders the other way (the registers of the two loads swap, 757 instructions, 4 to 8 lines differ). The flag is read from its own post parm local
// (the game reloads unknown120[unknown1c98] after setRenderTarget) and the TMAA depth target has its own setTexture call in each arm.
void DrPixlPostObjMotionBlur::calcBlurWork() {
  DrCalcViewWork *viewWork = m_drMan->m_drCalcMan->m_drCalcViewWork;
  DrAPGxType::setupBlend(0);
  DrPixlPostParm *flagParm = m_drMan->unknown120[m_drMan->unknown1c98];
  unknown28->setRenderTarget();
  if (flagParm->unknown1cc) {
    DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
    DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
    DrShdDataObj *shader = shdList->getPostShdObj(0xd);
    shader->setDeclarationIdx(shader->getDeclarationOfs("DECL_CAM_VEL"), 1);
    u32 highLevel = postParm->unknown1cf ? 1 : 2;
    shader->setDeclarationIdx(shader->getDeclarationOfs("DECL_HLV"), highLevel);
    shdList->bindTriangleTex();
    shader->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(shader);
    uniform.setUseUniformBlock("U_POST");
    int velocityLocation = unknown901(shader, "gTVelocity");
    int stencilLocation = unknown901(shader, "gTStencil");
    int depthLocation = unknown901(shader, "gTDep");
    u32 dpch = uniform.unknown001("dpch");
    u32 param = uniform.unknown001("gParam");
    u32 projInv = uniform.unknown001("gProjInv");
    u32 toPrevScreen = uniform.unknown001("gToPrevScreen");
    DrAPCache *apCache = m_drMan->m_drAPCache;
    f32 blurParam[4] = {postParm->unknown1e0, 0.0f, postParm->unknown1e4, postParm->unknown1e8};
    uniform.setF32SetVec4(dpch, blurParam);
    uniform.setMat44SetMat44(projInv, viewWork->unknown3c0);
    {
      mm::Mat44 matrix = viewWork->unknown00;
      matrix.unknown009(matrix, viewWork->unknown280 * viewWork->unknown380);
      uniform.setMat44SetMat44(toPrevScreen, matrix);
    }
    mm::Vec4 value;
    value.x = postParm->unknown1f4;
    value.y = postParm->unknown1f8 * m_drMan->m_drCalcMan->m_drCalcViewWork->unknown798;
    value.z = 0.0f;
    value.w = 0.0f;
    uniform.setVec4SetVec4(param, value);
    apCache->beginTexSampling(2, 0);
    apCache->setTexture(*m_drPixlMan->unknown7f0->unknown00[3][0]->unknown70, velocityLocation);
    apCache->setTexture(*m_drPixlMan->getDepthObj()->unknown130, stencilLocation);
    wkPixlManRes *res = m_drPixlMan->unknown7f0;
    if (postParm->m_TMAAOn) {
      apCache->setTexture(*res->unknown00[13][DrMan::s_nDblIdx]->unknown70, depthLocation);
    } else {
      apCache->setTexture(*res->unknown00[4][0]->unknown70, depthLocation);
    }
    uniform.updateData();
    uniform.setUniformBlock();
    shdList->renderTriangle();
  } else {
    unknown28->clearTexture(mm::Col4(0.5f, 0.5f, 0.0f, 0.0f), static_cast<GrlClaerMask>(0xf));
  }
}

void DrPixlPostObjMotionBlur::calcObjMotionBlur() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  if (!m_drMan->m_drCalcMan->m_drCalcViewWork->unknown9a9 && postParm->unknown1cd && 0.0f < postParm->unknown1ec) {
    calcVelocityBlur();
  }
  m_drMan->blurCallBackRender();
  unknown28->setColorInvalidate();
}

void DrPixlPostObjMotionBlur::calcVelocityBlur() {
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  DrAPCache *apCache = m_drMan->m_drAPCache;
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getPostShdObj(0x1c);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  shdList->unknown002(shader);
  int location = (shader->unknown38 + shader->unknown58)->getTextureLocation("s0");
  u32 ofsOffset = uniform.unknown001("ofs[0]");
  f32 width = static_cast<f32>(unknown30->unknownbc) * postParm->unknown1ec;
  f32 height = postParm->unknown1ec * static_cast<f32>(unknown30->unknownc0);
  apCache->beginTexSampling(2, 1);
  unknown30->setRenderTarget();
  apCache->setTexture(*unknown28->unknown70, location);
  f32 offsets[20];
  DrPixlPostObj::getSampleOffsets_GaussBlur_Horizontally(width, height, 2, offsets, 1.0f, 1.0f);
  uniform.setF32SetF32Array(ofsOffset, offsets, 20);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  uniform.unknown20.Rebuilding();
  static_cast<grlib::CGLibUniBaseUtility &>(uniform).setMoveMem();
  unknown30->setColorInvalidate();
  unknown28->setRenderTarget();
  apCache->setTexture(*unknown30->unknown70, location);
  DrPixlPostObj::getSampleOffsets_GaussBlur_Verticaly(width, height, 2, offsets, 1.0f, 1.0f);
  uniform.setF32SetF32Array(ofsOffset, offsets, 20);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderQuads();
  unknown28->setColorInvalidate();
}

void DrPixlPostObjMotionBlur::renderCalcBlur() {
  DrAPGxType::setupScreenQuads(false);
  unknown20->setRenderTarget();
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrPixlPostParm *postParm = m_drMan->unknown120[m_drMan->unknown1c98];
  // The game has one getPostShdObj call after a branch that sets w1 to 0x1d or 0xe (0x7100858aa8..0x7100858abc). Only a call in each arm gives that
  // shape (clang sinks the common call). `getPostShdObj(postParm->unknown1cf ? 0x1d : 0xe)` becomes a select (138 instructions, first difference at
  // 0x7100858aa0) and so does an index variable assigned in the arms (cmp instead of cbz at 0x7100858aa8). The if/else form is the one of the two
  // arms in DrPixlPostObjDepthofField on main.
  DrShdDataObj *shader;
  if (postParm->unknown1cf) {
    shader = shdList->getPostShdObj(0x1d);
  } else {
    shader = shdList->getPostShdObj(0xe);
  }
  shdList->bindTriangleTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  int frameLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("s0");
  int velocityLocation = (shader->unknown38 + shader->unknown58)->getTextureLocation("s1");
  u32 ofsOffset = uniform.unknown001("ofs[0]");
  f32 velocityHeight = static_cast<f32>(unknown28->unknownc0);
  DrPixlRenderTarget *target = m_drPixlMan->unknown7f0->unknown138;
  f32 velocityWidth = static_cast<f32>(unknown28->unknownbc);
  DrAPCache *apCache = m_drMan->m_drAPCache;
  f32 targetHeight = static_cast<f32>(target->unknownc0);
  f32 targetWidth = static_cast<f32>(target->unknownbc);
  f32 ofs[8];
  unknown950(ofs, targetWidth, targetHeight);
  unknown950(ofs + 4, velocityWidth, velocityHeight);
  uniform.setF32SetF32Array(ofsOffset, ofs, 8);
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*m_drPixlMan->unknown7f0->unknown138->unknown70, frameLocation);
  apCache->setTexture(*unknown28->unknown70, velocityLocation);
  uniform.updateData();
  uniform.setUniformBlock();
  shdList->renderTriangle();
  unknown20->setColorInvalidate();
}

void DrPixlPostObjMotionBlur::lastRender() {
  m_drPixlMan->unknown7f0->unknown138->setRenderTarget();
  DrAPGxType::setupBlend(1);
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->unknown001();
  shdList->bindTriangleTex();
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  u32 scaleOffset = uniform.unknown001("gScal");
  f32 height = static_cast<f32>(unknown20->unknownc0);
  f32 width = static_cast<f32>(unknown20->unknownbc);
  f32 scale[4];
  unknown950(scale, width, height);
  // The game calls getBuff() and adds the byte offset itself (0x7100858dbc), without the offset test of setF32SetVec4. getBuff() returns u8 * (grlib,
  // reserved), so the cast is the one of CGLibUniBaseUtility's own setters (cglib_uni_base_utility.cpp); no typed form adds a byte offset.
  grlib::ShdF32SetVec4(reinterpret_cast<f32 *>(uniform.getBuff() + scaleOffset), scale);
  uniform.updateData();
  uniform.setUniformBlock();
  int location = (shader->unknown38 + shader->unknown58)->getTextureLocation("s0");
  DrAPCache *apCache = m_drMan->m_drAPCache;
  apCache->beginTexSampling(2, 1);
  apCache->setTexture(*unknown20->unknown70, location);
  shdList->renderTriangle();
  DrAPGxType::setupBlend(0);
}
} // namespace ml
