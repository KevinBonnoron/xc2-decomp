// Original file name from the game string C:/Monolithsoft/BF2/prog/application/BF2/gf/camera/plugin/gf_camera_plugin_ship_roll.cpp.
#include "gf/camera/plugin/gf_camera_plugin_ship_roll.h"

#include <math.h>

#include "framework/framework.h"
#include "framework/memory/framework_memory.h"
#include "fw/fw_param_manager.h"
#include "gf/camera/gf_camera_player.h"
#include "gf/game/gf_game_manager.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/rtti.h"

namespace gf {

// Inferred role: the plugin pushed on the camera layer; no game symbol, original name unknown.
static mm::mtl::IntrusivePtr<fw::CameraPlugin> unknown001;

// Inferred role: ship roll part of the player camera parameters; original type name unknown.
// Layout from ShipRollPlugin::update (1.0.0: 0x71001e5440), which reads the flags at 0x65 and the six values from 0x6c.
struct unknown002 {
  u8 _00[0x65 - 0x00];
  u8 unknown65; // Inferred role: flags, bit 0 selects the sine motion and bit 1 the random amplitude; original member name unknown.
  u8 _66[0x6c - 0x66];
  f32 unknown6c; // Inferred role: smallest roll amplitude in degrees; original member name unknown.
  f32 unknown70; // Inferred role: roll amplitude in degrees; original member name unknown.
  f32 unknown74; // Inferred role: roll speed in degrees; original member name unknown.
  f32 unknown78; // Inferred role: smallest pitch amplitude; original member name unknown.
  f32 unknown7c; // Inferred role: pitch amplitude; original member name unknown.
  f32 unknown80; // Inferred role: pitch speed; original member name unknown.
};

static_assert(offsetof(unknown002, unknown65) == 0x65, "");
static_assert(offsetof(unknown002, unknown6c) == 0x6c, "");
static_assert(offsetof(unknown002, unknown80) == 0x80, "");
static_assert(sizeof(unknown002) == 0x84, "");

ShipRollPlugin::ShipRollPlugin() : unknown20(0.0f), unknown24(0.0f) {}

ShipRollPlugin::~ShipRollPlugin() {}

// The roll amplitude choice (random between unknown6c and unknown70 with the flag, else unknown70) is written out three times: a helper called from the three places gives 200 instructions against
// the game's 201.
void ShipRollPlugin::update(fw::Camera *camera) {
  if (GfGameManager::isPlayerCameraPause() || camera == nullptr) {
    return;
  }

  PlayerCamera *player = mm::mtl::dynamicCast<PlayerCamera>(camera);
  if (player == nullptr) {
    return;
  }

  const unknown002 *param = player->m_paramAdapter.get<unknown002>();
  if ((param->unknown65 & 1) != 0) {
    if (unknown28.unknown09) {
      unknown28.unknown00 = param->unknown74 + unknown28.unknown00;
      if (unknown28.unknown00 > 360.0f) {
        unknown28.unknown00 -= 360.0f;
        if ((param->unknown65 & 2) != 0) {
          unknown28.unknown04 = ml::mtRandf1(param->unknown6c, param->unknown70);
        } else {
          unknown28.unknown04 = param->unknown70;
        }
      }
      unknown20 = unknown28.unknown04 * sinf(unknown28.unknown00 * mm::DEG_TO_RAD) * mm::DEG_TO_RAD;
    } else {
      unknown28.unknown00 = 0.0f;
      unknown20 = 0.0f;
      unknown28.unknown04 = param->unknown70;
    }

    if (unknown34.unknown09) {
      unknown34.unknown00 = param->unknown80 + unknown34.unknown00;
      if (unknown34.unknown00 > 360.0f) {
        unknown34.unknown00 -= 360.0f;
        if ((param->unknown65 & 2) != 0) {
          unknown34.unknown04 = ml::mtRandf1(param->unknown78, param->unknown7c);
        } else {
          unknown34.unknown04 = param->unknown7c;
        }
      }
      unknown24 = unknown34.unknown04 * sinf(unknown34.unknown00 * mm::DEG_TO_RAD);
    } else {
      unknown34.unknown00 = 0.0f;
      unknown24 = 0.0f;
      unknown34.unknown04 = param->unknown7c;
    }
  } else {
    unknown28.unknown00 = 0.0f;
    unknown34.unknown00 = 0.0f;
    if (unknown28.unknown09) {
      if (unknown28.unknown08) {
        unknown20 -= param->unknown74 * mm::DEG_TO_RAD;
        if (unknown20 < -unknown28.unknown04 * mm::DEG_TO_RAD) {
          unknown28.unknown08 = false;
          if ((param->unknown65 & 2) != 0) {
            unknown28.unknown04 = ml::mtRandf1(param->unknown6c, param->unknown70);
          } else {
            unknown28.unknown04 = param->unknown70;
          }
        }
      } else {
        unknown20 += param->unknown74 * mm::DEG_TO_RAD;
        if (unknown28.unknown04 * mm::DEG_TO_RAD < unknown20) {
          unknown28.unknown08 = true;
          if ((param->unknown65 & 2) != 0) {
            unknown28.unknown04 = ml::mtRandf1(param->unknown6c, param->unknown70);
          } else {
            unknown28.unknown04 = param->unknown70;
          }
        }
      }
    } else {
      unknown20 = 0.0f;
      unknown28.unknown04 = param->unknown70;
    }

    if (unknown34.unknown09) {
      if (unknown34.unknown08) {
        unknown24 -= param->unknown80;
        if (unknown24 < -unknown34.unknown04) {
          unknown34.unknown08 = false;
          if ((param->unknown65 & 2) != 0) {
            unknown34.unknown04 = ml::mtRandf1() * (param->unknown7c - param->unknown78) + param->unknown78;
          } else {
            unknown34.unknown04 = param->unknown7c;
          }
        }
      } else {
        unknown24 = param->unknown80 + unknown24;
        if (unknown34.unknown04 < unknown24) {
          unknown34.unknown08 = true;
          if ((param->unknown65 & 2) != 0) {
            unknown34.unknown04 = ml::mtRandf1() * (param->unknown7c - param->unknown78) + param->unknown78;
          } else {
            unknown34.unknown04 = param->unknown7c;
          }
        }
      }
    } else {
      unknown24 = 0.0f;
      unknown34.unknown04 = param->unknown7c;
    }
  }

  camera->unknown40.y += unknown24;
  camera->unknown50.y += unknown24;
  camera->unknowna4 = unknown20;
  camera->updateViewMatrix();
}

void ShipRollPlugin::setEnable(bool isRoll, bool isPitch) {
  const bool isEnable = isRoll || isPitch;
  if (unknown001.get() != nullptr) {
    if (!isEnable) {
      fw::CameraManager::get()->unknown20[0].popPlugin(unknown001);
      unknown001 = nullptr;
    }
  } else if (isEnable) {
    // __LINE__ must be 204 as in the original file: it is the line argument of operator new.
#line 204
    unknown001 = new (fw::Framework::getAllocator(), 16, __FILE__, __LINE__) ShipRollPlugin();
    fw::CameraManager::get()->unknown20[0].pushPlugin(unknown001);
  }
  if (isEnable) {
    static_cast<ShipRollPlugin *>(unknown001.get())->unknown28.unknown09 = isRoll;
    static_cast<ShipRollPlugin *>(unknown001.get())->unknown34.unknown09 = isPitch;
  }
}

bool ShipRollPlugin::isRollEnable() {
  if (unknown001.get() != nullptr) {
    return static_cast<ShipRollPlugin *>(unknown001.get())->unknown28.unknown09;
  }
  return false;
}

bool ShipRollPlugin::isPitchEnable() {
  if (unknown001.get() != nullptr) {
    return static_cast<ShipRollPlugin *>(unknown001.get())->unknown34.unknown09;
  }
  return false;
}

} // namespace gf
