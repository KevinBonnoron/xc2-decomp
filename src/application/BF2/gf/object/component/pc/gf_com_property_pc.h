#pragma once
#include <stddef.h>

#include "anm/anm_qs_transform.h"
#include "fw/fw_param_manager.h"
#include "fw/fw_transform.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/pc/gf_pc_property_battle.h"
#include "gf/object/component/pc/gf_pc_property_field.h"
#include "gf/object/component/property/gf_com_property.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"

namespace fw {
class MessageObject;
} // namespace fw

namespace mm {
struct Mat44;

namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm

namespace gf {

struct MsgDebugActivateComponentWindow;
struct MsgObjectGetVelocity;
struct MsgPcFieldNotifyChangePlayerID;
struct MsgPcFieldWarpCancel;

namespace pc {
struct MoveParam;
struct SensorAIParam;
struct SlideParam;
struct WarpParam;

enum InputID {
  INPUT_ID_UNKNOWN_0 = 0,   // Inferred role: input id decide; original name unknown.
  INPUT_ID_UNKNOWN_1 = 1,   // Inferred role: input id lock; original name unknown.
  INPUT_ID_UNKNOWN_2 = 2,   // Inferred role: input id jump; original name unknown.
  INPUT_ID_UNKNOWN_3 = 3,   // Inferred role: input id wall release; original name unknown.
  INPUT_ID_UNKNOWN_4 = 4,   // Inferred role: input id lure; original name unknown.
  INPUT_ID_UNKNOWN_5 = 5,   // Inferred role: input id battle start; original name unknown.
  INPUT_ID_UNKNOWN_6 = 6,   // Inferred role: input id battle end; original name unknown.
  INPUT_ID_UNKNOWN_7 = 7,   // Inferred role: input id art 01; original name unknown.
  INPUT_ID_UNKNOWN_8 = 8,   // Inferred role: input id art 02; original name unknown.
  INPUT_ID_UNKNOWN_9 = 9,   // Inferred role: input id art 03; original name unknown.
  INPUT_ID_UNKNOWN_10 = 10, // Inferred role: input id blade change 00; original name unknown.
  INPUT_ID_UNKNOWN_11 = 11, // Inferred role: input id blade change 01; original name unknown.
  INPUT_ID_UNKNOWN_12 = 12, // Inferred role: input id blade change 02; original name unknown.
  INPUT_ID_UNKNOWN_13 = 13, // Inferred role: input id kakusei; original name unknown.
  INPUT_ID_UNKNOWN_14 = 14, // Inferred role: input id request permit 01; original name unknown.
  INPUT_ID_UNKNOWN_15 = 15, // Inferred role: input id request permit 02; original name unknown.
  INPUT_ID_UNKNOWN_16 = 16, // Inferred role: input id sp attack; original name unknown.
  INPUT_ID_UNKNOWN_17 = 17, // Inferred role: input id chain attack; original name unknown.
  INPUT_ID_UNKNOWN_18 = 18, // Inferred role: input id battle rescue; original name unknown.
  INPUT_ID_UNKNOWN_19 = 19, // Inferred role: input id change camera mode; original name unknown.
  INPUT_ID_UNKNOWN_20 = 20, // Inferred role: input id order rally; original name unknown.
  INPUT_ID_UNKNOWN_21 = 21, // Inferred role: input id change target r; original name unknown.
  INPUT_ID_UNKNOWN_22 = 22, // Inferred role: input id change target l; original name unknown.
};

} // namespace pc

class GfComPropertyPc : public GfComProperty {
public:
  struct Input {
    f32 unknown00;                     // Inferred role: x; original member name unknown.
    f32 unknown04;                     // Inferred role: y; original member name unknown.
    mm::mtl::unknown027<32> unknown08; // Inferred role: flags; original member name unknown.
  };

  // Layout and defaults from the stores of createComponent (0x710058e1cc) before setup.
  struct SetupInfo {
    SetupInfo() : unknown08(0.0f), unknown0c(false) {}

