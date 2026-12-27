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

static unknown009 unknown014[] = {
    {"setClock", reinterpret_cast<void *>(unknown001)},
    {"setClockStop", reinterpret_cast<void *>(unknown002)},
    {"setWeather", reinterpret_cast<void *>(unknown003)},
    {"setWeatherType", reinterpret_cast<void *>(unknown004)},
    {"setColorFilter", reinterpret_cast<void *>(unknown005)},
    {"setMotBlur", reinterpret_cast<void *>(unknown006)},
    {"setToneMap", reinterpret_cast<void *>(unknown008)},
    {"resetScene", reinterpret_cast<void *>(unknown010)},
    {nullptr, nullptr},
};

void pluginEvtEnvRegist() { vmPluginRegist("evt_env", unknown014); }
