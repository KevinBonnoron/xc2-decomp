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

static unknown012 unknown015[] = {
    {"getVal", reinterpret_cast<void *>(unknown002), 0, 0},
    {"getArrayVal", reinterpret_cast<void *>(unknown003), 0, 0},
    {"getArrayCount", reinterpret_cast<void *>(unknown004), 0, 0},
    {"getVarType", reinterpret_cast<void *>(unknown005), 0, 0},
    {"getIdCount", reinterpret_cast<void *>(unknown006), 0, 0},
    {"getIdTop", reinterpret_cast<void *>(unknown008), 0, 0},
    {"getIdEnd", reinterpret_cast<void *>(unknown010), 0, 0},
    {"getFlagVal", reinterpret_cast<void *>(unknown014), 0, 0},
    {nullptr, nullptr, 0, 0},
};

static unknown013 unknown016 = {"bdat", reinterpret_cast<void *>(unknown001), nullptr, unknown015};

void ocBdatRegist() { vmOCRegist(&unknown016); }
