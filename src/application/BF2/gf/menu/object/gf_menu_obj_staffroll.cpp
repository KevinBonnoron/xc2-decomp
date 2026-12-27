#include "gf/menu/object/gf_menu_obj_staffroll.h"

#include "framework/resource/common_resource.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/menu/gf_menu_object.h"
#include "gf/menu/gf_menu_types.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_pnt.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/event/ui_event_data.h"
#include "ui/list/ui_select_obj_list.h"
#include "ui/ui_object_acc.h"
#include "ui/ui_str.h"
#include "ui/ui_util.h"

namespace gf {

// Inferred role: name of the text object of each column alignment; original name unknown.
const char *const unknown002[] = {"TXT_left", "TXT_center", "TXT_right", "TXT_right2"};

// Inferred role: attached call id; original name unknown.
constexpr u32 unknown001 = 0x85;

GfMenuObjStaffroll::GfMenuObjStaffroll(u32 handle) : GfMenuObject(handle), unknown28(nullptr), unknown58(0), unknown5c(0), unknown60(0), unknown64(0.0f), unknown68(0.0f), unknown6c(false) {
  unknown70 = unknown185();
}

GfMenuObjStaffroll::~GfMenuObjStaffroll() {
  mm::mtl::safeRelease(unknown70);
  mm::mtl::safeRelease(unknown28);
}

void GfMenuObjStaffroll::initialize() {
  ui::UIObjectAcc main(unknown18, "LAY_main");
// __LINE__ must be 107 as in the original file: it is the line argument of operator new.
#line 107
  MainListener *listener = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) MainListener(this);
  unknown172(main, listener);
  attachExternalCall(unknown001, main.unknown10);
  const char *path = GfMenuManager::isRegionJP() ? "/menu/credit/endroll.crt" : "/menu/credit/endroll_us.crt";
  unknown28 = fw::CommonResource::request(ui::UIUtil::getResourceAllocator(), path, 10, false);
  GfMenuObject::initialize();
}

void GfMenuObjStaffroll::finalize() {
  if (unknown78.capacity() != 0) {
    unknown78.destroy();
  }
  GfMenuObject::finalize();
}

u32 GfMenuObjStaffroll::createText(u32 index, const CreditReader::Column &column) {
  mm::mtl::FixStr<32> name;
  const char *size;
  if (column.unknown04 < 22) {
    size = "_px20";
  } else if (column.unknown04 < 24) {
    size = "_px22";
  } else if (column.unknown04 < 28) {
    size = "_px24";
  } else {
    size = "_px28";
  }
  if (index == 1 && column.unknown08 == 0) {
    index = 3;
  }
  name.format("%s%s", unknown002[index], size);
  ui::UIObjectAcc main(unknown18, "LAY_main");
  ui::UIObjectAcc text(main.duplicateChild(name.c_str()));
  if (!text.isValid()) {
    return 0;
  }
  switch (column.unknown08) {
  case 0:
    text.setTextAlignH(0);
    break;
  case 1:
    text.setTextAlignH(1);
    break;
  case 2:
    text.setTextAlignH(2);
    break;
  }
  text.setBorderWeight(-0.5f);
  text.setSlopeRot(-12.0f);
  if (column.unknown00) {
    text.setBorderWeight(1.0f);
    text.setAddColor("white");
  }
  text.setText(ui::UIStr(column.unknown10, false));
  text.setDisp(true);
  return text.unknown10;
}

void GfMenuObjStaffroll::start(f32 time, int type) {
  ui::UIObjectAcc acc(getAttachedObject(unknown001));
  if (acc.isValid()) {
    ui::EventData event;
    event.unknown00 = GfMenuTypes::unknown003_33;
    event.unknown08_f32 = time;
    event.unknown0c = type;
    sendEvent(acc.unknown10, event, 0.0f);
  }
}

void GfMenuObjStaffroll::fadeout() { unknown144(unknown001, GfMenuTypes::unknown003_34); }

void GfMenuObjStaffroll::MainListener::reciveEvent(const ui::EventData &event, u32 handle) {
  ui::UIObjectAcc acc(handle);
  switch (event.unknown00) {
  case 1:
    acc.setDisp(false);
    break;
  case GfMenuTypes::unknown003_33: {
    f32 time = event.unknown08_f32;
    int x = event.unknown0c;
    m_menuObjStaffroll->unknown68 = m_menuObjStaffroll->unknown5c / (time * 30.0f);
    m_menuObjStaffroll->unknown58 = 2;
    mm::Pnt<s16> pos(x, 0);
    acc.setPos(pos);
    acc.setDisp(true);
    ui::UIObjectAcc grade(acc.searchSibiling("LAY_grade"));
    grade.setDisp(true);
    break;
  }
  case GfMenuTypes::unknown003_34: {
    GfMenuObjUtil::CtrlParam param;
    param.unknown08 = 2;
    param.unknown00 = 2.0f;
    GfMenuObjUtil::startCtrl(acc.unknown10, param, nullptr);
    ui::UIObjectAcc grade(acc.searchSibiling("LAY_grade"));
    grade.setDisp(false);
    break;
  }
  default:
    ui::UIObjectListener::reciveEvent(event, handle);
    break;
  }
}

