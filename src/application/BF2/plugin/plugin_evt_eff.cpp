#include "event/memory_manager.h"
#include "event/script_effect_anim.h"
#include "event/script_effect_cast.h"
#include "event/script_effect_color.h"
#include "event/script_effect_kill.h"
#include "event/script_effect_mount.h"
#include "event/script_effect_move.h"
#include "event/script_effect_play.h"
#include "event/script_effect_scale.h"
#include "event/script_effect_turn.h"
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

static unknown009 unknown010[] = {
    {"play", reinterpret_cast<void *>(unknown001)},
    {"kill", reinterpret_cast<void *>(unknown002)},
    {"playAnm", reinterpret_cast<void *>(unknown003)},
    {"moveTo", reinterpret_cast<void *>(unknown004)},
    {"turnTo", reinterpret_cast<void *>(unknown005)},
    {"scale", reinterpret_cast<void *>(unknown006)},
    {"colorTo", reinterpret_cast<void *>(unknown008)},
    {nullptr, nullptr},
};

void pluginEvtEffRegist() { vmPluginRegist("evt_eff", unknown010); }

namespace event {
class ITodo;

ITodo *ScriptEffectPlay::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptEffectPlay; }

ITodo *ScriptEffectCast::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptEffectCast; }

ITodo *ScriptEffectMount::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptEffectMount; }

ITodo *ScriptEffectKill::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptEffectKill; }

ITodo *ScriptEffectAnim::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptEffectAnim; }

ITodo *ScriptEffectMove::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptEffectMove; }

ITodo *ScriptEffectTurn::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptEffectTurn; }

ITodo *ScriptEffectScale::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptEffectScale; }

ITodo *ScriptEffectColor::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptEffectColor; }

} // namespace event
