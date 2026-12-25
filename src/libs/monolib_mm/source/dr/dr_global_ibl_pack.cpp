// No game string names this file: named after DrGlobalIBLPack, its own translation unit in the game (DrGlobalIBLMan calls its functions out of line).
#include "dr/dr_global_ibl_man.h"
#include "dr/dr_light_man.h"
#include "dr/dr_light_obj_global_ibl.h"
#include "dr/dr_man.h"
#include "dr/dr_mem_handle_allocator.h"
#include "dr/dr_shd_lgt_global_ibl.h"
#include "dr/dr_shd_lgt_man.h"
#include "grlib/cglib_vtl_mem_pool.h"
#include "mm_mtl/vector.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace ml {

void DrGlobalIBLPack::setup() {}

void DrGlobalIBLPack::resourceInit() {
  DrMan *man = DrMan::getIns();
  const u32 *header = static_cast<const u32 *>(unknown20);
  m_cGLibVtlMemPool.setupBuffer(const_cast<u8 *>(reinterpret_cast<const u8 *>(header) + header[4]), header[5]);
  u32 count = header[2];
  unknown28.setAllocator(&man->unknown38);
  unknown28.resize(count);
  for (u32 i = 0; i < count; i++) {
    DrLightObjGlobalIBL *light = new (man->unknown10) DrLightObjGlobalIBL;
    if (header[1] >= 20000) {
      light->initializeFromBuffer(man, unknown20, unknown007<_GlobalIBL2ObjData>(unknown20, header[3] + i * sizeof(_GlobalIBL2ObjData)), i, this);
    } else {
      light->initializeFromBuffer(man, unknown20, unknown007<_GlobalIBLObjData>(unknown20, header[3] + i * sizeof(_GlobalIBLObjData)), i, this);
    }
    unknown28[i] = light;
    man->unknown588->m_drShdLgtMan->m_drShdLgtGlobalIBL->addObj(light, unknown18);
  }
}

bool DrGlobalIBLPack::checkFileType(const void *data) {
  const u32 *header = static_cast<const u32 *>(data);
  if (header[0] == 0x4c424947) {
    return header[1] == 10100 || header[1] == 20000;
  }
  return false;
}

DrGlobalIBLPack::DrGlobalIBLPack(const void *data, int index) : unknown08(nullptr), unknown10(nullptr), unknown18(index), unknown20(data), unknown50(0), unknown54(0), m_fromCaptureTool(1) {}

DrGlobalIBLPack::~DrGlobalIBLPack() {
  for (u32 i = 0; i < unknown28.size(); i++) {
    if (unknown28[i] != nullptr) {
      delete unknown28[i];
      unknown28[i] = nullptr;
    }
  }
  unknown28.destroy();
  m_cGLibVtlMemPool.release();
}

void DrGlobalIBLPack::release() {
  DrMan *man = DrMan::getIns();
  for (u32 i = 0; i < unknown28.size(); i++) {
    man->unknown588->m_drShdLgtMan->m_drShdLgtGlobalIBL->removeObj(unknown28[i], unknown18);
  }
}

void DrGlobalIBLPack::update() {
  DrMan *man = DrMan::getIns();
  if ((unknown50 ^ unknown54) & FLAG_UNKNOWN_0) {
    if (unknown50 & FLAG_UNKNOWN_0) {
      for (u32 i = 0; i < unknown28.size(); i++) {
        man->unknown588->m_drShdLgtMan->m_drShdLgtGlobalIBL->removeObj(unknown28[i], unknown18);
      }
    } else {
      for (u32 i = 0; i < unknown28.size(); i++) {
        man->unknown588->m_drShdLgtMan->m_drShdLgtGlobalIBL->addObj(unknown28[i], unknown18);
      }
    }
  }
  if (!(unknown50 & FLAG_UNKNOWN_0)) {
    for (u32 i = 0; i < unknown28.size(); i++) {
      unknown28[i]->update();
    }
  }
  unknown54 = unknown50;
}

} // namespace ml
