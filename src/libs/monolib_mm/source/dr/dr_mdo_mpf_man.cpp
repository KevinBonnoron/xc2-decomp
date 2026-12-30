#include "dr/dr_mdo_mpf_man.h"
#include "mtl/mem_release.h"

#include <string.h>

#include "dr/dr_light_man.h"
#include "dr/dr_man.h"
#include "dr/dr_mpf_work_auto_inf.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/shd_util.h"
#include "ml/align.h"
#include "ml/halton.h"
#include "mm_math/mm_col3.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

// The block is carved in this order (the unity unit inlines `halton`, 0x710082c8dc to 0x710082c9ac): bit table 0x2000, work blocks (the first one has the size
// 0x2c0000, unknown1c), temporary memory 0x20000, five calculation tables of 0x600, halton table of 0x384 points (0x1c20 bytes). The pointer stores are in the
// game's order (0x710082c868 to 0x710082c898; 120 orders measured, other orders give 2 rows).
DrMdoMpfMan::DrMdoMpfMan(DrMan *man)
    : m_drMan(man), unknown08(1), unknown0c(0.6f), unknown10(10.0f), unknownd0(0), unknown3d00(nullptr), unknown3d20(0), unknown3d24(1.0f), unknown3d28(nullptr), unknown3d30(0) {
  for (int i = 0; i < 0x40; i++) {
    m_drMdoCtlMpfWindCalc[i].init();
  }
  u8 *memory = static_cast<u8 *>(mtl::MemManager::allocate(m_drMan->unknown14, 0x2e5a20, 0x10, false, "no name", 0));
  unknowne8 = static_cast<_MPFWorkAutoInf *>(static_cast<void *>(memory + 0x2000));
  unknown3d28 = memory;
  unknown3d00 = static_cast<u32 *>(static_cast<void *>(memory));
  unknown3d10 = memory + 0x2c2000;
  m_mPFWorkAutoPos = static_cast<_MPFWorkAutoPos *>(static_cast<void *>(memory + 0x2e2000));
  unknown3d38 = static_cast<f32 *>(static_cast<void *>(memory + 0x2e3e00));
  unknown60.setup(0x10);
  m_cGLibTriUniformBlock.setup(0x1800);
  unknownd8 = unknowne8;
  unknowne0 = unknowne8;
  memset(unknowne8, 0, 0x58);
  unknownd8->unknown1c = 0x2c0000;
  halton(unknown3d38, 0x384);
}

DrMdoMpfMan::~DrMdoMpfMan() {
  m_cGLibTriUniformBlock.release();
  unknown60.release();
  unknown98.release();
  MTL_SAFE_FREE(unknown3d28);
}

void DrMdoMpfMan::begin() {
  unknown3d24 = 1.0f;
  unknown3d20 = 0;
  unknownd0 = 0;
}

void DrMdoMpfMan::beginBitTbl(int num) {
  int size = unknown990<32>(num);
  memset(unknown3d00, 0, size);
}

int DrMdoMpfMan::getMpfWindMax() { return 0x40; }

void DrMdoMpfMan::updateInstanceBuff(u32 offset, u32 size) { unknown98.updateData(offset, size); }

u32 DrMdoMpfMan::advanceInstanceBuffOsf(u32 size) {
  u32 offset = unknownd0 + size;
  if ((offset & 0x1f) != 0) {
    offset = unknown991<32>(offset);
  }
  unknownd0 = offset;
  return offset;
}

void DrMdoMpfMan::bindInstanceBuffAsVertex(u32 stream, u32 offset, u32 stride, u32 divisor) { grlib::CGLibCtlVertex::setUniformVertex(unknown98, stride, offset, stream, divisor); }

void DrMdoMpfMan::addMpfObj() { unknown08++; }

bool DrMdoMpfMan::delMpfObj() {
  int count = unknown08;
  unknown08 = count - 1;
  return count < 2;
}

