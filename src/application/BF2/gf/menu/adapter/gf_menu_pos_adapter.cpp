#include "gf/menu/adapter/gf_menu_pos_adapter.h"

#include "fw/fw_transform.h"
#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "gf/util/gf_util.h"
#include "mm_math/mm_quat.h"
#include "ui/ui_object_plugin.h"

namespace gf {

GfMenuPosAdapter::GfMenuPosAdapter(ui::UIObjectPlugin *plugin)
    : GfMenuAdapter(plugin, false, true), m_GF_OBJ_HANDLE(unknown020), unknown80(false), unknown81(false), unknown82(false), unknown84(0, 0), m_partyDriverConverter(nullptr) {}

GfMenuPosAdapter::~GfMenuPosAdapter() {
  if (m_partyDriverConverter != nullptr) {
    delete m_partyDriverConverter;
    m_partyDriverConverter = nullptr;
  }
}

GfMenuPosAdapter *GfMenuPosAdapter::create(u32 handle, GF_OBJ_HANDLE *objHandle, const MenuOffset *menuOffset) {
  PluginSetup setup;
  setup.unknown00 = unknown004_4;
  ui::UIObjectPlugin *plugin = createPlugin(handle, setup);
  if (plugin == nullptr) {
    return nullptr;
  }
  // __LINE__ must be 103 as in the original source: it is the line argument of operator new.
#line 103
  GfMenuPosAdapter *adapter = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfMenuPosAdapter(plugin);
  if (adapter != nullptr) {
    adapter->setup(objHandle, menuOffset);
    adapter->unknown70 = adapter->unknown40;
  }
  plugin->release();
  return adapter;
}

void GfMenuPosAdapter::setup(GF_OBJ_HANDLE *objHandle, const MenuOffset *menuOffset) {
  this->m_GF_OBJ_HANDLE = objHandle;
  unknown40 = mm::Vec3(0.0f, 0.0f, 0.0f);
  unknown50 = "";
  if (menuOffset != nullptr) {
    unknown40.x = menuOffset->unknown00.x;
    unknown40.y = menuOffset->unknown00.y;
    unknown40.z = menuOffset->unknown00.z;
    unknown70.x = menuOffset->unknown00.x;
    unknown70.y = menuOffset->unknown00.y;
    unknown70.z = menuOffset->unknown00.z;
    if (menuOffset->unknown10 != nullptr && menuOffset->unknown10[0] != '\0') {
      unknown50 = menuOffset->unknown10;
    }
  }
}

GfMenuPosAdapter *GfMenuPosAdapter::createDiffOffset(u32 handle, GF_OBJ_HANDLE *objHandle, const MenuOffset *menuOffset, u16 limitX, u16 limitY) {
  PluginSetup setup;
  setup.unknown00 = unknown004_6;
  ui::UIObjectPlugin *plugin = createPlugin(handle, setup);
  if (plugin == nullptr) {
    return nullptr;
  }
  // __LINE__ must be 131 as in the original source: it is the line argument of operator new.
#line 131
  GfMenuPosAdapter *adapter = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfMenuPosAdapter(plugin);
  if (adapter != nullptr) {
    adapter->setup(objHandle, menuOffset);
    adapter->unknown70 = adapter->unknown40;
    adapter->unknown82 = true;
    adapter->setOffsetLimit(limitX, limitY);
  }
  plugin->release();
  return adapter;
}

GfMenuPosAdapter *GfMenuPosAdapter::createFromPartyDriver(u32 handle, u8 partyIndex, const MenuOffset *menuOffset) {
  // __LINE__ must be 153 as in the original source: it is the line argument of operator new.
#line 153
  PartyDriverConverter *converter = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) PartyDriverConverter(partyIndex);
  GfMenuPosAdapter *adapter = create(handle, converter->getGfObjHandle(), menuOffset);
  adapter->m_partyDriverConverter = converter;
  return adapter;
}