    u32 unknown00;  // Inferred role: player id; original member name unknown.
    u32 unknown04;  // Inferred role: value copied into unknown3c; original member name unknown.
    f32 unknown08;  // Inferred role: head height; original member name unknown.
    bool unknown0c; // Inferred role: value of two flags; original member name unknown.
  };

  static mm::mtl::RTTI m_rtti;

  GfComPropertyPc();

  bool existInputXY() const;
  const mm::mtl::RTTI *getRTTI() const override;
  bool recieveMessage(fw::MessageObject *sender, fw::Message &message) override;
  f32 getGravity() const;
  void flush();
  const fw::Transform &getLocomotion() const;
  void setPadControl(bool padControl);
  void resetParams();
  void setup(const SetupInfo &info);
  void cleanup();
  void writeBack();
  void setLocomotion(const anm::QsTransform &locomotion);
  void setViewMtx(const mm::Mat44 &view);
  void syncDirection();
  // Inferred role: sets the flag unknown110_4; original name unknown. The bool parameter gives the game's csel, a bitfield assignment gives bfi.
  void unknown041(bool isOn) {
    if (isOn) {
      unknown110.unknown110_4 = true;
    } else {
      unknown110.unknown110_4 = false;
    }
  }
  void updateWorldDirs();
  void procMsgObjectGetVelocity(fw::MessageObject *sender, MsgObjectGetVelocity &message);
  void setEnvSensorCheckFlags(u32 flags, bool isEnable);
  bool testEnvSensorCheckFlags(EnviromentSensor::Flag flag);
  EnviromentSensor *getEnvSensor() const;
  void resetInput();
  void setInputDirPow(const mm::Vec3 &direction, f32 power);
  void procMsgActivateComponentDebugWindow(fw::MessageObject *sender, MsgDebugActivateComponentWindow &message);
  void procMsgPcFieldNotifyChangePlayerID(fw::MessageObject *object, MsgPcFieldNotifyChangePlayerID &message);
  void procMsgPcFieldWarpCancel(fw::MessageObject *object, MsgPcFieldWarpCancel &message);
  void procMsgObjectFlushProperty(fw::MessageObject *sender, MsgObjectFlushProperty &message);

  // Inferred role: slide param of the pc param list entry 4 ("slide"); original name unknown.
  const pc::SlideParam *unknown001() const { return static_cast<const pc::SlideParam *>(unknown300->unknown10[4].param); }
  // Inferred role: slide param of the pc param list entry 4 ("slide"), null when the list is shorter; original name unknown.
  const pc::SlideParam *unknown004() const {
    const fw::ParamList *paramList = unknown300.operator->();
    return paramList->unknown0c > 4 ? static_cast<const pc::SlideParam *>(paramList->unknown10[4].param) : nullptr;
  }
  // Inferred role: move param of the pc param list entry 1 ("move"), null when the list is shorter; original name unknown.
  const pc::MoveParam *unknown005() const {
    const fw::ParamList *paramList = unknown300.operator->();
    return paramList->unknown0c > 1 ? static_cast<const pc::MoveParam *>(paramList->unknown10[1].param) : nullptr;
  }

  // Inferred role: warp param of the pc param list entry 2 ("warp"), null when the list is shorter; original name unknown.
  const pc::WarpParam *unknown006() const {
    const fw::ParamList *paramList = unknown300.operator->();
    return paramList->unknown0c > 2 ? static_cast<const pc::WarpParam *>(paramList->unknown10[2].param) : nullptr;
  }

  // Inferred role: sensor ai param of the pc param list entry 3 ("sensor_ai"), null when the list is shorter; original name unknown.
  // Evidence: gf::pc::TaskFieldSensor::update (1.0.0: 0x7100544988) tests the count (4) before the read at +0x38.
  const pc::SensorAIParam *unknown010() const {
    const fw::ParamList *paramList = unknown300.operator->();
    return paramList->unknown0c > 3 ? static_cast<const pc::SensorAIParam *>(paramList->unknown10[3].param) : nullptr;
  }

