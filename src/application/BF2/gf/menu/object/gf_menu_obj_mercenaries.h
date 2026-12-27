#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_object.h"
#include "gf/menu/gf_menu_sequence.h"
#include "mm_mtl/intrusive_ptr.h"
#include "types.h"
#include "ui/event/ui_object_listener.h"

namespace mm {
namespace mtl {
class ReferenceObject;
} // namespace mtl
} // namespace mm

namespace ui {
class UICtrlCursorSelect;
class UIObjectAcc;
class UISelectObjList;
} // namespace ui

namespace gf {

class GfMenuBladeList;
class GfMenuCallContext;
class GfMenuFieldSkillList;
class GfMenuMissionList;
class GfMenuReferenceNumber;
class GfMenuTeamList;

class GfMenuObjMercenaries : public GfMenuObject {
public:
  class MainListener : public ui::UIObjectListener {
  public:
    MainListener(GfMenuObjMercenaries *owner) : _0c(), m_menuObjMercenaries(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjMercenaries *m_menuObjMercenaries; // Inferred role: owner; original member name unknown.
  };

  class LocationListener : public ui::UIObjectListener {
  public:
    LocationListener(GfMenuObjMercenaries *owner) : _0c(), m_menuObjMercenaries(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjMercenaries *m_menuObjMercenaries; // Inferred role: owner; original member name unknown.
  };

  class LocationSelectListener : public ui::UIObjectListener {
  public:
    LocationSelectListener(GfMenuObjMercenaries *owner) : _0c(), m_menuObjMercenaries(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjMercenaries *m_menuObjMercenaries; // Inferred role: owner; original member name unknown.
  };

  class MissionFieldSkillListener : public ui::UIObjectListener {
  public:
    MissionFieldSkillListener(GfMenuObjMercenaries *owner) : _0c(), m_menuObjMercenaries(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjMercenaries *m_menuObjMercenaries; // Inferred role: owner; original member name unknown.
  };

  class MissionListener : public ui::UIObjectListener {
  public:
    MissionListener(GfMenuObjMercenaries *owner) : _0c(), m_menuObjMercenaries(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjMercenaries *m_menuObjMercenaries; // Inferred role: owner; original member name unknown.
  };

  class MissionDetailListener : public ui::UIObjectListener {
  public:
    MissionDetailListener(GfMenuObjMercenaries *owner) : _0c(), m_menuObjMercenaries(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjMercenaries *m_menuObjMercenaries; // Inferred role: owner; original member name unknown.
  };

  class MissionRewardListener : public ui::UIObjectListener {
  public:
    MissionRewardListener(GfMenuObjMercenaries *owner) : _0c(), m_menuObjMercenaries(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];
    GfMenuObjMercenaries *m_menuObjMercenaries; // Inferred role: owner; original member name unknown.
  };

  class MissionListListener : public ui::UIObjectListener {
  public:
    MissionListListener(GfMenuObjMercenaries *owner) : _0c(), m_menuObjMercenaries(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];                        // Actively zero-initialized unknown byte range, NOT padding; original name/role unknown.
    GfMenuObjMercenaries *m_menuObjMercenaries; // Inferred role: owner; original member name unknown.
  };

  class LaunchListener : public ui::UIObjectListener {
  public:
    LaunchListener(GfMenuObjMercenaries *owner) : _0c(), m_menuObjMercenaries(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    u8 _0c[0x1c - 0x0c];                        // Actively zero-initialized unknown byte range, NOT padding; original name/role unknown.
    GfMenuObjMercenaries *m_menuObjMercenaries; // Inferred role: owner; original member name unknown.
  };

  GfMenuObjMercenaries(u32 handle);
  ~GfMenuObjMercenaries() override;
  static void setupLocationSelect(ui::UIObjectAcc &acc);
  static void setupLocationZone(ui::UIObjectAcc &acc, u16 zone);
  static void setupMission(ui::UIObjectAcc &acc);
  static void setupLocation(ui::UIObjectAcc &acc);
  static void setupMissionList(ui::UIObjectAcc &acc, GfMenuMissionList *list);
  static void setupMissionFieldSkill(ui::UIObjectAcc &acc, const GfMenuBladeList *blades);
  static void setupFormBladeSelect(ui::UIObjectAcc &acc, const GfMenuBladeList *blades);
  static void setupReward(ui::UIObjectAcc &acc, const GfMenuBladeList *blades);
  static void setupMissionDetail(ui::UIObjectAcc &acc, GfMenuBladeList *blades, mm::mtl::IntrusivePtr<GfMenuReferenceNumber> number);
  static void setupMercenaries(ui::UIObjectAcc &acc);
  static void updateTeamList(GfMenuTeamList *list);
  static void updateMissionList(GfMenuMissionList *list, u16 zone);
  static void updateBladeListReserver(GfMenuBladeList *list);
  static void updateBladeList(GfMenuBladeList *list, u32 team);
  static void updateFieldSkillList(GfMenuFieldSkillList *list, const GfMenuBladeList *blades);
  static bool isExistFieldSkill(u32 mission, u32 index);
  static void moveFieldSkillStart(ui::UIObjectAcc &acc, u32 mission, u32 index);
  static void moveFieldSkillEnd(ui::UIObjectAcc &acc, u32 mission, u32 index);
  static void setupMercenariesCondParam(ui::UIObjectAcc &acc, int index, u32 type, const char *adapterFormat, const char *iconFormat);
  static bool isInvokeFieldSkill(u32 mission, u32 team);
  static void sendEvent(u32 handle, u32 type, u32 param);
  static void changeScreen(u32 handle, u32 screen, bool isOpen, u32 layer);
  static int setFadeIn(u32 handle);
  static int setFadeOut(u32 handle);
  void initialize() override;
  void finalize() override;
  void update() override;
  bool seqRewardStart();
  bool seqRewardStart2();
  bool seqRewardStart3();
  bool seqRewardComp();
  bool seqRewardComp2();
  bool seqRewardComp3();
  bool seqRewardComp4();
  bool seqRewardComp5();

