#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

struct unknown007;

static int unknown001(unknown007 *);
static int unknown002(unknown007 *);
static int unknown003(unknown007 *);
static int unknown004(unknown007 *);

static unknown009 unknown005[] = {
    {"judge", reinterpret_cast<void *>(unknown001)},
    {"change", reinterpret_cast<void *>(unknown002)},
    {"getLeader", reinterpret_cast<void *>(unknown003)},
    {"getPartner", reinterpret_cast<void *>(unknown004)},
    {nullptr, nullptr},
};

void pluginEvtStatusRegist() { vmPluginRegist("evt_status", unknown005); }
