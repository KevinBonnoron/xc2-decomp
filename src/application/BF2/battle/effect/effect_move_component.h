#pragma once
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "types.h"
#include <stddef.h>

namespace fw {
struct UpdateInfo;
}

namespace gf {
struct GF_OBJ_HANDLE;
}

namespace btl {

class EffectMoveComponent {
public:
  enum MOVE_TYPE {
    MOVE_TYPE_NONE,
    MOVE_TYPE_NORMAL,
    MOVE_TYPE_PARABOLA,
    MOVE_TYPE_HOMING,
    MOVE_TYPE_BOUNCE,
    MOVE_TYPE_LINK_OBJ,
    MOVE_TYPE_UP,
  };

  // Layout from the loads of EffectMoveComponent::Initialize(const MOVE_PARAM &), which reads the up, homing and link views;
  // ReboundUp, ReturnLinkObj and StartAdditionalAttack use the up, link and parabola views; no compiled code uses the
  // homing view yet. The builders (CreateBullet, ReboundUp, ReturnLinkObj, EndProc,
  // StartAdditionalAttack) open by zeroing +0x1c and +0x38, which the constructor does.
  // The value of one end condition: EffectMoveComponent::IsEnd (0x710007ca84) loads it before it switches on the bit of the flag
  // and reads it as a character id for bit 0 and as a number for the other bits.
  union END_PARAM {
    int unknown00_0; // Inferred role: character id; original member name unknown.
    f32 unknown00_1; // Inferred role: limit; original member name unknown.
  };

  // Inferred role: the end conditions, copied as a whole by Initialize; original name unknown.
  struct END_PARAM_LIST {
    END_PARAM unknown00[6]; // Inferred role: end parameters; original member name unknown.
  };

  struct MOVE_PARAM {
    MOVE_PARAM() : unknown1c(0.0f), unknown38(0) {}

    // Inferred role: ends at the character; original name unknown.
    void unknown001(int characterId) {
      unknown38 |= 0x1;
      unknown20.unknown00[0].unknown00_0 = characterId;
    }
    // Inferred role: ends after a distance; original name unknown.
    void unknown002(f32 distance) {
      unknown38 |= 0x2;
      unknown20.unknown00[1].unknown00_1 = distance;
    }
    // Inferred role: ends after a distance on the XZ plane; original name unknown.
    void unknown003(f32 distance) {
      unknown38 |= 0x4;
      unknown20.unknown00[2].unknown00_1 = distance;
    }
    // Inferred role: ends after a time; original name unknown.
    void unknown004(f32 time) {
      unknown38 |= 0x10;
      unknown20.unknown00[4].unknown00_1 = time;
    }
    // Inferred role: ends within a distance of the target; original name unknown.
    void unknown005(f32 distance) {
      unknown38 |= 0x20;
      unknown20.unknown00[5].unknown00_1 = distance;
    }

    mm::Vec3 unknown00;       // Inferred role: direction; original member name unknown.
    f32 unknown10;            // Inferred role: speed; original member name unknown.
    f32 unknown14;            // Inferred role: speed max; original member name unknown.
    f32 unknown18;            // Inferred role: acceleration; original member name unknown.
    f32 unknown1c;            // Inferred role: acceleration delay; original member name unknown.
    END_PARAM_LIST unknown20; // Inferred role: end conditions; original member name unknown.
    u8 unknown38;             // Inferred role: end flags; original member name unknown.
    u8 unknown39;             // Inferred role: move type; original member name unknown.
    union {
      struct {
        gf::GF_OBJ_HANDLE *unknown40; // Inferred role: handle; original member name unknown.
        f32 unknown48[3];             // Inferred role: target; original member name unknown.
        f32 unknown54;                // Inferred role: start time; original member name unknown.
        f32 unknown58;                // Inferred role: turn speed; original member name unknown.
        f32 unknown5c;                // Inferred role: turn speed max; original member name unknown.
        f32 unknown60;                // Inferred role: turn acceleration; original member name unknown.
      } unknown40_0;                  // Inferred role: homing move parameters; original member name unknown.
      struct {
        gf::GF_OBJ_HANDLE *unknown40; // Inferred role: handle; original member name unknown.
        const char *unknown48;        // Inferred role: bone name; original member name unknown.
        mm::Vec3NA unknown50;         // Inferred role: offset; original member name unknown.
        f32 unknown5c;                // Inferred role: time; original member name unknown.
      } unknown40_1;                  // Inferred role: link object parameters; original member name unknown.
      f32 unknown40_2;                // Inferred role: time of the up move; original member name unknown.
      struct {
        mm::Vec3NA unknown40; // Inferred role: start position; original member name unknown.
        mm::Vec3NA unknown4c; // Inferred role: target position; original member name unknown.
      } unknown40_3;          // Inferred role: parabola move parameters; original member name unknown.
    };
  };

  EffectMoveComponent();
  // Inferred role: move type; original name unknown.
  u8 unknown006() const { return unknowna5; }
  void Initialize();
  void Initialize(const MOVE_PARAM &param);
  f32 CalcFakeGravity(const mm::Vec3 &position, const mm::Vec3 &target, f32 time) const;
  void SetGravity(f32 gravity);
  bool IsEnd(const mm::Vec3 &previous, mm::Vec3 &position, f32 time) const;
  void UpdateNormal(f32 time, f32 frame, const mm::Vec3 &position);
  void UpdateHoming(f32 time, f32 frame, const mm::Vec3 &position);
  void UpdateBounce(f32 time, f32 frame, const mm::Vec3 &position);
  void UpdateLinkObj(f32 time, f32 frame, const mm::Vec3 &position);
  void UpdateUp(f32 time, f32 frame, const mm::Vec3 &position);
  void Update(const fw::UpdateInfo &updateInfo, const mm::Vec3 &position);

