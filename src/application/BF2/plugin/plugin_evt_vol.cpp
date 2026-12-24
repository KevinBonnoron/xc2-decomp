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
static int unknown019(unknown007 *);

static unknown009 unknown020[] = {
    {"changeBgmCategory", reinterpret_cast<void *>(unknown001)},
    {"changeFldCategory", reinterpret_cast<void *>(unknown002)},
    {"changeGmkCategory", reinterpret_cast<void *>(unknown003)},
    {"changeEnvCategory", reinterpret_cast<void *>(unknown004)},
    {"changeWeaCategory", reinterpret_cast<void *>(unknown005)},
    {"changeEvtSeCategory", reinterpret_cast<void *>(unknown006)},
    {"changeEvtCsCategory", reinterpret_cast<void *>(unknown008)},
    {"resetBgmCategory", reinterpret_cast<void *>(unknown010)},
    {"resetFldCategory", reinterpret_cast<void *>(unknown014)},
    {"resetGmkCategory", reinterpret_cast<void *>(unknown015)},
    {"resetEnvCategory", reinterpret_cast<void *>(unknown016)},
    {"resetWeaCategory", reinterpret_cast<void *>(unknown017)},
    {"resetEvtSeCategory", reinterpret_cast<void *>(unknown018)},
    {"resetEvtCsCategory", reinterpret_cast<void *>(unknown019)},
    {nullptr, nullptr},
};

void pluginEvtVolRegist() { vmPluginRegist("evt_vol", unknown020); }