  u8 _24[0x28 - 0x24];
  GfMenuCallContext *m_menuCallContext; // Inferred role: call context; original member name unknown.
  ui::UISelectObjList *unknown30;       // Inferred role: list objects, not cleared by the constructor; original member name unknown.
  mm::mtl::ReferenceObject *unknown38;  // Inferred role: reference-counted object; type and original member name unknown.
  ui::UISelectObjList *unknown40;       // Inferred role: list objects; original member name unknown.
  mm::mtl::ReferenceObject *unknown48;  // Inferred role: reference-counted object; type and original member name unknown.
  GfMenuBladeList *unknown50;           // Inferred role: blades; original member name unknown.
  GfMenuFieldSkillList *unknown58;      // Inferred role: field skills; original member name unknown.
  GfMenuBladeList *unknown60;           // Inferred role: blades; original member name unknown.
  GfMenuMissionList *m_menuMissionList; // Inferred role: missions; original member name unknown.
  GfMenuTeamList *m_menuTeamList;       // Inferred role: teams; original member name unknown.
  mm::mtl::ReferenceObject *unknown78;  // Inferred role: reference-counted object; type and original member name unknown.
  mm::mtl::ReferenceObject *unknown80;  // Inferred role: reference-counted object; type and original member name unknown.
  mm::mtl::ReferenceObject *unknown88;  // Inferred role: reference-counted object; type and original member name unknown.
  ui::UICtrlCursorSelect *unknown90;    // Inferred role: mission list cursor, made by GfMenuObjUtil::createCursor in MissionListListener::reciveEvent; original member name unknown.
  u32 unknown98;                        // Role and original member name unknown, cleared by the constructor.
  u16 unknown9c;                        // Role and original member name unknown, set to 1 by the constructor.
  u16 unknown9e;                        // Role and original member name unknown, cleared by the constructor.
  u16 unknowna0;                        // Role and original member name unknown, cleared by the constructor.
  u8 _a2[0xa8 - 0xa2];
  GfMenuBladeList *unknown0a8;      // Inferred role: blades; original member name unknown.
  GfMenuFieldSkillList *unknown0b0; // Inferred role: field skills; original member name unknown.
  GfMenuBladeList *unknown0b8;      // Inferred role: blades; original member name unknown.
  GfMenuBladeList *unknown0c0;      // Inferred role: blades; original member name unknown.
  GfMenuBladeList *unknown0c8;      // Inferred role: blades; original member name unknown.
  u16 unknown0d0[8];                // Role and original member name unknown, cleared by the constructor.
  u16 unknown0e0;                   // Role and original member name unknown, cleared by the constructor.
  u8 _e2[0xe8 - 0xe2];
  GfMenuSequence<GfMenuObjMercenaries, 8> unknown0e8; // Inferred role: queued steps; original member name unknown.
  int unknown378;                                     // Inferred role: control of the reward screen steps; original member name unknown.
  u8 _37c[0x380 - 0x37c];
  mm::mtl::IntrusivePtr<GfMenuReferenceNumber> unknown380; // Inferred role: reference number; original member name unknown.
  u32 unknown388;                                          // Role and original member name unknown, cleared by the constructor.
};

static_assert(offsetof(GfMenuObjMercenaries, m_menuCallContext) == 0x28, "");
static_assert(offsetof(GfMenuObjMercenaries::MainListener, m_menuObjMercenaries) == 0x20, "");
static_assert(offsetof(GfMenuObjMercenaries, unknown30) == 0x30, "");
static_assert(offsetof(GfMenuObjMercenaries, unknown90) == 0x90, "");
static_assert(offsetof(GfMenuObjMercenaries::MissionListListener, m_menuObjMercenaries) == 0x20, "");
static_assert(sizeof(GfMenuObjMercenaries::MissionListListener) == 0x28, "");
static_assert(offsetof(GfMenuObjMercenaries::LaunchListener, m_menuObjMercenaries) == 0x20, "");
static_assert(sizeof(GfMenuObjMercenaries::LaunchListener) == 0x28, "");
static_assert(offsetof(GfMenuObjMercenaries, unknown98) == 0x98, "");
static_assert(offsetof(GfMenuObjMercenaries, unknown0a8) == 0xa8, "");
static_assert(offsetof(GfMenuObjMercenaries, unknown0d0) == 0xd0, "");
static_assert(offsetof(GfMenuObjMercenaries, unknown0e0) == 0xe0, "");
static_assert(offsetof(GfMenuObjMercenaries, unknown0e8) == 0xe8, "");
static_assert(offsetof(GfMenuObjMercenaries, unknown378) == 0x378, "");
static_assert(offsetof(GfMenuObjMercenaries, unknown380) == 0x380, "");
static_assert(offsetof(GfMenuObjMercenaries, unknown388) == 0x388, "");

} // namespace gf
