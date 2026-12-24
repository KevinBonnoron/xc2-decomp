#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

struct unknown007;

static int unknown001(unknown007 *);
static int unknown002(unknown007 *);
static int unknown003(unknown007 *);

static unknown012 unknown004[] = {
    {"isExistProperty", reinterpret_cast<void *>(unknown001), 0, 0},
    {"isExistSelector", reinterpret_cast<void *>(unknown002), 0, 0},
    {"getOCName", reinterpret_cast<void *>(unknown003), 0, 0},
    {nullptr, nullptr, 0, 0},
};

static unknown013 unknown005 = {"builtin", nullptr, nullptr, unknown004};

void ocBuiltinRegist() { vmBuiltinOCRegist(&unknown005); }
