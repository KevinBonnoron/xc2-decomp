#pragma once
#include <stddef.h>

#include "battle/effect/effect_object.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
class EffectPack;
} // namespace fw

namespace gf {
struct GF_OBJ_HANDLE;
}

namespace btl {

struct ARTS_DATA;

constexpr int EFFECT_DATA_COUNT = 100;
constexpr int REGISTER_DATA_COUNT = 30;

class EffectManager : public mm::mtl::PtrSingleton<EffectManager> {
public:
  // Inferred role: an effect of a type other than 0 replaces the running effects of the same type.
  enum EXCLUSION_TYPE {
    EXCLUSION_TYPE_UNKNOWN_0,
  };

  struct PROC_DATA {
    u32 unknown00; // Inferred role: effect id; original member name unknown.
    int unknown04; // Inferred role: effect data index; original member name unknown.
  };

  struct REGISTER_PROC_DATA {
    u8 unknown00; // Inferred role: register data index; original member name unknown.
  };

  struct REGISTER_DATA {
    REGISTER_DATA() : unknownb2(false) {}

    mm::mtl::FixedVector<fw::EffectPack *, 8> unknown00; // Inferred role: effect packs; original member name unknown.
    gf::GF_OBJ_HANDLE *unknown48;                        // Inferred role: attacker; original member name unknown.
    gf::GF_OBJ_HANDLE *unknown50;                        // Inferred role: target; original member name unknown.
    mm::mtl::FixStr<32> unknown58;                       // Inferred role: effect name; original member name unknown.
    mm::Vec3 unknown80;                                  // Inferred role: position; original member name unknown.
    mm::Vec3 unknown90;                                  // Inferred role: rotation; original member name unknown.
    f32 unknowna0;                                       // Inferred role: interval; original member name unknown.
    f32 unknowna4;                                       // Inferred role: timer; original member name unknown.
    u32 unknowna8;                                       // Inferred role: attack id; original member name unknown.
    u8 unknownac;                                        // Inferred role: arts slot; original member name unknown.
    u8 unknownad;                                        // Inferred role: hit; original member name unknown.
    u8 unknownae;                                        // Inferred role: repeat count; original member name unknown.
    u8 unknownaf;                                        // Inferred role: repeats done; original member name unknown.
    u8 unknownb0;                                        // Inferred role: effects per repeat; original member name unknown.
    bool unknownb1;                                      // Inferred role: arts; original member name unknown.
    bool unknownb2;                                      // Inferred role: in use; original member name unknown.
  };

  struct EFFECT_DATA {
    EFFECT_DATA() : unknown261(false) {}

    EffectObject unknown00; // Inferred role: effect; original member name unknown.
    u8 unknown260;          // Inferred role: exclusion type; original member name unknown.
    bool unknown261;        // Inferred role: in use; original member name unknown.
    u8 _262[0x270 - 0x262];
  };

  EffectManager();
  virtual ~EffectManager() {}
  static void Create();
  void Initialize();
  static void Destroy();
  void Finalize();
  void NotifyMapChange();
  void DeleteAllEffect();
  EffectObject *GetEffect(u32 id);
  u32 CreateEffect(EXCLUSION_TYPE type);
  void CreateBullet(int slot, const ARTS_DATA &data, int hit, u32 attack, int attr, gf::GF_OBJ_HANDLE *attacker, gf::GF_OBJ_HANDLE *target, const mm::Vec3 &position, const mm::Vec3 &direction,
                    bool isFinish);
  bool IsExistChrHitEffect(gf::GF_OBJ_HANDLE *handle) const;
  void RegisterCreateEffect(mm::mtl::FixedVector<fw::EffectPack *, 8> &packs, const char *name, const mm::Vec3 &position, const mm::Vec3 &scale, f32 interval, int count, int num,
                            gf::GF_OBJ_HANDLE *target, int artsSlot, int hit, bool isArts, u32 attackId);
  static void PreUpdate(const fw::UpdateInfo &updateInfo);
  void PreUpdateProc(const fw::UpdateInfo &updateInfo);
  static void Update(const fw::UpdateInfo &updateInfo);
  void UpdateProc(const fw::UpdateInfo &updateInfo);
  int GetFreeDataIndex() const;
  void CreateCircleEffect(int circleId, gf::GF_OBJ_HANDLE *attacker, gf::GF_OBJ_HANDLE *target);

  u8 _08[0x10 - 0x08];
  EFFECT_DATA unknown10[EFFECT_DATA_COUNT];                                 // Inferred role: effects; original member name unknown.
  mm::mtl::FixedList<PROC_DATA, EFFECT_DATA_COUNT> unknownf3d0;             // Inferred role: effects in use; original member name unknown.
  REGISTER_DATA unknownf900[REGISTER_DATA_COUNT];                           // Inferred role: registered effects; original member name unknown.
  mm::mtl::FixedList<REGISTER_PROC_DATA, REGISTER_DATA_COUNT> unknown10f80; // Inferred role: registers in use; original member name unknown.
  u32 unknown11024;                                                         // Inferred role: id of the next effect; original member name unknown.
  u8 _11028[0x11030 - 0x11028];
};

static_assert(sizeof(EffectManager::EFFECT_DATA) == 0x270, "");
static_assert(sizeof(EffectManager::REGISTER_DATA) == 0xc0, "");
static_assert(offsetof(EffectManager, unknownf900) == 0xf900, "");
static_assert(offsetof(EffectManager, unknown10) == 0x10, "");
static_assert(offsetof(EffectManager, unknownf3d0) == 0xf3d0, "");
static_assert(offsetof(EffectManager, unknown10f80) == 0x10f80, "");
static_assert(sizeof(EffectManager) == 0x11030, "");

} // namespace btl
