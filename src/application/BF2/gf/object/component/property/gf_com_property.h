#pragma once
#include <stddef.h>

#include "framework/message/message_object.h"
#include "framework/object/updatable_object.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/gf_component.h"
#include "gf/object/component/property/gf_env_property.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/unique_ptr.h"
#include "types.h"

namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
struct Vec3;
} // namespace mm

namespace gf {

struct GF_OBJ_HANDLE;

class GfStatusProperty : public mm::mtl::ReferenceObject {
public:
  // createComponent (0x710058e1cc) constructs it with separate max and current hp.
  GfStatusProperty(u32 maxHp, u32 hp) : unknown0c(maxHp), unknown10(hp), unknown14(0), unknown18(false), unknown19(false), unknown1a(false), unknown1b(false) {}
  GfStatusProperty(u32 hp) : unknown0c(hp), unknown10(hp), unknown14(0), unknown18(false), unknown19(false), unknown1a(false), unknown1b(false) {}

  u32 unknown0c;  // Inferred role: max hp; original member name unknown.
  u32 unknown10;  // Inferred role: hp; original member name unknown.
  u32 unknown14;  // Inferred role: limit hp; original member name unknown.
  bool unknown18; // Inferred role: invincible; original member name unknown.
  bool unknown19; // Inferred role: sub invincible; original member name unknown.
  bool unknown1a; // Inferred role: disable auto heal; original member name unknown.
  bool unknown1b; // Inferred role: battle special sequence running, written by the pc battle states; original member name unknown.
};

static_assert(offsetof(GfStatusProperty, unknown0c) == 0x0c, "");
static_assert(offsetof(GfStatusProperty, unknown10) == 0x10, "");
static_assert(offsetof(GfStatusProperty, unknown14) == 0x14, "");
static_assert(offsetof(GfStatusProperty, unknown18) == 0x18, "");
static_assert(offsetof(GfStatusProperty, unknown19) == 0x19, "");
static_assert(offsetof(GfStatusProperty, unknown1a) == 0x1a, "");
static_assert(offsetof(GfStatusProperty, unknown1b) == 0x1b, "");

struct GfTargetProperty {
  GF_OBJ_HANDLE *handle;
};

struct GfAlphaProperty {
  // The stores of createComponent (0x710058e1cc) after the allocation; hidden clears alpha 4 and the total.
  GfAlphaProperty(bool hidden) : unknown18(1.0f), unknown1c(true) {
    for (int i = 0; i < OBJ_ALPHA_MAX; i++) {
      unknown00[i] = 1.0f;
    }
    if (hidden) {
      unknown00[4] = 0.0f;
      unknown18 = 0.0f;
    }
  }

  f32 unknown00[OBJ_ALPHA_MAX]; // Inferred role: alphas; original member name unknown.
  f32 unknown18;                // Inferred role: total alpha; original member name unknown.
  bool unknown1c;               // Inferred role: changed; original member name unknown.
};

static_assert(offsetof(GfAlphaProperty, unknown18) == 0x18, "");
static_assert(offsetof(GfAlphaProperty, unknown1c) == 0x1c, "");

struct GfDebugStatusProperty {
  bool invincible;
  bool disableFallDead;
};

struct MsgObjectInvincible;
struct MsgObjectMaxHp;
struct MsgObjectSetHp;
struct MsgObjectStopAutoHeal;
struct MsgObjectLimitHP;
struct MsgObjectDead;
struct MsgObjectNotifyDead;
struct MsgObjectNotifyDamage;
struct MsgObjectNotifyHealHp;
struct MsgGameChangeTarget;
struct MsgObjectAlpha;
struct MsgObjectNotifyChangeAttribute;
struct MsgObjectDamage;
struct MsgObjectHealHp;

class GfComProperty : public GfComponent {
public:
  static mm::mtl::RTTI m_rtti;
  static const u32 COMPONENT_INDEX = 5;

