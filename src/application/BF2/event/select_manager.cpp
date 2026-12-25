#include "event/select_manager.h"

#include "event/chara_obj.h"
#include "event/frame_manager.h"
#include "event/mstxt_manager.h"
#include "event/object.h"
#include "event/object_chara.h"
#include "event/object_manager.h"
#include "event/object_party_list.h"
#include "event/skip_manager.h"
#include "gf/data/gf_object_type.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixed_vector.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

SelectManager::SelectManager() : unknown10(0), unknown14(0), unknown38(0), m_result(0) {}

void SelectManager::clear() {
  m_selectWindow.clear();
  unknown38 = 0;
  m_result = 0;
  unknown10 = 0;
  unknown14 = 0;
}

void SelectManager::update() {
  if (isActive()) {
    m_selectWindow.update();
  }
}

void SelectManager::OnEventProc(MSG_TYPE type) {
  switch (type) {
  case MSG_TYPE_UNKNOWN_4:
    clear();
    break;
  case MSG_TYPE_UNKNOWN_12:
    clear();
    break;
  case MSG_TYPE_UNKNOWN_14:
    update();
    break;
  default:
    break;
  }
}

bool SelectManager::play(SELECT_TYPE type, const char *label, mm::mtl::FixedVector<const char *, 16> &items, CharaObj *chara) {
  if (!mm::mtl::Singleton<MstxtManager>::getPtr()->isLoaded()) {
    return true;
  }

  if ((unknown10 & FLAG_UNKNOWN_0) == 0) {
    unsigned char *bdat = mm::mtl::Singleton<MstxtManager>::getPtr()->getFp();
    int labelId = mm::mtl::Singleton<MstxtManager>::getPtr()->getSeatID(label);
    int ids[16] = {};
    for (u32 i = 0; i < items.size(); i++) {
      ids[i] = mm::mtl::Singleton<MstxtManager>::getPtr()->getSeatID(items[i]);
    }

    gf::GF_OBJ_HANDLE *handle = gf::unknown020;
    if (type == SELECT_TYPE_UNKNOWN_0) {
      if (chara != nullptr) {
        handle = chara->getHandle();
      } else {
        switch (unknown14) {
        case 0:
          handle = mm::mtl::Singleton<ObjectPartyList>::getPtr()->getDriver(1);
          break;
        case 1: {
          gf::GfObjAcc acc(mm::mtl::Singleton<ObjectPartyList>::getPtr()->getDriver(1));
          if (ObjectChara *leader = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_PC, 1)) {
            if (leader->getType() == OBJTYPE_UNKNOWN_2) {
              handle = leader->getCharaObj()->getHandle();
            }
          } else if (ObjectChara *driver = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_PC, acc.getBdatId())) {
            if (driver->getType() == OBJTYPE_UNKNOWN_2) {
              handle = driver->getCharaObj()->getHandle();
            }
          } else if (ObjectChara *blade = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_BLADE, acc.getBdatId())) {
            if (blade->getType() == OBJTYPE_UNKNOWN_2) {
              handle = blade->getCharaObj()->getHandle();
            }
          }
          break;
        }
        }
      }
    }
    m_selectWindow.open(type, labelId, ids, items.size(), bdat, handle);
    unknown10 |= FLAG_UNKNOWN_0 | FLAG_UNKNOWN_1;
  }

  if ((unknown10 & FLAG_UNKNOWN_1) != 0) {
    if (!m_selectWindow.isOpen()) {
      unknown38 = m_selectWindow.getSelected();
      if (unknown38 != 0) {
        unknown40 = 0;
        unknown10 = (unknown10 & ~(FLAG_UNKNOWN_1 | FLAG_UNKNOWN_2)) | FLAG_UNKNOWN_2;
      }
    } else {
      unknown38 = 0;
    }
  }

  if ((unknown10 & FLAG_UNKNOWN_2) != 0 && unknown40-- <= 0) {
    unknown10 &= ~FLAG_UNKNOWN_2;
  }

  if ((unknown10 & (FLAG_UNKNOWN_1 | FLAG_UNKNOWN_2)) == 0) {
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(FrameManager::PAUSE_TYPE_UNKNOWN_2, false);
    m_result = mm::max(0, unknown38);
    unknown10 = 0;
    return true;
  }

  mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
  mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
  mm::mtl::Singleton<FrameManager>::getPtr()->pause(FrameManager::PAUSE_TYPE_UNKNOWN_2, true);
  return false;
}

int SelectManager::getResult() const { return m_result; }

bool SelectManager::isActive() const { return (unknown10 & FLAG_UNKNOWN_0) != 0; }

} // namespace event