  // Inferred role: moving, from the velocity or the value at 0xc0 (shared by gf::pc::isMainPcMove and isBuddyPcMove); original
  // name unknown.
  bool unknown002() const {
    if (unknown80.unknown005(unknown80) > 0.0f) {
      return true;
    }

    return unknownc0 > 0.0f;
  }

  // Inferred role: requests a warp of the given type to the transform (sets the warp requested flag); original name unknown.
  void unknown003(const fw::Transform &transform, u32 type) {
    unknown150 = type;
    unknown130 = transform;
    unknown110.unknown113_2 = true;
  }

  // Inferred role: stops the movement, zeroes the velocity and the horizontal speed (shared by the enter of StateFieldIdle,
  // StateFieldIdleTurn, StateFieldLure, StateFieldTalk, StateFieldTurn, StateFieldWaterDead, StateFieldWaterIdle and
  // StateFieldWaterIdleTurn and the leave of the two idle turn states); original name unknown.
  void unknown007() {
    unknown80 = mm::Vec3::zero;
    unknown94 = 0.0f;
  }

  // Inferred role: as unknown007, and zeroes the vertical speed (shared by the enter of the field states which stop the character); original name unknown.
  void unknown012() {
    unknown80 = mm::Vec3::zero;
    unknown90 = 0.0f;
    unknown94 = 0.0f;
  }

