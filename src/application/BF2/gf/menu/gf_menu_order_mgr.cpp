// Original file name from the game string C:/Monolithsoft/BF2/prog/application/BF2/gf/menu/gf_menu_order_mgr.cpp.
#include "gf/menu/gf_menu_order_mgr.h"

#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_manager.h"
#include "gf/menu/gf_menu_str_linker.h"
#include "ui/ui_manager.h"

namespace gf {

// Inferred role: order and its priority; original type name unknown.
struct unknown001 {
  int unknown00; // Inferred role: order; original member name unknown.
  int unknown04; // Inferred role: priority; original member name unknown.
};

// Inferred role: priority of each order; original table name unknown.
static const unknown001 unknown003[] = {{ORDER_UNKNOWN_1, 6}, {ORDER_UNKNOWN_2, 5}};
// Inferred role: number of entries of the priority table; original name unknown.
constexpr u32 unknown004 = ARRAY_COUNT(unknown003);

void GfMenuOrderMgr::initialize(const GfSetupParam &) {
  unknown08 = true;
  unknown10.clear();
}

GfMenuOrderMgr::GfMenuOrderMgr(const GfSetupParam &param) : unknown368(0) { initialize(param); }

GfMenuOrderMgr::~GfMenuOrderMgr() {}

void GfMenuOrderMgr::build(const GfSetupParam &param) {
  // __LINE__ must be 64 as in the original file: it is the line argument of operator new.
#line 64
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfMenuOrderMgr(param);
}

void GfMenuOrderMgr::destroy() {
  GfMenuOrderMgr *manager = get();
  manager->finalize();
  delete manager;
}

void GfMenuOrderMgr::finalize() { unknown08 = false; }

bool GfMenuOrderMgr::isInitialized() {
  if (get() != nullptr) {
    return get()->unknown08;
  }
  return false;
}

void GfMenuOrderMgr::postUpdate(const fw::UpdateInfo &) {
  GfMenuOrderMgr *manager = get();
  if (manager != nullptr && manager->unknown368 == 0) {
    if (manager->pickLogOrder(manager->m_sLog)) {
      ui::UIManager::get()->requestObjectEvent(manager->m_sLog.unknown04, manager->m_sLog.m_eventData, 0.0f);
      manager->unknown368 = 1;
    }
  }
}

int GfMenuOrderMgr::getPrioOrder(int order) {
  for (u32 i = 0; i < unknown004; i++) {
    if (unknown003[i].unknown00 == order) {
      return unknown003[i].unknown04;
    }
  }
  return 0;
}

void GfMenuOrderMgr::setOrder(int order, u32 handle, const ui::EventData &event) {
  sLog log(order, handle, event);
  log.unknown20 = get()->getPrioOrder(order);
  get()->pushLogOrder(log);
}

void GfMenuOrderMgr::pushLogOrder(const sLog &log) {
  if (!unknown10.full()) {
    for (mm::mtl::FixedQueue<sLog, LOG_UNKNOWN_20>::iterator it = unknown10.begin(); it != unknown10.end(); ++it) {
      if ((*it).unknown00 == log.unknown00 && (*it).unknown00 == ORDER_UNKNOWN_2 && (*it).m_eventData.unknown14 == 0) {
        *it = log;
        return;
      }
      if ((*it).unknown20 < log.unknown20) {
        unknown10.insert(it, log);
        return;
      }
    }
    unknown10.push(log);
  }
}

void GfMenuOrderMgr::cancelOrder(int order) { get()->cancelLogOrder(order); }

void GfMenuOrderMgr::cancelLogOrder(int order) {
  unknown10.remove_if([&](const sLog &log) {
    // The last parameter is read through the array view: the game reaches it from the address of the first one (0x71003cac14).
    if (order == ORDER_UNKNOWN_2 && log.unknown00 == order && log.m_eventData.unknown08_params[3] == 0) {
      GfMenuCallManager::get()->m_menuStrLinker.delString(log.m_eventData.unknown08);
      return true;
    }
    return false;
  });
}

void GfMenuOrderMgr::finishOrder(int order) {
  if (get()->m_sLog.unknown00 == order) {
    get()->unknown368 = 0;
  }
}

bool GfMenuOrderMgr::pickLogOrder(sLog &log) {
  if (!unknown10.empty()) {
    unknown10.unknown002(log);
    return true;
  }
  log.unknown00 = 0;
  log.unknown04 = 0;
  log.unknown20 = 0;
  return false;
}

} // namespace gf

template mm::mtl::PtrSingleton<gf::GfMenuOrderMgr>::~PtrSingleton();
