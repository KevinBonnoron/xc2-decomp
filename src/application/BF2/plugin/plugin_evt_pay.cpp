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
    {"begin", reinterpret_cast<void *>(unknown001)},
    {"setText", reinterpret_cast<void *>(unknown002)},
    {"setMoney", reinterpret_cast<void *>(unknown003)},
    {"setSelect", reinterpret_cast<void *>(unknown004)},
    {"setCancel", reinterpret_cast<void *>(unknown005)},
    {"play", reinterpret_cast<void *>(unknown006)},
    {"getResult", reinterpret_cast<void *>(unknown008)},
    {nullptr, nullptr},
};

void pluginEvtPayRegist() { vmPluginRegist("evt_pay", unknown010); }
