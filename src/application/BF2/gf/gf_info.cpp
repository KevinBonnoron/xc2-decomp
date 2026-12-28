#include "gf/gf_info.h"

#include "framework/framework.h"
#include "gf/gf_allocator.h"
#include "gf/gf_manager.h"
#include "ml/attr_transform.h"
#include "ml/dev_graph.h"
#include "ml/micro_thread.h"
#include "ml/proc_desktop.h"
#include "ml/scn.h"
#include "ml/threadval.h"
#include "ml/work_cpu.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_plane.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_vec3.h"

namespace gf {

constexpr f32 unknown089 = 40.0f;   // Inferred role: camera fov; original name unknown.
constexpr f32 unknown090 = 8000.0f; // Inferred role: camera far; original name unknown.
constexpr f32 unknown091 = 0.1f;    // Inferred role: camera near; original name unknown.

mm::Plane GfInfo::m_camPlanes[PLANE_UNKNOWN_6];
mm::Mat44 GfInfo::m_frustum;
mm::Mat44 GfInfo::m_projection;
mm::Mat44 GfInfo::m_viewMat;
mm::Mat44 GfInfo::m_viewMatInv;
mm::Mat44 GfInfo::m_viewProj;
mm::Vec3 GfInfo::m_camPos;
mm::Vec3 GfInfo::m_camRot;
mm::Vec3 GfInfo::m_camTgt;
mm::Pnt<int> GfInfo::m_camSize;
f32 GfInfo::m_camFov;
f32 GfInfo::m_camFar;
f32 GfInfo::m_camNear;
f32 GfInfo::m_camAspect;
f32 GfInfo::m_camLength;
f32 GfInfo::m_fSecPerFrame;
int GfInfo::m_nScreenW;
int GfInfo::m_nScreenH;
bool GfInfo::m_bDispNpcMobInfo;

GfInfo::GfInfo(const GfSetupParam &param) : unknown08(false) { initialize(param); }

void GfInfo::initialize(const GfSetupParam &) {
  m_nScreenW = ml::DevGraph::getRootWidth();
  m_nScreenH = ml::DevGraph::getRootHeight();
  mm::Plane plane;
  plane.set(mm::Vec3::zero, mm::Vec3::unitY);
  for (u32 i = 0; i < PLANE_UNKNOWN_6; i++) {
    m_camPlanes[i] = plane;
  }
  m_frustum = mm::Mat44::identity;
  m_projection = mm::Mat44::identity;
  m_viewMat = mm::Mat44::identity;
  m_viewProj = mm::Mat44::identity;
  m_camPos = mm::Vec3::zero;
  m_camRot = mm::Vec3::zero;
  m_camTgt = mm::Vec3::zero;
  m_camSize.x = m_nScreenW;
  m_camSize.y = m_nScreenH;
  m_camFov = unknown089;
  m_camFar = unknown090;
  m_camNear = unknown091;
  m_camAspect = 1.0f;
  m_camLength = 1.0f;
  m_fSecPerFrame = ml::DevGraph::getFrameSyncSec();
  unknown08 = true;
}

GfInfo::~GfInfo() {}

void GfInfo::build(const GfSetupParam &param) {
  // __LINE__ must be 70 as in the original file: its value changes the instruction order.
#line 70
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfInfo(param);
}

void GfInfo::destroy() {
  GfInfo *info = get();
  info->finalize();
  delete info;
}

void GfInfo::finalize() { unknown08 = false; }

void GfInfo::apply() {
  m_nScreenW = ml::DevGraph::getRootWidth();
  m_nScreenH = ml::DevGraph::getRootHeight();
  ml::ScnObjCam *camera = GfManager::getSetupParam().unknown00->getCam(-1);
  for (u32 i = 0; i < PLANE_UNKNOWN_6; i++) {
    m_camPlanes[i] = *camera->getPlaneGbl(i, true);
  }
  m_frustum = camera->unknown70.m_back->unknown160;
  m_projection = camera->unknown70.m_back->unknown1a0;
  m_viewMat = camera->unknown70.m_back->unknown00.unknownb0;
  m_viewMatInv = camera->unknown70.m_back->unknown00.unknown70;
  m_viewProj.unknown009(m_viewMat, m_projection);
  m_camPos = camera->unknown70.m_back->unknown00.unknown10;
  m_camRot = camera->unknown70.m_back->unknown00._100;
  m_camTgt = camera->unknown70.m_back->m_targetPos;
  m_camFov = camera->unknown70.m_back->unknown1e8;
  m_camFar = camera->unknown70.m_back->unknown1f8;
  m_camNear = camera->unknown70.m_back->unknown1f4;
  m_camAspect = camera->unknown70.m_back->unknown1f0;
  m_camSize = camera->unknown70.m_back->unknown1e0;
  m_camLength = camera->unknown70.m_back->m_targetDist;
}

bool GfInfo::isInitialized() { return get() != nullptr && get()->unknown08; }

u64 GfInfo::getFrameCount64() { return ml::WorkCpu::getFrameCount(); }

u32 GfInfo::getFrameCount32() { return fw::Framework::getFrameCount(); }

bool GfInfo::isDebugDisp() { return ml::ProcDesktop::isDispInfo(); }

bool GfInfo::isNpcMobDispForDebug() { return m_bDispNpcMobInfo && ml::ProcDesktop::isDispInfo(); }

void GfInfo::setNpcMobDispForDebug(bool isDisp) { m_bDispNpcMobInfo = isDisp; }

void GfSleep(u32 frame) { ml::MicroThread::get()->sleep(frame, true); }

int GfScreenW() { return GfInfo::m_nScreenW; }

int GfScreenH() { return GfInfo::m_nScreenH; }

} // namespace gf
