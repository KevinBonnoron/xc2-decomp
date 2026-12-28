#include <string.h>

#include "ml/dev_file_th.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "navi/nvmsh_ac_obj_base.h"
#include "navi/nvmsh_res_man.h"
#include "navi/nvmsh_res_mem_man.h"
#include "navi/nvmsh_res_obj.h"
#include "types.h"

namespace navi {
struct unknown035;

NvmshResMan::NvmshResMan(mtl::ALLOC_HANDLE handle, int size1, int size2)
    : unknown48(nullptr), unknown50(nullptr), unknown58(nullptr), unknown60(nullptr), unknown16a4(0), unknown16d0(nullptr), unknown16e8(0), unknown16ea(0), unknown16ec(1) {
  for (s32 i = 0; i < 4; ++i) {
    m_fileHandleTh[i] = nullptr;
    unknown28[i] = nullptr;
  }
  unknown16b0 = size1;
  unknown16a8 = static_cast<u8 *>(mtl::MemManager::allocate(handle, unknown16b0 + size2 + 0x460, 0x40, false, "no name", 0));
  unknown48 = new (handle) NvmshResMemMan(unknown16a8, unknown16b0, handle);
  unknown16d0 = unknown16a8 + unknown16b0;
  u8 *work = unknown16a8 + (unknown16b0 + size2);
  m_naviCalcResTbl = reinterpret_cast<_NaviCalcResTbl *>(work);
  m_naviCalcResInfo = reinterpret_cast<_NaviCalcResInfo *>(work + 0x380);
  unknown16c8 = reinterpret_cast<unknown003 *>(work + 0x400);
  memset(unknown16c8, 0, sizeof(unknown003));
  unknown16c8->unknown10 = mm::Vec3(100000.0f, 100000.0f, 100000.0f);
  unknown16c8->unknown20 = mm::Vec3(-100000.0f, -100000.0f, -100000.0f);
  unknown16c8->unknown30 = mm::Vec3(100000.0f, 100000.0f, 100000.0f);
  unknown16c8->unknown40 = 1.0f;
  unknown16c8->unknown44 = 1.0f;
  for (s32 i = 0; i < 2; ++i) {
    m_naviCalcResTbl[i].unknown1b8 = unknown16c8;
  }
  int offset = 0;
  for (s32 i = 0; i < 2; ++i) {
    m_naviCalcResInfo[i].unknown18 = reinterpret_cast<u32 *>(unknown16d0 + offset);
    m_naviCalcResInfo[i].unknown08 = 0x3000;
    offset += 0x3000;
    m_naviCalcResInfo[i].unknown28 = reinterpret_cast<u32 *>(unknown16d0 + offset);
    m_naviCalcResInfo[i].unknown10 = 0x20;
    offset += 0x20;
    m_naviCalcResInfo[i].unknown20 = reinterpret_cast<u16 *>(unknown16d0 + offset);
    m_naviCalcResInfo[i].unknown0c = 0x30000;
    offset += 0x30000;
    m_naviCalcResInfo[i].unknown30 = reinterpret_cast<unknown035 *>(unknown16d0 + offset);
    offset += 0x6000;
    m_naviCalcResInfo[i].unknown38 = reinterpret_cast<unknown035 *>(unknown16d0 + offset);
    m_naviCalcResInfo[i].unknown14 = 0x6000;
    offset += 0x6000;
    m_naviCalcResInfo[i].unknown00 = this;
  }
  unknown16d8 = unknown16d0 + offset;
  unknown16e0 = size2 - offset;
  unknown16e4 = unknown16e0 / 0x101 / sizeof(u32);
}

NvmshResMan::~NvmshResMan() {
  for (s32 i = 0; i < 4; ++i) {
    if (m_fileHandleTh[i] != nullptr) {
      ml::DevFileTh::cancel(m_fileHandleTh[i], false);
    }

    m_fileHandleTh[i] = nullptr;
  }

  if (unknown48 != nullptr) {
    delete unknown48;
    unknown48 = nullptr;
  }

  if (unknown16a8 != nullptr) {
    mtl::MemManager::deallocate(unknown16a8, 0, false);
    unknown16a8 = nullptr;
  }
}

void NvmshResMan::setupResource(const u8 *data, const char *name) {
  if (reinterpret_cast<const unknown024 *>(data)->unknown04 != 0x1013) {
    return;
  }
  unknown68 = name;
  int dot = unknown68.unknown004('.');
  if (dot != -1) {
    unknown68.erase(dot, -1);
  }
  unknown68 += ".winvda";
  unknown16a4 = (unknown16a4 & 0xff00fff6) | 8;
  unknown58 = nullptr;
  unknown60 = nullptr;
  unknown50 = data;
  for (s32 i = 0; i < 26; ++i) {
    m_nvmshResData[i].unknown00 |= 4;
    m_nvmshResData[i].unknown04 = 0;
  }

  for (s32 i = 0; i < 4; ++i) {
    if (m_fileHandleTh[i] != nullptr) {
      ml::DevFileTh::cancel(m_fileHandleTh[i], false);
    }

    m_fileHandleTh[i] = nullptr;
    unknown28[i] = nullptr;
  }
}

// Cancels the four pending reads, releases the 26 resource data blocks and marks the resource as released.
void NvmshResMan::releaseResource() {
  // Clears bits 0, 1, 3 and 12 to 15, then sets bits 0 and 3.
  unknown16a4 = (unknown16a4 & 0xff00fff4) | 9;
  for (s32 i = 0; i < 26; ++i) {
    m_nvmshResData[i].unknown00 |= 4;
    m_nvmshResData[i].unknown04 = 0;
  }

  for (s32 i = 0; i < 4; ++i) {
    if (m_fileHandleTh[i] != nullptr) {
      ml::DevFileTh::cancel(m_fileHandleTh[i], false);
    }

    m_fileHandleTh[i] = nullptr;
    unknown28[i] = nullptr;
  }
}

// Clears bits 0 to 2 and 26; when bit 3 is set, sets bit 2 and clears bits 0 to 3.
void NvmshResMan::notResCall(int unknown) {
  unknown16a4 &= ~0x04000007;
  unknown50 = nullptr;
  unknown58 = nullptr;
  unknown60 = nullptr;
  if ((unknown16a4 & 8) != 0) {
    unknown16a4 = (unknown16a4 & ~0xf) | 4;
  }

  if (unknown16e8 != unknown) {
    unknown16e8 = unknown;
    unknown16a4 |= 4;
  }

  if ((unknown16a4 & 4) != 0) {
    for (s32 i = 0; i < 26; ++i) {
      m_nvmshResData[i].unknown00 |= 4;
      m_nvmshResData[i].unknown04 = 0;
    }
  }

  memset(m_naviCalcResTbl, 0, sizeof(_NaviCalcResTbl) * 2);
  for (s32 i = 0; i < 2; ++i) {
    m_naviCalcResTbl[i].unknown1b8 = unknown16c8;
  }
  unknown16a0 = 0;
  for (s32 i = 0; i < 26; ++i) {
    m_nvmshResData[i].update(unknown48);
  }
}

// The game inlines calcMemMove and notResCall here (same unit).
void NvmshResMan::updateMemMove(const mm::Vec3 &position, bool unknown, const mm::Vec3 &previous, int index) {
  if ((unknown16a4 & 0x10) != 0) {
    if ((unknown16a4 & 0xf0000) == 0) {
      unknown48->calcMemMove();
    }
    unknown16a4 = (unknown16a4 & ~0x30) | 0x20;
  }

  if (unknown50 != nullptr && (unknown16a4 & 1) == 0) {
    resInfoUpdate(position, unknown, previous, index);
    return;
  }
  notResCall(index);
}

void NvmshResMan::resInfoUpdate(const mm::Vec3 &position, bool unknown, const mm::Vec3 &previous, int index) {
  for (s32 i = 0; i < 4; ++i) {
    if ((unknown16a4 & (0x110000 << i)) == (0x100000 << i)) {
      if (unknown28[i] != nullptr) {
        unknown28[i]->createNavi();
        unknown28[i] = nullptr;
      }
      unknown16a4 &= ~(0x100000 << i);
    }
  }

  unknown16a4 &= ~4;
  unknown58 = nullptr;
  unknown60 = nullptr;
  if ((unknown16a4 & 8) != 0) {
    unknown16a4 = (unknown16a4 & ~0xc) | 4;
  }

  if (unknown16e8 != index) {
    unknown16e8 = index;
    unknown16a4 |= 4;
  }

  const unknown024 *head = reinterpret_cast<const unknown024 *>(unknown50);
  const _NvMhAllWorldHead *worlds = reinterpret_cast<const _NvMhAllWorldHead *>(unknown50 + head->unknown10);
  s32 found = -1;
  for (s32 i = 0; i < head->unknown14; ++i) {
    if (worlds[i].unknown2c == unknown16e8) {
      found = i;
      break;
    }
  }

  if ((unknown16a4 & 4) != 0) {
    for (s32 i = 0; i < 26; ++i) {
      m_nvmshResData[i].unknown00 |= 4;
      m_nvmshResData[i].unknown04 = 0;
    }
  }

  memset(m_naviCalcResTbl, 0, sizeof(_NaviCalcResTbl) * 2);
  for (s32 i = 0; i < 2; ++i) {
    m_naviCalcResTbl[i].unknown1b8 = unknown16c8;
  }
  if (found == -1) {
    unknown16a4 &= ~0x04000002;
    unknown16a0 = 0;
    for (s32 i = 0; i < 26; ++i) {
      m_nvmshResData[i].update(unknown48);
    }
    return;
  }

  unknown58 = &worlds[found];
  calcNaviInfoUpdate(position, unknown58, unknown, previous);
  if (head->unknown18 != 0) {
    unknown60 = reinterpret_cast<const _NvMhAllWrdConectHead *>(unknown50 + head->unknown18) + found;
    calcConectInfoUpdate(unknown58, unknown60);
  }
  unknown16c8->unknown00 = unknown58;
  calcNaviObjUpdate();
}

void NvmshResMan::calcNaviInfoUpdate(const mm::Vec3 &position, const _NvMhAllWorldHead *world, bool unknown, const mm::Vec3 &previous) {
  unknown16a4 |= 2;
  memset(unknown16c8, 0, sizeof(unknown003));
  f32 offsetX = position.x - world->unknown18;
  f32 offsetZ = position.z - world->unknown20;
  unknown16c8->unknown10 = position;
  unknown16c8->unknown30 = position;
  unknown16c8->unknown40 = world->unknown08;
  unknown16c8->unknown44 = 1.0f / unknown16c8->unknown40;
  unknown16c8->unknown48_s16.unknown00 = static_cast<s16>(static_cast<int>(offsetX * unknown16c8->unknown44)) - 2;
  unknown16c8->unknown48_s16.unknown02 = static_cast<s16>(static_cast<int>(offsetZ * unknown16c8->unknown44)) - 2;
  unknown16c8->unknown30.x = world->unknown08 * unknown16c8->unknown48_s16.unknown00 + world->unknown18;
  unknown16c8->unknown30.z = world->unknown08 * unknown16c8->unknown48_s16.unknown02 + world->unknown20;
  unknown16c8->unknown20 = unknown16c8->unknown30;
  unknown16c8->unknown20.x = world->unknown08 * 5.0f + unknown16c8->unknown20.x;
  unknown16c8->unknown20.z = world->unknown08 * 5.0f + unknown16c8->unknown20.z;
  unknown16c8->unknown54 = mm::max<int>(unknown16c8->unknown48_s16.unknown00, 0);
  unknown16c8->unknown56 = mm::max<int>(unknown16c8->unknown48_s16.unknown02, 0);
  unknown16c8->unknown50 = unknown16c8->unknown48_s16.unknown00 + 5;
  if (unknown16c8->unknown50 > world->unknown00) {
    unknown16c8->unknown50 = world->unknown00;
  }
  unknown16c8->unknown52 = unknown16c8->unknown48_s16.unknown02 + 5;
  if (unknown16c8->unknown52 > world->unknown04) {
    unknown16c8->unknown52 = world->unknown04;
  }
  unknown16a0 = 0;
  if (unknown) {
    f32 previousX = previous.x - world->unknown18;
    f32 previousZ = previous.z - world->unknown20;
    unknown16c8->unknown4c_s16.unknown00 = static_cast<s16>(static_cast<int>(previousX * unknown16c8->unknown44));
    unknown16c8->unknown4c_s16.unknown02 = static_cast<s16>(static_cast<int>(previousZ * unknown16c8->unknown44));
    if (unknown16c8->unknown4c_s16.unknown00 >= 0 && unknown16c8->unknown4c_s16.unknown02 >= 0 && unknown16c8->unknown4c_s16.unknown00 < world->unknown00 &&
        unknown16c8->unknown4c_s16.unknown02 < world->unknown04) {
      unknown16a4 |= 0x04000000;
    } else {
      unknown16a4 &= ~0x04000000;
    }
  } else {
    unknown16a4 &= ~0x04000000;
  }

  if (unknown58->unknown30 != 0) {
    const u8 *resource = unknown50 + unknown58->unknown30;
    const unknown025 *wayPoint = reinterpret_cast<const unknown025 *>(resource);
    unknown006 &first = m_naviCalcResTbl[0].unknown190;
    first.unknown00 = resource;
    first.unknown08 = reinterpret_cast<const unknown016 *>(resource + wayPoint->unknown04);
    first.unknown10 = reinterpret_cast<const unknown007 *>(resource + wayPoint->unknown1c);
    first.m_nvMhWayPointTree = reinterpret_cast<const _NvMhWayPointTree *>(resource + wayPoint->unknown08);
    first.unknown20 = reinterpret_cast<const u16 *>(resource + wayPoint->unknown10);
    unknown006 &second = m_naviCalcResTbl[1].unknown190;
    second.unknown00 = resource;
    second.unknown08 = reinterpret_cast<const unknown016 *>(resource + wayPoint->unknown04);
    second.unknown10 = reinterpret_cast<const unknown007 *>(resource + wayPoint->unknown20);
    second.m_nvMhWayPointTree = reinterpret_cast<const _NvMhWayPointTree *>(resource + wayPoint->unknown08);
    second.unknown20 = reinterpret_cast<const u16 *>(resource + wayPoint->unknown10);
  }
}

// Inferred helper: picks the free read slot of the cell, -1 when every slot is taken or a slot already reads it;
// original name unknown. Used twice by resourceNaviUpdate.
static inline s32 unknown026(NvmshResMan *resMan, s32 cell) {
  s32 slot = -1;
  for (s32 i = 0; i < 4; ++i) {
    if (resMan->unknown28[i] == nullptr) {
      if (slot == -1 && (resMan->unknown16a4 & (0x100000 << i)) == 0) {
        slot = i;
      }
    } else if (cell == resMan->unknown28[i]->unknownc0) {
      return -1;
    }
  }
  return slot;
}

void NvmshResMan::calcNaviObjUpdate() {
  for (s32 i = 0; i < 26; ++i) {
    NvmshResData &data = m_nvmshResData[i];
    data.update(unknown48);
    if ((data.unknown00 & 1) == 0) {
      if ((data.unknown00 & 2) == 0) {
        unknown15d0[unknown16a0] = &data;
        unknown16a0++;
      }
    } else if ((data.unknown00 & 6) == 0 && data.isCreated()) {
      const unknown001 *header = data.getHeader();
      bool isUse = false;
      int x = header->unknown08.unknown00 - static_cast<s16>(unknown16c8->unknown48);
      int y = header->unknown08.unknown02 - (unknown16c8->unknown48 >> 16);
      if (y <= 4 && x <= 4 && (y | x) >= 0) {
        int index = y * 5 + x;
        u32 bit = 1 << index;
        const NvmshResObj *first = &data.unknown10[0];
        m_naviCalcResTbl[0].unknown00 |= bit;
        m_naviCalcResTbl[0].unknown08[index] = first;
        m_naviCalcResTbl[0].unknownd0[index] = m_naviCalcResTbl[0].unknown134;
        m_naviCalcResTbl[0].unknown134 += header->unknown2c;
        m_naviCalcResTbl[1].unknown00 |= bit;
        m_naviCalcResTbl[1].unknown08[index] = &data.unknown10[1];
        m_naviCalcResTbl[1].unknownd0[index] = m_naviCalcResTbl[1].unknown134;
        m_naviCalcResTbl[1].unknown134 += header->unknown2c;
        isUse = true;
      }

      if ((unknown16a4 & 0x04000000) != 0 && header->unknown08.unknown00 == unknown16c8->unknown4c_s16.unknown00 && header->unknown08.unknown02 == unknown16c8->unknown4c_s16.unknown02) {
        m_naviCalcResTbl[0].unknown140 = &data.unknown10[0];
        m_naviCalcResTbl[1].unknown140 = &data.unknown10[1];
        isUse = true;
      }

      if (isUse) {
        data.unknown00 |= 0x10;
      }
    }
  }

  m_naviCalcResTbl[0].unknown138 = m_naviCalcResTbl[0].unknown134;
  if ((m_naviCalcResTbl[0].unknown138 & 0x1f) != 0) {
    m_naviCalcResTbl[0].unknown138 += 0x20 - (m_naviCalcResTbl[0].unknown138 & 0x1f);
  }
  m_naviCalcResTbl[1].unknown138 = m_naviCalcResTbl[1].unknown134;
  if ((m_naviCalcResTbl[1].unknown138 & 0x1f) != 0) {
    m_naviCalcResTbl[1].unknown138 += 0x20 - (m_naviCalcResTbl[1].unknown138 & 0x1f);
  }
}

void NvmshResMan::resourceNaviUpdate() {
  const _NvMhAllWorldHead *world = unknown58;
  if (world == nullptr) {
    return;
  }

  s32 free = 0;
  for (s32 i = 0; i < 4; ++i) {
    if ((unknown16a4 & (0x100000 << i)) == 0) {
      ++free;
    }
  }
  if (free == 0) {
    return;
  }

  const u8 *resource = unknown50;
  const unknown024 *head = reinterpret_cast<const unknown024 *>(resource);
  const u16 *cells = reinterpret_cast<const u16 *>(resource + world->unknown24);
  for (s32 y = 0; y < 5; ++y) {
    for (s32 x = 0; x < 5; ++x) {
      if (m_naviCalcResTbl->unknown08[y * 5 + x] != nullptr) {
        continue;
      }

      s32 cellX = x + static_cast<s16>(unknown16c8->unknown48);
      if (cellX < 0 || cellX >= world->unknown00) {
        continue;
      }
      s32 cellY = y + (unknown16c8->unknown48 >> 16);
      if (cellY < 0 || cellY >= world->unknown04) {
        continue;
      }

      s32 cell = cellX + world->unknown00 * cellY;
      u32 readIndex = cells[cell];
      if (readIndex == 0) {
        continue;
      }

      s32 slot = unknown026(this, cell);
      if (slot != -1) {
        unknown28[slot] = createNaviDataRead(reinterpret_cast<const _NvMhAllReadObj *>(unknown50 + head->unknown08) + readIndex - 1, slot, cell);
        if (unknown28[slot] == nullptr) {
          return;
        }
        if (free-- < 2) {
          return;
        }
      }
    }
  }

  if ((unknown16a4 & 0x04000000) == 0 || m_naviCalcResTbl->unknown140 != nullptr) {
    return;
  }

  s32 cellX = unknown16c8->unknown4c_s16.unknown00;
  if (cellX < 0 || cellX >= world->unknown00) {
    return;
  }
  s32 cellY = unknown16c8->unknown4c_s16.unknown02;
  if (cellY < 0 || cellY >= world->unknown04) {
    return;
  }

  s32 cell = world->unknown00 * cellY + cellX;
  u32 readIndex = cells[cell];
  if (readIndex == 0) {
    return;
  }

  s32 slot = unknown026(this, cell);
  if (slot != -1) {
    unknown28[slot] = createNaviDataRead(reinterpret_cast<const _NvMhAllReadObj *>(unknown50 + head->unknown08) + readIndex - 1, slot, cell);
  }
}

NvmshResData *NvmshResMan::createNaviDataRead(const _NvMhAllReadObj *readObj, int slot, int cell) {
  if (unknown16a0 == 0) {
    return nullptr;
  }

  NvmshResMemObj *piece = unknown48->createFreeObj(readObj->unknown08);
  if (piece == nullptr) {
    return nullptr;
  }

  NvmshResData *data = unknown15d0[unknown16a0 - 1];
  data->unknownc8 = piece;
  ml::DevFileParamTh param;
  param.unknown40 = piece->unknown18;
  param.unknown48 = readObj->unknown08;
  param.unknown00 = unknown68.c_str();
  param.unknown4c = readObj->unknown04;
  param.unknown50 = readObj->unknown08;
  param.unknown60 = this;
  param.unknown68 = 1;
  m_fileHandleTh[slot] = ml::DevFileTh::readFile(param);
  data->unknown00 |= 2;
  data->setReadData(readObj, cell);
  unknown16a4 |= 0x10000 << slot;
  unknown16a4 |= 0x100000 << slot;
  unknown16a0--;
  return data;
}

// Inferred helper: fills the connect tables of one layer from its connect resource; original name unknown. The names
// unknown001 to unknown003 are taken in the unit (nvmsh_res_obj.cpp), so this one is the next free name.
static void unknown004(NvmshResMan *resMan, int layer, const u8 *resource) {
  const unknown015 *connect = reinterpret_cast<const unknown015 *>(resource);
  u32 size = (connect->unknown1c / 32) * 4 + 4;
  u32 padding = 0;
  if ((size & 0x1c) != 0) {
    padding = 0x20 - (size & 0x1c);
  }
  resMan->m_naviCalcResTbl[layer].unknown13c = padding + size;
  _NaviCalcResTbl *table = &resMan->m_naviCalcResTbl[layer];
  table->unknown148 = resource;
  table->unknown150 = reinterpret_cast<const u16 *>(resource + connect->unknown08);
  table->unknown158 = reinterpret_cast<const u16 *>(resource + connect->unknown10);
  table->unknown160 = reinterpret_cast<const unknown017 *>(resource + connect->unknown18);
  table->unknown168 = reinterpret_cast<const u32 *>(resource + connect->unknown20);
  table->unknown170 = reinterpret_cast<const unknown019 *>(resource + connect->unknown28);
  table->unknown178 = resource + connect->unknown48;
  if (connect->unknown34 != 0) {
    table->unknown180 = reinterpret_cast<const u16 *>(resource + connect->unknown30);
  }
  if (connect->unknown3c != 0) {
    table->unknown188 = reinterpret_cast<const u16 *>(resource + connect->unknown38);
  }
}

void NvmshResMan::calcConectInfoUpdate(const _NvMhAllWorldHead *world, const _NvMhAllWrdConectHead *conect) {
  if (conect->unknown00 != 0) {
    unknown004(this, 0, unknown50 + conect->unknown00);
  }
  if (conect->unknown04 != 0) {
    unknown004(this, 1, unknown50 + conect->unknown04);
  }
}

// Ruling 8: the game inlines calcPieceMem here because the two files share a unit (nvmsh_res_obj.cpp includes both), so
// this calls it instead of repeating the loop; the call form gives the game's 20 instructions.
void NvmshResMan::calcCheckPiece() {
  if ((unknown16a4 & 0xf0000) != 0) {
    return;
  }
  if (unknown48->calcPieceMem()) {
    unknown16a4 |= 0x10;
  }
}

void NvmshResMan::tail() {
  u16 value = unknown16ec == 0;
  u16 inverse = unknown16ec != 0;
  unknown16ec = value;
  unknown16ea = inverse;
}

void NvmshResMan::resourceUpdate() {
  if ((unknown16a4 & 0x20) != 0) {
    unknown16a4 &= ~0x20;
  } else if ((unknown16a4 & 0x12) == 2) {
    resourceNaviUpdate();
  }
}

void NvmshResMan::update() {
  resourceUpdate();
  calcCheckPiece();
}

bool NvmshResMan::OnFileEvent(ml::EventFileTh *event) {
  if (event->type == ml::EventFileTh::TYPE_UNKNOWN_2) {
    for (int i = 0; i < 4; ++i) {
      if (m_fileHandleTh[i] == event->unknown08) {
        m_fileHandleTh[i] = nullptr;
        unknown16a4 &= ~(0x10000u << i);
        break;
      }
    }
  }

  return true;
}

} // namespace navi
