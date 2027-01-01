#include "dr/dr_shd_lgt_man.h"
#include "mtl/mem_release.h"

#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_lgt_clustered.h"
#include "dr/dr_shd_lgt_global_ibl.h"
#include "dr/dr_shd_lgt_hybrid.h"
#include "dr/dr_shd_lgt_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_shd_list.h"
#include "grlib/cglib_uni_base_utility.h"
#include "grlib/shd_util.h"
#include "ml/file_res_th.h"
#include "ml/scn.h"
#include "ml/work_util.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mtl/alloc_handle.h"

#include <math.h>

namespace ml {

DrShdLgtMan::DrShdLgtMan(DrMan *drMan) : m_drMan(drMan), m_fileResTh(nullptr), m_hybridLight(nullptr), m_drShdLgtClustered(nullptr) {
  unknown10 = new (m_drMan->unknown0c) grlib::CGLibShdListBase<DrShdLgtObj>();
  m_drResFetch.setLgtVertexParam();
  releaseLightShader();
  reloadShader(0);
  m_hybridLight = new (drMan->unknown0c) DrShdLgtHybrid(drMan);
  m_drShdLgtGlobalIBL = new (drMan->unknown0c) DrShdLgtGlobalIBL(drMan);
  m_drShdLgtClustered = new (drMan->unknown0c) DrShdLgtClustered(drMan, true);
}

void DrShdLgtMan::releaseLightShader() {
  unknown10->release();
  if (m_fileResTh != nullptr) {
    m_fileResTh->Release();
    m_fileResTh = nullptr;
  }
}

void DrShdLgtMan::reloadShader(int) {
  Scn *scn = Scn::get();
  if (scn != nullptr) {
    m_fileResTh = scn->allocEntryRes("/monolib/shader/shd_lgt.wishp");
  }
  if (m_fileResTh == nullptr) {
    m_fileResTh = new (WorkUtil::getWorkMem()) FileResTh();
    m_fileResTh->loadBlock(m_drMan->unknown1c, "/monolib/shader/shd_lgt.wishp", 0x1000, 0);
  }
  createLightShader();
}

DrShdLgtMan::~DrShdLgtMan() {
  releaseLightShader();
  m_drResFetch.clearWork();
  MTL_SAFE_DELETE(m_hybridLight);
  MTL_SAFE_DELETE(m_drShdLgtGlobalIBL);
  MTL_SAFE_DELETE(m_drShdLgtClustered);
  MTL_SAFE_DELETE(unknown10);
}

DrShdLgtHybrid *DrShdLgtMan::getHybridLight() { return m_hybridLight; }

const char *DrShdLgtMan::getDeclarationName(DECLARATION type) const { return s_DeclarationNames[type]; }

void DrShdLgtMan::renderBegin() {
  unknown42 = 0xffff;
  unknown44 = 0xffff;
  unknown48 = 0xffffffff;
  unknown40 = 1;
}

void DrShdLgtMan::beforeUpdateCate(int viewNum) { m_drShdLgtGlobalIBL->update(viewNum); }

void DrShdLgtMan::resetColorBuff(int index) {
  DrShdLgtGlobalIBL *globalIBL = m_drShdLgtGlobalIBL;
  if (globalIBL != nullptr) {
    globalIBL->resetColorBuff(index);
  }
}

void DrShdLgtMan::setupLocalIBLShader(DrShdLgtObj *obj) { grlib::CGLibCtlShader::setShader(*obj, m_drResFetch); }

void DrShdLgtMan::setupGlobalIBLShader(DrShdLgtObj *obj) { grlib::CGLibCtlShader::setShader(*obj, m_drResFetch); }

DrShdLgtObj *DrShdLgtMan::getGlobalIBLShader(GIBL_SHADER_TYPE type) { return &unknown18[1][type]; }

DrShdLgtObj *DrShdLgtMan::getComputeShader(COMP_SHADER_TYPE type) { return &unknown18[2][type]; }

void DrShdLgtMan::stockBegin() {
  m_hybridLight->stockBegin();
  m_drShdLgtClustered->stockBegin();
}

void DrShdLgtMan::stockEnd() {
  m_hybridLight->stockEnd();
  m_drShdLgtClustered->stockEnd();
}

void DrShdLgtMan::updateCate(int cate) {
  m_hybridLight->update();
  m_drShdLgtClustered->update();
}

void DrShdLgtMan::setupCate(int cate) {
  m_hybridLight->setupCate(cate);
  m_drShdLgtClustered->setupCate(cate);
}

void DrShdLgtMan::addViewInfo(int cate) {
  m_hybridLight->addViewInfo(cate);
  m_drShdLgtClustered->addViewInfo(cate);
}

void DrShdLgtMan::delViewInfo(int cate) {
  m_hybridLight->delViewInfo(cate);
  m_drShdLgtClustered->delViewInfo(cate);
  m_drShdLgtGlobalIBL->delViewInfo(cate);
}

bool DrShdLgtMan::createLightShader() {
  if (unknown10->createPacShader(m_fileResTh->m_glassBreakage, 0x3f3, true)) {
    for (s32 i = 0; i < unknown10->unknown54; i++) {
      unknown18[i] = unknown10->unknown004(i);
    }
    return true;
  }
  return false;
}

void DrShdLgtMan::setupLgtBuff() {
  if (unknown48 != 0) {
    unknown48 = 0;
    DrAPGxType::setupCullingOff();
    DrAPGxType::setupBlend(7);
    m_drMan->m_drPixlMan->selectLightRenderTarget();
  }
}

void DrShdLgtMan::renderDebugSpt(DrLightObjSpt *light) {
  mm::Quat rotation = mm::Quat::identity;
  const mm::Vec3 &direction = light->unknown90;
  // The game compares with -0.0f (0x710089dd50, constant 0x80000000) and normalises the axis twice.
  if (direction.z != -0.0f) {
    mm::Vec3 axis;
    axis.unknown004(direction, -mm::Vec3::unitZ);
    f32 length = axis.unknown007();
    axis.unknown002();
    axis.unknown002();
    f32 sine = sinf(length * 0.5f);
    rotation.w = cosf(length * 0.5f);
    rotation.x = axis.x * sine;
    rotation.y = axis.y * sine;
    rotation.z = axis.z * sine;
  }
  renderDebug(RENDER_DEBUG_TYPE_UNKNOWN_1, light->m_pos, rotation, mm::Vec3::unit * light->unknowndc, light->unknownb0);
}

void DrShdLgtMan::renderDebugPnt(DrLightObjPnt *light) { renderDebug(RENDER_DEBUG_TYPE_UNKNOWN_0, light->m_pos, mm::Quat::identity, mm::Vec3::unit * light->unknownb4[0], light->unknown90); }

// Inferred names; kept as an exception to the unknown-name rule (AGENTS.md): single-user helpers whose existence only the match proves; rename if a sibling build gives a symbol.
// Scale and rotation matrices returned by value, like mm::Mat44::unknown036 for the translation. Their user is renderDebug (1.0.0: 0x710089d670, 422 instructions).
// With two local matrices filled in renderDebug 94 registers differ, with a local rotation only 7, and `makeScale(scale) * makeRotation(rotation)` is 419 instructions.
static inline mm::Mat44 makeScale(const mm::Vec3 &scale) {
  mm::Mat44 result;
  result.unknown010(scale);
  return result;
}

static inline mm::Mat44 makeRotation(const mm::Quat &rotation) {
  mm::Mat44 result;
  mm::unknown001(result, rotation);
  return result;
}

// Ruling 8: the opening of the uniform block repeats in the post passes; the utility has a destructor, so a helper cannot build it.
void DrShdLgtMan::renderDebug(RENDER_DEBUG_TYPE type, const mm::Vec3 &position, const mm::Quat &rotation, const mm::Vec3 &scale, const mm::Col3 &color) {
  DrShdDataList *shdList = m_drMan->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = shdList->getDebugShdObj(15);
  switch (type) {
  case RENDER_DEBUG_TYPE_UNKNOWN_0:
    shdList->bindShdSphereVertex();
    break;
  case RENDER_DEBUG_TYPE_UNKNOWN_1:
    shdList->bindShdSpotVertex();
    break;
  }
  shader->setupShader(0u);
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock("U_POST");
  mm::Mat44 translate = mm::Mat44::unknown036(position);
  mm::Mat44 matrix;
  matrix.unknown008(makeScale(scale), makeRotation(rotation));
  matrix.unknown009(matrix, translate);
  matrix.unknown009(matrix, m_drMan->m_drCalcMan->m_drCalcViewWork->unknown200);
  grlib::ShdMat44SetMat44(reinterpret_cast<f32 *>(uniform.getBuff()), matrix);
  f32 maxColor = color.r > color.g ? color.r : color.g;
  maxColor = maxColor > color.b ? maxColor : color.b;
  mm::Col3 normalized(color.r, color.g, color.b);
  f32 w = 1.0f;
  if (maxColor > 0.000001f) {
    normalized.r /= maxColor;
    normalized.g /= maxColor;
    normalized.b /= maxColor;
    w = 1.0f / m_drMan->m_drPixlMan->unknown7f0->unknown188;
  }
  mm::Vec4 param(mm::Vec3(normalized.r, normalized.g, normalized.b), w);
  grlib::ShdVec4SetVec4(reinterpret_cast<f32 *>(uniform.getBuff() + 0x40), param);
  uniform.updateData();
  uniform.setUniformBlock();
  switch (type) {
  case RENDER_DEBUG_TYPE_UNKNOWN_0:
    shdList->renderSphere();
    break;
  case RENDER_DEBUG_TYPE_UNKNOWN_1:
    shdList->renderSpotMdl();
    break;
  }
}

} // namespace ml
