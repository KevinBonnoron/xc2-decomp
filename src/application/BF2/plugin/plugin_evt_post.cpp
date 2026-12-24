#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

struct unknown007;

static int unknown001(unknown007 *);
static int unknown002(unknown007 *);
static int unknown003(unknown007 *);
static int unknown004(unknown007 *);
static int unknown005(unknown007 *);

static unknown009 unknown006[] = {
    {"playDof", reinterpret_cast<void *>(unknown001)},
    {"playDofSimple", reinterpret_cast<void *>(unknown002)},
    {"stopDof", reinterpret_cast<void *>(unknown003)},
    {"playShake", reinterpret_cast<void *>(unknown004)},
    {"playFade", reinterpret_cast<void *>(unknown005)},
    {nullptr, nullptr},
};

void pluginEvtPostRegist() { vmPluginRegist("evt_post", unknown006); }
