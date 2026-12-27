#include "dr/dr_gpu_check_base.h"

#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_man.h"

namespace ml {

bool DrGpuCheckBase::isClip(const mm::Vec3 &position, f32 radius) { return DrMan::get()->m_drCalcMan->m_drCalcViewWork->m_drCalcClipWorkViewPlane.clipTest(position, radius); }

DrGpuCheckBase *DrGpuCheckBase::createGpuCheckObj(int type) { return DrMan::get()->m_drMdlMan->createGpuCheckObj(type); }

DrGpuCheckBase *DrGpuCheckBase::createEffGpuCheckObj(int type) { return DrMan::get()->m_drMdlMan->createEffGpuCheckObj(type); }

} // namespace ml

// The game compiles the three gpu check files as one unit (0x710086caa0 to 0x710086d5a0): DrGpuCheckObj::update inlines DrGpuCheckRender::stockParmPos and stockWroldParmPos.
// clang-format off
#include "dr_gpu_check_render.cpp"
#include "dr_gpu_check_obj.cpp"
// clang-format on
