#pragma once
#include "fw/fw_camera.h" // IWYU pragma: keep
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/singleton.h"
#include "types.h"
#include <stddef.h>

namespace fw {
struct UpdateInfo;
} // namespace fw

namespace gf {
struct GF_OBJ_HANDLE;
class GfArtsMovie;
class GfTrinityAttack;
struct GAME_VOICE_HANDLE;
} // namespace gf

namespace btl {

class SpAttackManager : public mm::mtl::PtrSingleton<SpAttackManager> {
public:
  enum MOVIE_STEP {
    MOVIE_STEP_NONE,
    MOVIE_STEP_WAIT_ANIMATION,
    MOVIE_STEP_CREATE,
    MOVIE_STEP_LOAD,
    MOVIE_STEP_PLAY,
    MOVIE_STEP_END,
  };

  struct PROC_DATA {
    PROC_DATA() : unknown00(nullptr), unknown08(nullptr) { Reset(); }
    void Reset();
    bool IsRegister(gf::GF_OBJ_HANDLE *handle) const;

    gf::GfArtsMovie *unknown00;          // Inferred role: movie; original member name unknown.
    gf::GfTrinityAttack *unknown08;      // Inferred role: trinity attack; original member name unknown.
    gf::GF_OBJ_HANDLE *unknown10;        // Inferred role: driver handle; original member name unknown.
    gf::GF_OBJ_HANDLE *unknown18;        // Inferred role: blade handle; original member name unknown.
    gf::GF_OBJ_HANDLE *unknown20;        // Inferred role: target handle; original member name unknown.
    gf::GAME_VOICE_HANDLE *unknown28[3]; // Inferred role: voices of the driver, blade and third character; original member name unknown.
    int unknown40;                       // Inferred role: step; original member name unknown.
    int unknown44;                       // Role and original member name unknown.
    u16 unknown48;                       // Role and original member name unknown.
    u16 unknown4a;                       // Role and original member name unknown.
    int unknown4c;                       // Role and original member name unknown.
    u8 unknown50;                        // Role and original member name unknown.
    s8 unknown51;                        // Role and original member name unknown.
    u8 unknown52;                        // Role and original member name unknown.
    u8 unknown53;                        // Inferred role: movie step; original member name unknown.
    struct unknown001 {
      u16 unknown54; // Role and original member name unknown.
      u16 unknown56; // Role and original member name unknown.
      u8 unknown58;  // Role and original member name unknown.
      u8 unknown59;  // Role and original member name unknown.
      u8 unknown5a;  // Inferred role: slot; original member name unknown.
      u8 unknown5b;  // Role and original member name unknown.
    };
    unknown001 unknown54; // Inferred role: the eight bytes Reset clears with one store; original member name unknown.
    u8 unknown5c_0 : 1;   // Role and original member name unknown.
    u8 unknown5c_1 : 1;   // Role and original member name unknown.
    u8 unknown5c_2 : 1;   // Inferred role: update attack data; original member name unknown.
    u8 unknown5c_3 : 1;   // Inferred role: last attack driver; original member name unknown.
    u8 unknown5c_4 : 1;   // Role and original member name unknown.
    u8 unknown5c_5 : 1;   // Role and original member name unknown.
    u8 unknown5c_6 : 1;   // Inferred role: display third character; original member name unknown.
    u8 : 1;
  };

  enum PROGRESS_ID {};

  SpAttackManager();
  ~SpAttackManager();
  static void Create();
  void Initialize();
  static void Destroy();
  void Finalize();
  void NotifyMapChange();
  void DeleteCamera(bool isFade);
  static void PreUpdate(const fw::UpdateInfo &updateInfo);
  void PreUpdateProc(const fw::UpdateInfo &updateInfo);
  static void Update(const fw::UpdateInfo &updateInfo);
  void UpdateProc(const fw::UpdateInfo &updateInfo);
  bool MirrorCopyProc(PROC_DATA &data);
  bool SeparatelyProc(PROC_DATA &data);
  void SlowProc(PROC_DATA &data, bool isEnd);
  bool MovieProc(PROC_DATA &data);
  void VoiceProc(PROC_DATA &data, bool isEnd);
  bool IsRegister(gf::GF_OBJ_HANDLE *handle) const;
  bool RegisterSpAttack(gf::GF_OBJ_HANDLE *driver, gf::GF_OBJ_HANDLE *blade, gf::GF_OBJ_HANDLE *target, bool isReturn, bool isUnknown);
  void NotifyProgress(gf::GF_OBJ_HANDLE *handle, PROGRESS_ID progress);
  void FinishUpdateAttackData(gf::GF_OBJ_HANDLE *handle);
  int GetSpAttackSlot(gf::GF_OBJ_HANDLE *handle) const;
  gf::GF_OBJ_HANDLE *GetTargetHandle(gf::GF_OBJ_HANDLE *handle) const;
  bool IsLastAttackDriver(gf::GF_OBJ_HANDLE *handle) const;
  bool IsTrinityAttack(gf::GF_OBJ_HANDLE *handle) const;
  bool IsDispThirdChr() const;
  bool IsMovie() const;

  const PROC_DATA *GetProcDataConst(gf::GF_OBJ_HANDLE *handle) const {
    int num = unknown208;
    for (int i = 0; i < num; i++) {
      if (unknown28[i].IsRegister(handle)) {
        return &unknown28[i];
      }
    }

    return nullptr;
  }

  mm::mtl::IntrusivePtr<fw::Camera> unknown08; // Inferred role: camera; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown10;                // Inferred role: driver handle; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown18;                // Inferred role: blade handle; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown20;                // Inferred role: target handle; original member name unknown.
  PROC_DATA unknown28[5];                      // Inferred role: procs; original member name unknown.
  int unknown208;                              // Inferred role: proc count; original member name unknown.
  f32 unknown20c;                              // Inferred role: fade out time; original member name unknown.
  u8 unknown210;                               // Inferred role: fade frame; original member name unknown.
};

static_assert(sizeof(SpAttackManager::PROC_DATA) == 0x60, "");
static_assert(offsetof(SpAttackManager::PROC_DATA, unknown40) == 0x40, "");
static_assert(offsetof(SpAttackManager::PROC_DATA, unknown53) == 0x53, "");
static_assert(offsetof(SpAttackManager::PROC_DATA, unknown54) == 0x54, "");
static_assert(offsetof(SpAttackManager::PROC_DATA::unknown001, unknown5a) == 0x6, "");
static_assert(offsetof(SpAttackManager, unknown08) == 0x8, "");
static_assert(offsetof(SpAttackManager, unknown28) == 0x28, "");
static_assert(offsetof(SpAttackManager, unknown10) == 0x10, "");
static_assert(offsetof(SpAttackManager, unknown208) == 0x208, "");
static_assert(offsetof(SpAttackManager, unknown20c) == 0x20c, "");
static_assert(offsetof(SpAttackManager, unknown210) == 0x210, "");
static_assert(sizeof(SpAttackManager) == 0x218, "");

} // namespace btl
