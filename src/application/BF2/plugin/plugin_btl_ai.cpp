#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

// btl_ai is defined by the part of the unit that holds the AI functions, which is not reconstructed yet.
extern "C" unknown009 btl_ai[];

void pluginBtlAiRegist() { vmPluginRegist("btl_ai", btl_ai); }
