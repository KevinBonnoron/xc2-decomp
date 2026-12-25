#pragma once
#include <stddef.h>

#include "fw/fw_camera.h"
#include "types.h"

namespace gf {

class ShipRollPlugin : public fw::CameraPlugin {
public:
  // Inferred role: the swing of one axis; original type name unknown.
  struct unknown003 {
    unknown003() : unknown00(0.0f), unknown04(0.0f), unknown08(false), unknown09(false) {}

    f32 unknown00;  // Inferred role: cycle angle; original member name unknown.
    f32 unknown04;  // Inferred role: amplitude; original member name unknown.
    bool unknown08; // Inferred role: goes back; original member name unknown.
    bool unknown09; // Inferred role: enabled, read by isRollEnable and isPitchEnable (two accessors, so no accessor name); original member name unknown.
  };

  ShipRollPlugin();
  ~ShipRollPlugin() override;
  virtual void update(fw::Camera *camera);
  static void setEnable(bool isRoll, bool isPitch);
  static bool isRollEnable();
  static bool isPitchEnable();

  f32 unknown20;        // Inferred role: roll angle; original member name unknown.
  f32 unknown24;        // Inferred role: pitch angle; original member name unknown.
  unknown003 unknown28; // Inferred role: roll; original member name unknown.
  unknown003 unknown34; // Inferred role: pitch; original member name unknown.
};

static_assert(offsetof(ShipRollPlugin, unknown20) == 0x20, "");
static_assert(offsetof(ShipRollPlugin, unknown28) == 0x28, "");
static_assert(offsetof(ShipRollPlugin, unknown34) == 0x34, "");
static_assert(sizeof(ShipRollPlugin) == 0x40, "");

} // namespace gf
