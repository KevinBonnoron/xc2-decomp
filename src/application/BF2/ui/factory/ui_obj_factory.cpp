#include "ui/factory/ui_obj_factory.h"

#include <string.h>

#include "bdat.h"
#include "framework/memory/allocator.h"
#include "framework/memory/framework_memory.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "ui/input/ui_input_layer.h"
#include "ui/input/ui_input_manager.h"
#include "ui/input/ui_input_pad.h"
#include "ui/input/ui_input_pointer.h"
#include "ui/input/ui_input_wheel.h"
#include "ui/object/ui_layout_object.h"
#include "ui/ui_build_info.h"
#include "ui/ui_build_info_bdat.h"
#include "ui/ui_build_info_uio.h"
#include "ui/ui_group.h"
#include "ui/ui_obj_build_data.h"
#include "ui/ui_resource.h"
#include "ui/ui_util.h"

namespace ui {

UIObjFactory::UIObjFactory() {
  UIUtil::initObjectMap(0x1fa0);
  UIObjBuildData::initialize();
  unknown08.setAllocator(UIUtil::getProgAllocator());
  unknown08.reserve(0x20);
}

UIObjFactory::~UIObjFactory() {
  for (OrderInfo *it = unknown08.begin(); it != unknown08.end(); ++it) {
    if (it->unknown18 != nullptr) {
      delete it->unknown18;
      it->unknown18 = nullptr;
    }
    mm::mtl::safeRelease(it->unknown20);
  }
  unknown08.destroy();

  for (PreloadResource *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown00 != nullptr) {
      delete it->unknown00;
      it->unknown00 = nullptr;
    }
    mm::mtl::safeRelease(it->unknown08);
  }
  unknown30.clear();
  UIUtil::termObjectMap();
}

void UIObjFactory::order(const OrderParam &param) {
  for (OrderInfo *it = unknown08.begin(); it != unknown08.end(); ++it) {
    if (it->unknown00 == param.unknown00 && strcmp(it->unknown10, param.unknown10) == 0) {
      return;
    }
  }

  OrderInfo info;
  info.unknown08 = param.m_uiGroup;
  info.unknown01 = param.unknown01;
  info.unknown00 = param.unknown00;
  info.unknown02 = param.unknown02;
  PreloadResource resource;
  bool preloaded = getPreloadResource(param.unknown10, resource);
  if (preloaded) {
    info.unknown10 = resource.unknown08->unknown0c.c_str();
    info.unknown18 = resource.unknown00;
    info.unknown20 = resource.unknown08;
    info.unknown28 = true;
  } else {
    switch (param.unknown04) {
    case 0:
      // __LINE__ must be 307 and 311 as in the original file: they are the line arguments of operator new.
#line 307
      info.unknown18 = new (fw::Allocator::getProcAllocator(), 16, __FILE__, __LINE__) UIBuildInfoBdat(param.unknown10);
      break;
    case 1:
#line 311
      info.unknown18 = new (fw::Allocator::getProcAllocator(), 16, __FILE__, __LINE__) UIBuildInfoUIO(param.unknown10);
      break;
    }
    info.unknown20 = nullptr;
    if (info.unknown18 != nullptr) {
      info.unknown10 = param.unknown10;
      info.unknown28 = false;
    }
  }
  unknown08.push_back(info);
}

bool UIObjFactory::getPreloadResource(const char *name, PreloadResource &resource) {
  for (const PreloadResource *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown08 != nullptr && strcmp(it->unknown08->unknown0c.c_str(), name) == 0) {
      resource = *it;
      return true;
    }
  }
  return false;
}

void UIObjFactory::registPreloadResource(u32 type, const char *name) {
  for (const PreloadResource *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown00 != nullptr && strcmp(it->unknown00->getName(), name) == 0) {
      return;
    }
  }

  UIBuildInfo *buildInfo;
  switch (type) {
  case 0:
    // __LINE__ must be 212 and 216 as in the original file: they are the line arguments of operator new.
#line 212
    buildInfo = new (fw::Allocator::getProcAllocator(), 16, __FILE__, __LINE__) UIBuildInfoBdat(name);
    break;
  case 1:
#line 216
    buildInfo = new (fw::Allocator::getProcAllocator(), 16, __FILE__, __LINE__) UIBuildInfoUIO(name);
    break;
  default:
    return;
  }
  if (buildInfo != nullptr) {
    PreloadResource resource = {buildInfo, nullptr};
    unknown30.push_back(resource);
  }
}

void UIObjFactory::releasePreloadResource(const char *name) {
  for (PreloadResource *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (strcmp(it->unknown08->unknown0c.c_str(), name) == 0) {
      if (it->unknown00 != nullptr) {
        delete it->unknown00;
        it->unknown00 = nullptr;
      }
      mm::mtl::safeRelease(it->unknown08);
      unknown30.erase(it);
      return;
    }
  }
}

