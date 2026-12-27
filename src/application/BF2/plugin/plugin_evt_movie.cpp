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

static unknown009 unknown026[] = {
    {"preload", reinterpret_cast<void *>(unknown001)},
    {"preloadObj", reinterpret_cast<void *>(unknown002)},
    {"play", reinterpret_cast<void *>(unknown003)},
    {"playObj", reinterpret_cast<void *>(unknown004)},
    {nullptr, nullptr},
};

static unknown009 unknown027[] = {
    {"setDisp", reinterpret_cast<void *>(unknown005)},
    {nullptr, nullptr},
};

static unknown009 unknown028[] = {
    {"openChapTelop", reinterpret_cast<void *>(unknown006)},
    {"openAvanTitle", reinterpret_cast<void *>(unknown008)},
    {"closeAvanTitle", reinterpret_cast<void *>(unknown010)},
    {"openZoneTelop", reinterpret_cast<void *>(unknown014)},
    {"openOpeningTelopC", reinterpret_cast<void *>(unknown015)},
    {"openOpeningTelopLB", reinterpret_cast<void *>(unknown016)},
    {"openOpeningTelopRT", reinterpret_cast<void *>(unknown017)},
    {"closeOpeningTelopC", reinterpret_cast<void *>(unknown018)},
    {"closeOpeningTelopLB", reinterpret_cast<void *>(unknown019)},
    {"closeOpeningTelopRT", reinterpret_cast<void *>(unknown020)},
    {"startStaffroll", reinterpret_cast<void *>(unknown021)},
    {"endStaffroll", reinterpret_cast<void *>(unknown022)},
    {"openHomuraHikari", reinterpret_cast<void *>(unknown023)},
    {"openMiniGame", reinterpret_cast<void *>(unknown024)},
    {nullptr, nullptr},
};

static unknown009 unknown029[] = {
    {"play", reinterpret_cast<void *>(unknown025)},
    {nullptr, nullptr},
};

void pluginEvtMovRegist() { vmPluginRegist("evt_movie", unknown026); }
void pluginEvtMapRegist() { vmPluginRegist("evt_map", unknown027); }
void pluginEvtUiRegist() { vmPluginRegist("evt_ui", unknown028); }
void pluginEvtVoiceRegist() { vmPluginRegist("evt_voice", unknown029); }
