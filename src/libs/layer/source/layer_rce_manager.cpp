#include "layer/layer_rce_manager.h"

#include "layer/layer_manager.h"
#include "layer/layer_rce_obj.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace layer {

// The game clears unknown20[] after unknown50 (0x710090f290); without this reset the array comes first (10/10, 3 rows).
LayerRceManager::LayerRceManager(LayerManager *manager) : m_layerManager(manager) {
  for (int i = 0; i < 2; i++) {
    unknown20[i].unknown10 = 0;
    unknown20[i].unknown00 = nullptr;
    unknown20[i].unknown08 = nullptr;
  }
}

LayerRceManager::~LayerRceManager() {}

LayerRceObj *LayerRceManager::createRceObj(const void *data, const char *name) {
  LayerRceObj *obj = new (m_layerManager->unknown28) LayerRceObj(data, name);
  unknown20[LayerManager::s_nStkIdx].unknown002(obj);
  return obj;
}

void LayerRceManager::releaseObj(LayerRceObj *obj) { obj->unknown30 |= 1 << LayerManager::s_nStkIdx; }

void LayerRceManager::update() {
  unknown50.unknown003();
  LayerRceObj *obj = unknown20[LayerManager::s_nDebIdx].unknown00;
  while (obj != nullptr) {
    LayerRceObj *next = obj->unknown08;
    unknown20[LayerManager::s_nDebIdx].unknown001(obj);
    unknown08.unknown002(obj);
    obj = next;
  }
  unknown20[LayerManager::s_nDebIdx].unknown10 = 0;
  unknown20[LayerManager::s_nDebIdx].unknown00 = nullptr;
  unknown20[LayerManager::s_nDebIdx].unknown08 = nullptr;
  obj = unknown08.unknown00;
  while (obj != nullptr) {
    // Ruling 2: `index` places the load of s_nDebIdx before the flag load (0x710090f510 to 0x710090f518, the game's `and w13, w12, w13`
    // keeps the flags first; without the local the `and` has its operands swapped); `isRelease` reads the flags before the next node (0x710090f518,
    // 0x710090f524).
    s32 index = LayerManager::s_nDebIdx;
    bool isRelease = (obj->unknown30 & (1 << index)) != 0;
    LayerRceObj *next = obj->unknown08;
    if (isRelease) {
      unknown08.unknown001(obj);
      unknown50.unknown002(obj);
    }
    obj = next;
  }
}

} // namespace layer
