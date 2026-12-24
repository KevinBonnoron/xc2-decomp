#include "event/memory_manager.h"
#include "event/script_cam_cut.h"
#include "event/script_cam_follow_pos.h"
#include "event/script_cam_follow_tar.h"
#include "event/script_cam_fov.h"
#include "event/script_cam_motion.h"
#include "event/script_cam_move_fov.h"
#include "event/script_cam_move_pos.h"
#include "event/script_cam_move_rot_z.h"
#include "event/script_cam_move_tar.h"
#include "event/script_cam_nearfar.h"
#include "event/script_cam_pos.h"
#include "event/script_cam_rot_z.h"
#include "event/script_cam_tar.h"
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"
#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

struct unknown007;

static int unknown001(unknown007 *);
static int unknown002(unknown007 *);
static int unknown003(unknown007 *);
static int unknown004(unknown007 *);
static int unknown005(unknown007 *);
static int unknown006(unknown007 *);
static int unknown008(unknown007 *);
static int unknown010(unknown007 *);
static int unknown014(unknown007 *);
static int unknown015(unknown007 *);
static int unknown016(unknown007 *);
static int unknown017(unknown007 *);
static int unknown018(unknown007 *);
static int unknown019(unknown007 *);
static int unknown020(unknown007 *);

static unknown009 unknown021[] = {
    {"playMotion", reinterpret_cast<void *>(unknown001)},
    {"setPos", reinterpret_cast<void *>(unknown002)},
    {"movePos", reinterpret_cast<void *>(unknown003)},
    {"setTar", reinterpret_cast<void *>(unknown004)},
    {"moveTar", reinterpret_cast<void *>(unknown005)},
    {"setFov", reinterpret_cast<void *>(unknown006)},
    {"moveFov", reinterpret_cast<void *>(unknown008)},
    {"setRotZ", reinterpret_cast<void *>(unknown010)},
    {"moveRotZ", reinterpret_cast<void *>(unknown014)},
    {"setNearfar", reinterpret_cast<void *>(unknown015)},
    {"setCut", reinterpret_cast<void *>(unknown016)},
    {"followPos", reinterpret_cast<void *>(unknown017)},
    {"followTar", reinterpret_cast<void *>(unknown018)},
    {"setSeamlessReadPos", reinterpret_cast<void *>(unknown019)},
    {"setSeamlessReadAxis", reinterpret_cast<void *>(unknown020)},
    {nullptr, nullptr},
};

void pluginEvtCamRegist() { vmPluginRegist("evt_cam", unknown021); }

namespace event {
class ITodo;

ITodo *ScriptCamMotion::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamMotion; }

ITodo *ScriptCamPos::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamPos; }

ITodo *ScriptCamMovePos::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamMovePos; }

ITodo *ScriptCamTar::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamTar; }

ITodo *ScriptCamMoveTar::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamMoveTar; }

ITodo *ScriptCamFov::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamFov; }

ITodo *ScriptCamMoveFov::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamMoveFov; }

ITodo *ScriptCamRotZ::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamRotZ; }

ITodo *ScriptCamMoveRotZ::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamMoveRotZ; }

ITodo *ScriptCamNearfar::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamNearfar; }

ITodo *ScriptCamCut::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamCut; }

ITodo *ScriptCamFollowPos::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamFollowPos; }

ITodo *ScriptCamFollowTar::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCamFollowTar; }

} // namespace event
