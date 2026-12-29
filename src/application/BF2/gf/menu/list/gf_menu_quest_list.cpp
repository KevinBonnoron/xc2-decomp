// Original file name from the game string C:/Monolithsoft/BF2/prog/application/BF2/gf/menu/list/gf_menu_quest_list.cpp.
#include "gf/menu/list/gf_menu_quest_list.h"

#include "gf/data/gf_bdat_quest.h"
#include "gf/game/quest/gf_quest_info.h"
#include "gf/gf_allocator.h"

namespace gf {

GfMenuQuestList::GfMenuQuestList() {}

GfMenuQuestList::~GfMenuQuestList() { ; }

GfMenuQuestList *GfMenuQuestList::create() {
  // __LINE__ must be 41 as in the original source: it is the line argument of operator new.
#line 41
  GfMenuQuestList *list = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfMenuQuestList();
  list->addRef();
  return list;
}

void GfMenuQuestList::setup(const SetupParam &param) {
  QuestListAcc *questListAcc = QuestListAcc::get();
  UIListInfo<QuestID>::setup(getAllocator(ALLOCATOR_UNKNOWN_0), param);
  if (!isValid()) {
    return;
  }
  for (qlist_iterator it = questListAcc->begin(QTYPE_UNKNOWN_0); it != questListAcc->end(QTYPE_UNKNOWN_0); ++it) {
    bool isCategory = false;
    bool isState = false;
    if (!GfQuestInfo::isParent(it.getQuestID()) || !questListAcc->getListVisible(it.getQuestID())) {
      continue;
    }
    u32 category = questListAcc->getListQuestCategory(it.getQuestID());
    if ((param.unknown14 & 1) != 0 && category == QTYPE_UNKNOWN_3) {
      isCategory = true;
    } else if ((param.unknown14 & 2) != 0 && category == QTYPE_UNKNOWN_2) {
      isCategory = true;
    } else if ((param.unknown14 & 4) != 0 && category == QTYPE_UNKNOWN_1) {
      isCategory = true;
    }
    if ((param.unknown18 & 1) != 0 && GfQuestInfo::isQuestOrder(it.getQuestID())) {
      isState = true;
    } else if ((param.unknown18 & 2) != 0 && GfQuestInfo::isQuestFin(it.getQuestID())) {
      isState = true;
    }
    if (isCategory && isState) {
      addContents(it.getQuestID());
    }
  }
}

} // namespace gf
