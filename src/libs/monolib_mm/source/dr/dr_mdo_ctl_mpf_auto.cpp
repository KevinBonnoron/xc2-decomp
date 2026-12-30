#include "dr/dr_mdo_ctl_mpf_auto.h"

#include <math.h>
#include <string.h>

#include "dr/dr_calc_clip_work_view_plane.h"
#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdo_ctl_mpf_work.h"
#include "dr/dr_mdo_mpf_man.h"
#include "dr/dr_mpf_work_auto_inf.h"
#include "ml/align.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"

namespace ml {

namespace {

// Inferred helper: sets result to color scaled by weight; original name unknown. Written through the components: with Vec3's operator* the first term of
// the mixed color is stored through a temporary and the x sums come out with their terms exchanged.
inline void unknown523(mm::Vec3 &result, const mm::Vec3 &color, f32 weight) {
  result.x = color.x * weight;
  result.y = color.y * weight;
  result.z = color.z * weight;
}

// Inferred helper: reciprocal that is zero for a very small value; original name unknown.
inline f32 unknown520(f32 value) { return value >= 0.001f ? 1.0f / value : 0.0f; }

// Inferred helper: stores at num the point of an edge that crosses the line of constant x through the current point, for the hlv data; original name unknown.
inline void unknown525(mm::Vec3 *colors, f32 *alphas, f32 *positions, int &num, f32 xA, const f32 &zA, const mm::Vec3 &colorA, f32 alphaA, f32 xB, const f32 &zB, const mm::Vec3 &colorB, f32 alphaB) {
  f32 inverse = unknown520(fabsf(xA) + fabsf(xB));
  f32 rate = fabsf(xA) * inverse;
  f32 weightA = 1.0f - rate;
  f32 weightB = 1.0f - fabsf(xB) * inverse;
  alphas[num] = alphaA * weightA + alphaB * weightB;
  unknown523(colors[num], colorA, weightA);
  colors[num] += colorB * weightB;
  positions[num] = zA + rate * (zB - zA);
}

} // namespace

DrMdoCtlMpfAuto::DrMdoCtlMpfAuto() : unknown68(0), unknown6c(0), unknown70(0), unknown80(0), unknown84(0) {
  unknownd0.unknown00.z = 0.0f;
  unknownd0.unknown00.x = 0.0f;
  unknownd0.unknown00.y = 0.0f;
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
    if (unknown58->unknown08 > unknownd0.unknown00.x || unknown58->unknown00 < unknownd0.unknown00.x || unknown58->unknown0c > unknownd0.unknown00.z || unknown58->unknown04 < unknownd0.unknown00.z) {
      continue;
    }
    gridTreeColiCalc(unknown58->m_mdsMpfAutoTree);
  }
  StockPoint();
}

bool DrMdoCtlMpfAuto::gridInstColiCalc() {
  unknownf8 = 0;
  for (int i = 0; i < unknown68; i++) {
    unknown58 = unknown60[i];
    if (unknown58->unknown08 > unknownd0.unknown00.x || unknown58->unknown00 < unknownd0.unknown00.x || unknown58->unknown0c > unknownd0.unknown00.z || unknown58->unknown04 < unknownd0.unknown00.z) {
      continue;
    }
    if (unknown58->m_mdsMpfAutoTree != nullptr) {
      gridTreeColiCalc(unknown58->m_mdsMpfAutoTree);
    }
    if (unknown58->m_mdsMpfAutoPosData != nullptr) {
      seachInstTree(unknown58->m_mdsMpfAutoPosTree);
    }
  }
  return StockPoint();
}

// The table entries are read through a pointer to their x (the game keeps the address of each entry, add x13 at 0x71007fc668): with `const unknown515 &` and the two members the function is
// 122 instructions against 119.
void DrMdoCtlMpfAuto::gridTreeColiCalc(const MdsMpfAutoTree *tree) {
  f32 positionX = unknownd0.unknown00.x;
  f32 positionZ = unknownd0.unknown00.z;
  while ((tree->unknown08 & unknown70) != 0) {
    const unknown515 *table = unknown58->unknown50;
    const f32 *origin = &table[tree->unknown06].unknown00;
    const f32 *scale = &table[tree->unknown04].unknown00;
    s32 x = static_cast<s32>((positionX - origin[0]) * scale[0]);
    s32 width = tree->unknown0a;
    s32 depth = tree->unknown0b;
    if (x < 0) {
      return;
    }
    s32 z = static_cast<s32>((positionZ - origin[1]) * scale[1]);
    if (z < 0) {
      return;
    }
    if (x >= width || z >= depth) {
      return;
    }
    u32 cell = unknown58->unknown48[tree->unknown00 + depth * x + z];
    if (cell == 0) {
      return;
    }
    if (static_cast<s32>(cell) < 0) {
      const u32 *list = unknown58->unknown40 + (cell & 0x7fffffff);
      s32 count = *list;
      for (s32 i = 0; i < count; i++) {
        list++;
        if (calcColiChk(unknown58->unknown10 + *list)) {
          StockTempPoint();
        }
      }
      return;
    }
    tree = unknown58->m_mdsMpfAutoTree + cell;
  }
}

