#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

struct unknown007;

static int unknown001(unknown007 *);
static int unknown002(unknown007 *);
static int unknown003(unknown007 *);
static int unknown004(unknown007 *);
static int unknown005(unknown007 *);

static unknown009 unknown006[] = {
    {"getStartId", reinterpret_cast<void *>(unknown001)},
    {"playEvent", reinterpret_cast<void *>(unknown002)},
    {"reserveEvent", reinterpret_cast<void *>(unknown003)},
    {"returnTitle", reinterpret_cast<void *>(unknown004)},
    {"fadeClear", reinterpret_cast<void *>(unknown005)},
    {nullptr, nullptr},
};

void pluginSysRegist() { vmPluginRegist("sys", unknown006); }
