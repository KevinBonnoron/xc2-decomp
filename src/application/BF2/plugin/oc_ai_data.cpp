#include "plugin/plugin_regist.h"
#include "vm/vm_plugin.h"

// aiData is defined by the part of the unit that holds the AI selectors, which is not reconstructed yet.
extern "C" unknown013 aiData;

void ocAiDataRegist() { vmOCRegist(&aiData); }