GfMenuPosAdapter *GfMenuPosAdapter::createWorld(u32 handle, GF_OBJ_HANDLE *objHandle, const MenuOffset *menuOffset) {
  PluginSetup setup;
  setup.unknown00 = unknown004_5;
  ui::UIObjectPlugin *plugin = createPlugin(handle, setup);
  if (plugin == nullptr) {
    return nullptr;
  }
  // __LINE__ must be 175 as in the original source: it is the line argument of operator new.
#line 175
  GfMenuPosAdapter *adapter = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfMenuPosAdapter(plugin);
  if (adapter != nullptr) {
    adapter->setup(objHandle, menuOffset);
    adapter->unknown70 = adapter->unknown40;
    adapter->unknown80 = true;
  }
  plugin->release();
  return adapter;
}

GfMenuPosAdapter *GfMenuPosAdapter::createFixedPoint(u32 handle, const mm::Vec3 &pos, bool isWorld) {
  PluginSetup setup;
  setup.unknown00 = isWorld ? unknown004_5 : unknown004_4;
  ui::UIObjectPlugin *plugin = createPlugin(handle, setup);
  if (plugin == nullptr) {
    return nullptr;
  }
  // __LINE__ must be 210 as in the original source: it is the line argument of operator new.
#line 210
  GfMenuPosAdapter *adapter = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfMenuPosAdapter(plugin);
  if (adapter != nullptr) {
    adapter->setup(unknown020, nullptr);
    adapter->changeFixedPoint(pos);
    adapter->unknown80 = isWorld;
    adapter->unknown81 = true;
  }
  plugin->release();
  return adapter;
}

void GfMenuPosAdapter::changeReference(GF_OBJ_HANDLE *objHandle, const MenuOffset *menuOffset) { setup(objHandle, menuOffset); }

void GfMenuPosAdapter::changeFixedPoint(const mm::Vec3 &pos) { unknown70 = pos; }

void GfMenuPosAdapter::update(const fw::UpdateInfo &) {
  GF_OBJ_HANDLE *handle = m_partyDriverConverter == nullptr ? m_GF_OBJ_HANDLE : m_partyDriverConverter->getGfObjHandle();
  GfObjAcc acc(GfObjUtil::getObj(handle));
  bool isDisp;
  if (acc.isValid() && acc.isDisp(static_cast<OBJDISP>(0)) && acc.isValidTransform()) {
    mm::Vec3 offset = unknown40;
    mm::Vec3 rotated = acc.getWorldTransform().unknown10.rotate(offset);
    fw::Transform transform;
    if (unknown50.empty() || !acc.getBoneTransform(transform, unknown50.c_str())) {
      transform = acc.getWorldTransform();
    }
    rotated *= acc.getModelScale();
    unknown70 = rotated + transform.unknown00;
    isDisp = true;
  } else {
    isDisp = unknown81;
  }
  mm::Vec3 screenPos;
  bool isScreen = util::getScreenPos(screenPos, unknown70);
  screenPos.x += unknown84.x;
  screenPos.y += unknown84.y;
  bool isVisible = false;
  if (mm::isValidFloat(screenPos.x) && mm::isValidFloat(screenPos.y)) {
    isVisible = isDisp && isScreen;
    if (unknown82) {
      setOffsetTargetPos(mm::Pnt<s16>(screenPos.x, screenPos.y));
    } else {
      setPos(mm::Pnt<s16>(screenPos.x, screenPos.y));
    }
  }
  if (unknown80) {
    setPosWorld(unknown70);
  }
  if (!unknown82 && isPosScreenAdjust()) {
    setDisp(true);
  } else {
    setDisp(isVisible);
  }
}

GF_OBJ_HANDLE *GfMenuPosAdapter::PartyDriverConverter::getGfObjHandle() { return GfGameParty::getHandleDriver(partyIndex); }

} // namespace gf
