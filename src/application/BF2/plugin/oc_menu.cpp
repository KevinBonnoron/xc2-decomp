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

static unknown012 unknown019[] = {
    {"checkEvent", reinterpret_cast<void *>(unknown002), 0, 0},
    {"getEventID", reinterpret_cast<void *>(unknown003), 0, 0},
    {"getEventData", reinterpret_cast<void *>(unknown004), 0, 0},
    {"setDisp", reinterpret_cast<void *>(unknown005), 0, 0},
    {"setText", reinterpret_cast<void *>(unknown006), 0, 0},
    {"setImageIndex", reinterpret_cast<void *>(unknown008), 0, 0},
    {"fadeIn", reinterpret_cast<void *>(unknown010), 0, 0},
    {"fadeOut", reinterpret_cast<void *>(unknown014), 0, 0},
    {"startCtrl", reinterpret_cast<void *>(unknown015), 0, 0},
    {"undoCtrl", reinterpret_cast<void *>(unknown016), 0, 0},
    {"addCtrlScale", reinterpret_cast<void *>(unknown017), 0, 0},
    {"addCtrlPosition", reinterpret_cast<void *>(unknown018), 0, 0},
    {nullptr, nullptr, 0, 0},
};

static unknown013 unknown020 = {"ocMenu", reinterpret_cast<void *>(unknown001), nullptr, unknown019};

void ocMenuRegist() { vmOCRegist(&unknown020); }