  u32 unknown38; // Inferred role: player id set by MsgPcFieldNotifyChangePlayerID; original member name unknown.
  u32 unknown3c; // Inferred role: unknown; compared with 2 by StateUtilField::requestBattleStart; original member name unknown.
  f32 unknown40; // Inferred role: head height, the head collision position is only computed above FLT_EPSILON; original member name unknown.
  u8 _44[0x50 - 0x44];
  mm::Vec3 unknown50; // Inferred role: head collision position; original member name unknown.
  Input unknown60;    // Inferred role: input; original member name unknown.
  Input unknown6c;    // Inferred role: previous input; original member name unknown.
  u8 _78[0x80 - 0x78];
  mm::Vec3 unknown80; // Inferred role: velocity; original member name unknown.
  f32 unknown90;      // Inferred role: vertical speed; original member name unknown.
  f32 unknown94;      // Inferred role: horizontal speed; original member name unknown.
  u8 _98[0xa0 - 0x98];
  fw::Transform m_locomotion;
  f32 unknownc0; // Role and original member name unknown.
  u8 _c4[0xd0 - 0xc4];
  mm::Vec3 unknownd0; // Inferred role: slide direction, written by StateUtilField::setSlideDirForce; original member name unknown.
  mm::Vec3 unknowne0; // Role and original member name unknown; set to zero by the constructor.
  f32 unknownf0;      // Role and original member name unknown; compared with the start time of the slide param by StateUtilField::isStartSlidePosuture.
  u8 _f4[0x100 - 0xf4];
  mm::Vec3 unknown100; // Inferred role: offset added to the fall speed; original member name unknown.
  // Inferred role: state flags; original type name unknown. Nested so that StateFieldOnGround::update (0x7100563b40), GfComBehaviorPc::onWarpNormal and TaskFieldCheckWarpBattleWaterDead::update read
  // one flag through a bool accessor: as direct members of the 16-aligned class the flags are loaded with unknown114 in one 64-bit load.
  struct unknown040 {
    unknown040()
        : unknown110_0(false), unknown110_1(false), unknown110_2(false), unknown110_3(false), unknown110_4(false), unknown110_5(false), unknown110_6(false), unknown110_7(false), unknown111_0(false),
          unknown111_1(false), unknown111_2(false), unknown111_3(false), unknown111_4(false), unknown111_5(false), unknown111_6(false), unknown111_7(false), unknown112_0(false), unknown112_1(0),
          unknown113_2(false), unknown113_3(0), unknown113_7(false) {}
    u32 unknown110_0 : 1; // Inferred role: field control; original member name unknown.
    u32 unknown110_1 : 1; // Inferred role: battle control; original member name unknown.
    u32 unknown110_2 : 1; // Inferred role: locomotion set by setLocomotion; original member name unknown.
    u32 unknown110_3 : 1; // Inferred role: enable gravity; original member name unknown.
    u32 unknown110_4 : 1; // Inferred role: set by GfPropertyField::flushOwner while sliding; original member name unknown.
    u32 unknown110_5 : 1; // Inferred role: water warp enabled, tested by AIAgentField::procMsgPcFieldNotifyWaterWarp; original member name unknown.
    u32 unknown110_6 : 1; // Inferred role: battle action running, cleared by StateBattle::Leave; original member name unknown.
    u32 unknown110_7 : 1; // Inferred role: on slide; original member name unknown.
    u32 unknown111_0 : 1; // Role and original member name unknown; tested by GfComBehaviorPc::procMsgGameChangeTarget.
    u32 unknown111_1 : 1; // Inferred role: selects mode 2 in getMode; original member name unknown.
    u32 unknown111_2 : 1; // Inferred role: pad control; original member name unknown.
    u32 unknown111_3 : 1; // Inferred role: dead; original member name unknown.
    u32 unknown111_4 : 1; // Inferred role: dead sequence requested; original member name unknown.
    u32 unknown111_5 : 1; // Inferred role: poisoned, selects the poison slow of the field param; original member name unknown.
    u32 unknown111_6 : 1; // Inferred role: head detect for the switcher, set by StateUtil::setEnableHeadDetectForSwitcher; original member name unknown.
    u32 unknown111_7 : 1; // Inferred role: cleared with the battle control flag by StateBattle::Leave; original member name unknown.
    u32 unknown112_0 : 1; // Inferred role: skips integrateMove; original member name unknown.
    u32 unknown112_1 : 9; // Role and original member name unknown.
    u32 unknown113_2 : 1; // Inferred role: warp requested, cleared by MsgPcFieldWarpCancel; original member name unknown.
    u32 unknown113_3 : 4; // Role and original member name unknown.
    u32 unknown113_7 : 1; // Inferred role: selects the second pair of access params (AccessPlugin::getParamIndex); original member name unknown.
    // Inferred role: the flag set while sliding; original name unknown.
    bool unknown001() const { return unknown110_4; }
    // Inferred role: the dead flag; original name unknown.
    bool unknown002() const { return unknown111_3; }
    // Inferred role: the battle control flag; original name unknown.
    bool unknown003() const { return unknown110_1; }
  } unknown110;
  s32 unknown114; // Inferred role: ground type, 3 in water (the field AI then reads the water params); original member name unknown.
  f32 unknown118; // Inferred role: water height compared by StateUtilField::isInterruptionWater; original member name unknown.
  f32 unknown11c; // Inferred role: water depth; original member name unknown.
  s32 unknown120; // Inferred role: mode compared with 1 by StateFieldWaterDeadDive::enter; original member name unknown.
  u8 _124[0x130 - 0x124];
  fw::Transform unknown130; // Inferred role: warp target transform; original member name unknown.
  u32 unknown150;           // Inferred role: warp type; original member name unknown.
  u8 _154[0x160 - 0x154];
  fw::Transform unknown160; // Inferred role: position and rotation; original member name unknown.
  fw::Transform unknown180; // Inferred role: previous position and rotation, compared with the position by gf::pc::isStack; original member name unknown.
  fw::Transform unknown1a0; // Inferred role: position and rotation saved by flush and restored into unknown180 by writeBack; original member name unknown.
  mm::Vec3 unknown1c0;      // Inferred role: up axis, unitY rotated by the rotation in syncDirection; original member name unknown.
  mm::Vec3 unknown1d0;      // Role and original member name unknown; set to zero by the constructor.
  mm::Vec3 unknown1e0;      // Inferred role: default input direction; original member name unknown.
  mm::Vec3 unknown1f0;      // Inferred role: negated unknown1e0, written by syncDirection; original member name unknown.
  mm::Vec3 unknown200;      // Inferred role: negated X axis, -unitX rotated by the rotation in syncDirection; original member name unknown.
  mm::Vec3 unknown210;      // Role and original member name unknown; set to zero by the constructor.
  mm::Vec3 unknown220;      // Role and original member name unknown; set to zero by the constructor.
  mm::Vec3 unknown230;      // Role and original member name unknown; set to zero by the constructor.
  mm::Vec3 unknown240;      // Role and original member name unknown; set to zero by the constructor.
  mm::Vec3 unknown250;      // Role and original member name unknown; set to zero by the constructor.
  mm::Vec3 unknown260;      // Role and original member name unknown; set to zero by the constructor.
  mm::Vec3 unknown270;      // Role and original member name unknown; set to zero by the constructor.
  mm::Vec3 unknown280;      // Role and original member name unknown; set to zero by the constructor.
  mm::Vec3 unknown290;      // Inferred role: input Y axis on the wall, read by TaskFieldWallEscape::update; original member name unknown.
  mm::Vec3 unknown2a0;      // Inferred role: negated unknown290, written by updateWorldDirs; original member name unknown.
  mm::Vec3 unknown2b0;      // Inferred role: input Y axis; original member name unknown.
  mm::Vec3 unknown2c0;      // Inferred role: negated unknown2b0, written by updateWorldDirs; original member name unknown.
  mm::Vec3 unknown2d0;      // Inferred role: input X axis; original member name unknown.
  mm::Vec3 unknown2e0;      // Inferred role: negated unknown2d0, written by updateWorldDirs; first axis of the basis inverted by setInputDirPow; original member name unknown.
  f32 unknown2f0;           // Inferred role: water offset compared by StateUtilField::isInterruptionWater; original member name unknown.
  f32 unknown2f4;           // Role and original member name unknown; set to zero by the constructor in one 64-bit store with unknown2f0, so its type is not proven.
  f32 unknown2f8;           // Inferred role: landing height; original member name unknown.
  u8 _2fc[0x300 - 0x2fc];
  mm::mtl::IntrusivePtr<fw::ParamList> unknown300; // Inferred role: pc param list; original member name unknown.
  u8 _308[0x310 - 0x308];
  pc::GfPropertyField m_propertyField;   // Inferred role: field; original member name unknown.
  pc::GfPropertyBattle m_battleProperty; // Inferred role: battle; named after the game accessor gf::pc::StateBattleBase::GetBattleProperty.
};

static_assert(offsetof(GfComPropertyPc, unknown38) == 0x38, "");
static_assert(offsetof(GfComPropertyPc, unknown3c) == 0x3c, "");
static_assert(offsetof(GfComPropertyPc, unknown40) == 0x40, "");
static_assert(offsetof(GfComPropertyPc, unknown50) == 0x50, "");
static_assert(offsetof(GfComPropertyPc, unknown60) == 0x60, "");
static_assert(offsetof(GfComPropertyPc, unknown6c) == 0x6c, "");
static_assert(offsetof(GfComPropertyPc, unknown80) == 0x80, "");
static_assert(offsetof(GfComPropertyPc, unknown90) == 0x90, "");
static_assert(offsetof(GfComPropertyPc, unknown94) == 0x94, "");
static_assert(offsetof(GfComPropertyPc, m_locomotion) == 0xa0, "");
static_assert(offsetof(GfComPropertyPc, unknownc0) == 0xc0, "");
static_assert(offsetof(GfComPropertyPc, unknownd0) == 0xd0, "");
static_assert(offsetof(GfComPropertyPc, unknowne0) == 0xe0, "");
static_assert(offsetof(GfComPropertyPc, unknownf0) == 0xf0, "");
static_assert(offsetof(GfComPropertyPc, unknown100) == 0x100, "");
static_assert(offsetof(GfComPropertyPc, unknown114) == 0x114, "");
static_assert(offsetof(GfComPropertyPc, unknown118) == 0x118, "");
static_assert(offsetof(GfComPropertyPc, unknown11c) == 0x11c, "");
static_assert(offsetof(GfComPropertyPc, unknown120) == 0x120, "");
static_assert(offsetof(GfComPropertyPc, unknown130) == 0x130, "");
static_assert(offsetof(GfComPropertyPc, unknown150) == 0x150, "");
static_assert(offsetof(GfComPropertyPc, unknown160) == 0x160, "");
static_assert(offsetof(GfComPropertyPc, unknown160.unknown10) == 0x170, "");
static_assert(offsetof(GfComPropertyPc, unknown180) == 0x180, "");
static_assert(offsetof(GfComPropertyPc, unknown1a0) == 0x1a0, "");
static_assert(offsetof(GfComPropertyPc, unknown1c0) == 0x1c0, "");
static_assert(offsetof(GfComPropertyPc, unknown1d0) == 0x1d0, "");
static_assert(offsetof(GfComPropertyPc, unknown1e0) == 0x1e0, "");
static_assert(offsetof(GfComPropertyPc, unknown1f0) == 0x1f0, "");
static_assert(offsetof(GfComPropertyPc, unknown200) == 0x200, "");
static_assert(offsetof(GfComPropertyPc, unknown210) == 0x210, "");
static_assert(offsetof(GfComPropertyPc, unknown220) == 0x220, "");
static_assert(offsetof(GfComPropertyPc, unknown230) == 0x230, "");
static_assert(offsetof(GfComPropertyPc, unknown240) == 0x240, "");
static_assert(offsetof(GfComPropertyPc, unknown250) == 0x250, "");
static_assert(offsetof(GfComPropertyPc, unknown260) == 0x260, "");
static_assert(offsetof(GfComPropertyPc, unknown270) == 0x270, "");
static_assert(offsetof(GfComPropertyPc, unknown280) == 0x280, "");
static_assert(offsetof(GfComPropertyPc, unknown290) == 0x290, "");
static_assert(offsetof(GfComPropertyPc, unknown2a0) == 0x2a0, "");
static_assert(offsetof(GfComPropertyPc, unknown2b0) == 0x2b0, "");
static_assert(offsetof(GfComPropertyPc, unknown2c0) == 0x2c0, "");
static_assert(offsetof(GfComPropertyPc, unknown2d0) == 0x2d0, "");
static_assert(offsetof(GfComPropertyPc, unknown2e0) == 0x2e0, "");
static_assert(offsetof(GfComPropertyPc, unknown2f0) == 0x2f0, "");
static_assert(offsetof(GfComPropertyPc, unknown2f4) == 0x2f4, "");
static_assert(offsetof(GfComPropertyPc, unknown2f8) == 0x2f8, "");
static_assert(offsetof(GfComPropertyPc, unknown300) == 0x300, "");
static_assert(offsetof(GfComPropertyPc, m_propertyField) == 0x310, "");
static_assert(offsetof(GfComPropertyPc, m_battleProperty) == 0x470, "");

// Inferred role: sets the turn direction from the input axes, the facing direction when there is no input (shared by the enter of
// StateFieldTurn, StateFieldIdleTurn and StateFieldWaterIdleTurn); original name unknown. Internal linkage: as an inline member
// the game's three enter functions would call it (41, 53 and 35 instructions against 104, 115 and 97 measured on 2026-11-15); the
// game inlines it into each.
static inline void unknown008(const GfComPropertyPc &property, mm::Vec3 &direction) {
  direction = property.unknown2b0 * property.unknown60.unknown04 + property.unknown2d0 * property.unknown60.unknown00;
  if (!direction.unknown003()) {
    direction.unknown001();
  } else {
    direction = property.unknown1f0;
  }
}

// Inferred role: sets the locomotion with its x and z translation zeroed (shared by the update of StateFieldWallLand,
// StateFieldWallClimbEnd, StateFieldWallAdsorptionGround and StateFieldWallAdsorptionUnderGround); original name unknown. Internal
// linkage, like unknown008: the game inlines it into each of its four users.
static inline void unknown009(GfComPropertyPc &property, const anm::QsTransform &locomotion) {
  anm::QsTransform horizontal = locomotion;
  horizontal.unknown00.x = 0.0f;
  horizontal.unknown00.z = 0.0f;
  property.setLocomotion(horizontal);
}

u32 getMode(GfComPropertyPc &property);

} // namespace gf
