#include "navi/nvmsh_res_man.h"

#include <string.h>

#include "ml/dev_file_th.h"
#include "navi/nvmsh_ac_obj_base.h"
#include "navi/nvmsh_res_mem_man.h"

namespace navi {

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
  m_naviCalcResTbl[0].unknown1b8 = unknown16c8;
  m_naviCalcResTbl[1].unknown1b8 = unknown16c8;
  unknown16a0 = 0;
  for (s32 i = 0; i < 26; ++i) {
    m_nvmshResData[i].update(unknown48);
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
