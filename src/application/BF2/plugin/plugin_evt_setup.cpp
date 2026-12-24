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
static int unknown030(unknown007 *);
static int unknown031(unknown007 *);
static int unknown032(unknown007 *);
static int unknown033(unknown007 *);
static int unknown034(unknown007 *);
static int unknown035(unknown007 *);
static int unknown036(unknown007 *);
static int unknown037(unknown007 *);
static int unknown038(unknown007 *);
static int unknown039(unknown007 *);
static int unknown040(unknown007 *);
static int unknown041(unknown007 *);
static int unknown042(unknown007 *);
static int unknown043(unknown007 *);

static unknown009 unknown044[] = {
    {"talk", reinterpret_cast<void *>(unknown001)},
    {"walk", reinterpret_cast<void *>(unknown002)},
    {"pc", reinterpret_cast<void *>(unknown003)},
    {"blade", reinterpret_cast<void *>(unknown004)},
    {"npc", reinterpret_cast<void *>(unknown005)},
    {"en", reinterpret_cast<void *>(unknown006)},
    {"model", reinterpret_cast<void *>(unknown008)},
    {"pcByWalk", reinterpret_cast<void *>(unknown010)},
    {"pcByBlade", reinterpret_cast<void *>(unknown014)},
    {"bladeByWalk", reinterpret_cast<void *>(unknown015)},
    {"bladeByPc", reinterpret_cast<void *>(unknown016)},
    {"pcPartyIn", reinterpret_cast<void *>(unknown017)},
    {"pcsev", reinterpret_cast<void *>(unknown018)},
    {"blsev", reinterpret_cast<void *>(unknown019)},
    {"npsev", reinterpret_cast<void *>(unknown020)},
    {"ensev", reinterpret_cast<void *>(unknown021)},
    {"cs", reinterpret_cast<void *>(unknown022)},
    {"evpa", reinterpret_cast<void *>(unknown023)},
    {"motion", reinterpret_cast<void *>(unknown024)},
    {"mdlstm", reinterpret_cast<void *>(unknown025)},
    {"pcstm", reinterpret_cast<void *>(unknown026)},
    {"blstm", reinterpret_cast<void *>(unknown027)},
    {"npstm", reinterpret_cast<void *>(unknown028)},
    {"enstm", reinterpret_cast<void *>(unknown029)},
    {"cammotion", reinterpret_cast<void *>(unknown030)},
    {"camera", reinterpret_cast<void *>(unknown031)},
    {"effmotion", reinterpret_cast<void *>(unknown032)},
    {"effect", reinterpret_cast<void *>(unknown033)},
    {"lgtmotion", reinterpret_cast<void *>(unknown034)},
    {"light", reinterpret_cast<void *>(unknown035)},
    {"se", reinterpret_cast<void *>(unknown036)},
    {"focal", reinterpret_cast<void *>(unknown037)},
    {"offsetSrc", reinterpret_cast<void *>(unknown038)},
    {"offsetDes", reinterpret_cast<void *>(unknown039)},
    {"keyframe", reinterpret_cast<void *>(unknown040)},
    {"camframe", reinterpret_cast<void *>(unknown041)},
    {"setSeamlessReadPos", reinterpret_cast<void *>(unknown042)},
    {"setSeamlessReadAxis", reinterpret_cast<void *>(unknown043)},
    {nullptr, nullptr},
};

void pluginEvtSetupRegist() { vmPluginRegist("evt_setup", unknown044); }