// The game reads the float table pointer (ldr x10, [x20, #0x50] at 0x71007fd27c) and the two table indexes (ldrh at 0x71007fd274 and 0x71007fd280, zero-extended) before the first float load
// (ldr s1, [x19, #0x88] at 0x71007fd284) and keeps them for the four range products. Reading them once into locals, the indexes as 64 bit values, gives that order and the register
// assignment (w12 the origin index, w11 the scale index). Without the locals (`buff->unknown50[tree->unknown06]` in each product) the function has 132 instructions as well, but the scale
// index is loaded after the float loads and the two index registers are swapped (13 differing lines); two of the three locals, or 32 bit indexes, leave 9 to 31 differing lines.
bool DrMdoCtlMpfAuto::gridColiRangeChk(const MdsMpfAutoTree *tree) {
  if ((tree->unknown08 & unknown70) == 0) {
    return false;
  }
  const _wkMpfAutoBuff *buff = unknown58;
  const unknown515 *table = buff->unknown50;
  u64 originIndex = tree->unknown06;
  u64 scaleIndex = tree->unknown04;
  s32 width = tree->unknown0a;
  s32 depth = tree->unknown0b;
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
    f32 difference = unknownd0.unknown00.y - unknownf0[i].unknown00;
    if (difference < 2.0f && difference > -2.0f) {
      if (difference > 0.0f) {
        unknownf0[i].unknown04 = unknownd0.unknown0c;
        unknownf0[i].unknown00 = unknownd0.unknown00.y;
      }
      return;
    }
  }
  unknownf0[unknownf8].unknown04 = unknownd0.unknown0c;
  unknownf0[unknownf8].unknown00 = unknownd0.unknown00.y;
  unknownf8++;
}

bool DrMdoCtlMpfAuto::StockPoint() {
  unknownd0.unknown0d.unknown03 = unknown78;
  bool result = false;
  for (int i = 0; i < unknownf8; i++) {
    u32 amount = unknown48->unknown02;
    if (amount != 0) {
      s32 range = amount * 2;
      s32 bias = amount * 4;
      s32 red = unknownf0[i].unknown05.unknown00 + mtRand() % range * 4 - bias;
      s32 green = unknownf0[i].unknown05.unknown01 + mtRand() % range * 4 - bias;
      s32 blue = unknownf0[i].unknown05.unknown02 + mtRand() % range * 4 - bias;
      // The channels are doubled: halve them, clamped to 0..255.
      u32 positiveRed = mm::max(red, 0);
      u32 positiveGreen = mm::max(green, 0);
      u32 positiveBlue = mm::max(blue, 0);
      unknownd0.unknown0d.unknown00 = red > 0x1ff ? 0xff : positiveRed >> 1;
      unknownd0.unknown0d.unknown01 = green > 0x1ff ? 0xff : positiveGreen >> 1;
      unknownd0.unknown0d.unknown02 = blue > 0x1ff ? 0xff : positiveBlue >> 1;
    } else {
      unknownd0.unknown0d.unknown00 = unknownf0[i].unknown05.unknown00 >> 1;
      unknownd0.unknown0d.unknown01 = unknownf0[i].unknown05.unknown01 >> 1;
      unknownd0.unknown0d.unknown02 = unknownf0[i].unknown05.unknown02 >> 1;
    }
    unknownd0.unknown00.y = unknownf0[i].unknown00;
    result |= StockWorkPoint();
  }
  return result;
}