  GfComProperty();
  ~GfComProperty() override;
  bool recieveMessage(fw::MessageObject *sender, fw::Message &message) override;
  void changeLayer(u32 oldLayer, u32 newLayer) override;
  const mm::mtl::RTTI *getRTTI() const override;
  void onDead(MsgObjectNotifyDead &message);
  void onDamage(MsgObjectNotifyDamage &message);
  void onHeal(MsgObjectNotifyHealHp &message);
  void procMsgObjectDead(fw::MessageObject *object, MsgObjectDead &message);
  void procMsgGameChangeTarget(fw::MessageObject *object, MsgGameChangeTarget &message);
  void flush();
  void procMsgObjectInvincible(fw::MessageObject *object, MsgObjectInvincible &message);
  void procMsgObjectMaxHp(fw::MessageObject *object, MsgObjectMaxHp &message);
  void procMsgObjectSetHp(fw::MessageObject *object, MsgObjectSetHp &message);
  void procMsgObjectStopAutoHeal(fw::MessageObject *object, MsgObjectStopAutoHeal &message);
  void procMsgObjectLimitHP(fw::MessageObject *object, MsgObjectLimitHP &message);
  void procMsgObjectAlpha(fw::MessageObject *object, MsgObjectAlpha &message);
  void procMsgObjectNotifyChangeAttribute(fw::MessageObject *object, MsgObjectNotifyChangeAttribute &message);
  void procMsgObjectDamage(fw::MessageObject *object, MsgObjectDamage &message);
  void procMsgObjectHealHp(fw::MessageObject *object, MsgObjectHealHp &message);
  void setAlpha(u32 type, f32 alpha);
  // Inferred role: unknown021 to unknown024 create the alpha, environment, target and status properties inline; original names unknown. The line directives give the __LINE__ of their
  // allocations in createComponent (0x710058e1cc).
#line 89
  void unknown021(bool hidden) { unknown20.reset(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfAlphaProperty(hidden)); }

#line 125
  void unknown022() { unknown28.reset(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfEnvProperty); }

#line 71
  void unknown023() { unknown18.reset(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfTargetProperty{reinterpret_cast<GF_OBJ_HANDLE *>(-1)}); }

#line 56
  void unknown024(u32 maxHp, u32 hp) { unknown10 = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfStatusProperty(maxHp, hp); }

  // Inferred role: status of an object, nullptr without one; original name unknown.
  static GfStatusProperty *unknown001(const fw::UpdatableObject *obj) {
    if (obj != nullptr) {
      GfComProperty *property = obj->getComponent<GfComProperty>();
      if (property != nullptr) {
        return property->unknown10.get();
      }
    }
    return nullptr;
  }
  // Inferred role: debug flags of an object, nullptr without them; original name unknown.
  static GfDebugStatusProperty *unknown002(const fw::UpdatableObject *obj) {
    if (obj != nullptr) {
      GfComProperty *property = obj->getComponent<GfComProperty>();
      if (property != nullptr) {
        return property->unknown30.get();
      }
    }
    return nullptr;
  }
  // Inferred role: environment of an object, nullptr without one; original name unknown.
  static GfEnvProperty *unknown003(const fw::UpdatableObject &obj) {
    GfComProperty *property = obj.getComponent<GfComProperty>();
    if (property != nullptr) {
      return property->unknown28.get();
    }
    return nullptr;
  }

