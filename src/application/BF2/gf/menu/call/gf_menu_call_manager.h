#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_str_linker.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
} // namespace fw
namespace ui {
struct EventData;
class UIStr;
} // namespace ui

namespace gf {

class GfMenuCallContext;
struct GfSetupParam;

class GfMenuCallManager : public mm::mtl::PtrSingleton<GfMenuCallManager> {
public:
  // Inferred role: number of calls; original name unknown.
  static const u32 CALL_UNKNOWN_135 = 135;
  // Inferred role: capacity of the call contexts; original name unknown.
  static const u32 CONTEXT_UNKNOWN_256 = 256;

  // Inferred role: call info; original type name unknown.
  struct unknown001 {
    GfMenuCallContext *m_menuCallContext; // Inferred role: context; original member name unknown.
    u32 unknown08;                        // Inferred role: handler; original member name unknown.
  };

  GfMenuCallManager(const GfSetupParam &param);
  void reset();
  ~GfMenuCallManager() override;
  bool canCall(u32 call) const;
  static void build(const GfSetupParam &param);
  static void destroy();
  static bool isInitialized();
  static void postUpdate(const fw::UpdateInfo &info);
  // Declaration only; static: GfMenuManager::reciveEvent tail calls it (1.0.0 0x71003c4d2c) with the event in x0 and the handle in w1, with no instance.
  static void reciveUIEvent(const ui::EventData &event, u32 handle);
  void attachCall(u32 call, u32 object);
  void detachCall(u32 call);
  u32 getAttachedObject(u32 call);
  u16 registString(const ui::UIStr &string);
  void releaseString(u16 id);
  const ui::UIStr &getString(u16 id);
  void startCallContext(GfMenuCallContext *context, u32 menu, u32 object);
  void nextCallContext(GfMenuCallContext *context, u32 menu);
  void setCallContextEventHandler(GfMenuCallContext *context, u32 handler);

  u32 unknown08[CALL_UNKNOWN_135];                                   // Inferred role: calls; original member name unknown.
  GfMenuStrLinker m_menuStrLinker;                                   // Inferred role: str linker; original member name unknown.
  mm::mtl::FixedVector<unknown001, CONTEXT_UNKNOWN_256> unknown1108; // Inferred role: contexts; original member name unknown.
};

static_assert(offsetof(GfMenuCallManager, unknown08) == 0x08, "");
static_assert(offsetof(GfMenuCallManager, m_menuStrLinker) == 0x228, "");
static_assert(offsetof(GfMenuCallManager, unknown1108) == 0x1108, "");
static_assert(sizeof(GfMenuCallManager) == 0x2110, "");

} // namespace gf
