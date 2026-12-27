#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

struct unknown007;

static int unknown001(unknown007 *);
static int unknown002(unknown007 *);

static unknown009 unknown003[] = {
    {"put", reinterpret_cast<void *>(unknown001)},
    {"dummy", reinterpret_cast<void *>(unknown002)},
    {nullptr, nullptr},
};

void pluginDebRegist() { vmPluginRegist("deb", unknown003); }