  mm::mtl::IntrusivePtr<GfStatusProperty> unknown10;   // Inferred role: status; original member name unknown.
  mm::mtl::UniquePtr<GfTargetProperty> unknown18;      // Inferred role: target; original member name unknown.
  mm::mtl::UniquePtr<GfAlphaProperty> unknown20;       // Inferred role: alpha; original member name unknown.
  mm::mtl::UniquePtr<GfEnvProperty> unknown28;         // Inferred role: environment; original member name unknown.
  mm::mtl::UniquePtr<GfDebugStatusProperty> unknown30; // Inferred role: debug flags; original member name unknown.
};

static_assert(offsetof(GfComProperty, unknown10) == 0x10, "");
static_assert(offsetof(GfComProperty, unknown18) == 0x18, "");
static_assert(offsetof(GfComProperty, unknown20) == 0x20, "");
static_assert(offsetof(GfComProperty, unknown28) == 0x28, "");
static_assert(offsetof(GfComProperty, unknown30) == 0x30, "");

enum {
  HEAL_TYPE_UNKNOWN_0 = 0, // Inferred role: heal type normal; original name unknown.
  HEAL_TYPE_UNKNOWN_1 = 1, // Inferred role: heal type full; original name unknown.
  HEAL_TYPE_UNKNOWN_2 = 2, // Inferred role: heal type set; original name unknown.
};

enum {
  MSG_OBJECT_UNKNOWN_16777266 = 0x1000032, // Inferred role: msg object damage; original name unknown.
  MSG_OBJECT_UNKNOWN_16777267 = 0x1000033, // Inferred role: msg object heal hp; original name unknown.
  MSG_OBJECT_UNKNOWN_16777268 = 0x1000034, // Inferred role: msg object max hp; original name unknown.
  MSG_OBJECT_UNKNOWN_16777269 = 0x1000035, // Inferred role: msg object set hp; original name unknown.
  MSG_OBJECT_UNKNOWN_16777270 = 0x1000036, // Inferred role: msg object dead; original name unknown.
  MSG_OBJECT_UNKNOWN_16777274 = 0x100003a, // Inferred role: msg object alpha; original name unknown.
  MSG_OBJECT_UNKNOWN_16777282 = 0x1000042, // Inferred role: msg object notify change attribute; original name unknown.
  MSG_OBJECT_UNKNOWN_16777283 = 0x1000043, // Inferred role: msg object stop auto heal; original name unknown.
  MSG_OBJECT_UNKNOWN_16777284 = 0x1000044, // Inferred role: msg object invincible; original name unknown.
  MSG_OBJECT_UNKNOWN_16777285 = 0x1000045, // Inferred role: msg object limit hp; original name unknown.
  MSG_OBJECT_UNKNOWN_16777271 = 0x1000037, // Inferred role: msg object notify damage; original name unknown.
  MSG_OBJECT_UNKNOWN_16777272 = 0x1000038, // Inferred role: msg object notify dead; original name unknown.
  MSG_OBJECT_UNKNOWN_16777273 = 0x1000039, // Inferred role: msg object notify heal hp; original name unknown.
  MSG_OBJECT_UNKNOWN_16777275 = 0x100003b, // Inferred role: msg object flush property; original name unknown.
};

// Layout evidence: GfComBehaviorEnemy::procMsgObjectLure (0x7100513fc4) and GfFieldDmg::update build it on the stack and the
// handlers of GfComBehaviorEnemy read the members at 0x20, 0x2a and 0x2e.
struct MsgObjectDamage : fw::Message {
  // Inferred role: flags of unknown28, built apart by btl::BattleCharacter::NotifyDamage (0x7100050988); original names unknown.
  enum {
    FLAG_UNKNOWN_0 = 1 << 0, // Inferred role: friendly damage; original name unknown.
    FLAG_UNKNOWN_1 = 1 << 1, // Inferred role: critical; original name unknown.
    FLAG_UNKNOWN_2 = 1 << 2, // Inferred role: overwrites the damage; original name unknown.
    FLAG_UNKNOWN_3 = 1 << 3, // Inferred role: guarded; original name unknown.
    FLAG_UNKNOWN_4 = 1 << 4, // Role and original name unknown.
    FLAG_UNKNOWN_5 = 1 << 5, // Role and original name unknown.
  };

  MsgObjectDamage(u32 damage, u32 type, u8 flags = 0, const mm::Vec3 *position = nullptr)
      : fw::Message(MSG_OBJECT_UNKNOWN_16777266, 0x20), unknown08(damage), unknown0c(damage), unknown10(type), unknown18(position), m_GF_OBJ_HANDLE(unknown020), unknown28(flags), unknown29(0),
        unknown2a(0), unknown2b(0), unknown2c(0), unknown2d(false), unknown2e(false), unknown2f(true), unknown30(false), unknown34(0.0f), unknown38(false) {}

