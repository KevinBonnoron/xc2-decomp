#include "gf/game/gf_game_util_skip_travel.h"

#include "bdat.h"
#include "gf/data/gf_data_map.h"
#include "gf/game/gf_game_cond.h"
#include "gf/request/gf_req_command.h"
#include "mm_mtl/fixstr.h"

namespace gf {
bool GfGameUtilSkipTravel::isEnableSkipTravel(u32 mapjump) {
  const char *resource = GfDataMap::getMapResourceName(mapjump);
  mm::mtl::FixStr<64> name;
  name.format("%s_FLD_LandmarkPop", resource);
  unsigned char *bdat = Bdat::getFP(name.c_str());
  if (bdat == nullptr) {
    return true;
  }
  // isCondOK is read only when a row was found: the game (0x7100354dbc) leaves its register unset on the not-found path (orr w8, w8, w9); it is declared first, as the match needs.
  bool isCondOK;
  bool isFound = false;
  u32 top = Bdat::getIdTop(bdat);
  u32 end = top + Bdat::getIdCount(bdat);
  for (u32 id = top; id < end; id++) {
    if (static_cast<u16>(Bdat::getValCheck(bdat, "MAPJUMPID", id, 2)) == mapjump) {
      u16 condition = Bdat::getValCheck(bdat, "stoff_cndID", id, 2);
      isFound = true;
      isCondOK = condition ? !GfGameCond::isGameCond(condition) : true;
      break;
    }
  }
  return isFound ? isCondOK : true;
}

void GfGameUtilSkipTravel::execSkipTravel(u32 mapjump) {
  if (isEnableSkipTravel(mapjump)) {
    GfMapjumpInfo info(mapjump);
    GfReqCommand::reqMapjump(info);
  }
}

} // namespace gf
