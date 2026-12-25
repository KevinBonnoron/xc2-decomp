#include <new>

#include "idcoli/idcoli.h"
#include "idcoli/idcoli_util_coli.h"
#include "ml/align.h"
#include "mm_math/mm_vec3.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "types.h"

namespace idcoli {

IDColiObjGrdChar::IDColiObjGrdChar() {
  unknown88 = 0;
  m_iDColiObj = nullptr;
  unknown80 = nullptr;
  unknown70 = nullptr;
  unknown50 = mm::Vec3(1.0f, 1.0f, 1.0f);
  unknown60.x = -1.0f;
  unknown60.y = -1.0f;
  unknown60.z = -1.0f;
}

void IDColiObjGrdChar::update() {
  unknown50 = mm::Vec3(-1000000.0f, -1000000.0f, -1000000.0f);
  unknown60 = mm::Vec3(1000000.0f, 1000000.0f, 1000000.0f);
  for (int i = 0; i < unknown88; i++) {
    const IDCmfPosData &posData = unknown80[i].m_iDCmfPosData;
    if (unknown50.x < posData.unknown80.x) {
      unknown50.x = posData.unknown80.x;
    }
    if (unknown60.x > posData.unknown90.x) {
      unknown60.x = posData.unknown90.x;
    }
    if (unknown50.y < posData.unknown80.y) {
      unknown50.y = posData.unknown80.y;
    }
    if (unknown60.y > posData.unknown90.y) {
      unknown60.y = posData.unknown90.y;
    }
    if (unknown50.z < posData.unknown80.z) {
      unknown50.z = posData.unknown80.z;
    }
    if (unknown60.z > posData.unknown90.z) {
      unknown60.z = posData.unknown90.z;
    }
  }
}

IDColiObjGrdChar::~IDColiObjGrdChar() { workClear(); }

void IDColiObjGrdChar::workClear() {
  if (unknown88 != 0) {
    for (int i = 0; i < unknown88; i++) {
      unknown80[i].m_iDColiObjGrand->~IDColiObjGrand();
    }
    unknown88 = 0;
    unknown80 = nullptr;
    if (unknown70 != nullptr) {
      mtl::MemManager::deallocate(unknown70, 0, false);
      unknown70 = nullptr;
    }
  }
}

int IDColiObjGrdChar::getWorkSize(const u8 *binary) {
  const unknown022 *info = reinterpret_cast<const unknown022 *>(binary + reinterpret_cast<const unknown002 *>(binary)->unknown0c);
  int size = info->unknown34 * sizeof(unknown019);
  if (info->unknown34 > 0) {
    const unknown025 *record = reinterpret_cast<const unknown025 *>(binary + info->unknown30 + info->unknown34 * sizeof(unknown026));
    for (int i = 0; i < info->unknown34; i++, record++) {
      size = ml::unknown991<16>(size) + IDColiObjGrand::calcGrandBufferSize(binary + record->unknown04) + sizeof(IDColiObjGrand);
    }
  }
  return size;
}

void IDColiObjGrdChar::createWorkBuffer(const u8 *binary, IDColiObj *owner) {
  workClear();
  m_iDColiObj = owner;
  u32 size = getWorkSize(binary);
  void *buffer = mtl::MemManager::allocate(IDColiManager::get()->m_ALLOC_HANDLE, size, 0x10, false, "no name", 0);
  unknown70 = buffer;
  const unknown022 *info = reinterpret_cast<const unknown022 *>(binary + reinterpret_cast<const unknown002 *>(binary)->unknown0c);
  const CHCLBaseData *data = reinterpret_cast<const CHCLBaseData *>(binary + info->unknown00);
  const CHCLBaseInfo *primInfo = reinterpret_cast<const CHCLBaseInfo *>(data + info->unknown04);
  const unknown026 *moves = reinterpret_cast<const unknown026 *>(binary + info->unknown30);
  const unknown025 *records = reinterpret_cast<const unknown025 *>(moves + info->unknown34);
  unknown80 = static_cast<unknown019 *>(buffer);
  unknown88 = info->unknown34;
  u32 offset = info->unknown34 * sizeof(unknown019);
  int count = 0;
  for (int i = 0; i < info->unknown04; i++, primInfo++) {
    if (primInfo->unknown00 == 5) {
      IDColiObjGrand *object = new (static_cast<u8 *>(unknown70) + offset) IDColiObjGrand();
      offset = ml::unknown991<16>(offset);
      offset += sizeof(IDColiObjGrand);
      u32 index = primInfo->unknown0c;
      const u8 *grand = binary + records[index].unknown04;
      const unknown026 *move = &moves[index];
      object->createGrandAdder(static_cast<u8 *>(unknown70) + offset, grand);
      offset += IDColiObjGrand::calcGrandBufferSize(grand);
      unknown019 &work = unknown80[count++];
      work.m_iDColiObjGrand = object;
      work.unknownb8 = grand;
      work.unknownb0 = &records[index];
      work.unknowna8 = move;
    }
  }
  unknown50 = mm::Vec3(1.0f, 1.0f, 1.0f);
  unknown60.x = -1.0f;
  unknown60.y = -1.0f;
  unknown60.z = -1.0f;
}

bool IDColiObjGrdChar::testLine(IDColiResult &result, const IDColiInput &input) {
  if (!unknown171(result, input)) {
    return false;
  }
  bool isHit = false;
  for (int i = 0; i < unknown88; i++) {
    const unknown019 &work = unknown80[i];
    IDColiObjGrand *grand = work.m_iDColiObjGrand;
    int mode = result.unknown00;
    bool hit = grand->unknown051(result, input, &work.m_iDCmfPosData);
    if (mode == 0) {
      if (hit) {
        return true;
      }
    } else {
      isHit |= hit;
    }
  }
  return isHit;
}

bool IDColiObjGrdChar::testRay(IDColiResult &result, const IDColiInput &input) {
  if (!unknown171(result, input)) {
    return false;
  }
  bool isHit = false;
  for (int i = 0; i < unknown88; i++) {
    const unknown019 &work = unknown80[i];
    IDColiObjGrand *grand = work.m_iDColiObjGrand;
    int mode = result.unknown00;
    bool hit = grand->unknown052(result, input, &work.m_iDCmfPosData);
    if (mode == 0) {
      if (hit) {
        return true;
      }
    } else {
      isHit |= hit;
    }
  }
  return isHit;
}

bool IDColiObjGrdChar::testSphere(IDColiResult &result, const IDColiInput &input) {
  if (!unknown171(result, input)) {
    return false;
  }
  bool isHit = false;
  for (int i = 0; i < unknown88; i++) {
    const unknown019 &work = unknown80[i];
    IDColiObjGrand *grand = work.m_iDColiObjGrand;
    int mode = result.unknown00;
    bool hit = grand->unknown053(result, input, false, &work.m_iDCmfPosData);
    if (mode == 0) {
      if (hit) {
        return true;
      }
    } else {
      isHit |= hit;
    }
  }
  return isHit;
}

bool IDColiObjGrdChar::testCapsule(IDColiResult &result, const IDColiInput &input) {
  if (!unknown171(result, input)) {
    return false;
  }
  bool isHit = false;
  for (int i = 0; i < unknown88; i++) {
    const unknown019 &work = unknown80[i];
    IDColiObjGrand *grand = work.m_iDColiObjGrand;
    int mode = result.unknown00;
    bool hit = grand->unknown054(result, input, false, &work.m_iDCmfPosData);
    if (mode == 0) {
      if (hit) {
        return true;
      }
    } else {
      isHit |= hit;
    }
  }
  return isHit;
}

bool IDColiObjGrdChar::testWallSphere(IDColiResult &result, const IDColiInput &input) {
  if (!unknown171(result, input)) {
    return false;
  }
  bool isHit = false;
  for (int i = 0; i < unknown88; i++) {
    const unknown019 &work = unknown80[i];
    IDColiObjGrand *grand = work.m_iDColiObjGrand;
    int mode = result.unknown00;
    bool hit = grand->unknown053(result, input, true, &work.m_iDCmfPosData);
    if (mode == 0) {
      if (hit) {
        return true;
      }
    } else {
      isHit |= hit;
    }
  }
  return isHit;
}

bool IDColiObjGrdChar::testWallCapsule(IDColiResult &result, const IDColiInput &input) {
  if (!unknown171(result, input)) {
    return false;
  }
  bool isHit = false;
  for (int i = 0; i < unknown88; i++) {
    const unknown019 &work = unknown80[i];
    IDColiObjGrand *grand = work.m_iDColiObjGrand;
    int mode = result.unknown00;
    bool hit = grand->unknown054(result, input, true, &work.m_iDCmfPosData);
    if (mode == 0) {
      if (hit) {
        return true;
      }
    } else {
      isHit |= hit;
    }
  }
  return isHit;
}

} // namespace idcoli
