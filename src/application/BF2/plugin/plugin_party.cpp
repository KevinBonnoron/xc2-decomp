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
    {"setBladeEnable", reinterpret_cast<void *>(unknown001)},
    {"setBladeDisable", reinterpret_cast<void *>(unknown002)},
    {"setDriverEnable", reinterpret_cast<void *>(unknown003)},
    {"setDriverDisable", reinterpret_cast<void *>(unknown004)},
    {"setDriverAway", reinterpret_cast<void *>(unknown005)},
    {"startBattle", reinterpret_cast<void *>(unknown006)},
    {"setBladeCreator", reinterpret_cast<void *>(unknown008)},
    {"setCurrentBlade", reinterpret_cast<void *>(unknown010)},
    {"setHomuraHikari", reinterpret_cast<void *>(unknown014)},
    {"setMaxGauge", reinterpret_cast<void *>(unknown015)},
    {"setSoloRex", reinterpret_cast<void *>(unknown016)},
    {"setPartyChange10010", reinterpret_cast<void *>(unknown017)},
    {"setPartyChange10020", reinterpret_cast<void *>(unknown018)},
    {nullptr, nullptr},
};

void pluginPartyRegist() { vmPluginRegist("pt", unknown019); }
