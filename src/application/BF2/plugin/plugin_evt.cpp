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

static unknown009 unknown019[] = {
    {"init", reinterpret_cast<void *>(unknown001)},
    {"setupScene", reinterpret_cast<void *>(unknown002)},
    {"setupSceneEnd", reinterpret_cast<void *>(unknown003)},
    {"startScene", reinterpret_cast<void *>(unknown004)},
    {"startPage", reinterpret_cast<void *>(unknown005)},
    {"endScene", reinterpret_cast<void *>(unknown006)},
    {"end", reinterpret_cast<void *>(unknown008)},
    {"wait", reinterpret_cast<void *>(unknown010)},
    {"print", reinterpret_cast<void *>(unknown014)},
    {"beginJP", reinterpret_cast<void *>(unknown015)},
    {"endJP", reinterpret_cast<void *>(unknown016)},
    {"beginUS", reinterpret_cast<void *>(unknown017)},
    {"endUS", reinterpret_cast<void *>(unknown018)},
    {nullptr, nullptr},
};

void pluginEvtRegist() { vmPluginRegist("evt", unknown019); }