void *DrMdoMpfMan::getTempMemTbl(int size) { return unknown001(size); }

void DrMdoMpfMan::releaseList(_MPFWorkAutoInf *work) {
  _MPFWorkAutoInf *first = work->unknown28;
  _MPFWorkAutoInf *second = work->unknown30;
  if (first == nullptr) {
    if (second != nullptr) {
      unknowne0 = second;
      second->unknown28 = nullptr;
      return;
    }
    unknownd8 = nullptr;
    unknowne0 = nullptr;
    return;
  }
  if (second != nullptr) {
    first->unknown30 = second;
    work->unknown30->unknown28 = work->unknown28;
    return;
  }
  unknownd8 = first;
  first->unknown30 = nullptr;
}

void DrMdoMpfMan::debugListCheck(_MPFWorkAutoInf *work, int type) {
  switch (type) {
  case 0:
    for (_MPFWorkAutoInf *current = unknownd8; current != nullptr && current != work; current = current->unknown28) {
    }
    for (_MPFWorkAutoInf *current = unknowne0; current != nullptr && current != work; current = current->unknown30) {
    }
    break;
  case 2:
    for (_MPFWorkAutoInf *current = unknowne8; current != nullptr; current = current->unknown38) {
      if (current == work) {
        break;
      }
      if (current->unknown38 == work) {
        break;
      }
    }
    break;
  case 3: {
    _MPFWorkAutoInf *current = unknowne8;
    if (current != nullptr) {
      while (current->unknown38 != nullptr) {
        current = current->unknown38;
      }
    }
    break;
  }
  }
}

_MPFWorkAutoInf *DrMdoMpfMan::getTempResMem(int count, int param18, int param14, int param16, f32 param04, f32 param0c) {
  unknownf0 = nullptr;
  u32 required = sizeof(unknown513) * count + 0x60;
  _MPFWorkAutoInf *current = unknownd8;
  while (current != nullptr) {
    if (static_cast<u32>(current->unknown1c) >= required) {
      current->unknown00 = 0;
      current->unknown18 = param18;
      current->unknown14 = param14;
      current->unknown16 = param16;
      current->unknown04 = param04;
      current->unknown0c = param0c;
      current->unknown08 = 100000.0f;
      current->unknown1a = count + (current->unknown1c - required) / sizeof(unknown513);
      current->unknown20 = 0.0f;
      return current;
    }
    // Combining these tests with || changes both inlined searches in ChagPoliCalcLayer (416 instead of 422 instructions).
    if (unknownf0 == nullptr) {
      unknownf0 = current;
    } else if (static_cast<u32>(unknownf0->unknown1c) > static_cast<u32>(current->unknown1c)) {
      unknownf0 = current;
    }
    current = current->unknown28;
  }
  return current;
}

void DrMdoMpfMan::freeMemWork(_MPFWorkAutoInf *work) {
  bool isTail = true;
  _MPFWorkAutoInf *preceding = work->unknown40;
  if (preceding != nullptr && (preceding->unknown02 & 2) == 0) {
    preceding->unknown1c += work->unknown1c;
    _MPFWorkAutoInf *next = work->unknown38;
    preceding->unknown38 = next;
    if (next != nullptr) {
      next->unknown40 = preceding;
    }
    memset(work, 0, 0x58);
    isTail = false;
    work = preceding;
  }
  _MPFWorkAutoInf *following = work->unknown38;
  if (following != nullptr && (following->unknown02 & 2) == 0) {
    work->unknown1c += following->unknown1c;
    _MPFWorkAutoInf *next = following->unknown38;
    work->unknown38 = next;
    if (next != nullptr) {
      next->unknown40 = work;
    }
    releaseList(following);
  }
  if (isTail) {
    work->unknown02 = 0;
    if (unknowne0 == nullptr) {
      unknownd8 = work;
      work->unknown30 = nullptr;
    } else {
      work->unknown30 = unknowne0;
      unknowne0->unknown28 = work;
    }
    work->unknown28 = nullptr;
    unknowne0 = work;
  }
}

