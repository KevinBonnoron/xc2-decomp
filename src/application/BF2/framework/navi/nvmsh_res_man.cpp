#include "navi/nvmsh_res_man.h"

#include "ml/dev_file_th.h"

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
    if (unknown08[i] != nullptr) {
      ml::DevFileTh::cancel(unknown08[i], false);
    }

    unknown08[i] = nullptr;
    unknown28[i] = nullptr;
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
      if (unknown08[i] == event->unknown08) {
        unknown08[i] = nullptr;
        unknown16a4 &= ~(0x10000u << i);
        break;
      }
    }
  }

  return true;
}

} // namespace navi
