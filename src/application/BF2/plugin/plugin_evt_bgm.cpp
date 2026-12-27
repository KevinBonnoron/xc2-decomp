#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

struct unknown007;

static int unknown001(unknown007 *);
static int unknown002(unknown007 *);

static unknown009 unknown003[] = {
    {"play", reinterpret_cast<void *>(unknown001)},
    {"changeVolume", reinterpret_cast<void *>(unknown002)},
    {nullptr, nullptr},
};

void pluginEvtBgmRegist() { vmPluginRegist("evt_bgm", unknown003); }
