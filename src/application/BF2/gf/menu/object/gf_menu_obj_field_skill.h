#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_object.h"
#include "gf/menu/gf_menu_sequence.h"
#include "gf/menu/list/gf_menu_field_skill_list.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"

namespace gf {
class GfMenuCallContext;
class GfMenuReferenceFs;
class GfMenuReferenceNumber;
struct GAME_VOICE_HANDLE;

class GfMenuObjFieldSkill : public GfMenuObject {
public:
  // The seven listeners are allocated with 0x28 bytes and constructed inline in GfMenuObjFieldSkill::initialize (0x71004671ec): the game zeroes 0x0c..0x1c with two 64-bit stores and stores the
  // owner at 0x20.
  class MainListener : public ui::UIObjectListener {
  public:
    MainListener(GfMenuObjFieldSkill *owner) : _0c(), m_menuObjFieldSkill(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjFieldSkill *m_menuObjFieldSkill; // Inferred role: owner; original member name unknown.
  };

  class InputListener : public ui::UIObjectListener {
  public:
    InputListener(GfMenuObjFieldSkill *owner) : _0c(), m_menuObjFieldSkill(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjFieldSkill *m_menuObjFieldSkill; // Inferred role: owner; original member name unknown.
  };

  class BladeListener : public ui::UIObjectListener {
  public:
    BladeListener(GfMenuObjFieldSkill *owner) : unknown0c(0), _10(), m_menuObjFieldSkill(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c; // Inferred role: shown flag; original member name unknown.
    u8 _10[0x1c - 0x10];
    GfMenuObjFieldSkill *m_menuObjFieldSkill; // Inferred role: owner; original member name unknown.
  };

  class BaseListener : public ui::UIObjectListener {
  public:
    BaseListener(GfMenuObjFieldSkill *owner) : unknown0c(0), unknown10(0), _14(), m_menuObjFieldSkill(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c; // Inferred role: row of the animation name table; original member name unknown.
    int unknown10; // Inferred role: skill animation started flag; original member name unknown.
    u8 _14[0x1c - 0x14];
    GfMenuObjFieldSkill *m_menuObjFieldSkill; // Inferred role: owner; original member name unknown.
  };

  class TotalListener : public ui::UIObjectListener {
  public:
    TotalListener(GfMenuObjFieldSkill *owner) : unknown0c(0), _10(), m_menuObjFieldSkill(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c; // Inferred role: shown flag; original member name unknown.
    u8 _10[0x1c - 0x10];
    GfMenuObjFieldSkill *m_menuObjFieldSkill; // Inferred role: owner; original member name unknown.
  };

  class ResultListener : public ui::UIObjectListener {
  public:
    ResultListener(GfMenuObjFieldSkill *owner) : unknown0c(0), unknown10(0), _14(), m_menuObjFieldSkill(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c; // Inferred role: result shown flag; original member name unknown.
    int unknown10; // Inferred role: result type, 0 for success; original member name unknown.
    u8 _14[0x1c - 0x14];
    GfMenuObjFieldSkill *m_menuObjFieldSkill; // Inferred role: owner; original member name unknown.
  };

  class SkillInfoListener : public ui::UIObjectListener {
  public:
    SkillInfoListener(GfMenuObjFieldSkill *owner) : unknown0c(0), unknown10_u64(0), _18(), m_menuObjFieldSkill(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c; // Inferred role: blade shown flag; original member name unknown.
    // Both views are in the game's accesses: 32-bit loads and stores of each member, and one 64-bit store of zero for both (str xzr) by the first event.
    union {
      u64 unknown10_u64; // 64-bit view of the two members below; original member name unknown.
      struct {
        int unknown10; // Inferred role: skill shown flag; original member name unknown.
        u32 unknown14; // Inferred role: blade; original member name unknown.
      };
    };
    u8 _18[0x1c - 0x18];
    GfMenuObjFieldSkill *m_menuObjFieldSkill; // Inferred role: owner; original member name unknown.
  };

