#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

struct unknown007;

static int unknown001(unknown007 *);
static int unknown002(unknown007 *);
static int unknown003(unknown007 *);

static unknown009 unknown004[] = {
    {"playMotion", reinterpret_cast<void *>(unknown001)},
    {"setPos", reinterpret_cast<void *>(unknown002)},
    {"setRot", reinterpret_cast<void *>(unknown003)},
    {nullptr, nullptr},
};

void pluginEvtLgtRegist() { vmPluginRegist("evt_lgt", unknown004); }
