#pragma once
#include <stddef.h>

#include "framework/dynamics/dynamics_updater.h"
#include "framework/dynamics/force_calculator.h"
#include "gf/object/component/gf_component.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"

namespace fw {
class MessageObject;
} // namespace fw
namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm
namespace skd {
class CollisionObject;
class ResDynamics;
} // namespace skd

namespace gf {

class GfComDynamics : public GfComponent {
public:
  static mm::mtl::RTTI m_rtti;
  static const u32 COMPONENT_INDEX = 8;
  static const u32 ITERATION_UNKNOWN_6 = 6;   // Inferred role: iteration count default; original name unknown.
  static const u32 ITERATION_UNKNOWN_30 = 30; // Inferred role: iteration count max; original name unknown.

  enum {
    ASM_ATTRIBUTE_UNKNOWN_2 = 1 << 2, // Inferred role: asm attribute limit movement; original name unknown.
    ASM_ATTRIBUTE_UNKNOWN_6 = 1 << 6, // Inferred role: asm attribute max iteration; original name unknown.
  };

  // The factory helper at 0x71005a3510 takes a reference before replacing the pointer at +0x10; both it and 0x71005a3068 release that reference after setup.
  struct SetupInfo {
    const skd::ResDynamics *resDynamics;
    skd::CollisionObject *collisionObject;
    mm::mtl::IntrusivePtr<fw::ForceCalculator> forceCalculator;
    u32 iterationCount;
  };

  class ViewerListener {
  public:
    virtual void onWkStandbyLogout() {
      if (m_comDynamics != nullptr) {
        m_comDynamics->unknown100 = nullptr;
      }
    }

    GfComDynamics *m_comDynamics; // Inferred role: owner; original member name unknown.
  };

  bool recieveMessage(fw::MessageObject *sender, fw::Message &message) override;
  void procMsgActivateComponentDebugWindow(fw::MessageObject *sender, MsgDebugActivateComponentWindow &message);
  GfComDynamics();
  ~GfComDynamics() override;
  void setup(const SetupInfo &info);
  void applyAttribute();
  void cleanup();
  void changeLayer(u32 oldLayer, u32 newLayer) override;
  void resetMovement();
  u32 getSolverCount() const;
  const char *getSolverName(u32 index) const;
  u32 getSolverID(const char *name) const;
  void setSolverBlendWeight(u32 index, f32 weight);
  f32 getSolverBlendWeight(u32 index) const;
  const mm::mtl::RTTI *getRTTI() const override;

  fw::DynamicsUpdater unknown10;                        // Inferred role: updater; original member name unknown.
  fw::DynamicsColObjUpdater m_dynamicsColObjUpdater;    // Inferred role: col object updater; original member name unknown.
  mm::mtl::IntrusivePtr<fw::ForceCalculator> unknowne0; // Inferred role: force calculator; original member name unknown.
  u32 unknowne8;                                        // Inferred role: iteration count; original member name unknown.
  bool unknownec;                                       // Inferred role: max iteration; original member name unknown.
  ViewerListener m_viewerListener;                      // Inferred role: viewer listener; original member name unknown.
  void *unknown100;                                     // Inferred role: viewer; original member name unknown.
};

static_assert(offsetof(GfComDynamics::SetupInfo, forceCalculator) == 0x10, "");
static_assert(offsetof(GfComDynamics::SetupInfo, iterationCount) == 0x18, "");
static_assert(sizeof(GfComDynamics::SetupInfo) == 0x20, "");
static_assert(offsetof(GfComDynamics, unknown10) == 0x10, "");
static_assert(offsetof(GfComDynamics, m_dynamicsColObjUpdater) == 0xc0, "");
static_assert(offsetof(GfComDynamics, unknowne0) == 0xe0, "");
static_assert(offsetof(GfComDynamics, unknowne8) == 0xe8, "");
static_assert(offsetof(GfComDynamics, unknownec) == 0xec, "");
static_assert(offsetof(GfComDynamics, m_viewerListener) == 0xf0, "");
static_assert(offsetof(GfComDynamics, unknown100) == 0x100, "");

} // namespace gf
