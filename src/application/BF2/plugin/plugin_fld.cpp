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
static int unknown020(unknown007 *);
static int unknown021(unknown007 *);
static int unknown022(unknown007 *);
static int unknown023(unknown007 *);
static int unknown024(unknown007 *);
static int unknown025(unknown007 *);
static int unknown026(unknown007 *);
static int unknown027(unknown007 *);
static int unknown028(unknown007 *);
static int unknown029(unknown007 *);

static unknown009 unknown030[] = {
    {"getScenario", reinterpret_cast<void *>(unknown001)},
    {"setScenario", reinterpret_cast<void *>(unknown002)},
    {"getTime", reinterpret_cast<void *>(unknown003)},
    {"setTime", reinterpret_cast<void *>(unknown004)},
    {"stopTime", reinterpret_cast<void *>(unknown005)},
    {"setWeather", reinterpret_cast<void *>(unknown006)},
    {"setFlag1", reinterpret_cast<void *>(unknown008)},
    {"getFlag1", reinterpret_cast<void *>(unknown010)},
    {"setFlag2", reinterpret_cast<void *>(unknown014)},
    {"getFlag2", reinterpret_cast<void *>(unknown015)},
    {"setFlag4", reinterpret_cast<void *>(unknown016)},
    {"getFlag4", reinterpret_cast<void *>(unknown017)},
    {"setFlag8", reinterpret_cast<void *>(unknown018)},
    {"getFlag8", reinterpret_cast<void *>(unknown019)},
    {"setFlag16", reinterpret_cast<void *>(unknown020)},
    {"getFlag16", reinterpret_cast<void *>(unknown021)},
    {"startScript", reinterpret_cast<void *>(unknown022)},
    {"addMoney", reinterpret_cast<void *>(unknown023)},
    {"addItem", reinterpret_cast<void *>(unknown024)},
    {"isGameCond", reinterpret_cast<void *>(unknown025)},
    {"setCamShip", reinterpret_cast<void *>(unknown026)},
    {"startCam", reinterpret_cast<void *>(unknown027)},
    {"endCam", reinterpret_cast<void *>(unknown028)},
    {"moveCam", reinterpret_cast<void *>(unknown029)},
    {nullptr, nullptr},
};

void pluginFldRegist() { vmPluginRegist("fld", unknown030); }
