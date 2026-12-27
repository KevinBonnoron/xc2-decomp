#pragma once
#include <stddef.h>

#include "gmk/gmk_base.h"
#include "gmk/gmk_cond.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_phantom.h"
#include "mm_mtl/intrusive_list.h"
#include "types.h"

struct CBdatWrapper;

namespace gmk {

class GmkTutorialGob;

class GmkTutorial : public AGmkBase, public mm::mtl::IntrusiveListNode<GmkTutorial> {
public:
  struct BdatInfo {
    BdatInfo() : unknown00(0) {}
    void create(CBdatWrapper bdat, int id, const AGmkBase &gmk);
    bool isCondMatched() const;

    u8 unknown00;                        // Inferred role: sys multi flag; original member name unknown.
    ScenarioFlagCond m_scenarioFlagCond; // Inferred role: scenario flag; original member name unknown.
    QuestFlagCond m_questFlagCond;       // Inferred role: quest flag; original member name unknown.
  };

  struct Data {
    const char *unknown00; // Inferred role: tutorial name; original member name unknown.
    int unknown08;         // Role and original member name unknown.
  };

  static const GmkType GMK_TYPE = GMK_TYPE_TUTORIAL; // Inferred name; shared by every gimmick class for the TGmkList templates.

  GmkTutorial();
  ~GmkTutorial() override { dispose(); }
  GmkType getGmkType() const override;
  int getGameFlagId() const;
  bool isBooted() const;
  void setBooted() const;
  bool isValid() const override;
  void create(const CreateInfo &info) override;
  void dispose() override;
  void update(f32 deltaTime) override;
  void updateInActiveList(f32 deltaTime);
  void beginTutorial();
  void debugDraw() const override;
  void disposeGmkPhantom();
  void createGmkPhantom();

  const BdatInfo *getBdatInfo() const { return reinterpret_cast<const BdatInfo *>(m_createInfo.unknown10); }
  const Data *getData() const { return static_cast<const Data *>(m_createInfo.unknown08); }

  GmkPhantom m_gmkPhantom; // Inferred role: phantom; original member name unknown.
  bool unknownf0;          // Role and original member name unknown.
};

static_assert(sizeof(GmkTutorial::BdatInfo) == 0xa, "");
static_assert(offsetof(GmkTutorial::Data, unknown08) == 0x08, "");
static_assert(offsetof(GmkTutorial, m_gmkPhantom) == 0x60, "");
static_assert(offsetof(GmkTutorial, unknownf0) == 0xf0, "");
static_assert(sizeof(GmkTutorial) == 0x100, "");

template <> inline void unknown022<GmkTutorialGob>(u8 *record, const char *strings) {
  GmkTutorial::Data *data = reinterpret_cast<GmkTutorial::Data *>(record);
  data->unknown00 = strings + reinterpret_cast<u64>(data->unknown00);
}

class GmkTutorialList : public TGmkList<GmkTutorial, GmkTutorial::BdatInfo, 0x4f545554, 4, GmkTutorialGob> {
public:
  explicit GmkTutorialList(u32 updateGmkNumPerFrame);
  ~GmkTutorialList() override { dispose(); }
  void setBootedOthers(const GmkTutorial &gmk) const;
};

} // namespace gmk