// Inferred role: the height of a row once a column of the given font size is added; original name unknown.
static int unknown003(int height, int size) { return height < size ? mm::max(size, 24) : height; }

void GfMenuObjStaffroll::update() {
  if (unknown28 == nullptr) {
    return;
  }
  if (unknown58 == 0) {
    if (unknown28->valid()) {
      m_creditReader.bind(unknown28->getAssetData(), unknown28->getAssetSize());
      u32 count = m_creditReader.getRowCount();
      unknown78.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
      unknown78.reserve(count);
      u32 top = 0;
      for (u32 index = 0; index < count; index++) {
        CreditReader::Row row;
        if (m_creditReader.getRow(index, row)) {
          if (!row.unknown04 || row.unknown08 != 0) {
            RowInfo info;
            info.unknown00 = top;
            info.unknown04 = 0;
            info.unknown08 = index;
            info.unknown0c = false;
            info.unknown0d = false;
            if (row.unknown08 != 0) {
              mm::mtl::FixStr<32> name;
              name.format("IMG_image@%02d", row.unknown08);
              ui::UIObjectAcc image(unknown18, name.c_str());
              s16 width;
              s16 height;
              image.getSize(false, width, height);
              info.unknown04 = height;
            }
            unknown78.push_back(info);
          }
          int height;
          if (!row.unknown04) {
            height = 0;
            for (int i = 0; i < 3; i++) {
              height = unknown003(height, row.unknown10[i].unknown04);
            }
          } else {
            height = static_cast<u32>(row.unknown00) > 10 ? 24 : 8;
          }
          top += height;
        }
      }
      unknown5c = top + 0x2d0;
      unknown58 = 1;
      unknown6c = false;
    }
  } else if (unknown58 == 2) {
    unknown64 = unknown68 + unknown64;
    u32 position = unknown64;
    for (u32 i = unknown60; i < unknown78.size(); i++) {
      RowInfo &info = unknown78[i];
      if (!info.unknown0c) {
        if (position <= info.unknown00) {
          break;
        }
        CreditReader::Row row;
        m_creditReader.getRow(info.unknown08, row);
        if (row.unknown08 != 0) {
          mm::mtl::FixStr<32> name;
          name.format("IMG_image@%02d", row.unknown08);
          ui::UIObjectAcc image(unknown18, name.c_str());
          if (image.isValid()) {
            u32 object = image.unknown10;
            info.unknown10.push_back(object);
            image.setDisp(true);
          }
        } else {
          for (u32 c = 0; c < 3; c++) {
            const CreditReader::Column &column = row.unknown10[c];
            if (column.unknown04 > 0) {
              info.unknown10.push_back(createText(c, column));
            }
          }
        }
        info.unknown0c = true;
      }
      if (info.unknown0c) {
        int y = info.unknown00 - position + 0x2d0;
        if (i >= unknown78.size() - 2 && y < 0x154) {
          for (u32 j = i; j < unknown78.size(); j++) {
            unknown78[j].unknown0d = true;
          }
          unknown6c = true;
          if (unknown60 >= unknown78.size() - 2) {
            unknown58 = 4;
          }
        }
        if (info.unknown04 + y < 0) {
          for (u32 k = 0; k < info.unknown10.size(); k++) {
            ui::UIObjectAcc acc(info.unknown10[k]);
            acc.setTerm();
            info.unknown10[k] = 0;
          }
          unknown60 = i + 1;
          if (unknown6c && unknown60 >= unknown78.size() - 2) {
            unknown58 = 4;
          }
        } else if (!info.unknown0d) {
          for (u32 k = 0; k < info.unknown10.size(); k++) {
            ui::UIObjectAcc acc(info.unknown10[k]);
            mm::Pnt<s16> pos;
            acc.getPos(pos);
            pos.y = y;
            acc.setPos(pos);
          }
        }
      }
    }
  }
  GfMenuObject::update();
}

} // namespace gf

template void mm::mtl::Vector<gf::GfMenuObjStaffroll::RowInfo>::push_back(const gf::GfMenuObjStaffroll::RowInfo &);
template void mm::mtl::Vector<gf::GfMenuObjStaffroll::RowInfo>::expand(size_t, size_t);