void DrMdoMpfMan::fixTempResMem(_MPFWorkAutoInf *work) {
  // The game reads the point count (ldrh, 0x71007fb3d0) before the block size (ldr, 0x71007fb3d4): `static_cast<u32>(work->unknown1c) < work->unknown00 * 0x20 + 0x1c0`
  // loads the size first and gives w9/w10 swapped (3 differing lines), `expr > static_cast<u32>(work->unknown1c)` swaps the operands of the compare.
  u32 neededSize = work->unknown00 * 0x20 + 0x1c0;
  if (static_cast<u32>(work->unknown1c) < neededSize) {
    releaseList(work);
  } else {
    s64 size = work->unknown00 * 0x20 + 0x60;
    _MPFWorkAutoInf *rest = static_cast<_MPFWorkAutoInf *>(static_cast<void *>(static_cast<u8 *>(static_cast<void *>(work)) + size));
    memset(rest, 0, 0x58);
    _MPFWorkAutoInf *next = work->unknown38;
    rest->unknown38 = next;
    rest->unknown40 = work;
    if (next != nullptr) {
      next->unknown40 = rest;
    }
    work->unknown38 = rest;
    rest->unknown1c = work->unknown1c - static_cast<s32>(size);
    _MPFWorkAutoInf *second = work->unknown30;
    work->unknown1c = static_cast<s32>(size);
    if (second == nullptr) {
      unknownd8 = rest;
    } else {
      rest->unknown30 = second;
      second->unknown28 = rest;
    }
    _MPFWorkAutoInf *first = work->unknown28;
    if (first == nullptr) {
      unknowne0 = rest;
    } else {
      rest->unknown28 = first;
      first->unknown30 = rest;
    }
  }
  work->unknown02 = 2;
  work->unknown20 = 0;
}

void DrMdoMpfMan::getTempCalcTbl(_MPFWorkAutoPos **tables, int count) {
  for (int i = 0; i < count; i++) {
    tables[i] = &m_mPFWorkAutoPos[i];
  }
}

void DrMdoMpfMan::update() {
  u32 flags = unknown3d30;
  unknown3d30 = flags | 1;
  if ((flags & 2) == 0) {
    return;
  }
  unknown3d30 &= ~2;
  if (!m_drMan->unknown1d7c) {
    f32 speed = unknown3d24 * 0.4f * m_drMan->unknown1c8c;
    if (speed != 0.0f) {
      for (int i = 0; i < getMpfWindMax(); i++) {
        m_drMdoCtlMpfWindCalc[i].calcUpdate(1.0f, speed, 1.0f);
      }
    }
  }
  updateUniformWork();
}

void DrMdoMpfMan::updateUniformWork() {
  f32 *buffer = static_cast<f32 *>(m_cGLibTriUniformBlock.getBuff());
  for (int i = 0; i < getMpfWindMax(); i++) {
    grlib::ShdMat44TransposeMat34(buffer, m_drMdoCtlMpfWindCalc[i].unknown70);
    grlib::ShdMat44TransposeMat34(buffer + 0xc, m_drMdoCtlMpfWindCalc[i].unknownb0);
    buffer += 0x18;
  }
  m_cGLibTriUniformBlock.updateData();
  mm::Col3 color = m_drMan->unknown588->unknown12c;
  color.r *= 0.5f;
  color.g *= 0.5f;
  color.b *= 0.5f;
  f32 *ambient = static_cast<f32 *>(unknown60.getBuff());
  ambient[0] = color.r;
  ambient[1] = color.g;
  ambient[2] = color.b;
  ambient[3] = 0.0f;
  unknown60.updateData();
}

void DrMdoMpfMan::bindInstanceBuffAsSSBO(u32 index, u32 offset, u32 size) { unknown98.setStorageBuffer(index, offset, size); }

} // namespace ml
