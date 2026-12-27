#include "gf/menu/list/gf_menu_msg_list.h"

#include "bdat.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_bdat.h"
#include "ui/ui_str.h"

namespace gf {

GfMenuMsgList::GfMenuMsgList() : unknown68(nullptr), unknown70(nullptr) {}

GfMenuMsgList::~GfMenuMsgList() { ; }

GfMenuMsgList *GfMenuMsgList::create() {
  // __LINE__ must be 41 as in the original source: it is the line argument of operator new.
#line 41
  GfMenuMsgList *list = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfMenuMsgList();
  list->addRef();
  return list;
}

void GfMenuMsgList::setBdat(u32 nameBdatId, u32 msgBdatId) {
  u8 *names = nullptr;
  if (nameBdatId != 0) {
    names = GfDataBdat::getFP(nameBdatId);
    if (names == nullptr) {
      return;
    }
  }
  u8 *msgs = GfDataBdat::getFP(msgBdatId);
  if (msgs != nullptr) {
    unknown68 = names;
    unknown70 = msgs;
  }
}

bool GfMenuMsgList::getMsg(int index, ui::UIStr &msg, bool isPage) {
  if (unknown70 == nullptr) {
    return false;
  }
  int slot = index;
  if (isPage) {
    slot = getPageIndex(index);
  }
  u32 id;
  if (slot == -1) {
    id = getContents(getIndex(false)).unknown00;
  } else {
    if (slot >= static_cast<int>(getSize())) {
      return false;
    }
    id = getContents(slot).unknown00;
  }
  if (id == 0) {
    return false;
  }
  if (unknown68 != nullptr) {
    if (!GfMenuBdat::isValidBdatID(unknown68, id)) {
      return false;
    }
    id = Bdat::getVal(unknown68, "name", id).valueU16;
    if (id == 0) {
      return false;
    }
  }
  if (!GfMenuBdat::isValidBdatID(unknown70, id)) {
    return false;
  }
  msg.setupMstxt(unknown70, id);
  return false; // The game returns false here too (mov w0, wzr at 0x71003df048).
}

} // namespace gf
