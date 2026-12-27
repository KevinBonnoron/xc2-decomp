#pragma once
#include <stddef.h>

#include "gf/menu/call/gf_menu_call_context.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace mm {
struct Vec3;
}

namespace fw {
struct UpdateInfo;
}

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace btl {

class BattleCharacter;

class UIManager : public mm::mtl::PtrSingleton<UIManager> {
public:
  enum INPUT_TYPE {
    INPUT_TYPE_ARTS_PALETTE,
    INPUT_TYPE_BLADE_CHANGE,
    INPUT_TYPE_SPECIAL_GAUGE,
    INPUT_TYPE_REVERSE_PALETTE_0,
    INPUT_TYPE_REVERSE_PALETTE_1,
    INPUT_TYPE_REVERSE_PALETTE_2,
    INPUT_TYPE_REVERSE_PALETTE_3,
  };

  // Inferred role: the running elemental combo effect; original type name unknown. The game clears it as one object through a pointer to it.
  struct unknown001 {
    unknown001() : unknown00(nullptr), unknown08(0), unknown0c(0), unknown0d(false) {}

    // Inferred role: releases a canceled effect once it has ended; original name unknown.
    void unknown002() {
      if (unknown0d && (unknown00 == nullptr || unknown00->isTerm())) {
        mm::mtl::safeRelease(unknown00);
        unknown00 = nullptr;
        unknown08 = 0;
        unknown0c = 0;
        unknown0d = false;
      }
    }

    gf::GfMenuCallContext *unknown00; // Inferred role: context; original member name unknown.
    u32 unknown08;                    // Inferred role: id; original member name unknown.
    u8 unknown0c;                     // Inferred role: attribute; original member name unknown.
    bool unknown0d;                   // Inferred role: canceled; original member name unknown.
  };

  UIManager();
  ~UIManager();
  static void Create();
  void Initialize();
  static void Destroy();
  void Finalize();
  static void PreUpdate(const fw::UpdateInfo &updateInfo);
  void PreUpdateProc(const fw::UpdateInfo &updateInfo);
  static void Update(const fw::UpdateInfo &updateInfo);
  void UpdateProc(const fw::UpdateInfo &updateInfo);
  void UpdateMenuData(const fw::UpdateInfo &updateInfo);
  void UpdateElementalComboUI();
  void UpdateRescueUI();
  void UpdateTutorial(const fw::UpdateInfo &updateInfo);
  void ExitElementalComboDirectionUI(u32 id);
  void SetKakuseiData(bool isEnableKakusei, bool isKakusei, f32 kakuseiRestTimeRatio);
  void RegisterRescueUI(gf::GF_OBJ_HANDLE *handle);
  void DispChainUI(gf::GF_OBJ_HANDLE *handle);
  void DispElementalEffectUI(gf::GF_OBJ_HANDLE *handle, int caption);
  void NotifyInput(INPUT_TYPE type, int value);
  void NotifyMapChange();
  void DispUniteComboUI(const mm::Vec3 &position, int attribute, int combo);
  void DispUniteComboUI(int unknown00, int unknown04, u16 name0, u16 name1, u16 name2, u8 argument0, u8 argument1, u8 argument2);
  void DispBuffUI(const mm::Vec3 &position, int buff, bool flag);
  void DispSystemMessageUI(const BattleCharacter *character, int message, bool flag);
  void RegisterTutorial(u32 tutorial, f32 time, bool isRequest);
  u32 StartElementalComboDirectionUI(int attribute);
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  void setElemComboRoot(u32 index, u32 id, int attribute, u32 attributeFlags, int partyId, bool isAvailable);

  unknown001 unknown08; // Inferred role: element effect; original member name unknown.
  f32 unknown18;        // Inferred role: kakusei rest time ratio; original member name unknown.
  bool unknown1c;       // Inferred role: enable kakusei; original member name unknown.
  bool unknown1d;       // Inferred role: kakusei; original member name unknown.
  u8 _1e[0x20 - 0x1e];
  gf::GF_OBJ_HANDLE *unknown20; // Inferred role: rescue target; original member name unknown.
  bool unknown28;               // Inferred role: rescue window opened; original member name unknown.
  u8 _29[0x30 - 0x29];
  u32 unknown30;       // Inferred role: pending tutorial bit field; original member name unknown.
  f32 unknown34;       // Inferred role: tutorial display delay; original member name unknown.
  u32 unknown38;       // Inferred role: element effect sequence id; original member name unknown.
  u16 unknown3c[3];    // Inferred role: attribute bits of the blades of each driver; original member name unknown.
  u8 unknown42;        // Inferred role: Homura mode request; original member name unknown.
  u8 unknown43;        // Inferred role: element combo chosen for Homura or Hikari; original member name unknown.
  u16 unknown44_0 : 1; // Role and original member name unknown.
  u16 unknown44_1 : 1; // Role and original member name unknown.
  u16 unknown44_2 : 1; // Role and original member name unknown.
  u16 unknown44_3 : 1; // Inferred role: push reverse palette 0; original member name unknown.
  u16 unknown44_4 : 1; // Inferred role: push reverse palette 1; original member name unknown.
  u16 unknown44_5 : 1; // Inferred role: push reverse palette 2; original member name unknown.
  u16 unknown44_6 : 1; // Inferred role: push reverse palette 3; original member name unknown.
  u16 unknown44_7 : 1; // Inferred role: display battle UI; original member name unknown.
  u16 unknown45_0 : 1; // Inferred role: the arts palette accepts input; original member name unknown.
  u16 unknown45_1 : 1; // Role and original member name unknown.
  u16 unknown45_2 : 1; // Role and original member name unknown.
  u16 : 5;
};

static_assert(offsetof(UIManager, unknown08) == 0x08, "");
static_assert(offsetof(UIManager, unknown18) == 0x18, "");
static_assert(offsetof(UIManager, unknown1c) == 0x1c, "");
static_assert(offsetof(UIManager, unknown20) == 0x20, "");
static_assert(offsetof(UIManager, unknown28) == 0x28, "");
static_assert(offsetof(UIManager, unknown30) == 0x30, "");
static_assert(offsetof(UIManager, unknown34) == 0x34, "");
static_assert(offsetof(UIManager, unknown38) == 0x38, "");

} // namespace btl