namespace {

// Inferred role: one pad button of the input setup; original type name unknown.
struct unknown001 {
  const char *unknown00; // Inferred role: column of the pad input table (UI_BDAT_INPUT_PAD, UI_BDAT_INPUT_WHEEL...); original member name unknown.
  u32 unknown08;         // Inferred role: button code stored in the action; original member name unknown.
};

// Inferred role: the 26 pad button columns, in the order of the game's table; original name unknown.
const unknown001 unknown002[26] = {
    {"pad_decide", 1}, {"pad_cancel", 2},   {"pad_A", 3},         {"pad_B", 4},        {"pad_X", 5},      {"pad_Y", 6},        {"pad_UP", 7},        {"pad_DOWN", 8},     {"pad_RIGHT", 9},
    {"pad_LEFT", 10},  {"pad_L1", 11},      {"pad_L2", 12},       {"pad_L3", 13},      {"pad_R1", 14},    {"pad_R2", 15},      {"pad_R3", 16},       {"pad_START", 17},   {"pad_SELECT", 18},
    {"pad_LS_UP", 19}, {"pad_LS_DOWN", 20}, {"pad_LS_RIGHT", 21}, {"pad_LS_LEFT", 22}, {"pad_RS_UP", 23}, {"pad_RS_DOWN", 24}, {"pad_RS_RIGHT", 25}, {"pad_RS_LEFT", 26},
};

} // namespace

void UIObjFactory::setupObjectInput(u32 id, const OrderInfo &info) {
  UIBuildInfo *buildInfo = info.unknown18;
  // Inferred role: object data of the build info, read for each object; original name unknown.
  UIBuildInfo::ObjectData data;
  UILayoutObject *layout = UIUtil::getLayoutObject(id);
  for (u32 i = 0; i < buildInfo->getObjectNum(); i++) {
    buildInfo->getObjectData(i, data);
    if (data.unknown60 == 0 || data.unknown62 == 0) {
      continue;
    }
    const u32 childIndex = layout->searchChild(data.unknown00);
    if (!UIUtil::isValid(childIndex)) {
      continue;
    }
    // Inferred role: actions of the input layer, one per enabled button; original name unknown.
    mm::mtl::FixedVector<UIInputLayer::InputAction, 27> actions;
    const u32 priority = UIUtil::getGroupPriority(info.unknown00) + info.unknown01;
    actions.clear();
    u8 *actionTable = UIUtil::getBdatFP(UI_BDAT_INPUT_ACT);
    u8 *inputTable = nullptr;
    switch (data.unknown60) {
    case 1:
      inputTable = UIUtil::getBdatFP(UI_BDAT_INPUT_PAD);
      break;
    case 2:
      inputTable = UIUtil::getBdatFP(UI_BDAT_INPUT_WHEEL);
      break;
    case 3:
      inputTable = UIUtil::getBdatFP(UI_BDAT_INPUT_POINTER);
      break;
    }
    UIInputLayer::InputAction action;
    if (actionTable != nullptr) {
      for (u32 button = 0; button < 26; button++) {
        if (Bdat::getMember(inputTable, unknown002[button].unknown00) != nullptr) {
          const Bdat::Value value = Bdat::getVal(inputTable, unknown002[button].unknown00, data.unknown62);
          if (value.valueU8) {
            const int row = value.valueS8;
            mm::mtl::FixStr<32> name;
            action.unknown00 = unknown002[button].unknown08;
            action.unknown02 = Bdat::getVal(actionTable, "act_id", row).valueU8;
            action.unknown04[0] = Bdat::getVal(actionTable, "text", row).valueU16;
            for (u32 column = 2; column <= 4; column++) {
              name.format("text%d", column);
              if (Bdat::getMember(actionTable, name.c_str()) != nullptr) {
                action.unknown04[column - 1] = Bdat::getVal(actionTable, name.c_str(), row).valueU16;
              }
            }
            action.unknown0c = Bdat::getVal(actionTable, "repeat", row).valueU8 != 0;
            action.unknown0d = true;
            actions.push_back(action);
          }
        }
      }
    } else {
      for (u32 button = 0; button < 26; button++) {
        if (Bdat::getMember(inputTable, unknown002[button].unknown00) != nullptr && Bdat::getVal(inputTable, unknown002[button].unknown00, data.unknown62).valueU8) {
          action.unknown00 = unknown002[button].unknown08;
          action.unknown02 = 9;
          action.unknown04[0] = 0;
          action.unknown0c = false;
          action.unknown0d = true;
          actions.push_back(action);
        }
      }
    }

    UIInputLayer *layer = nullptr;
    switch (data.unknown60) {
    case 3: {
      UIInputPointer::PointerSetup setup;
      setup.unknown00 = actions;
      setup.unknown188 = 0;
      setup.unknown18a = 0;
      setup.unknown188 = Bdat::getVal(inputTable, "pointer_speed", data.unknown62).valueU16;
      setup.unknown18a = Bdat::getVal(inputTable, "snap", data.unknown62).valueU8 == 1;
      setup.unknown18c = Bdat::getVal(inputTable, "select_text", data.unknown62).valueU16;
      setup.unknown18e = Bdat::getVal(inputTable, "key_sort", data.unknown62).valueU8;
      layer = UIInputPointer::create(childIndex, priority, setup, UIUtil::getProgAllocator());
      break;
    }
    case 1: {
      UIInputPad::PadSetup setup;
      setup.unknown00 = actions;
      setup.unknown188.unknown06 = 0;
      setup.unknown188.unknown00 = false;
      setup.unknown188.unknown02 = 0;
      setup.unknown188.unknown04 = false;
      setup.unknown188.unknown06 = static_cast<s8>(Bdat::getVal(inputTable, "pad_select", data.unknown62).valueU8);
      setup.unknown188.unknown08 = Bdat::getVal(inputTable, "select_text", data.unknown62).valueU16;
      if (Bdat::getVal(inputTable, "loop", data.unknown62).valueU8) {
        setup.unknown188.unknown00 = true;
      }
      setup.unknown188.unknown02 = Bdat::getVal(inputTable, "repeat", data.unknown62).valueU8;
      if (Bdat::getVal(inputTable, "shift", data.unknown62).valueU8) {
        setup.unknown188.unknown04 = true;
      }
      setup.unknown188.unknown0a = Bdat::getVal(inputTable, "key_sort", data.unknown62).valueU8;
      layer = UIInputPad::create(childIndex, priority, setup, UIUtil::getProgAllocator());
      break;
    }
    case 2: {
      UIInputWheel::WheelSetup setup;
      setup.unknown00 = actions;
      setup.unknown188 = 0;
      setup.unknown18a = 0;
      setup.unknown18c = 0;
      setup.unknown188 = Bdat::getVal(inputTable, "start_angle", data.unknown62).valueU16;
      setup.unknown18a = Bdat::getVal(inputTable, "angle_range", data.unknown62).valueU16;
      setup.unknown18c = Bdat::getVal(inputTable, "select_dir", data.unknown62).valueU8;
      layer = UIInputWheel::create(childIndex, priority, setup, UIUtil::getProgAllocator());
      break;
    }
    }
    if (layer != nullptr) {
      layer->addRef();
      info.unknown08->attachInput(info.unknown20->unknown0c.c_str(), layer);
      if (data.unknown64 != 0) {
        const u32 handle = UIInputManager::get()->searchInputHandle(childIndex);
        UIInputManager::get()->disableInput(handle);
      }
      mm::mtl::safeRelease(layer);
    }
  }
}

