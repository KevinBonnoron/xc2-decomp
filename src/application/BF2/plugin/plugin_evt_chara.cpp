#include "event/memory_manager.h"
#include "event/script_chara_action.h"
#include "event/script_chara_facial.h"
#include "event/script_chara_fade.h"
#include "event/script_chara_head.h"
#include "event/script_chara_liner_pos.h"
#include "event/script_chara_liner_rot.h"
#include "event/script_chara_motion.h"
#include "event/script_chara_motion_abc.h"
#include "event/script_chara_mount.h"
#include "event/script_chara_set_idle.h"
#include "event/script_chara_talk.h"
#include "event/script_chara_tgt.h"
#include "event/script_chara_turn_rot.h"
#include "event/script_chara_walk_pos.h"
#include "event/script_chara_wink.h"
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
static int unknown021(unknown007 *);
static int unknown022(unknown007 *);
static int unknown023(unknown007 *);
static int unknown024(unknown007 *);
static int unknown025(unknown007 *);
static int unknown026(unknown007 *);
static int unknown027(unknown007 *);
static int unknown028(unknown007 *);
static int unknown029(unknown007 *);
static int unknown030(unknown007 *);
static int unknown031(unknown007 *);
static int unknown032(unknown007 *);

static unknown009 unknown033[] = {
    {"setPos", reinterpret_cast<void *>(unknown001)},
    {"walkPos", reinterpret_cast<void *>(unknown002)},
    {"linerPos", reinterpret_cast<void *>(unknown003)},
    {"setRot", reinterpret_cast<void *>(unknown004)},
    {"turnRot", reinterpret_cast<void *>(unknown005)},
    {"linerRot", reinterpret_cast<void *>(unknown006)},
    {"setTar", reinterpret_cast<void *>(unknown008)},
    {"setIdle", reinterpret_cast<void *>(unknown010)},
    {"playAction", reinterpret_cast<void *>(unknown014)},
    {"playMotion", reinterpret_cast<void *>(unknown015)},
    {"playMotionABC", reinterpret_cast<void *>(unknown016)},
    {"playHead", reinterpret_cast<void *>(unknown017)},
    {"playFacial", reinterpret_cast<void *>(unknown018)},
    {"playTalk", reinterpret_cast<void *>(unknown019)},
    {"playWink", reinterpret_cast<void *>(unknown020)},
    {"mount", reinterpret_cast<void *>(unknown021)},
    {"playFade", reinterpret_cast<void *>(unknown022)},
    {"playVolumeFade", reinterpret_cast<void *>(unknown023)},
    {"playVolumeFadeAnim", reinterpret_cast<void *>(unknown024)},
    {"stopVolumeFade", reinterpret_cast<void *>(unknown025)},
    {"playRimBloom", reinterpret_cast<void *>(unknown026)},
    {"stopRimBloom", reinterpret_cast<void *>(unknown027)},
    {"setPartsDisp", reinterpret_cast<void *>(unknown028)},
    {"setExtParam", reinterpret_cast<void *>(unknown029)},
    {"setWeaponDisp", reinterpret_cast<void *>(unknown030)},
    {"setWeaponDispByBladeID", reinterpret_cast<void *>(unknown031)},
    {"setCharaDisp", reinterpret_cast<void *>(unknown032)},
    {nullptr, nullptr},
};

void pluginEvtCharaRegist() { vmPluginRegist("evt_chara", unknown033); }

namespace event {
class ITodo;

ITodo *ScriptCharaWalkPos::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaWalkPos; }

ITodo *ScriptCharaLinerPos::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaLinerPos; }

ITodo *ScriptCharaTurnRot::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaTurnRot; }

ITodo *ScriptCharaLinerRot::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaLinerRot; }

ITodo *ScriptCharaTgt::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaTgt; }

ITodo *ScriptCharaSetIdle::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaSetIdle; }

ITodo *ScriptCharaAction::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaAction; }

ITodo *ScriptCharaMotion::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaMotion; }

ITodo *ScriptCharaMotionABC::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaMotionABC; }

ITodo *ScriptCharaHead::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaHead; }

ITodo *ScriptCharaFacial::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaFacial; }

ITodo *ScriptCharaTalk::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaTalk; }

ITodo *ScriptCharaWink::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaWink; }

ITodo *ScriptCharaMount::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaMount; }

ITodo *ScriptCharaFade::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptCharaFade; }

} // namespace event