  static void (EffectMoveComponent::*const m_apUpdateFuncList[])(f32 time, f32 frame, const mm::Vec3 &position);

  union {
    struct {
      gf::GF_OBJ_HANDLE *unknown00; // Inferred role: handle; original member name unknown.
      mm::Vec3NA unknown08;         // Inferred role: target position; original member name unknown.
      mm::Vec3NA unknown14;         // Inferred role: way position; original member name unknown.
      f32 unknown20;                // Inferred role: start time; original member name unknown.
      f32 unknown24;                // Inferred role: time; original member name unknown.
      f32 unknown28;                // Inferred role: wait time; original member name unknown.
      f32 unknown2c;                // Inferred role: way time; original member name unknown.
      f32 unknown30;                // Inferred role: turn speed; original member name unknown.
      f32 unknown34;                // Inferred role: turn speed max; original member name unknown.
      f32 unknown38;                // Inferred role: turn acceleration; original member name unknown.
      bool unknown3c;               // Inferred role: far flag; original member name unknown.
    } unknown00_0;                  // Inferred role: homing move parameters; original member name unknown.
    struct {
      gf::GF_OBJ_HANDLE *unknown00; // Inferred role: handle; original member name unknown.
      const char *unknown08;        // Inferred role: bone name; original member name unknown.
      f32 unknown10;                // Inferred role: time; original member name unknown.
    } unknown00_1;                  // Inferred role: link object parameters; original member name unknown.
    struct {
      f32 unknown00; // Inferred role: time; original member name unknown.
    } unknown00_2;   // Inferred role: up move parameters; original member name unknown.
  };
  mm::Vec3 unknown40;               // Inferred role: move; original member name unknown.
  mm::Vec3 unknown50;               // Inferred role: direction; original member name unknown.
  f32 unknown60;                    // Inferred role: time; original member name unknown.
  f32 unknown64;                    // Inferred role: distance; original member name unknown.
  f32 unknown68;                    // Inferred role: distance XZ; original member name unknown.
  f32 unknown6c;                    // Inferred role: speed; original member name unknown.
  f32 unknown70;                    // Inferred role: speed max; original member name unknown.
  f32 unknown74;                    // Inferred role: speed rate; original member name unknown.
  f32 unknown78;                    // Inferred role: acceleration; original member name unknown.
  f32 unknown7c;                    // Inferred role: acceleration delay; original member name unknown.
  f32 unknown80;                    // Inferred role: acceleration time; original member name unknown.
  f32 unknown84;                    // Inferred role: gravity; original member name unknown.
  f32 unknown88;                    // Inferred role: gravity time; original member name unknown.
  mutable END_PARAM_LIST unknown8c; // Inferred role: end conditions; original member name unknown.
  u8 unknowna4[1];                  // Inferred role: end flags; original member name unknown.
  u8 unknowna5;                     // Inferred role: move type; original member name unknown.
};

static_assert(sizeof(EffectMoveComponent::MOVE_PARAM) == 0x70, "");
static_assert(offsetof(EffectMoveComponent::MOVE_PARAM, unknown10) == 0x10, "");
static_assert(offsetof(EffectMoveComponent::MOVE_PARAM, unknown1c) == 0x1c, "");
static_assert(offsetof(EffectMoveComponent::MOVE_PARAM, unknown20) == 0x20, "");
static_assert(offsetof(EffectMoveComponent::MOVE_PARAM, unknown38) == 0x38, "");
static_assert(offsetof(EffectMoveComponent::MOVE_PARAM, unknown39) == 0x39, "");
static_assert(offsetof(EffectMoveComponent::MOVE_PARAM, unknown40_2) == 0x40, "");
static_assert(offsetof(EffectMoveComponent::MOVE_PARAM, unknown40_0.unknown60) == 0x60, "");
static_assert(offsetof(EffectMoveComponent::MOVE_PARAM, unknown40_1.unknown5c) == 0x5c, "");
static_assert(offsetof(EffectMoveComponent::MOVE_PARAM, unknown40_3.unknown4c) == 0x4c, "");
static_assert(offsetof(EffectMoveComponent, unknown00_0.unknown38) == 0x38, "");
static_assert(offsetof(EffectMoveComponent, unknown00_0.unknown3c) == 0x3c, "");
static_assert(offsetof(EffectMoveComponent, unknown40) == 0x40, "");
static_assert(offsetof(EffectMoveComponent, unknown50) == 0x50, "");
static_assert(offsetof(EffectMoveComponent, unknown60) == 0x60, "");
static_assert(offsetof(EffectMoveComponent, unknown6c) == 0x6c, "");
static_assert(offsetof(EffectMoveComponent, unknown84) == 0x84, "");
static_assert(offsetof(EffectMoveComponent, unknown8c) == 0x8c, "");
static_assert(offsetof(EffectMoveComponent, unknowna4) == 0xa4, "");
static_assert(offsetof(EffectMoveComponent, unknowna5) == 0xa5, "");
static_assert(sizeof(EffectMoveComponent) == 0xb0, "");

} // namespace btl
