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

static unknown012 unknown010[] = {
    {"start", reinterpret_cast<void *>(unknown002), 0, 0},
    {"end", reinterpret_cast<void *>(unknown003), 0, 0},
    {"isAlive", reinterpret_cast<void *>(unknown004), 0, 0},
    {"join", reinterpret_cast<void *>(unknown005), 0, 0},
    {"sleep", reinterpret_cast<void *>(unknown006), 0, 0},
    {"wakeup", reinterpret_cast<void *>(unknown008), 0, 0},
    {nullptr, nullptr, 0, 0},
};

static unknown013 unknown014 = {"thread", reinterpret_cast<void *>(unknown001), nullptr, unknown010};

void ocThreadRegist() { vmOCRegist(&unknown014); }
