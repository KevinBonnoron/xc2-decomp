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

static unknown009 unknown037[] = {
    {"dispCommonUI", reinterpret_cast<void *>(unknown001)},
    {"isDispCommonUI", reinterpret_cast<void *>(unknown002)},
    {"getDispCommonUI", reinterpret_cast<void *>(unknown003)},
    {"openChapterSave", reinterpret_cast<void *>(unknown004)},
    {"isCloseChapterSave", reinterpret_cast<void *>(unknown005)},
    {"openChapter", reinterpret_cast<void *>(unknown006)},
    {"openChapterEnd", reinterpret_cast<void *>(unknown008)},
    {"openZone", reinterpret_cast<void *>(unknown010)},
    {"settingPartyFormBeforeBattle", reinterpret_cast<void *>(unknown014)},
    {"openPartyForm", reinterpret_cast<void *>(unknown015)},
    {"openBladeCreate", reinterpret_cast<void *>(unknown016)},
    {"openOrbMenu", reinterpret_cast<void *>(unknown017)},
    {"openTutorial", reinterpret_cast<void *>(unknown018)},
    {"waitCloseFullScreen", reinterpret_cast<void *>(unknown019)},
    {"enableEnvironmentInfo", reinterpret_cast<void *>(unknown020)},
    {"disableEnvironmentInfo", reinterpret_cast<void *>(unknown021)},
    {"openMiniGame", reinterpret_cast<void *>(unknown022)},
    {"openTutorialText", reinterpret_cast<void *>(unknown023)},
    {"closeTutorialText", reinterpret_cast<void *>(unknown024)},
    {"nextTutorialText", reinterpret_cast<void *>(unknown025)},
    {"openTutorialArrow", reinterpret_cast<void *>(unknown026)},
    {"closeTutorialArrow", reinterpret_cast<void *>(unknown027)},
    {"openTutorialIcon", reinterpret_cast<void *>(unknown028)},
    {"closeTutorialIcon", reinterpret_cast<void *>(unknown029)},
    {"closeTutorial", reinterpret_cast<void *>(unknown030)},
    {"openPopup", reinterpret_cast<void *>(unknown031)},
    {"startTutorial", reinterpret_cast<void *>(unknown032)},
    {"enableMinimap", reinterpret_cast<void *>(unknown033)},
    {"disableMinimap", reinterpret_cast<void *>(unknown034)},
    {"lockQuestLogOpen", reinterpret_cast<void *>(unknown035)},
    {"unlockQuestLogOpen", reinterpret_cast<void *>(unknown036)},
    {nullptr, nullptr},
};

void pluginUiRegist() { vmPluginRegist("ui", unknown037); }
