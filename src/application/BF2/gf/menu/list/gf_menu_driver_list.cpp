#include "gf/menu/list/gf_menu_driver_list.h"

#include "gf/gf_allocator.h"
#include "mm_mtl/fixed_vector.h"

namespace gf {

GfMenuDriverList::GfMenuDriverList() {}

GfMenuDriverList::~GfMenuDriverList() { ; }

GfMenuDriverList *GfMenuDriverList::create() {
  // __LINE__ must be 42 as in the original source: it is the line argument of operator new.
#line 42
  GfMenuDriverList *list = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfMenuDriverList();
  list->addRef();
  return list;
}

void GfMenuDriverList::setupFromParty(const PartySetup &setup) {
  SetupParam param = setup.m_setupParam;
  mm::mtl::FixedVector<u16, 16> drivers;
  u32 option = setup.unknown18;
  switch (setup.unknown14) {
  case GfPartySelect::LIST_TYPE_UNKNOWN_2:
    GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_2, option);
    break;
  case GfPartySelect::LIST_TYPE_UNKNOWN_1:
    GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE_UNKNOWN_1, option);
    break;
  case GfPartySelect::LIST_TYPE_UNKNOWN_0:
    for (u32 partyId = 0; partyId < 3; partyId++) {
      u32 driver = GfGameParty::getDriverBdatId(partyId);
      if (driver != 0) {
        drivers.push_back(driver);
      }
    }
    break;
  default:
    break;
  }
  if (drivers.size() != 0) {
    UIListInfo<MenuDriverInfo>::setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
    if (isValid()) {
      MenuDriverInfo info = {};
      for (u32 i = 0; i < drivers.size(); i++) {
        info.unknown00 = drivers[i];
        addContents(info);
      }
    }
  }
}

} // namespace gf

template gf::MenuDriverInfo *mm::mtl::Vector<gf::MenuDriverInfo>::erase(gf::MenuDriverInfo *);
