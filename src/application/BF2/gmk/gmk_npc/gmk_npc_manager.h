#pragma once
#include <stddef.h>

#include "gf/data/gf_bdat_wrapper.h"
#include "gf/game/quest/gf_quest_id.h"
#include "mm_mtl/intrusive_list.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
}

namespace gmk {

class AGmkNpc;

class GmkNpcIdInfo {
public:
  struct BdatInfo {
    BdatInfo();

    void create(CBdatWrapper bdat, int id);
    void dispose();

    gf::QuestID m_questID; // Inferred role: quest; original member name unknown.
    u16 unknown04;         // Inferred role: shop id; original member name unknown.
    u16 unknown06;         // Inferred role: mount point; original member name unknown.
    u16 unknown08;         // Inferred role: mount object; original member name unknown.
    u16 unknown0a;         // Inferred role: mount point2; original member name unknown.
    u16 unknown0c;         // Inferred role: mount object2; original member name unknown.
  };

  // Layout evidence: GmkNpcIdInfo::create (0x71005f7068) copies these 16 bytes as two 64-bit words to the start of the info, and
  // GmkNpcManager::addGmkNpc (0x71005f84b4) stores the npc id at 0 and the bdat at 8. CBdatWrapper, as in BdatInfo::create,
  // gives the two separate address calculations for the load and store at 8; a raw pointer keeps the address in x27 across dispose.
  struct CreateInfo {
    CreateInfo() : unknown00(0), m_cBdatWrapper(nullptr) {}

    u16 unknown00; // Inferred role: npc id; original member name unknown.
    CBdatWrapper m_cBdatWrapper;
  };

  GmkNpcIdInfo(const CreateInfo *info = nullptr);
  ~GmkNpcIdInfo() { dispose(); }

  void create(const CreateInfo &info);
  void dispose();
  void update(f32 deltaTime, bool isCreate);
  void createGobInst();
  void disposeGobInst(bool isFadeOut);
  void addGmkNpc(AGmkNpc *npc);
  void removeGmkNpc(AGmkNpc *npc);
  void setActiveGmkNpc(AGmkNpc *npc);
  void unknown001();

  // Inferred helper: checks that the npc id info has been created; original name unknown.
  bool unknown002() const { return m_createInfo.unknown00 != 0 && m_createInfo.m_cBdatWrapper.unknown00 != nullptr && unknown10 != nullptr; }

  CreateInfo m_createInfo;                    // Inferred role: create info; original member name unknown.
  mm::mtl::IntrusiveList<AGmkNpc> *unknown10; // Inferred role: npcs; original member name unknown.
  AGmkNpc *m_aGmkNpc;                         // Inferred role: active npc; original member name unknown.
  BdatInfo m_bdatInfo;                        // Inferred role: bdat info; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown30;               // Inferred role: handle; original member name unknown.
};

static_assert(sizeof(GmkNpcIdInfo::BdatInfo) == 0xe, "");
static_assert(offsetof(GmkNpcIdInfo, unknown10) == 0x10, "");
static_assert(offsetof(GmkNpcIdInfo::CreateInfo, m_cBdatWrapper) == 0x08, "");
static_assert(sizeof(GmkNpcIdInfo::CreateInfo) == 0x10, "");
static_assert(offsetof(GmkNpcIdInfo, m_aGmkNpc) == 0x18, "");
static_assert(offsetof(GmkNpcIdInfo, m_bdatInfo) == 0x20, "");
static_assert(offsetof(GmkNpcIdInfo, unknown30) == 0x30, "");
static_assert(sizeof(GmkNpcIdInfo) == 0x38, "");

class GmkNpcManager {
public:
  explicit GmkNpcManager(u32 updateNpcNumPerFrame);
  virtual ~GmkNpcManager() { dispose(); }

  void create();
  void dispose();
  void update(f32 deltaTime);
  void updateImmediate(f32 deltaTime);
  void addGmkNpc(AGmkNpc *npc);
  void removeGmkNpc(AGmkNpc *npc);
  bool isGroupCondMatched(u16 group) const;
  GmkNpcIdInfo *getNpcIdInfoByNpcId(int npcId);
  const GmkNpcIdInfo *getNpcIdInfoByNpcId(int npcId) const;
  static int getNpcIdInfoIdxFromNpcId(int npcId);
  void setUpdateNpcNumPerFrame(u32 num) { unknown34 = num; }

  mm::mtl::Vector<GmkNpcIdInfo> unknown08; // Inferred role: npc id infos; original member name unknown.
  int unknown30;                           // Inferred role: first npc list bdat id; original member name unknown.
  u32 unknown34;                           // Inferred role: update npc num per frame; original member name unknown.
  u32 unknown38;                           // Inferred role: update npc index; original member name unknown.
  bool unknown3c;                          // Inferred role: create game entity; original member name unknown.
};

static_assert(offsetof(GmkNpcManager, unknown30) == 0x30, "");
static_assert(sizeof(GmkNpcManager) == 0x40, "");

} // namespace gmk
