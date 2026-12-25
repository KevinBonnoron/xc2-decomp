#include "dr/dr_res_etc_uniform_obj.h"

#include "dr/dr_man.h"
#include "ml/align.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

DrResEtcUniformObj::DrResEtcUniformObj(DrMan *drMan, int max, int size, int bufferSize) : unknown04(max), unknown08(0), unknown0c(0), unknown10(bufferSize), unknown20(nullptr) {
  int allocSize = unknown04 * 8 + unknown10 * 0x40;
  void *buffer = mtl::MemManager::allocate(drMan->unknown14, allocSize, 0x10, false, "no name", 0);
  unknown18 = static_cast<u8 *>(buffer) + (unknown04 << 3);
  unknown20 = buffer;
  unknown28 = static_cast<unknown001 *>(buffer);
  unknown00 = size;
  m_cGLibDblUniformBlock.setup(size);
}

DrResEtcUniformObj::~DrResEtcUniformObj() {
  m_cGLibDblUniformBlock.release();
  if (unknown20 != nullptr) {
    mtl::MemManager::deallocate(unknown20, 0, false);
    unknown20 = nullptr;
  }
}

void DrResEtcUniformObj::begin() {
  unknown08 = 0;
  unknown0c = 0;
}

void DrResEtcUniformObj::end() {
  if (unknown0c != 0) {
    m_cGLibDblUniformBlock.updateData(0, unknown0c);
  }
}

void DrResEtcUniformObj::setUniformBlock(s16 index, u32 binding) { m_cGLibDblUniformBlock.setUniformBlock(binding, unknown28[index].unknown00, unknown28[index].unknown04); }

void DrResEtcUniformObj::setStorageBuffer(s16 index, u32 binding, u32 offset) {
  m_cGLibDblUniformBlock.setStorageBuffer(binding, unknown28[index].unknown00 + offset, unknown28[index].unknown04 - offset);
}

void *DrResEtcUniformObj::createUniformBuff(int size) {
  int alignedSize = unknown990<256>(size);
  u8 *buffer = static_cast<u8 *>(m_cGLibDblUniformBlock.getBuff()) + unknown0c;
  unknown28[unknown08].unknown00 = unknown0c;
  unknown28[unknown08].unknown04 = size;
  unknown0c += alignedSize;
  unknown08++;
  return buffer;
}

} // namespace ml
