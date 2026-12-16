#pragma once
#include <stddef.h>

#include "gf/menu/adapter/gf_menu_adapter.h"
#include "gf/menu/gf_menu_reference_number.h"
#include "gf/menu/list/gf_menu_id_list.h"
#include "gf/menu/list/gf_menu_mission_list.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/reference_object.h"
#include "types.h"

namespace ui {
class UIObjectPlugin;
} // namespace ui

namespace gf {

class GfMenuBladeList;

class GfMenuMissionAdapter : public GfMenuAdapter {
public:
  struct TypeInfo {
    bool (GfMenuMissionAdapter::*update)();
    PluginSetup setup;
  };

  class IConverter {
  public:
    virtual ~IConverter() {}
    virtual u32 getMissionId() = 0;
  };

  class MissionListConverter : public IConverter {
  public:
    MissionListConverter(GfMenuMissionList *list, u32 listIndex) : list(list), listIndex(listIndex) { list->addRef(); }
    ~MissionListConverter() override { mm::mtl::safeRelease(list); }
    u32 getMissionId() override;

    GfMenuMissionList *list;
    u32 listIndex;
  };

  class ReferenceConverter : public IConverter {
  public:
    ReferenceConverter(mm::mtl::IntrusivePtr<GfMenuReferenceNumber> number) : number(number) {}
    ~ReferenceConverter() override { number = nullptr; }
    u32 getMissionId() override;

    mm::mtl::IntrusivePtr<GfMenuReferenceNumber> number;
  };

  class ListConverter : public IConverter {
  public:
    ListConverter(GfMenuIDList *list, u32 listIndex) : list(list), listIndex(listIndex) { list->addRef(); }
    ~ListConverter() override { mm::mtl::safeRelease(list); }
    u32 getMissionId() override;

    GfMenuIDList *list;
    u32 listIndex;
  };

  class ReferenceMissionConverter : public IConverter {
  public:
    u32 getMissionId() override;
  };

  static GfMenuMissionAdapter *createFromReferenceMission(u32 handle, u32 type, u32 index, bool isUpdateAlways);
  static GfMenuMissionAdapter *createFromCoverter(u32 handle, u32 type, IConverter *converter, bool isUpdateAlways);
  static GfMenuMissionAdapter *createFromList(u32 handle, u32 type, GfMenuIDList *list, u32 index, GfMenuBladeList *bladeList, bool isUpdateAlways);
  static GfMenuMissionAdapter *createFromMissionList(u32 handle, u32 type, GfMenuMissionList *list, u32 index, bool isUpdateAlways);
  static GfMenuMissionAdapter *createFromReference(u32 handle, u32 type, mm::mtl::IntrusivePtr<GfMenuReferenceNumber> number, bool isUpdateAlways);
  static GfMenuMissionAdapter *createFromBladeList(u32 handle, u32 type, u32 mission, GfMenuBladeList *list, bool isUpdateAlways);
  static GfMenuMissionAdapter *createFromReferenceMissionBladeList(u32 handle, u32 type, int index, GfMenuBladeList *list, bool isUpdateAlways);
  GfMenuMissionAdapter(ui::UIObjectPlugin *plugin, bool isUpdateAlways);
  ~GfMenuMissionAdapter() override;
  static GfMenuMissionAdapter *create(u32 handle, u32 type, u32 mission, bool isUpdateAlways);
  bool update_MissionName();
  bool update_MissionSummary();
  bool update_MissionCategoryIcon();
  bool update_MissionTime();
  bool update_MissionTimeRemain();
  bool update_MissionStatusIcon();
  bool update_MissionStatus();
  bool update_MissionStatusColor();
  bool update_MissionRewardGold();
  bool update_MissionRewardGoldBonus();
  bool update_MissionRewardExp();
  bool update_MissionRewardZone();
  bool update_MissionRewardZonePoint();
  bool update_MissionRewardZonePointBonus();
  bool update_MissionRewardIdeaPoint();
  bool update_MissionRewardMerPoint();
  bool update_MissionFieldSkill();
  bool update_MissionCond();
  bool update_MissionCondIcon();
  bool update_MissionCondParam();
  bool update_MissionCondLv();
  bool update_MissionCondBladeMax();
  bool update_MissionCondBladeCount();
  bool update_MissionCondCheckIcon();
  bool update_MissionCondCheckDisp();
  bool update_MissionTeamIcon();
  bool update_MissionPartyIcon();
  bool update_MissionStateIcon();
  bool update_MissionNewDisp();
  bool update_MissionCondParamIcon();
  bool update_MissionProgressDisp();
  bool update_MissionFieldSkillColor();
  bool update_MemberFieldSkillLv();
  bool update_MemberFieldSkillColor();
  bool update_MissionTimeOriginal();
  bool update_MissionTimeAdjust();
  bool update_MissionFieldSkillDisp();
  bool update_MissionFieldSkillLevelCount();
  bool update_MissionFieldSkillBladeCount();
  bool update_MissionFieldSkillBladeMax();
  void update(const fw::UpdateInfo &info) override;
  int getStat(u32 mission, bool isOrderParty);

  mm::mtl::Delegate<bool()> unknown30; // Inferred role: updater; original member name unknown.
  IConverter *m_iConverter;            // Inferred role: converter; original member name unknown.
  u32 unknown58;                       // Inferred role: mission; original member name unknown.
  int unknown5c;                       // Inferred role: mission status; original member name unknown.
  u32 unknown60;                       // Role and original member name unknown.
  int unknown64;                       // Role and original member name unknown.
  GfMenuBladeList *m_menuBladeList;    // Inferred role: blade list; original member name unknown.
  int unknown70;                       // Inferred role: task; original member name unknown.
};

static_assert(offsetof(GfMenuMissionAdapter, unknown30) == 0x30, "");
static_assert(offsetof(GfMenuMissionAdapter, m_iConverter) == 0x50, "");
static_assert(offsetof(GfMenuMissionAdapter, unknown58) == 0x58, "");
static_assert(offsetof(GfMenuMissionAdapter, unknown5c) == 0x5c, "");
static_assert(offsetof(GfMenuMissionAdapter, unknown60) == 0x60, "");
static_assert(offsetof(GfMenuMissionAdapter, m_menuBladeList) == 0x68, "");
static_assert(offsetof(GfMenuMissionAdapter, unknown70) == 0x70, "");
static_assert(sizeof(GfMenuMissionAdapter) == 0x78, "");

} // namespace gf
