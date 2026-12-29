#include "event/object_party_list.h"

#include "gf/game/event/gf_game_event.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_util.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_mtl/fixed_vector.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

mm::mtl::FixedVector<gf::GF_OBJ_HANDLE *, ObjectPartyList::MEMBER_UNKNOWN_3> ObjectPartyList::s_drlist;
mm::mtl::FixedVector<gf::GF_OBJ_HANDLE *, ObjectPartyList::MEMBER_UNKNOWN_3> ObjectPartyList::s_bllist;

void ObjectPartyList::init() {
  gf::GF_OBJ_HANDLE *leader = gf::GfGameManager::getPartyLeaderDriver();
  gf::GF_OBJ_HANDLE *drivers[3];
  gf::GF_OBJ_HANDLE *blades[3];
  for (u32 i = 0; i < 3; i++) {
    drivers[i] = gf::GfGameParty::getHandleDriver(i);
    blades[i] = gf::GfGameParty::getHandleBlade(i, -1);
    if (gf::GfGameUtil::isDummyBlade(blades[i])) {
      blades[i] = gf::unknown020;
    }
  }
  s_drlist.clear();
  s_bllist.clear();
  for (u32 i = 0; i < 3; i++) {
    if (drivers[i] == leader && !isTemporaryChara(drivers[i]) && !isInvalidChara(drivers[i])) {
      unknown002(drivers[i], blades[i]);
    }
  }
  for (u32 i = 0; i < 3; i++) {
    if (drivers[i] != leader && !isTemporaryChara(drivers[i]) && !isInvalidChara(drivers[i])) {
      unknown002(drivers[i], blades[i]);
    }
  }
  for (u32 i = 0; i < 3; i++) {
    if (isTemporaryChara(drivers[i])) {
      unknown002(drivers[i], blades[i]);
    }
  }
  for (u32 i = 0; i < 3; i++) {
    if (isInvalidChara(drivers[i])) {
      unknown002(drivers[i], blades[i]);
    }
  }
}

bool ObjectPartyList::isTemporaryChara(gf::GF_OBJ_HANDLE *handle) {
  if (handle != gf::unknown020) {
    gf::GfObjAcc acc(handle);
    u32 id = acc.getBdatId();
    if (gf::GfGameEvent::isLeaderCharaNG(id)) {
      return true;
    }
  }
  return false;
}

bool ObjectPartyList::isInvalidChara(gf::GF_OBJ_HANDLE *handle) { return handle == gf::unknown020; }

gf::GF_OBJ_HANDLE *ObjectPartyList::getDriver(u32 index) { return unknown001(s_drlist, index); }

gf::GF_OBJ_HANDLE *ObjectPartyList::getBlade(u32 index) { return unknown001(s_bllist, index); }

u32 ObjectPartyList::getLeaderDriverId() const {
  if (s_drlist.empty()) {
    return 1;
  }
  gf::GF_OBJ_HANDLE *handle = s_drlist.front();
  if (handle == gf::unknown020) {
    return 1;
  }
  return gf::GfObjAcc(handle).getBdatId();
}

} // namespace event
