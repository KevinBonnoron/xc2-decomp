#include "gf/game/gf_game_dead_camera.h"

#include "fw/fw_camera.h"
#include "gf/game/gf_game_fall_dead_camera.h"
#include "gf/gf_allocator.h"

namespace gf {

GfDeadCamera::GfDeadCamera(GfPlayerDead dead) : unknown00(nullptr) {
  if (dead == PLAYER_DEAD_UNKNOWN_4) {
    // __LINE__ must be 38 as in the original file: it is the line argument of operator new (0x7100314324).
#line 38
    unknown00 = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfGameFallDeadCamera();
  }
  if (unknown00.get() != nullptr) {
    if (fw::CameraManager::get() != nullptr) {
      fw::CameraManager::get()->unknown20[0].push(unknown00, 0.0f);
    }
  }
}

GfDeadCamera::~GfDeadCamera() {
  if (unknown00.get() != nullptr) {
    if (fw::CameraManager::get() != nullptr) {
      fw::CameraManager::get()->unknown20[0].pop(unknown00, 0.0f);
    }
    unknown00 = nullptr;
  }
}

} // namespace gf

// One game unit with gf_game_fall_dead_camera.cpp. Evidence: the constructor above (0x71003142f4) inlines the constructor of GfGameFallDeadCamera (the `fw::Camera` call with 55, the vtable
// store and the copy of Vec3::zero at 0x7100314338-0x7100314368), which clang can only do with that body in the same translation unit, and the functions of GfGameFallDeadCamera
// (0x7100314504 to 0x71003145fc, standalone constructor included) follow ~GfDeadCamera (0x7100314414) with no gap, as the include order below puts them.
#include "gf/game/gf_game_fall_dead_camera.cpp"
