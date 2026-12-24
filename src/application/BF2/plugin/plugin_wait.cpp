#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

struct unknown007;

static int unknown001(unknown007 *);

static unknown009 unknown002[] = {
    {"frame", reinterpret_cast<void *>(unknown001)},
    {nullptr, nullptr},
};

void pluginWaitRegist() { vmPluginRegist("wait", unknown002); }
