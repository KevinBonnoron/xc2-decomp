#include "dr/dr_gpu_check_render.h"

#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdo_vertex_man.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_data_obj.h"
#include "dr/dr_shd_man.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_vtx_instans.h"
#include "grlib/shd_util.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"

namespace ml {

DrGpuCheckRender::DrGpuCheckRender() { m_cGLibDblUniformBlock.setup(0x80); }

DrGpuCheckRender::~DrGpuCheckRender() {}

void DrGpuCheckRender::beginUpdate() {
  m_drCalcViewWork = DrMan::get()->m_drCalcMan->m_drCalcViewWork;
  unknown10 = DrMan::get()->m_drMdlMan->m_drMdoVertexMan->unknown10;
  unknown50 = unknown10->getNextInstansBuff();
  s32 offset = unknown10->unknown08;
  unknown58 = offset;
  unknown5c = offset;
  unknown64 = 1;
}

void DrGpuCheckRender::endUpdate() {
  if (unknown58 != unknown5c) {
    unknown10->unknown08 = unknown58 - unknown5c + unknown10->unknown08;
  }
}

void DrGpuCheckRender::beginRender(bool isDblDepth) {
  DrMan::get()->m_drPixlMan->depCheckBegin(isDblDepth);
  m_drCalcViewWork = DrMan::get()->m_drCalcMan->m_drCalcViewWork;
  m_drShdDataList = DrMan::get()->m_drShdMan->m_drShdDataList;
  DrShdDataObj *shader = m_drShdDataList->getSelectShdObj(8);
  unknown60 = shader->getDeclarationOfs("EFFMODE");
  m_drShdDataList->bindShdDepthCheck();
  shader->setDeclarationIdx(unknown60, 1);
  unknown64 = 1;
  shader->setupShader(0u);
  u32 staticOfs = (shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_Static");
  m_drCalcViewWork->unknown7b0.setUniformBlock(staticOfs);
  f32 *buff = static_cast<f32 *>(m_cGLibDblUniformBlock.getBuff());
  grlib::ShdMat44TransposeMat34(buff, m_drCalcViewWork->unknown40);
  grlib::ShdMat44TransposeMat44(buff + 12, m_drCalcViewWork->unknown180);
  f32 width = DrMan::get()->unknown5b8->unknown28;
  f32 height = DrMan::get()->unknown5b8->unknown2c;
  f32 invX = 1.0f / m_drCalcViewWork->unknown180.rows[0][0];
  f32 invY = 1.0f / m_drCalcViewWork->unknown180.rows[1][1];
  buff[28] = invX / width * 0.5f;
  buff[29] = invY / height * 0.5f;
  buff[30] = 0.0f;
  buff[31] = 0.0f;
  m_cGLibDblUniformBlock.updateData();
  m_cGLibDblUniformBlock.setUniformBlock((shader->unknown38 + shader->unknown58)->getUniformBlockOfs("U_Sub"));
}

void DrGpuCheckRender::endRender() { DrMan::get()->m_drPixlMan->depCheckEnd(); }

// 0x710086cd7c (47 instructions). `view` is a local: the game loads the view work (`ldr x8, [x19]`, 0x710086cd98) before it reads the position (`ldr x9, [x20]`, 0x710086cd9c) and
// builds the Vec3 argument; with the view work read inside the call, or the Vec3 built first, the position loads and the two stores `stp w9, w10; str w11` come first (8 to 10
// differing rows, measured). The buffer pointer is read again for every store (the stores may alias `unknown50`), so the four components are written through casts of the member.
bool DrGpuCheckRender::stockParmPos(u32 &offset, const mm::Vec4 &parm) {
  DrCalcViewWork *view = m_drCalcViewWork;
  mm::Vec3 position(parm.x, parm.y, parm.z);
  if (!view->m_drCalcClipWorkViewPlane.clipTest(position, 1.0f)) {
    return false;
  }
  offset = unknown58;
  static_cast<mm::Vec4 *>(unknown50)->x = parm.x;
  static_cast<mm::Vec4 *>(unknown50)->y = parm.y;
  static_cast<mm::Vec4 *>(unknown50)->z = parm.z;
  static_cast<mm::Vec4 *>(unknown50)->w = parm.w;
  unknown58 += 0x10;
  unknown50 = static_cast<mm::Vec4 *>(unknown50) + 1;
  return true;
}

// 0x710086ce38 (47 instructions): the same with the radius parm.w; the game loads the position (`ldp x8, x9, [x20]`) before the view work here, which the local `view` declared
// first gives as well (measured: the Vec3 first gives 6 rows, the view local after the Vec3 7).
bool DrGpuCheckRender::stockWroldParmPos(u32 &offset, const mm::Vec4 &parm) {
  DrCalcViewWork *view = m_drCalcViewWork;
  mm::Vec3 position(parm.x, parm.y, parm.z);
  if (!view->m_drCalcClipWorkViewPlane.clipTest(position, parm.w)) {
    return false;
  }
  offset = unknown58;
  static_cast<mm::Vec4 *>(unknown50)->x = parm.x;
  static_cast<mm::Vec4 *>(unknown50)->y = parm.y;
  static_cast<mm::Vec4 *>(unknown50)->z = parm.z;
  static_cast<mm::Vec4 *>(unknown50)->w = parm.w;
  unknown58 += 0x10;
  unknown50 = static_cast<mm::Vec4 *>(unknown50) + 1;
  return true;
}

void DrGpuCheckRender::render(u32 offset, int mode) {
  if (unknown64 != mode) {
    DrShdDataObj *shader = m_drShdDataList->getSelectShdObj(8);
    shader->setDeclarationIdx(unknown60, mode);
    shader->setupShader(0u);
    if (mode == 1) {
      m_drShdDataList->bindShdDepthCheck();
    } else {
      m_drShdDataList->bindShdBoxVertex();
    }
    unknown64 = mode;
  }
  grlib::CGLibCtlVertex::setInstanceVertex(*unknown10, 16, offset, 1, 1);
  if (mode == 1) {
    m_drShdDataList->renderQuads();
  } else {
    m_drShdDataList->renderBox();
  }
}

} // namespace ml