  u32 unknown08;                  // Inferred role: damage; original member name unknown.
  u32 unknown0c;                  // Role and original member name unknown.
  u32 unknown10;                  // Role and original member name unknown.
  const mm::Vec3 *unknown18;      // Role and original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: attacker; original member name unknown.
  u8 unknown28;                   // Inferred role: FLAG_UNKNOWN_* of the damage; original member name unknown.
  u8 unknown29;                   // Role and original member name unknown.
  u8 unknown2a;                   // Inferred role: reaction of the hit; original member name unknown.
  u8 unknown2b;                   // Role and original member name unknown.
  u8 unknown2c;                   // Role and original member name unknown.
  bool unknown2d;                 // Role and original member name unknown.
  bool unknown2e;                 // Role and original member name unknown.
  bool unknown2f;                 // Role and original member name unknown.
  bool unknown30;                 // Role and original member name unknown.
  f32 unknown34;                  // Inferred role: fall height (FallDamagePlugin::onDeactivate stores a float at 0x34, str s0, [sp, #52]); original member name unknown.
  bool unknown38;                 // Role and original member name unknown.
};

static_assert(offsetof(MsgObjectDamage, unknown08) == 0x08, "");
static_assert(offsetof(MsgObjectDamage, unknown18) == 0x18, "");
static_assert(offsetof(MsgObjectDamage, m_GF_OBJ_HANDLE) == 0x20, "");
static_assert(offsetof(MsgObjectDamage, unknown2a) == 0x2a, "");
static_assert(offsetof(MsgObjectDamage, unknown2c) == 0x2c, "");
static_assert(offsetof(MsgObjectDamage, unknown2e) == 0x2e, "");
static_assert(offsetof(MsgObjectDamage, unknown38) == 0x38, "");
static_assert(sizeof(MsgObjectDamage) == 0x40, "");

// Layout evidence: SCOM_CHAR_DEAD::create builds it on the stack.
struct MsgObjectNotifyDamage : fw::Message {
  MsgObjectNotifyDamage(const MsgObjectDamage *damage) : fw::Message(MSG_OBJECT_UNKNOWN_16777271, 0x40), m_msgObjectDamage(damage), m_GF_OBJ_HANDLE(unknown020), unknown18(0) {}

  const MsgObjectDamage *m_msgObjectDamage; // Inferred role: damage; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE;           // Inferred role: attacker; original member name unknown.
  u32 unknown18;                            // Role and original member name unknown.
};

static_assert(offsetof(MsgObjectNotifyDamage, m_GF_OBJ_HANDLE) == 0x10, "");
static_assert(offsetof(MsgObjectNotifyDamage, unknown18) == 0x18, "");

// Layout evidence: GfComProperty::procMsgObjectDead and StateBattleDead::Update (0x710053dfec) build it on the stack.
struct MsgObjectNotifyDead : fw::Message {
  MsgObjectNotifyDead(int deadType, const MsgObjectDamage *damage)
      : fw::Message(MSG_OBJECT_UNKNOWN_16777272, 0x40), unknown08(deadType), unknown10(damage), m_GF_OBJ_HANDLE(unknown020), unknown20(0), unknown24(90), unknown28(false) {}

  int unknown08;                    // Inferred role: dead type; original member name unknown.
  const MsgObjectDamage *unknown10; // Inferred role: damage; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE;   // Role and original member name unknown.
  u32 unknown20;                    // Role and original member name unknown.
  u32 unknown24;                    // Role and original member name unknown.
  bool unknown28;                   // Role and original member name unknown.
};

static_assert(offsetof(MsgObjectNotifyDead, unknown10) == 0x10, "");
static_assert(offsetof(MsgObjectNotifyDead, m_GF_OBJ_HANDLE) == 0x18, "");
static_assert(offsetof(MsgObjectNotifyDead, unknown24) == 0x24, "");
static_assert(offsetof(MsgObjectNotifyDead, unknown28) == 0x28, "");
static_assert(sizeof(MsgObjectNotifyDead) == 0x30, "");

struct MsgObjectHealHp : fw::Message {
  MsgObjectHealHp(u32 hp, u32 healType, bool isRevive = false, const mm::Vec3 *position = nullptr)
      : fw::Message(0x1000033, 0x20), unknown08(hp), unknown0c(healType), unknown10(position), m_GF_OBJ_HANDLE(reinterpret_cast<GF_OBJ_HANDLE *>(-1)), unknown20(false), unknown21(isRevive),
        unknown22(false), unknown23(false) {}