  struct OpenSkillInfoParam {
    u32 unknown00_0 : 16; // Inferred role: skill; original member name unknown.
    u32 unknown00_16 : 8; // Inferred role: level; original member name unknown.
    u32 unknown00_24 : 8; // Role and original member name unknown, completes the 32-bit word that openSkillInfo loads at once.
    u8 _04[0x0c - 0x04];
    u16 unknown0c; // Inferred role: blade; original member name unknown.
  };

  struct OpenResultParam {
    u8 unknown00;  // Inferred role: result type; original member name unknown.
    u8 *unknown08; // Inferred role: message bdat; original member name unknown.
    u32 unknown10; // Inferred role: message id; original member name unknown.
    u32 unknown14; // Inferred role: result parameter; original member name unknown.
  };

  struct OpenTotalParam {
    struct unknown001 {
      u16 unknown00; // Inferred role: field skill id; original member name unknown.
      u8 unknown02;  // Inferred role: skill level; original member name unknown.
    };

    OpenTotalParam() : unknown00(nullptr), unknown08(0), unknown10(), unknown20(false) {}

    u8 *unknown00;                                 // Inferred role: message bdat; original member name unknown.
    int unknown08;                                 // Inferred role: message id; original member name unknown.
    mm::mtl::FixedVector<unknown001, 2> unknown10; // Inferred role: total skills; original member name unknown.
    bool unknown20;                                // Inferred role: no skill to show; original member name unknown.
  };

  // Declaration only (1.0.0 0x7100466ab0): GfMenuManager::reciveEvent creates the object with it (0x71003c4130).
  GfMenuObjFieldSkill(u32 handle);
  ~GfMenuObjFieldSkill() override;
  static void attachSkip(GfMenuCallContext *context);
  void initialize() override;
  void finalize() override;
  void update() override;
  static void applyImageParam(u32 handle);
  static void close(GfMenuCallContext *context);
  static void setSkipInput(GfMenuCallContext *context, bool skip);
  static void openSkillInfo(GfMenuCallContext *context, u8 unknown, const OpenSkillInfoParam &param);
  static void closeSkillInfo(GfMenuCallContext *context, u8 unknown);
  static void openResult(GfMenuCallContext *context, const OpenResultParam &param);
  static void closeResult(GfMenuCallContext *context);
  static void openTotalInfo(GfMenuCallContext *context, const OpenTotalParam &param);
  static void closeTotalInfo(GfMenuCallContext *context);
  static void addTotalSkillLevel(u8 skill, u8 level);
  static void setCurrentTotalSkill(u8 skill);
  static void undoTotalSkillLevel(u8 skill);
  bool seqWaitVoice();