void UIObjFactory::update(const fw::UpdateInfo &) {
  PreloadResource *resource = unknown30.begin();
  while (resource != unknown30.end()) {
    if (resource->unknown08 == nullptr) {
      resource->unknown00->update();
      if (resource->unknown00->isReady()) {
        // __LINE__ must be 109 as in the original file: it is the line argument of operator new.
#line 109
        resource->unknown08 = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIResource(resource->unknown00->getName());
        resource->unknown08->addRef();
        resource->unknown08->load(resource->unknown00, UIUtil::getResourceAllocator());
        continue;
      }
    }
    ++resource;
  }

  for (OrderInfo *it = unknown08.begin(); it != unknown08.end(); ++it) {
    if (it->unknown20 == nullptr) {
      it->unknown18->update();
      if (!it->unknown18->isValid()) {
        unknown08.erase(it);
        return;
      }
      if (it->unknown18->isReady()) {
        // __LINE__ must be 167 as in the original file: it is the line argument of operator new.
#line 167
        it->unknown20 = new (UIUtil::getProgAllocator(), 16, __FILE__, __LINE__) UIResource(it->unknown10);
        it->unknown20->addRef();
        it->unknown20->load(it->unknown18, UIUtil::getResourceAllocator());
      }
      continue;
    }
    if (it->unknown20->isLoading()) {
      continue;
    }
    if (it->unknown20->isValid()) {
      createRootObject(*it);
    }
    if (it->unknown28) {
      it->unknown18 = nullptr;
      it->unknown20 = nullptr;
    } else {
      if (it->unknown18 != nullptr) {
        delete it->unknown18;
        it->unknown18 = nullptr;
      }
      mm::mtl::safeRelease(it->unknown20);
    }
    unknown08.erase(it);
    return;
  }
}

bool UIObjFactory::isLoading() const {
  if (unknown08.size() != 0) {
    return true;
  }

  for (const PreloadResource *it = unknown30.begin(); it != unknown30.end(); ++it) {
    if (it->unknown08->isLoading()) {
      return true;
    }
  }
  return false;
}

} // namespace ui

template ui::UIObjFactory::OrderInfo *mm::mtl::Vector<ui::UIObjFactory::OrderInfo>::erase(ui::UIObjFactory::OrderInfo *);