  u32 unknown08;                  // Inferred role: hp; original member name unknown.
  u32 unknown0c;                  // Inferred role: heal type; original member name unknown.
  const mm::Vec3 *unknown10;      // Inferred role: position; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: healer; original member name unknown.
  bool unknown20;                 // Role and original member name unknown.
  bool unknown21;                 // Inferred role: revive; original member name unknown.
  bool unknown22;                 // Inferred role: hp max; original member name unknown.
  bool unknown23;                 // Inferred role: healed; original member name unknown.
};

static_assert(offsetof(MsgObjectHealHp, unknown10) == 0x10, "");
static_assert(offsetof(MsgObjectHealHp, m_GF_OBJ_HANDLE) == 0x18, "");
static_assert(offsetof(MsgObjectHealHp, unknown21) == 0x21, "");
static_assert(offsetof(MsgObjectHealHp, unknown23) == 0x23, "");

// Layout evidence: GfComProperty sends it with the MsgObjectHealHp it handled (0x710057e288); the pc states test the member at 0x10.
struct MsgObjectNotifyHealHp : fw::Message {
  MsgObjectNotifyHealHp(const MsgObjectHealHp *heal, u32 hp) : fw::Message(MSG_OBJECT_UNKNOWN_16777273, 0x40), m_msgObjectHealHp(heal), unknown10(hp) {}

  const MsgObjectHealHp *m_msgObjectHealHp; // Inferred role: heal; original member name unknown.
  u32 unknown10;                            // Inferred role: zero when the heal revives; original member name unknown.
};

static_assert(offsetof(MsgObjectNotifyHealHp, unknown10) == 0x10, "");

struct MsgObjectAlpha : fw::Message {
  MsgObjectAlpha(OBJ_ALPHA type, f32 alpha) : fw::Message(0x100003a, 0x20), type(type), alpha(alpha) {}

  OBJ_ALPHA type;
  f32 alpha;
};

struct MsgObjectFlushProperty : fw::Message {
  MsgObjectFlushProperty() : fw::Message(MSG_OBJECT_UNKNOWN_16777275, 0x20) {}
};

struct MsgGameChangeTarget : fw::Message {
  MsgGameChangeTarget(GF_OBJ_HANDLE *target) : fw::Message(0x100002b, 0x20), m_GF_OBJ_HANDLE(target) {}

  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: target; original member name unknown.
};

static_assert(offsetof(MsgGameChangeTarget, m_GF_OBJ_HANDLE) == 0x08, "");

struct MsgObjectMaxHp : fw::Message {
  MsgObjectMaxHp(u32 maxHp) : fw::Message(0x1000034, 0x20), maxHp(maxHp) {}

  u32 maxHp;
};

struct MsgObjectSetHp : fw::Message {
  MsgObjectSetHp(u32 hp) : fw::Message(0x1000035, 0x20), hp(hp) {}

  u32 hp;
};

struct MsgObjectNotifyChangeAttribute : fw::Message {
  MsgObjectNotifyChangeAttribute() : fw::Message(0x1000042, 0x20) {}

  u32 unknown08; // Inferred role: attribute; original member name unknown.
  u32 unknown0c; // Inferred role: old attribute; original member name unknown.
};

enum {
  DEAD_TYPE_UNKNOWN_1 = 1, // Inferred role: game over of the controlled character, sent by StateBattleDead::Update; original name unknown.
  DEAD_TYPE_UNKNOWN_3 = 3, // Inferred role: death that the pc water states do not relay to the buddy; original name unknown.
  DEAD_TYPE_UNKNOWN_4 = 4, // Inferred role: dead type emergency escape; original name unknown.
  DEAD_TYPE_UNKNOWN_7 = 7, // Inferred role: death by staying inside the collision, sent by FallIntoColiPlugin::update; original name unknown.
};

struct MsgObjectDead : fw::Message {
  MsgObjectDead(u32 deadType) : fw::Message(0x1000036, 0x20), deadType(deadType) {}

  u32 deadType;
};

struct MsgObjectStopAutoHeal : fw::Message {
  MsgObjectStopAutoHeal(bool isStop) : fw::Message(0x1000043, 0x20), isStop(isStop) {}

  bool isStop;
};

struct MsgObjectInvincible : fw::Message {
  MsgObjectInvincible(bool invincible, bool invincibleSub) : fw::Message(0x1000044, 0x20), invincible(invincible), invincibleSub(invincibleSub) {}

  bool invincible;
  bool invincibleSub;
};

struct MsgObjectLimitHP : fw::Message {
  MsgObjectLimitHP(u32 limitHp) : fw::Message(0x1000045, 0x20), limitHp(limitHp) {}

  u32 limitHp;
};

} // namespace gf