void DrMdoCtlMpfAuto::changeMemAutoMpf(const u8 *data, const u8 *autoData) {
  unknown00 = reinterpret_cast<const MdsMpfAutoHead *>(autoData);
  unknown08 = reinterpret_cast<const unknown510 *>(data + unknown00->unknown04);
  unknown58 = unknown50;
  if (unknown00->unknown5c == 0) {
    unknown50->unknown10 = reinterpret_cast<const MdsMpfAutoPoli *>(data + unknown00->unknown08);
    unknown58->unknown18 = reinterpret_cast<const unknown515 *>(data + unknown00->unknown0c);
    unknown58->unknown20 = reinterpret_cast<const mm::Vec3NA *>(data + unknown00->unknown10);
    unknown58->unknown28 = reinterpret_cast<const mm::Vec3NA *>(data + unknown00->unknown14);
    unknown58->unknown30 = reinterpret_cast<const unknown516 *>(data + unknown00->unknown18);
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
    unknown10 = reinterpret_cast<const MdsMpfAutoHlvPoli *>(data + unknown00->unknown50);
    unknown18 = reinterpret_cast<const mm::Vec3 *>(data + unknown00->unknown54);
    unknown20 = reinterpret_cast<const mm::Vec3 *>(data + unknown00->unknown58);
    m_mdsMpfAutoHlvPoliTree = reinterpret_cast<const MdsMpfAutoHlvPoliTree *>(data + unknown00->unknown4c);
  } else {
    if (unknown00->unknown4c == 0) {
      return;
    }
    if (unknown00->unknown3c != -0xd) {
      return;
    }
    unknown38 = reinterpret_cast<const unknown516 *>(data + unknown00->unknown18);
    unknown30 = reinterpret_cast<const u32 *>(data + unknown00->unknown48);
    unknown10 = reinterpret_cast<const MdsMpfAutoHlvPoli *>(data + unknown00->unknown50);
    unknown18 = reinterpret_cast<const mm::Vec3 *>(data + unknown00->unknown54);
    unknown20 = reinterpret_cast<const mm::Vec3 *>(data + unknown00->unknown58);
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
  size = unknown990<16>(size);
  size += header->unknown00 * 0x10;
  return unknown990<16>(size);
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

bool DrMdoCtlMpfAuto::setHeMemWork(int index) {
  _MPFWorkAutoInf *work = m_drMdoMpfMan->getTempResMem(unknown144[index], unknowna8, unknown98, unknown9c, unknowna0, unknowna4);
  bool result = true;
  if (work != nullptr) {
    work->unknown10 = unknownac;
    work->unknown08 = unknown130[index];
    work->unknown00 = unknown144[index];
    int size = unknown144[index] << 5;
    memmove(work + 1, unknown108[index], size);
    getMemWork(work);
    result = false;
  }
  unknown144[index] = 0;
  return result;
}

// 1.0.0: 0x71007fa060 (205 instructions).
void DrMdoCtlMpfAuto::autoMpfCalc(bool isAll, bool isEnable, DrCalcViewWork *view, DrMdoCtlMpfWork *work, DrMdoMpfMan *man) {
  if (unknown00 == nullptr) {
    return;
  }
  m_drMdoMpfMan = man;
  int loopCount;
  if (isAll) {
    unknown78 = 0xf;
    loopCount = unknown00->unknown00;
    unknown6c = (unknown6c & ~0xa0) | 0x80;
  } else {
    unknown6c &= ~0xa0;
    unknown78 = 0;
    loopCount = 1;
  }
  int count = unknown00->unknown00;
  for (int n = 0; n < loopCount; n++) {
    unknown48 = unknown08;
    u32 mask = 0;
    for (int i = 0; i < count; i++, unknown48++) {
      if (!isAll && i != unknown80) {
        mask |= 1 << i;
      } else if (!isEnable) {
        mask |= 1 << i;
      } else {
        f32 range = unknown48->unknown08;
        int level = unknown48->unknown00 + DrMan::getIns()->unknown1df8;
        unknown7c = i;
        level = mm::clamp(level, 0, 60);
        unknown70 = 1 << unknown48->unknown04;
        if (unknown48->unknown01 == 3     ? ChagPoliCalcLayer(&unknownc0[i], i, level, range, view->unknown400, unknown48->unknown05)
            : range >= 40.0f && level > 5 ? ChagPoliCalcRange(&unknownc0[i], i, level - 2, range, view->unknown400)
                                          : ChagPoliCalc(&unknownc0[i], i, level, range, view->unknown400)) {
          mask |= 1 << i;
        }
      }
    }
    calcFreeMemWork(mask);
  }
  CreateDisplayList(view, work);
}

// 1.0.0: 0x71007ff4c0 (165 instructions).
void DrMdoCtlMpfAuto::CreateDisplayList(DrCalcViewWork *view, DrMdoCtlMpfWork *work) {
  f32 fadeInSpeed = DrMan::getIns()->unknown1c8c * (1.0f / 15.0f);
  f32 fadeOutSpeed = DrMan::getIns()->unknown1c8c * (1.0f / 15.0f);
  int count = unknown00->unknown00;
  for (int i = 0; i < count; i++) {
    _MPFWorkAutoInf *inf = unknown158[i];
    u8 index = unknown08[i].unknown04;
    for (; inf != nullptr; inf = inf->unknown28) {
      if (inf->unknown00 == 0 || (inf->unknown02 & 0x100)) {
        continue;
      }
      if (inf->unknown02 & 0x80) {
        if ((inf->unknown02 & 0xc) == 4) {
          if (view->unknown9aa) {
            inf->unknown20 = 0.0f;
          } else {
            inf->unknown20 -= fadeOutSpeed;
          }
          if (inf->unknown20 <= 0.0f) {
            inf->unknown20 = 0.0f;
          }
        } else {
          if (view->unknown9aa) {
            inf->unknown20 = 1.0f;
          } else {
            inf->unknown20 += fadeInSpeed;
          }
          if (inf->unknown20 >= 1.0f) {
            inf->unknown20 = 1.0f;
            inf->unknown02 &= ~0x80;
          }
        }
      }
      f32 radius = inf->unknown02 & 0x40 ? 56.568542f : inf->unknown02 & 0x20 ? 28.284271f : (inf->unknown02 & 0x200) == 0 ? 7.0710678f : 14.142136f;
      if (view->m_drCalcClipWorkViewPlane.clipTest(*reinterpret_cast<const mm::Vec3 *>(&inf->unknown04), radius)) {
        work->stockAlphaPos(index, inf);
      }
    }
  }
}

// Stocks the current point in the work list whose mean height is within the tolerance (0x71007fd6ac); a list that reaches its limit is moved to a free block by
// setHeMemWork. The limit test multiplies the count by sizeof(DrMdoCtlMpfAuto) (0x170, the distance between the auto and instance mpf objects in the work block of
// DrResMdoSeamWrkMpf::setupWork, 0x710088afc4 / 0x710088afcc) and compares it with the size of a calculation table (_MPFWorkAutoPos, 0x600; the tables at 0x108 are
// the ones DrMdoMpfMan::getTempCalcTbl hands out, 0x71007fd978). The game does it as a 64-bit unsigned value (ldrsw, mul x, cmp #1536).
bool DrMdoCtlMpfAuto::StockWorkPoint() {
  if (unknown100 == 0) {
    unknown130[0] = unknownd0.unknown00.y;
    memcpy(&unknown108[0]->unknown00[0], &unknownd0, sizeof(unknownd0));
    unknown144[0] = 1;
    unknown100++;
    return false;
  }
  unknown100++;
  for (int i = 0; i < unknown104; i++) {
    if (__builtin_fabsf(unknownd0.unknown00.y - unknown130[i]) <= unknownfc) {
      f32 ratio = 1.0f / static_cast<f32>(unknown144[i] + 1);
      unknown130[i] = unknownd0.unknown00.y * ratio + unknown130[i] * (1.0f - ratio);
      memcpy(&unknown108[i]->unknown00[unknown144[i]], &unknownd0, sizeof(unknownd0));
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
  unknown130[unknown104] = unknownd0.unknown00.y;
  memcpy(&unknown108[unknown104]->unknown00[0], &unknownd0, sizeof(unknownd0));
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
    unknown58->unknown10 = reinterpret_cast<const MdsMpfAutoPoli *>(data + unknown00->unknown08);
    unknown58->unknown18 = reinterpret_cast<const unknown515 *>(data + unknown00->unknown0c);
    unknown58->unknown20 = reinterpret_cast<const mm::Vec3NA *>(data + unknown00->unknown10);
    unknown58->unknown28 = reinterpret_cast<const mm::Vec3NA *>(data + unknown00->unknown14);
    unknown58->unknown30 = reinterpret_cast<const unknown516 *>(data + unknown00->unknown18);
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
      unknown10 = reinterpret_cast<const MdsMpfAutoHlvPoli *>(data + unknown00->unknown50);
      unknown18 = reinterpret_cast<const mm::Vec3 *>(data + unknown00->unknown54);
      unknown20 = reinterpret_cast<const mm::Vec3 *>(data + unknown00->unknown58);
      m_mdsMpfAutoHlvPoliTree = reinterpret_cast<const MdsMpfAutoHlvPoliTree *>(data + unknown00->unknown4c);
    } else {
      unknown58->m_mdsMpfAutoPosData = nullptr;
    }
    base = 0x78;
  } else {
    base = 0;
    if (unknown00->unknown4c != 0 && unknown00->unknown3c == -0xd) {
      unknown38 = reinterpret_cast<const unknown516 *>(data + unknown00->unknown18);
      unknown30 = reinterpret_cast<const u32 *>(data + unknown00->unknown48);
      unknown10 = reinterpret_cast<const MdsMpfAutoHlvPoli *>(data + unknown00->unknown50);
      unknown18 = reinterpret_cast<const mm::Vec3 *>(data + unknown00->unknown54);
      unknown20 = reinterpret_cast<const mm::Vec3 *>(data + unknown00->unknown58);
      m_mdsMpfAutoHlvPoliTree = reinterpret_cast<const MdsMpfAutoHlvPoliTree *>(data + unknown00->unknown4c);
    }
  }
  unknown74 = 0;
  unknown158 = reinterpret_cast<_MPFWorkAutoInf **>(work + base);
  int offset = base;
  offset += static_cast<u32>(unknown00->unknown00) * 8;
  unknown160 = reinterpret_cast<_MPFWorkAutoInf **>(work + offset);
  offset += static_cast<u32>(unknown00->unknown00) * 8;
  offset = unknown990<16>(offset);
  unknownc0 = reinterpret_cast<mm::Vec3 *>(work + offset);
  offset += static_cast<u32>(unknown00->unknown00) * 0x10;
  offset = unknown990<16>(offset);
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
  if ((tree->unknown1c & unknown70) == 0 || tree->unknown00 < unknownd0.unknown00.x || tree->unknown08 > unknownd0.unknown00.x || tree->unknown04 < unknownd0.unknown00.z ||
      tree->unknown0c > unknownd0.unknown00.z) {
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
      if (data->unknowna0 < unknownd0.unknown00.x || data->unknowna8 > unknownd0.unknown00.x || data->unknowna4 < unknownd0.unknown00.z || data->unknownac > unknownd0.unknown00.z) {
        continue;
      }
      gridTreeInstColiCalc(m_mdsMpfAutoHlvPoliTree + data->unknownb8, data);
    }
  }
}

void DrMdoCtlMpfAuto::caclTreePoliColi(const MdsMpfAutoHlvPoliTree *tree) {
  if ((tree->unknown20 & unknown70) == 0) {
    return;
  }
  f32 tMax = 1000000.0f;
  f32 tMin = -1000000.0f;
  for (int i = 0; i < 3; i++) {
    f32 inverse = unknown40->unknown80[i];
    if (inverse != 0.0f) {
      f32 first = inverse * (tree->unknown0c[i] - (&unknownb0.x)[i]);
      f32 second = inverse * (tree->unknown00[i] - (&unknownb0.x)[i]);
      if (first > second) {
        if (second > tMin) {
          tMin = second;
        }
        if (first < tMax) {
          tMax = first;
        }
      } else {
        if (first > tMin) {
          tMin = first;
        }
        if (second < tMax) {
          tMax = second;
        }
      }
      if (tMin > tMax) {
        return;
      }
    } else if ((&unknownb0.x)[i] < tree->unknown0c[i] || (&unknownb0.x)[i] > tree->unknown00[i]) {
      return;
    }
  }
  const u32 *indices = unknown30 + tree->unknown18;
  u32 count = tree->unknown1c;
  if (count != 0) {
    for (u32 i = 0; i < count; i++) {
      caclTreePoliColi(m_mdsMpfAutoHlvPoliTree + *indices++);
    }
    return;
  }
  count = tree->unknown1e;
  for (u32 i = 0; i < count; i++, indices++) {
    if (!calcHlvColiChk(unknown10 + *indices)) {
      continue;
    }
    const mm::Mat44 &matrix = unknown40->unknown00;
    matrix.unknown031(unknownd0.unknown00, unknownd0.unknown00);
    mm::Vec3 normal = mm::unknown019(matrix, mm::Vec3(-unknownd0.unknown10, unknownd0.unknown14, -unknownd0.unknown18));
    normal.unknown001();
    unknownd0.unknown10 = normal.x;
    unknownd0.unknown14 = normal.y;
    unknownd0.unknown18 = normal.z;
    StockTempPoint();
    unknownd0.unknown00 = unknownb0;
  }
}

void DrMdoCtlMpfAuto::gridTreeInstColiCalc(const MdsMpfAutoHlvPoliTree *tree, const MdsMpfAutoPosData *data) {
  unknown40 = data;
  f32 x = unknownd0.unknown00.x;
  f32 y = data->unknown00.rows[3][1];
  f32 z = unknownd0.unknown00.z;
  mm::Vec3 position = data->unknown40.unknown023(mm::Vec3(unknownd0.unknown00.x, data->unknown00.rows[3][1], unknownd0.unknown00.z));
  unknownb0.z = position.z;
  unknownb0.x = position.x;
  unknownb0.y = position.y;
  unknownd0.unknown00.x = position.x;
  unknownd0.unknown00.y = position.y;
  unknownd0.unknown00.z = position.z;
  caclTreePoliColi(tree);
  unknownd0.unknown00.x = x;
  unknownd0.unknown00.y = y;
  unknownd0.unknown00.z = z;
}

inline bool DrMdoCtlMpfAuto::unknown518(const unknown516 &color) {
  s32 alpha = color.unknown03;
  if (alpha < 250 && alpha < mtRand(250)) {
    return false;
  }
  unknownd0.unknown0d.unknown00 = color.unknown00;
  unknownd0.unknown0d.unknown01 = color.unknown01;
  unknownd0.unknown0d.unknown02 = color.unknown02;
  return true;
}

inline bool DrMdoCtlMpfAuto::unknown519(const mm::Vec3 &colorA, f32 alphaA, f32 weightA, const mm::Vec3 &colorB, f32 alphaB, f32 weightB) {
  s32 alpha = static_cast<s32>(alphaA * weightA + alphaB * weightB);
  if (alpha < 250 && alpha < mtRand(250)) {
    return false;
  }
  mm::Vec3 color = colorA * weightA + colorB * weightB;
  unknownd0.unknown0d.unknown00 = static_cast<u8>(color.x);
  unknownd0.unknown0d.unknown01 = static_cast<u8>(color.y);
  unknownd0.unknown0d.unknown02 = static_cast<u8>(color.z);
  return true;
}

// Inferred helper: color of an edge that lies on the line, mixed by the distances of its ends from the current point; original name unknown.
inline bool DrMdoCtlMpfAuto::unknown521(const unknown516 &color, const mm::Vec3 &colorA, f32 alphaA, f32 distanceA, const mm::Vec3 &colorB, f32 alphaB, f32 distanceB) {
  f32 sum = fabsf(distanceA) + fabsf(distanceB);
  if (sum != 0.0f) {
    f32 inverse = 1.0f / sum;
    f32 weightA = 1.0f - fabsf(distanceA) * inverse;
    f32 weightB = 1.0f - fabsf(distanceB) * inverse;
    return unknown519(colorA, alphaA, weightA, colorB, alphaB, weightB);
  }
  return unknown518(color);
}

// 0x71007fb64c: height, normal and color of the polygon under the current point, seen from above. The color is mixed between the two points where
// the line of constant x through the current point crosses the edges.
bool DrMdoCtlMpfAuto::calcColiChk(const MdsMpfAutoPoli *poli) {
  if ((poli->unknown20 & unknown70) != 0) {
    const _wkMpfAutoBuff *buff = unknown58;
    const unknown515 *vertex0 = &buff->unknown18[poli->unknown00];
    const unknown515 *vertex1 = &buff->unknown18[poli->unknown04];
    const unknown515 *vertex2 = &buff->unknown18[poli->unknown08];
    f32 x0 = vertex0->unknown00 - unknownd0.unknown00.x;
    f32 z0 = vertex0->unknown04 - unknownd0.unknown00.z;
    f32 x1 = vertex1->unknown00 - unknownd0.unknown00.x;
    f32 z1 = vertex1->unknown04 - unknownd0.unknown00.z;
    f32 x2 = vertex2->unknown00 - unknownd0.unknown00.x;
    f32 z2 = vertex2->unknown04 - unknownd0.unknown00.z;
    f32 cross0 = z1 * x2 - x1 * z2;
    f32 cross1 = x0 * z2 - z0 * x2;
    f32 cross2 = z0 * x1 - x0 * z1;
    if (cross2 * cross0 >= 0.0f && cross2 * cross1 >= 0.0f && cross1 * cross0 >= 0.0f) {
      const mm::Vec3NA &plane = *(buff->unknown20 + poli->unknown18);
      const mm::Vec3NA &normal = *(buff->unknown28 + poli->unknown1c);
      unknownd0.unknown00.y = x0 * plane.x + plane.z + z0 * plane.y;
      unknownd0.unknown10 = -normal.x;
      unknownd0.unknown14 = normal.y;
      unknownd0.unknown18 = -normal.z;
      const unknown516 &color0 = buff->unknown30[poli->unknown0c];
      const unknown516 &color1 = buff->unknown30[poli->unknown10];
      const unknown516 &color2 = buff->unknown30[poli->unknown14];
      mm::Vec3 rgb0(color0.unknown00, color0.unknown01, color0.unknown02);
      mm::Vec3 rgb1(color1.unknown00, color1.unknown01, color1.unknown02);
      mm::Vec3 rgb2(color2.unknown00, color2.unknown01, color2.unknown02);
      f32 alpha0 = color0.unknown03;
      f32 alpha1 = color1.unknown03;
      f32 alpha2 = color2.unknown03;
      f32 alphas[2];
      mm::Vec3 colors[2];
      f32 positions[2];
      int num = 0;
      f32 side = x0 * x1;
      if (side <= 0.0f) {
        if (side >= -0.001f) {
          return unknown521(color0, rgb0, alpha0, z0, rgb1, alpha1, z1);
        } else {
          f32 inverse = 1.0f / (fabsf(x0) + fabsf(x1));
          f32 rate = fabsf(x0) * inverse;
          f32 weight0 = 1.0f - rate;
          f32 weight1 = 1.0f - fabsf(x1) * inverse;
          alphas[num] = alpha0 * weight0 + alpha1 * weight1;
          unknown523(colors[num], rgb0, weight0);
          colors[num] += rgb1 * weight1;
          positions[num] = vertex0->unknown04 + rate * (vertex1->unknown04 - vertex0->unknown04);
          num++;
        }
      }
      side = x1 * x2;
      if (side < 0.0f) {
        if (side >= -0.001f) {
          return unknown521(color1, rgb1, alpha1, z1, rgb2, alpha2, z2);
        } else {
          f32 inverse = 1.0f / (fabsf(x1) + fabsf(x2));
          f32 rate = fabsf(x1) * inverse;
          f32 weight1 = 1.0f - rate;
          f32 weight2 = 1.0f - fabsf(x2) * inverse;
          alphas[num] = alpha1 * weight1 + alpha2 * weight2;
          unknown523(colors[num], rgb1, weight1);
          colors[num] += rgb2 * weight2;
          positions[num] = vertex1->unknown04 + rate * (vertex2->unknown04 - vertex1->unknown04);
          num++;
        }
      }
      if (num <= 1) {
        // The game tests the product of the second edge here.
        if (side <= 0.001f && side >= -0.001f) {
          return unknown521(color2, rgb2, alpha2, z2, rgb0, alpha0, z0);
        }
        f32 inverse = 1.0f / (fabsf(x2) + fabsf(x0));
        f32 rate = fabsf(x2) * inverse;
        f32 weight2 = 1.0f - rate;
        f32 weight0 = 1.0f - fabsf(x0) * inverse;
        alphas[num] = alpha2 * weight2 + alpha0 * weight0;
        unknown523(colors[num], rgb2, weight2);
        colors[num] += rgb0 * weight0;
        positions[num] = vertex2->unknown04 + rate * (vertex0->unknown04 - vertex2->unknown04);
      }
      f32 distance0 = fabsf(positions[0] - unknownd0.unknown00.z);
      f32 distance1 = fabsf(positions[1] - unknownd0.unknown00.z);
      f32 inverse = 1.0f / (distance0 + distance1);
      f32 weight0 = 1.0f - distance0 * inverse;
      f32 weight1 = 1.0f - distance1 * inverse;
      return unknown519(colors[0], alphas[0], weight0, colors[1], alphas[1], weight1);
    }
  }
  return false;
}

// Inferred helper: as unknown521, for the hlv data, where a short edge takes the color of its first vertex; original name unknown.
inline bool DrMdoCtlMpfAuto::unknown524(const unknown516 &color, const mm::Vec3 &colorA, f32 alphaA, f32 distanceA, const mm::Vec3 &colorB, f32 alphaB, f32 distanceB) {
  f32 sum = fabsf(distanceA) + fabsf(distanceB);
  if (sum >= 0.001f) {
    f32 inverse = 1.0f / sum;
    f32 weightA = 1.0f - fabsf(distanceA) * inverse;
    f32 weightB = 1.0f - fabsf(distanceB) * inverse;
    return unknown519(colorA, alphaA, weightA, colorB, alphaB, weightB);
  }
  return unknown518(color);
}

// 0x71007fbd38: as calcColiChk, for a polygon of the hlv data: the current point is moved along the ray of the position data onto the plane of the
// polygon first.
bool DrMdoCtlMpfAuto::calcHlvColiChk(const MdsMpfAutoHlvPoli *poli) {
  if ((poli->unknown2c & unknown70) == 0) {
    return false;
  }
  const mm::Vec3 *normals = unknown20;
  // size_t: the game reads this index before the position data (w8 and x9 in its prologue); with u32 the two are read the other way round.
  size_t normalIndex = poli->unknown18;
  const mm::Vec3 &direction = unknown40->unknown90;
  f32 dot = direction.unknown005(normals[normalIndex]);
  if (dot == 0.0f) {
    return false;
  }
  mm::Vec3 point = unknownb0 + direction * ((poli->unknown28 - normals[normalIndex].unknown005(unknownb0)) / dot);
  const mm::Vec3 &vertex0 = *(unknown18 + poli->unknown00);
  f32 x0 = vertex0.x - point.x;
  f32 y0 = vertex0.y - point.y;
  f32 z0 = vertex0.z - point.z;
  const mm::Vec3 &edge0 = normals[poli->unknown1c];
  if (x0 * edge0.x + y0 * edge0.y + z0 * edge0.z >= 0.0001f) {
    return false;
  }
  const mm::Vec3 &vertex1 = unknown18[poli->unknown04];
  f32 x1 = vertex1.x - point.x;
  f32 y1 = vertex1.y - point.y;
  f32 z1 = vertex1.z - point.z;
  const mm::Vec3 &edge1 = normals[poli->unknown20];
  if (x1 * edge1.x + y1 * edge1.y + z1 * edge1.z >= 0.0001f) {
    return false;
  }
  const mm::Vec3 &vertex2 = unknown18[poli->unknown08];
  f32 x2 = vertex2.x - point.x;
  f32 y2 = vertex2.y - point.y;
  f32 z2 = vertex2.z - point.z;
  const mm::Vec3 &edge2 = normals[poli->unknown24];
  if (x2 * edge2.x + y2 * edge2.y + z2 * edge2.z >= 0.0001f) {
    return false;
  }
  unknownd0.unknown00.x = point.x;
  unknownd0.unknown00.y = point.y;
  unknownd0.unknown00.z = point.z;
  const unknown516 &color0 = unknown38[poli->unknown0c];
  const unknown516 &color1 = unknown38[poli->unknown10];
  const unknown516 &color2 = unknown38[poli->unknown14];
  mm::Vec3 rgb0(color0.unknown00, color0.unknown01, color0.unknown02);
  mm::Vec3 rgb1(color1.unknown00, color1.unknown01, color1.unknown02);
  mm::Vec3 rgb2(color2.unknown00, color2.unknown01, color2.unknown02);
  f32 alpha0 = color0.unknown03;
  f32 alpha1 = color1.unknown03;
  f32 alpha2 = color2.unknown03;
  unknownd0.unknown10 = normals[normalIndex].x;
  unknownd0.unknown14 = normals[normalIndex].y;
  unknownd0.unknown18 = normals[normalIndex].z;
  f32 alphas[2];
  mm::Vec3 colors[2];
  f32 positions[2];
  int num = 0;
  f32 side = x0 * x1;
  if (side <= 0.0f) {
    if (side >= -0.001f) {
      return unknown524(color0, rgb0, alpha0, z0, rgb1, alpha1, z1);
    } else {
      unknown525(colors, alphas, positions, num, x0, vertex0.z, rgb0, alpha0, x1, vertex1.z, rgb1, alpha1);
      num++;
    }
  }
  side = x1 * x2;
  if (side < 0.0f) {
    if (side >= -0.001f) {
      return unknown524(color1, rgb1, alpha1, z1, rgb2, alpha2, z2);
    } else {
      unknown525(colors, alphas, positions, num, x1, vertex1.z, rgb1, alpha1, x2, vertex2.z, rgb2, alpha2);
      num++;
    }
  }
  if (num <= 1) {
    // The game tests the product of the second edge here, as in calcColiChk.
    if (side <= 0.001f && side >= -0.001f) {
      return unknown524(color2, rgb2, alpha2, z2, rgb0, alpha0, z0);
    }
    unknown525(colors, alphas, positions, num, x2, vertex2.z, rgb2, alpha2, x0, vertex0.z, rgb0, alpha0);
    if (num == 0) {
      s32 alpha = static_cast<s32>(alphas[0]);
      if (alpha < 250 && alpha < mtRand(250)) {
        return false;
      }
      unknownd0.unknown0d.unknown00 = static_cast<u8>(colors[0].x);
      unknownd0.unknown0d.unknown01 = static_cast<u8>(colors[0].y);
      unknownd0.unknown0d.unknown02 = static_cast<u8>(colors[0].z);
      return true;
    }
  }
  f32 distance0 = fabsf(positions[0] - point.z);
  f32 distance1 = fabsf(positions[1] - point.z);
  f32 inverse = unknown520(distance0 + distance1);
  f32 weight0 = 1.0f - distance0 * inverse;
  f32 weight1 = 1.0f - distance1 * inverse;
  return unknown519(colors[0], alphas[0], weight0, colors[1], alphas[1], weight1);
}

// 1.0.0: 0x71007fe1c0 (422 instructions).
bool DrMdoCtlMpfAuto::ChagPoliCalcLayer(mm::Vec3 *prePos, int index, int level, f32 range, const mm::Vec3 &viewPos, int layer) {
  auto gridCoord = [](f32 value) { return static_cast<int>(value + 15000.0f); };
  int gridX = gridCoord(viewPos.x);
  int gridZ = gridCoord(viewPos.z);
  int previousX = gridCoord(prePos->x);
  int previousZ = gridCoord(prePos->z);
  prePos->x = viewPos.x;
  prePos->z = viewPos.z;
  unknown6c = (unknown6c & ~0x40e) | 0x400;
  int size;
  if (layer == 2) {
    unknown6c |= 4;
    size = 20;
  } else if (layer == 1) {
    unknown6c |= 2;
    size = 10;
  } else {
    range = 50.0f;
    size = 5;
  }
  int cellX = gridX / size;
  f32 cellSize = size;
  unknownfc = cellSize;
  int cellZ = gridZ / size;
  if (cellX * size == previousX / size * size && cellZ * size == previousZ / size * size) {
    SeqListCount();
    return true;
  }

  m_drMdoMpfMan->getTempCalcTbl(unknown108, 5);
  unknown6c |= 0x20;
  int radius = static_cast<int>(range / cellSize);
  int total = level * level;
  int width = radius * 2 + 1;
  int originX = cellX * size - 15000;
  int originZ = cellZ * size - 15000;
  f32 half = unknownfc * 0.5f;
  f32 centerX = originX + half;
  f32 centerZ = originZ + half;
  unknownac = range;
  m_drMdoMpfMan->beginBitTbl((width * width / 32 + 1) * sizeof(u32));
  u32 *bits = m_drMdoMpfMan->unknown3d00;
  for (_MPFWorkAutoInf *work = unknown158[index]; work != nullptr; work = work->unknown28) {
    mm::Vec3 difference(work->unknown04 - centerX, 0.0f, work->unknown0c - centerZ);
    if (__builtin_fabsf(difference.x) <= range && __builtin_fabsf(difference.z) <= range) {
      work->unknown02 &= ~1;
      int bit = (radius - cellX + static_cast<u16>(work->unknown14)) * width + (radius - cellZ + static_cast<u16>(work->unknown16));
      bits[bit >> 5] |= 1u << (bit & 0x1f);
    } else if (unknown6c & 0x80) {
      work->unknown02 |= 0x100;
    }
  }
  if ((unknown6c & 0x40) != 0 || unknown68 == 0) {
    SeqListCount();
    return false;
  }

  auto addWork = [this, range]() {
    _MPFWorkAutoInf *work = m_drMdoMpfMan->getTempResMem(0, unknowna8, unknown98, unknown9c, unknowna0, unknowna4);
    if (work == nullptr) {
      return false;
    }
    work->unknown10 = range;
    getMemWork(work);
    return true;
  };
  int stockNum = 0;
  for (int i = 0; i < width; i++) {
    f32 x = (centerX - radius * cellSize) + i * cellSize;
    f32 minX = x - half;
    for (int j = 0; j < width; j++) {
      int bit = i * width + j;
      f32 z = (centerZ - radius * cellSize) + j * cellSize;
      f32 minZ = z - half;
      f32 dx = __builtin_fabsf(x - centerX);
      f32 dz = __builtin_fabsf(z - centerZ);
      if ((bits[bit >> 5] & (1u << (bit & 0x1f))) != 0 || dx > range || dz > range) {
        continue;
      }
      unknown98 = cellX - radius + i;
      unknown9c = cellZ - radius + j;
      unknowna0 = x;
      unknowna4 = z;
      unknowna8 = 0;
      if (!gridChkColiRange(half + x, minX, half + z, minZ)) {
        if (!addWork()) {
          prePos->x = -10000.0f;
          prePos->z = -10000.0f;
          SeqListCount();
          return false;
        }
        continue;
      }

      unknown100 = 0;
      unknown104 = 1;
      unknown144[0] = 0;
      f32 step = unknownfc / static_cast<f32>(level);
      for (int k = 0; k < total; k++) {
        unknownd0.unknown00.x = (minX + step * (k % level)) - step * mtRandf1();
        unknownd0.unknown00.z = (minZ + step * (k / level)) - step * mtRandf1();
        unknownd0.unknown1c = 0;
        if (gridInstColiCalc()) {
          break;
        }
      }
      if (unknown100 != 0) {
        for (int k = 0; k < unknown104; k++) {
          if (unknown144[k] != 0 && setHeMemWork(k)) {
            break;
          }
        }
      } else {
        addWork();
      }
      if (stockNum++ >= 25 && unknown78 == 0) {
        prePos->x = -10000.0f;
        prePos->z = -10000.0f;
        return false;
      }
    }
  }
  SeqListCount();
  return false;
}

} // namespace ml
