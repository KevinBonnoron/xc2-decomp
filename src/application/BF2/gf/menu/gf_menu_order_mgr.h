#pragma once
#include <stddef.h>

#include "mm_mtl/fixed_queue.h"
#include "mm_mtl/singleton.h"
#include "types.h"
#include "ui/event/ui_event_data.h"

namespace fw {
struct UpdateInfo;
} // namespace fw

namespace gf {

struct GfSetupParam;

enum {
  ORDER_UNKNOWN_1 = 1, // Inferred role: order of the zone telop; original enumerator name unknown.
  ORDER_UNKNOWN_2 = 2, // Inferred role: order of the location telop; original enumerator name unknown.
};

class GfMenuOrderMgr : public mm::mtl::PtrSingleton<GfMenuOrderMgr> {
public:
  // Inferred role: capacity of the queued orders; original name unknown.
  static const u32 LOG_UNKNOWN_20 = 20;

  struct sLog {
    // The members are assigned in the body: the game stores the event parameters in this order (0x71003ca7e4); a member initialiser list gives another store order.
    sLog() {
      m_eventData.unknown10 = 0;
      m_eventData.unknown14 = 0;
      m_eventData.unknown08 = 0;
      m_eventData.unknown0c = 0;
      unknown00 = 0;
      unknown04 = 0;
      unknown20 = 0;
    }
    sLog(int order, u32 handle, const ui::EventData &event) : unknown00(order), unknown04(handle), m_eventData(event) {}

    int unknown00;             // Inferred role: order; original member name unknown.
    u32 unknown04;             // Inferred role: object handle; original member name unknown.
    ui::EventData m_eventData; // Inferred role: object event; original member name unknown.
    int unknown20;             // Inferred role: priority; original member name unknown.
  };

  GfMenuOrderMgr(const GfSetupParam &param);
  ~GfMenuOrderMgr();
  void initialize(const GfSetupParam &param);
  static void build(const GfSetupParam &param);
  static void destroy();
  void finalize();
  static bool isInitialized();
  static void postUpdate(const fw::UpdateInfo &info);
  static void setOrder(int order, u32 handle, const ui::EventData &event);
  static void cancelOrder(int order);
  void cancelLogOrder(int order);
  static void finishOrder(int order);
  int getPrioOrder(int order);
  void pushLogOrder(const sLog &log);
  bool pickLogOrder(sLog &log);

  bool unknown08;                                      // Inferred role: initialized; original member name unknown.
  mm::mtl::FixedQueue<sLog, LOG_UNKNOWN_20> unknown10; // Inferred role: queued orders; original member name unknown.
  sLog m_sLog;                                         // Inferred role: current order; original member name unknown.
  int unknown368;                                      // Inferred role: current order running; original member name unknown.
};

static_assert(sizeof(GfMenuOrderMgr::sLog) == 0x28, "");
static_assert(offsetof(GfMenuOrderMgr, unknown08) == 0x08, "");
static_assert(offsetof(GfMenuOrderMgr, unknown10) == 0x10, "");
static_assert(offsetof(GfMenuOrderMgr, m_sLog) == 0x340, "");
static_assert(offsetof(GfMenuOrderMgr, unknown368) == 0x368, "");
static_assert(sizeof(GfMenuOrderMgr) == 0x370, "");

} // namespace gf