  u8 _24[0x28 - 0x24];
  // FixedArray, not a plain array: in TotalListener::reciveEvent (0x7100469078) the game loads the owner (ldr x9, [x19, #0x20]) before it computes the index (sub x20, x8, #1) at 0x710046954c, the
  // order of an operator[] call (object first, then argument); with `IntrusivePtr<...> unknown28[2]` the index comes first (524 instructions, one row apart).
  mm::mtl::FixedArray<mm::mtl::IntrusivePtr<GfMenuReferenceNumber>, 2>
      unknown28; // Inferred role: reference numbers of the two total skills, indexed by the skill of the event (TotalListener::reciveEvent); original member name unknown.
  mm::mtl::FixedArray<mm::mtl::IntrusivePtr<GfMenuReferenceNumber>, 2> unknown38; // Inferred role: reference numbers of the two total gauges, indexed like unknown28; original member name unknown.
  GfMenuFieldSkillList *m_menuFieldSkillList;                                     // Inferred role: field skills; original member name unknown.
  mm::mtl::IntrusivePtr<GfMenuReferenceFs> unknown50;                             // Inferred role: field skill reference; original member name unknown.
  // Both views are in the game's accesses: SkillInfoListener::reciveEvent copies it whole into unknown50 (one 32-bit load and store) and stores the 24-bit word of the event parameters (and w,
  // #0xffffff).
  union {
    MenuFieldSkill unknown58; // Inferred role: field skill shown by the skill info; original member name unknown.
    u32 unknown58_u32;        // 32-bit view of the field skill and its level; original member name unknown.
  };
  // Decision 2026-11-14 #19: two bools instead of the former u16, as the byte accesses of two game functions show: BaseListener::reciveEvent (ldrb at 0x7100468ad4, and ldrh then and w10, w9, #0xff /
  // cmp w9, #0x100 at 0x7100468a14) and TotalListener::reciveEvent (strb at 0x7100469600, 0x710046960c, 0x7100469798).
  bool unknown5c; // Inferred role: treasure request flag, read as a byte by BaseListener::reciveEvent (0x7100468ad4); original member name unknown.
  bool unknown5d; // Inferred role: treasure without skill object flag, tested with unknown5c by BaseListener::reciveEvent (0x7100468a14); original member name unknown.
  u8 _5e[0x60 - 0x5e];
  u32 unknown60; // Inferred role: main object handle, set by the closing event of the main listener; original member name unknown.
  u8 _64[0x68 - 0x64];
  GAME_VOICE_HANDLE *m_GAME_VOICE_HANDLE;           // Inferred role: playing voice; original member name unknown.
  GfMenuSequence<GfMenuObjFieldSkill, 4> unknown70; // Inferred role: queued steps; original member name unknown.
};

static_assert(offsetof(GfMenuObjFieldSkill, unknown28) == 0x28, "");
static_assert(offsetof(GfMenuObjFieldSkill, m_menuFieldSkillList) == 0x48, "");
static_assert(offsetof(GfMenuObjFieldSkill, unknown38) == 0x38, "");
static_assert(offsetof(GfMenuObjFieldSkill, unknown50) == 0x50, "");
static_assert(offsetof(GfMenuObjFieldSkill::MainListener, m_menuObjFieldSkill) == 0x20, "");
static_assert(offsetof(GfMenuObjFieldSkill::InputListener, m_menuObjFieldSkill) == 0x20, "");
static_assert(offsetof(GfMenuObjFieldSkill::TotalListener, unknown0c) == 0x0c, "");
static_assert(offsetof(GfMenuObjFieldSkill::TotalListener, m_menuObjFieldSkill) == 0x20, "");
static_assert(offsetof(GfMenuObjFieldSkill::ResultListener, unknown0c) == 0x0c, "");
static_assert(offsetof(GfMenuObjFieldSkill::ResultListener, unknown10) == 0x10, "");
static_assert(offsetof(GfMenuObjFieldSkill::ResultListener, m_menuObjFieldSkill) == 0x20, "");
static_assert(offsetof(GfMenuObjFieldSkill::BladeListener, unknown0c) == 0x0c, "");
static_assert(offsetof(GfMenuObjFieldSkill::BaseListener, unknown0c) == 0x0c, "");
static_assert(offsetof(GfMenuObjFieldSkill::BaseListener, unknown10) == 0x10, "");
static_assert(offsetof(GfMenuObjFieldSkill::BaseListener, m_menuObjFieldSkill) == 0x20, "");
static_assert(offsetof(GfMenuObjFieldSkill, unknown60) == 0x60, "");
static_assert(offsetof(GfMenuObjFieldSkill, unknown58) == 0x58, "");
static_assert(offsetof(GfMenuObjFieldSkill::SkillInfoListener, unknown0c) == 0x0c, "");
static_assert(offsetof(GfMenuObjFieldSkill::SkillInfoListener, unknown10) == 0x10, "");
static_assert(offsetof(GfMenuObjFieldSkill::SkillInfoListener, unknown14) == 0x14, "");
static_assert(offsetof(GfMenuObjFieldSkill::SkillInfoListener, m_menuObjFieldSkill) == 0x20, "");
static_assert(offsetof(GfMenuObjFieldSkill, unknown5c) == 0x5c, "");
static_assert(offsetof(GfMenuObjFieldSkill, unknown5d) == 0x5d, "");
static_assert(offsetof(GfMenuObjFieldSkill, m_GAME_VOICE_HANDLE) == 0x68, "");
static_assert(offsetof(GfMenuObjFieldSkill, unknown70) == 0x70, "");
static_assert(sizeof(GfMenuObjFieldSkill) == 0x1d0, "");

} // namespace gf
