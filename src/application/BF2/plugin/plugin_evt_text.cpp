#include "event/memory_manager.h"
#include "event/script_play_text.h"
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"
#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

struct unknown007;

static int unknown001(unknown007 *);
static int unknown002(unknown007 *);

static unknown009 unknown003[] = {
    {"seamVoice", reinterpret_cast<void *>(unknown001)},
    {"play", reinterpret_cast<void *>(unknown002)},
    {nullptr, nullptr},
};

void pluginEvtTextRegist() { vmPluginRegist("evt_text", unknown003); }

namespace event {
class ITodo;

ITodo *ScriptPlayText::exec() { return new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) ScriptPlayText; }

} // namespace event
