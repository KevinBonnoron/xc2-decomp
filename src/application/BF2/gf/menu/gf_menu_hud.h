#pragma once
#include <stddef.h>

#include "mm_mtl/delegate.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
} // namespace fw

namespace ui {
struct EventData;
} // namespace ui

namespace gf {

struct GfSetupParam;

class GfMenuHUD : public mm::mtl::PtrSingleton<GfMenuHUD> {
public:
  // Inferred role: capacity of the layers; original name unknown.
  static const u32 LAYER_UNKNOWN_8 = 8;

  // Inferred role: a layer of the HUD; original name unknown. A class type, not a plain u32: sceneChangeStart (0x71003bd3b4) tests
  // `begin() != end()` as `size << 2`, while the compiler reduces it to the size when the element is the storage word itself.
  struct unknown001 {
    u32 unknown00; // Inferred role: layer id; original member name unknown.
  };

  GfMenuHUD(const GfSetupParam &param);
  void initialize(const GfSetupParam &param);
  ~GfMenuHUD() override;
  static bool isDisp();
  static void build(const GfSetupParam &param);
  static void destroy();
  void finalize();
  static bool isInitialized();
  static void postUpdate(const fw::UpdateInfo &info);
  // Static: GfMenuManager::reciveEvent (1.0.0 0x71003c4d04) passes the event in x0 and the handle in w1, with no instance.
  static void reciveUIEvent(const ui::EventData &event, u32 handle);
  static void changeScene(u32 scene);
  void sceneChangeStart();
  static u32 getSceneID();
  void systemStart();
  void sceneWaitChange();
  void sceneUpdateField();
  void sceneUpdateBattle();
  void sceneUpdateEvent();
  void sceneUpdateFullscreen();
  void systemWait();
  void systemUpdate();

  bool m_initialized;                                          // Inferred role: initialized; named after the game accessor gf::GfMenuHUD::isInitialized.
  u32 unknown0c;                                               // Inferred role: scene id; original member name unknown.
  u32 unknown10;                                               // Inferred role: next scene id; original member name unknown.
  mm::mtl::FixedVector<unknown001, LAYER_UNKNOWN_8> unknown18; // Inferred role: layers; original member name unknown.
  mm::mtl::Delegate<void()> unknown40;                         // Inferred role: system updater; original member name unknown.
  mm::mtl::Delegate<void()> unknown60;                         // Inferred role: scene updater; original member name unknown.
};

static_assert(offsetof(GfMenuHUD, m_initialized) == 0x08, "");
static_assert(offsetof(GfMenuHUD, unknown0c) == 0x0c, "");
static_assert(offsetof(GfMenuHUD, unknown10) == 0x10, "");
static_assert(offsetof(GfMenuHUD, unknown18) == 0x18, "");
static_assert(offsetof(GfMenuHUD, unknown40) == 0x40, "");
static_assert(offsetof(GfMenuHUD, unknown60) == 0x60, "");
static_assert(sizeof(GfMenuHUD) == 0x80, "");

} // namespace gf
