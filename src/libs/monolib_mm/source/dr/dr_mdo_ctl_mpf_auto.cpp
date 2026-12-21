#include "dr/dr_mdo_ctl_mpf_auto.h"

#include "dr/dr_mdo_mpf_man.h"
#include "dr/dr_mpf_work_auto_inf.h"
#include "mm_math/mm_vec3.h"

namespace ml {

namespace {

// Inferred helper: rounds a size up to a multiple of 16; original name unknown.
int unknown113(int size) { return size + (0x10 - size % 0x10) % 0x10; }

} // namespace

DrMdoCtlMpfAuto::DrMdoCtlMpfAuto() : unknown68(0), unknown6c(0), unknown70(0), unknown80(0), unknown84(0) {
  unknownd0.unknown08 = 0.0f;
  unknownd0.unknown00 = 0.0f;
  unknownd0.unknown04 = 0.0f;
  unknown00 = nullptr;
  m_mdsMpfAutoHlvPoliTree = nullptr;
}

DrMdoCtlMpfAuto::~DrMdoCtlMpfAuto() { autoMpfRelease(); }

void DrMdoCtlMpfAuto::autoMpfRelease() {
  if (unknown00 != nullptr) {
    int count = unknown00->unknown00;
    for (int i = 0; i < count; i++) {
      _MPFWorkAutoInf *work = unknown158[i];
      while (work != nullptr) {
        _MPFWorkAutoInf *next = work->unknown28;
        m_drMdoMpfMan->freeMemWork(work);
        work = next;
      }
      unknown158[i] = nullptr;
      unknown160[i] = nullptr;
    }
    unknown00 = nullptr;
    unknown68 = 0;
  }
}

void DrMdoCtlMpfAuto::resetPrePos() {
  for (int i = 0; i < unknown00->unknown00; i++) {
    mm::Vec3 &position = unknownc0[i];
    position.x = -100000.0f;
    position.z = -100000.0f;
    position.y = -100000.0f;
  }
}

void DrMdoCtlMpfAuto::setBuffTbl(_wkMpfAutoBuff **table, int count) {
  unknown60 = table;
  unknown68 = count;
}

void DrMdoCtlMpfAuto::SeqListCount() {
  unknown80++;
  if (unknown00->unknown00 <= unknown80) {
    unknown80 = 0;
  }
}

void DrMdoCtlMpfAuto::memChgMinWork(_MPFWorkAutoInf *&work) {
  _MPFWorkAutoInf *minWork = m_drMdoMpfMan->unknownf0;
  if (minWork != nullptr) {
    minWork->unknown00 = 0;
    minWork->unknown1a = 0;
    minWork->unknown18 = work->unknown18;
    minWork->unknown14 = work->unknown14;
    minWork->unknown16 = work->unknown16;
    minWork->unknown04 = work->unknown04;
    minWork->unknown08 = work->unknown08;
    minWork->unknown0c = work->unknown0c;
    minWork->unknown10 = work->unknown10;
    work = minWork;
  }
}

void DrMdoCtlMpfAuto::DebugUpdateMem(_MPFWorkAutoInf *work, int index) {
  for (_MPFWorkAutoInf *current = *unknown158; current != nullptr && current != work; current = current->unknown28) {
  }
  for (_MPFWorkAutoInf *current = *unknown160; current != nullptr && current != work; current = current->unknown30) {
  }
}

void DrMdoCtlMpfAuto::gridColiCalc() {
  unknownf8 = 0;
  for (int i = 0; i < unknown68; i++) {
    unknown58 = unknown60[i];
    if (unknown58->unknown08 > unknownd0.unknown00 || unknown58->unknown00 < unknownd0.unknown00 || unknown58->unknown0c > unknownd0.unknown08 || unknown58->unknown04 < unknownd0.unknown08) {
      continue;
    }
    gridTreeColiCalc(unknown58->m_mdsMpfAutoTree);
  }
  StockPoint();
}

void DrMdoCtlMpfAuto::gridInstColiCalc() {
  unknownf8 = 0;
  for (int i = 0; i < unknown68; i++) {
    unknown58 = unknown60[i];
    if (unknown58->unknown08 > unknownd0.unknown00 || unknown58->unknown00 < unknownd0.unknown00 || unknown58->unknown0c > unknownd0.unknown08 || unknown58->unknown04 < unknownd0.unknown08) {
      continue;
    }
    if (unknown58->m_mdsMpfAutoTree != nullptr) {
      gridTreeColiCalc(unknown58->m_mdsMpfAutoTree);
    }
    if (unknown58->m_mdsMpfAutoPosData != nullptr) {
      seachInstTree(unknown58->m_mdsMpfAutoPosTree);
    }
  }
  StockPoint();
}

// The game reads the float table pointer (ldr x10, [x20, #0x50] at 0x71007fd27c) and the two table indexes (ldrh at 0x71007fd274 and 0x71007fd280, zero-extended) before the first float load
// (ldr s1, [x19, #0x88] at 0x71007fd284) and keeps them for the four range products. Reading them once into locals, the indexes as 64 bit values, gives that order and the register
// assignment (w12 the origin index, w11 the scale index). Without the locals (`buff->unknown50[tree->unknown06]` in each product) the function has 132 instructions as well, but the scale
// index is loaded after the float loads and the two index registers are swapped (13 differing lines); two of the three locals, or 32 bit indexes, leave 9 to 31 differing lines.
bool DrMdoCtlMpfAuto::gridColiRangeChk(const MdsMpfAutoTree *tree) {
  u32 word = tree->unknown08;
  if ((word & unknown70 & 0xffff) == 0) {
    return false;
  }
  const _wkMpfAutoBuff *buff = unknown58;
  const unknown515 *table = buff->unknown50;
  u64 originIndex = tree->unknown06;
  u64 scaleIndex = tree->unknown04;
  s32 width = (word >> 16) & 0xff;
  s32 depth = word >> 24;
  f32 minX = (unknown88 - table[originIndex].unknown00) * table[scaleIndex].unknown00;
  s32 startX = static_cast<s32>(minX);
  startX -= (minX - startX <= 0.01f);
  if (startX >= width) {
    return false;
  }
  if (startX < 0) {
    startX = 0;
  }
  f32 minZ = (unknown8c - table[originIndex].unknown04) * table[scaleIndex].unknown04;
  s32 startZ = static_cast<s32>(minZ);
  startZ -= (minZ - startZ <= 0.01f);
  if (startZ >= depth) {
    return false;
  }
  if (startZ < 0) {
    startZ = 0;
  }
  f32 maxX = (unknown90 - table[originIndex].unknown00) * table[scaleIndex].unknown00;
  s32 endX = static_cast<s32>(maxX);
  endX += (0.99f <= maxX - endX);
  if (endX < 0) {
    return false;
  }
  f32 maxZ = (unknown94 - table[originIndex].unknown04) * table[scaleIndex].unknown04;
  if (endX >= width) {
    endX = width - 1;
  }
  s32 endZ = static_cast<s32>(maxZ);
  endZ += (0.99f <= maxZ - endZ);
  if (endZ < 0) {
    return false;
  }
  if (endZ >= depth) {
    endZ = depth - 1;
  }
  if (startX > endX || startZ > endZ) {
    return false;
  }
  for (s32 x = startX; x <= endX; x++) {
    for (s32 z = startZ; z <= endZ; z++) {
      u32 cell = buff->unknown48[tree->unknown00 + z + x * depth];
      if (cell != 0) {
        if (static_cast<s32>(cell) < 0 || gridColiRangeChk(&buff->m_mdsMpfAutoTree[cell])) {
          return true;
        }
      }
    }
  }
  return false;
}

// The tables are walked with `*indices++` next to the counter: a second induction variable keeps the 32 bit compare of the counter (cmp w24, w23 at 0x71007fd4f8, cmp w9, w8 at 0x71007fd580)
// on the 64 bit index of the loads; with `indices[i]` (or a u32 index accessor) indvars widens the compare (cmp x, x, 94 instructions as well).
bool DrMdoCtlMpfAuto::gridColiInstPosRangeChk(const MdsMpfAutoPosTree *tree) {
  if ((tree->unknown1c & unknown70) == 0 || tree->unknown00 < unknown88 || tree->unknown08 > unknown90 || tree->unknown04 < unknown8c || tree->unknown0c > unknown94) {
    return false;
  }
  int count = tree->unknown18;
  if (count != 0) {
    const u32 *indices = unknown58->unknown68 + tree->unknown10;
    for (int i = 0; i < count; i++) {
      if (gridColiInstPosRangeChk(&unknown58->m_mdsMpfAutoPosTree[*indices++])) {
        return true;
      }
    }
  }
  count = tree->unknown1a;
  if (count != 0) {
    const u32 *indices = unknown58->unknown68 + tree->unknown14;
    for (int i = 0; i < count; i++, indices++) {
      const MdsMpfAutoPosData *data = unknown58->m_mdsMpfAutoPosData + *indices;
      if ((data->unknownb4 & unknown70) == 0) {
        break;
      }
      if (data->unknowna0 < unknown88 || data->unknowna8 > unknown90 || data->unknowna4 < unknown8c || data->unknownac > unknown94) {
        continue;
      }
      return true;
    }
  }
  return false;
}

bool DrMdoCtlMpfAuto::gridChkColiRange(f32 maxX, f32 minX, f32 maxZ, f32 minZ) {
  int count = unknown68;
  unknown88 = minX;
  unknown8c = minZ;
  unknown90 = maxX;
  unknown94 = maxZ;
  _wkMpfAutoBuff **table = unknown60;
  for (int i = 0; i < count; i++) {
    _wkMpfAutoBuff *buff = table[i];
    unknown58 = buff;
    if (!(buff->unknown08 > maxX || minX > buff->unknown00 || buff->unknown0c > maxZ || minZ > buff->unknown04)) {
      if (buff->m_mdsMpfAutoTree != nullptr) {
        if (gridColiRangeChk(buff->m_mdsMpfAutoTree)) {
          return true;
        }
        if (buff->m_mdsMpfAutoPosData != nullptr) {
          if (gridColiInstPosRangeChk(buff->m_mdsMpfAutoPosTree)) {
            return true;
          }
        }
      } else if (gridColiInstPosRangeChk(buff->m_mdsMpfAutoPosTree)) {
        return true;
      }
    }
  }
  return false;
}

void DrMdoCtlMpfAuto::StockTempPoint() {
  if (unknownf8 > 9) {
    return;
  }
  for (int i = 0; i < unknownf8; i++) {
    f32 difference = unknownd0.unknown04 - unknownf0[i].unknown00;
    if (difference < 2.0f && difference > -2.0f) {
      if (difference > 0.0f) {
        unknownf0[i].unknown04 = unknownd0.unknown0c;
        unknownf0[i].unknown00 = unknownd0.unknown04;
      }
      return;
    }
  }
  unknownf0[unknownf8].unknown04 = unknownd0.unknown0c;
  unknownf0[unknownf8].unknown00 = unknownd0.unknown04;
  unknownf8++;
}

void DrMdoCtlMpfAuto::changeMemAutoMpf(const u8 *data, const u8 *autoData) {
  unknown00 = reinterpret_cast<const MdsMpfAutoHead *>(autoData);
  unknown08 = reinterpret_cast<const unknown510 *>(data + unknown00->unknown04);
  unknown58 = unknown50;
  if (unknown00->unknown5c == 0) {
    unknown50->unknown10 = data + unknown00->unknown08;
    unknown58->unknown18 = data + unknown00->unknown0c;
    unknown58->unknown20 = data + unknown00->unknown10;
    unknown58->unknown28 = data + unknown00->unknown14;
    unknown58->unknown30 = data + unknown00->unknown18;
    unknown38 = unknown58->unknown30;
    if (unknown00->unknown1c == 0) {
      unknown58->m_mdsMpfAutoTree = nullptr;
    } else {
      unknown58->m_mdsMpfAutoTree = reinterpret_cast<const MdsMpfAutoTree *>(data + unknown00->unknown1c);
    }
    unknown58->unknown40 = reinterpret_cast<const u32 *>(data + unknown00->unknown20);
    unknown58->unknown48 = reinterpret_cast<const u32 *>(data + unknown00->unknown24);
    unknown58->unknown50 = reinterpret_cast<const unknown515 *>(data + unknown00->unknown28);
    if (unknown00->unknown40 == 0 || unknown00->unknown3c != -0xd) {
      unknown58->m_mdsMpfAutoPosData = nullptr;
      return;
    }
    unknown58->m_mdsMpfAutoPosData = reinterpret_cast<const MdsMpfAutoPosData *>(data + unknown00->unknown40);
    unknown58->m_mdsMpfAutoPosTree = reinterpret_cast<const MdsMpfAutoPosTree *>(data + unknown00->unknown44);
    unknown58->unknown68 = reinterpret_cast<const u32 *>(data + unknown00->unknown48);
    unknown30 = unknown58->unknown68;
    unknown10 = data + unknown00->unknown50;
    unknown18 = data + unknown00->unknown54;
    unknown20 = data + unknown00->unknown58;
    m_mdsMpfAutoHlvPoliTree = reinterpret_cast<const MdsMpfAutoHlvPoliTree *>(data + unknown00->unknown4c);
  } else {
    if (unknown00->unknown4c == 0) {
      return;
    }
    if (unknown00->unknown3c != -0xd) {
      return;
    }
    unknown38 = data + unknown00->unknown18;
    unknown30 = reinterpret_cast<const u32 *>(data + unknown00->unknown48);
    unknown10 = data + unknown00->unknown50;
    unknown18 = data + unknown00->unknown54;
    unknown20 = data + unknown00->unknown58;
    m_mdsMpfAutoHlvPoliTree = reinterpret_cast<const MdsMpfAutoHlvPoliTree *>(data + unknown00->unknown4c);
  }
}

int DrMdoCtlMpfAuto::calcWorkSize(const u8 *autoData) {
  const MdsMpfAutoHead *header = reinterpret_cast<const MdsMpfAutoHead *>(autoData);
  int size = header->unknown5c == 0 ? 0x78 : 0;
  size += header->unknown00 * 0x10;
  size += 0x50;
  // The game rounds the size up to 16 bytes twice (0x71007f8bb8: two signed remainders by 16 each time), once after the fixed part and once after the
  // second per-object part. The helper is inlined and matches; the statement written out twice matches as well.
  size = unknown113(size);
  size += header->unknown00 * 0x10;
  return unknown113(size);
}

// Inferred role: takes a block out of its work list and returns the block that follows; original name unknown.
inline _MPFWorkAutoInf *DrMdoCtlMpfAuto::unknown1047(int index, _MPFWorkAutoInf *work) {
  if (work->unknown30 != nullptr) {
    if (work->unknown28 != nullptr) {
      work->unknown30->unknown28 = work->unknown28;
      work->unknown28->unknown30 = work->unknown30;
      return work->unknown28;
    }
    unknown160[index] = work->unknown30;
    unknown160[index]->unknown28 = nullptr;
    return nullptr;
  }
  if (work->unknown28 != nullptr) {
    unknown158[index] = work->unknown28;
    unknown158[index]->unknown30 = nullptr;
    return unknown158[index];
  }
  unknown158[index] = nullptr;
  unknown160[index] = nullptr;
  return nullptr;
}

// 0x71007faf44: frees the released and faded out work lists; stops after 30 calls in a row that found none, until flag 0x20 is set.
void DrMdoCtlMpfAuto::calcFreeMemWork(u32 mask) {
  if (unknown6c & 0x20) {
    unknown84 = 0;
  } else if (unknown84++ >= 29) {
    unknown84 = 30;
    return;
  }
  bool isFreed = false;
  int count = unknown00->unknown00;
  for (int i = 0; i < count; i++) {
    _MPFWorkAutoInf *next;
    for (_MPFWorkAutoInf *work = unknown158[i]; work != nullptr; work = next) {
      if (work->unknown02 & 0x100) {
        next = unknown1047(i, work);
        m_drMdoMpfMan->freeMemWork(work);
        continue;
      }
      if (!(work->unknown02 & 1)) {
        work->unknown02 = (work->unknown02 & ~0xd) | 1;
      } else if (!(work->unknown02 & 4)) {
        if (mask & (1 << i)) {
          work->unknown02 &= ~0xc;
        } else {
          work->unknown02 |= 4;
        }
      } else if ((work->unknown02 & 8) && unknown78 == 0) {
        work->unknown02 &= ~8;
      } else if (!(work->unknown20 <= 0.0f)) { // `> 0.0f` gives b.le, the game has b.ls
        work->unknown02 |= 0x80;
        isFreed = true;
      } else {
        next = unknown1047(i, work);
        m_drMdoMpfMan->freeMemWork(work);
        isFreed = true;
        continue;
      }
      next = work->unknown28;
    }
  }
  if (isFreed) {
    unknown84 = 0;
  }
}

// 1.0.0: 0x71007fb208 (109 instructions); DrMdoMpfMan::fixTempResMem is inlined (its body matched as the call: the old drafts that wrote the split out gave a different register for
// the first load of the block size).
void DrMdoCtlMpfAuto::getMemWork(_MPFWorkAutoInf *work) {
  m_drMdoMpfMan->fixTempResMem(work);
  if (unknown158[unknown7c] == nullptr) {
    unknown158[unknown7c] = work;
    work->unknown30 = nullptr;
  } else {
    unknown160[unknown7c]->unknown28 = work;
    work->unknown30 = unknown160[unknown7c];
  }
  unknown160[unknown7c] = work;
  work->unknown28 = nullptr;
  if ((unknown6c & 2) != 0) {
    work->unknown02 |= 0x200;
  } else if ((unknown6c & 4) != 0) {
    work->unknown02 |= 0x20;
  } else if ((unknown6c & 8) != 0) {
    work->unknown02 |= 0x40;
  }
  if ((unknown6c & 0x80) != 0) {
    work->unknown20 = 1.0f;
  } else {
    work->unknown02 |= 0x80;
  }
  if ((unknown6c & 0x400) != 0) {
    work->unknown02 |= 0x400;
  }
}

// Stocks the current point in the work list whose mean height is within the tolerance (0x71007fd6ac); a list that reaches its limit is moved to a free block by
// setHeMemWork. The limit test multiplies the count by sizeof(DrMdoCtlMpfAuto) (0x170, the distance between the auto and instance mpf objects in the work block of
// DrResMdoSeamWrkMpf::setupWork, 0x710088afc4 / 0x710088afcc) and compares it with the size of a calculation table (_MPFWorkAutoPos, 0x600; the tables at 0x108 are
// the ones DrMdoMpfMan::getTempCalcTbl hands out, 0x71007fd978). The game does it as a 64-bit unsigned value (ldrsw, mul x, cmp #1536).
bool DrMdoCtlMpfAuto::StockWorkPoint() {
  if (unknown100 == 0) {
    unknown130[0] = unknownd0.unknown04;
    *unknown108[0] = unknownd0;
    unknown144[0] = 1;
    unknown100++;
    return false;
  }
  unknown100++;
  for (int i = 0; i < unknown104; i++) {
    if (__builtin_fabsf(unknownd0.unknown04 - unknown130[i]) <= unknownfc) {
      f32 ratio = 1.0f / static_cast<f32>(unknown144[i] + 1);
      unknown130[i] = unknownd0.unknown04 * ratio + unknown130[i] * (1.0f - ratio);
      unknown108[i][unknown144[i]] = unknownd0;
      unknown144[i]++;
      if (unknown144[i] * sizeof(DrMdoCtlMpfAuto) >= sizeof(_MPFWorkAutoPos)) {
        return setHeMemWork(i);
      }
      return false;
    }
  }
  if (unknown104 > 4) {
    return false;
  }
  unknown130[unknown104] = unknownd0.unknown04;
  *unknown108[unknown104] = unknownd0;
  unknown144[unknown104] = 1;
  unknown104++;
  return false;
}

void DrMdoCtlMpfAuto::setupAutoMpf(const u8 *data, const u8 *autoData, u8 *work) {
  unknown00 = reinterpret_cast<const MdsMpfAutoHead *>(autoData);
  unknown08 = reinterpret_cast<const unknown510 *>(data + unknown00->unknown04);
  m_mdsMpfAutoHlvPoliTree = nullptr;
  unknown50 = reinterpret_cast<_wkMpfAutoBuff *>(work);
  unknown58 = reinterpret_cast<_wkMpfAutoBuff *>(work);
  size_t base;
  if (unknown00->unknown5c == 0) {
    unknown60 = reinterpret_cast<_wkMpfAutoBuff **>(work + 0x70);
    *unknown60 = reinterpret_cast<_wkMpfAutoBuff *>(work);
    unknown68 = 1;
    unknown58->unknown00 = unknown00->unknown2c;
    unknown58->unknown08 = unknown00->unknown34;
    unknown58->unknown04 = unknown00->unknown30;
    unknown58->unknown0c = unknown00->unknown38;
    unknown58->unknown10 = data + unknown00->unknown08;
    unknown58->unknown18 = data + unknown00->unknown0c;
    unknown58->unknown20 = data + unknown00->unknown10;
    unknown58->unknown28 = data + unknown00->unknown14;
    unknown58->unknown30 = data + unknown00->unknown18;
    unknown38 = unknown58->unknown30;
    if (unknown00->unknown1c != 0) {
      unknown58->m_mdsMpfAutoTree = reinterpret_cast<const MdsMpfAutoTree *>(data + unknown00->unknown1c);
    } else {
      unknown58->m_mdsMpfAutoTree = nullptr;
    }
    unknown58->unknown40 = reinterpret_cast<const u32 *>(data + unknown00->unknown20);
    unknown58->unknown48 = reinterpret_cast<const u32 *>(data + unknown00->unknown24);
    unknown58->unknown50 = reinterpret_cast<const unknown515 *>(data + unknown00->unknown28);
    if (unknown00->unknown40 != 0 && unknown00->unknown3c == -0xd) {
      unknown58->m_mdsMpfAutoPosData = reinterpret_cast<const MdsMpfAutoPosData *>(data + unknown00->unknown40);
      unknown58->m_mdsMpfAutoPosTree = reinterpret_cast<const MdsMpfAutoPosTree *>(data + unknown00->unknown44);
      unknown58->unknown68 = reinterpret_cast<const u32 *>(data + unknown00->unknown48);
      unknown30 = unknown58->unknown68;
      unknown10 = data + unknown00->unknown50;
      unknown18 = data + unknown00->unknown54;
      unknown20 = data + unknown00->unknown58;
      m_mdsMpfAutoHlvPoliTree = reinterpret_cast<const MdsMpfAutoHlvPoliTree *>(data + unknown00->unknown4c);
    } else {
      unknown58->m_mdsMpfAutoPosData = nullptr;
    }
    base = 0x78;
  } else {
    base = 0;
    if (unknown00->unknown4c != 0 && unknown00->unknown3c == -0xd) {
      unknown38 = data + unknown00->unknown18;
      unknown30 = reinterpret_cast<const u32 *>(data + unknown00->unknown48);
      unknown10 = data + unknown00->unknown50;
      unknown18 = data + unknown00->unknown54;
      unknown20 = data + unknown00->unknown58;
      m_mdsMpfAutoHlvPoliTree = reinterpret_cast<const MdsMpfAutoHlvPoliTree *>(data + unknown00->unknown4c);
    }
  }
  unknown74 = 0;
  unknown158 = reinterpret_cast<_MPFWorkAutoInf **>(work + base);
  int offset = base;
  offset += static_cast<u32>(unknown00->unknown00) * 8;
  unknown160 = reinterpret_cast<_MPFWorkAutoInf **>(work + offset);
  offset += static_cast<u32>(unknown00->unknown00) * 8;
  offset = unknown113(offset);
  unknownc0 = reinterpret_cast<mm::Vec3 *>(work + offset);
  offset += static_cast<u32>(unknown00->unknown00) * 0x10;
  offset = unknown113(offset);
  for (int i = 0; i < unknown00->unknown00; i++) {
    mm::Vec3 &position = unknownc0[i];
    position.x = -100000.0f;
    position.y = -100000.0f;
    position.z = -100000.0f;
    unknown158[i] = nullptr;
    unknown160[i] = nullptr;
  }
  unknownf0 = reinterpret_cast<unknown512 *>(work + offset);
}

void DrMdoCtlMpfAuto::seachInstTree(const MdsMpfAutoPosTree *tree) {
  if ((tree->unknown1c & unknown70) == 0 || tree->unknown00 < unknownd0.unknown00 || tree->unknown08 > unknownd0.unknown00 || tree->unknown04 < unknownd0.unknown08 ||
      tree->unknown0c > unknownd0.unknown08) {
    return;
  }
  int count = tree->unknown18;
  if (count != 0) {
    const u32 *indices = unknown58->unknown68 + tree->unknown10;
    for (int i = 0; i < count; i++) {
      seachInstTree(unknown58->m_mdsMpfAutoPosTree + *indices++);
    }
  }
  count = tree->unknown1a;
  if (count != 0) {
    const u32 *indices = unknown58->unknown68 + tree->unknown14;
    for (int i = 0; i < count; i++, indices++) {
      const MdsMpfAutoPosData *data = unknown58->m_mdsMpfAutoPosData + *indices;
      if ((data->unknownb4 & unknown70) == 0) {
        continue;
      }
      if (data->unknowna0 < unknownd0.unknown00 || data->unknowna8 > unknownd0.unknown00 || data->unknowna4 < unknownd0.unknown08 || data->unknownac > unknownd0.unknown08) {
        continue;
      }
      gridTreeInstColiCalc(m_mdsMpfAutoHlvPoliTree + data->unknownb8, data);
    }
  }
}

void DrMdoCtlMpfAuto::gridTreeInstColiCalc(const MdsMpfAutoHlvPoliTree *tree, const MdsMpfAutoPosData *data) {
  unknown40 = data;
  f32 x = unknownd0.unknown00;
  f32 y = data->unknown34;
  f32 z = unknownd0.unknown08;
  mm::Vec3 position = data->unknown40.unknown023(mm::Vec3(unknownd0.unknown00, data->unknown34, unknownd0.unknown08));
  unknownb0.z = position.z;
  unknownb0.x = position.x;
  unknownb0.y = position.y;
  unknownd0.unknown00 = position.x;
  unknownd0.unknown04 = position.y;
  unknownd0.unknown08 = position.z;
  caclTreePoliColi(tree);
  unknownd0.unknown00 = x;
  unknownd0.unknown04 = y;
  unknownd0.unknown08 = z;
}

} // namespace ml
