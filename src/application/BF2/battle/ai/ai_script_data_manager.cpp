// Original file name inferred from the ai manager sources: the game calls AiScriptDataManager out of line.
#include "battle/ai/ai_manager.h"
#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixed_list.h"
#include "types.h"

namespace ai {

void AiScriptDataManager::_init() {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_AI);
  int top = Bdat::getIdTop(bdat);
  int count = Bdat::getIdCount(bdat);
  int num = mm::min(count, static_cast<int>(unknown002));
  for (int i = 0; i < num; i++) {
    int id = top + i;
    // getValCheck type 7 reads a string.
    const char *name = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "Script", id, 7));
    if (name == nullptr || name[0] == '\0') {
      continue;
    }
    unknown001 data;
    data.unknown00 = id;
    data.unknown08 = name;
    unknown08.push_back(data);
  }
}

const char *AiScriptDataManager::getScriptName(int id) {
  AiScriptDataManager *manager = getPtr();
  for (mm::mtl::FixedList<unknown001, unknown002>::iterator it = manager->unknown08.begin(); it != manager->unknown08.end(); ++it) {
    unknown001 &row = *it;
    if (row.unknown00 == id) {
      return row.unknown08;
    }
  }
  return nullptr;
}

} // namespace ai
