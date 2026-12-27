#include "gf/field/gf_gmk_locator_atlas.h"

#include <array>
#include <string.h>

#include "bdat.h"
#include "framework/debug/debug_draw.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_map.h"
#include "gf/field/gf_field_gimmick.h"
#include "gf/game/gf_game_manager.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_map_info.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_manager.h"
#include "mm_math/mm_aabb.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec2.h"
#include "mtl/alloc_handle.h"

namespace gf {

GfGmkLocatorAtlas::GfGmkLocatorAtlas(const CreateInfo *info) : m_createInfo(), unknown58(-1), unknown60(nullptr), unknown70(nullptr), unknown438(nullptr) {
  if (info != nullptr) {
    create(*info);
  }
}

void GfGmkLocatorAtlas::create(const CreateInfo &info) {
  dispose();
  m_createInfo = info;
  if (unknown30.size() == 0) {
    createBdatInfos();
  }
  void (GfGmkLocatorAtlas::*seq)(f32) = &GfGmkLocatorAtlas::seqWaitToCreateCurMapGmkSet;
  if (GfGameManager::getMapID() != info.unknown00) {
    gmk::GmkSet::CreateInfo setInfo;
    setInfo.m_ALLOC_HANDLE = getAllocator(ALLOCATOR_UNKNOWN_8)->getMemHandle();
    setInfo.unknown04 = GfFieldGimmick::getBdatIdFrom_FLD_maplist_To_RSC_GmkSetList(info.unknown00);
    setInfo.unknown24 = true;
    unknown70.create(setInfo);
    unknown60 = &unknown70;
    seq = &GfGmkLocatorAtlas::seqWaitToCreateGmkSet;
  }
  unknown438 = seq;
}

void GfGmkLocatorAtlas::dispose() {
  unknown438 = nullptr;
  unknown410.destroy();
  unknown70.dispose();
  unknown60 = nullptr;
  disposeBdatInfos();
  // The game stores the default values of CreateInfo field by field (0x71002df540: no temporary on the stack);
  // `m_createInfo = CreateInfo();` builds the object in a stack copy first and compiles to 84 instructions against the game's 81.
  m_createInfo.unknown00 = 0;
  m_createInfo.unknown04 = 0;
  m_createInfo.unknown10.min = mm::Vec3(1.0e12f, 1.0e12f, 1.0e12f);
  m_createInfo.unknown10.max = mm::Vec3(-1.0e12f, -1.0e12f, -1.0e12f);
}

const GfGmkLocatorAtlas::BdatInfo *GfGmkLocatorAtlas::getBdatInfo(int id) const {
  if (m_createInfo.unknown00 > 0) {
    s32 index = id - unknown58;
    if (index >= 0 && !(unknown30.size() <= static_cast<size_t>(index))) {
      return &unknown30[index];
    }
  }
  return nullptr;
}

void GfGmkLocatorAtlas::createBdatInfos() {
  disposeBdatInfos();
  u8 *bdat = GfDataBdat::getFP(BDAT_MNU_MAP_INFO);
  unknown30.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
  int count = Bdat::getIdCount(bdat);
  unknown30.reserve(count);
  unknown30.resize(count);
  unknown58 = Bdat::getIdTop(bdat);
  for (int i = 0; i < count; i++) {
    BdatInfo &info = unknown30[i];
    int id = unknown58 + i;
    info.unknown00 = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "level_name", id, gmk::BDAT_TYPE_UNKNOWN_7));
    info.unknown08 = Bdat::getValCheck(bdat, "level_priority", id, gmk::BDAT_TYPE_UNKNOWN_2);
  }
}

void GfGmkLocatorAtlas::disposeBdatInfos() {
  unknown58 = -1;
  unknown30.destroy();
}

void GfGmkLocatorAtlas::update(f32 deltaTime) {
  if (m_createInfo.unknown00 > 0) {
    if (unknown70.isValid()) {
      unknown70.update(deltaTime);
    }
    if (unknown438) {
      (this->*unknown438)(deltaTime);
    }
  }
}

bool GfGmkLocatorAtlas::isBelongToCurMap(const mm::Vec3 &position) const {
  if (m_createInfo.unknown00 <= 0 || m_createInfo.unknown04 <= 0) {
    return false;
  }
  const BdatInfo *info = getBdatInfo(m_createInfo.unknown04);
  if (info == nullptr || GfMenuMapInfo::get() == nullptr) {
    return false;
  }
  const char *mapName = GfDataMap::getMapResourceNameByMapID(m_createInfo.unknown00);
  if (mapName == nullptr) {
    return false;
  }
  int mapIndex = GfMenuMapInfo::getMapInfoIndex(mapName);
  const char *levelName = info->unknown00;
  if (levelName == nullptr) {
    return false;
  }
  const GfMenuMapInfo::MapAreaInfo *area = GfMenuMapInfo::getMapAreaFromName(mapIndex, levelName);
  if (area == nullptr) {
    return false;
  }
  u16 priority;
  if (position.x < area->unknown20 || area->unknown2c <= position.x || position.y < area->unknown24 || area->unknown30 <= position.y || position.z < area->unknown28 || area->unknown34 <= position.z) {
    priority = 0;
  } else {
    priority = info->unknown08;
  }
  u32 areaCount = GfMenuMapInfo::getMapAreaCount(mapIndex);
  for (u32 i = 0; i < areaCount; i++) {
    const GfMenuMapInfo::MapAreaInfo *other = GfMenuMapInfo::getMapArea(mapIndex, i);
    if (other == nullptr || strncmp(other->unknown00, levelName, 0x1f) == 0) {
      continue;
    }
    if (position.x < other->unknown20 || other->unknown2c <= position.x || position.y < other->unknown24 || other->unknown30 <= position.y || position.z < other->unknown28 ||
        other->unknown34 <= position.z) {
      continue;
    }
    u16 otherPriority = 0xffff;
    u32 bdatInfoNum = unknown30.size();
    for (u32 j = 0; j < bdatInfoNum; j++) {
      const BdatInfo &bdatInfo = unknown30[j];
      if (strcmp(bdatInfo.unknown00, other->unknown00) == 0) {
        otherPriority = bdatInfo.unknown08;
        break;
      }
    }
    if (priority > otherPriority) {
      return false;
    }
  }
  return true;
}

namespace {

// Inferred role: gimmick type of a locator group and whether its instances need a bound field skip id; original name unknown.
struct unknown001 {
  u32 unknown00;  // Inferred role: gimmick type; original member name unknown.
  bool unknown04; // Inferred role: needs a bound field skip id; original member name unknown.
};

const std::array<unknown001, 13> unknown002 = {{
    {gmk::GMK_TYPE_LANDMARK, false},
    {gmk::GMK_TYPE_ENEMY, false},
    {gmk::GMK_TYPE_ROUTED_ENEMY, false},
    {gmk::GMK_TYPE_COLLECTION, false},
    {gmk::GMK_TYPE_KIZUNA_TALK, false},
    {gmk::GMK_TYPE_NPC, false},
    {gmk::GMK_TYPE_ROUTED_NPC, false},
    {gmk::GMK_TYPE_SALVAGE, false},
    {gmk::GMK_TYPE_MAP_JUMP, false},
    {gmk::GMK_TYPE_TBOX, true},
    {gmk::GMK_TYPE_JUMP, true},
    {gmk::GMK_TYPE_WARP, true},
    {gmk::GMK_TYPE_MAP_GIMMICK, true},
}};

} // namespace

void GfGmkLocatorAtlas::seqWaitToCreateGmkSet(f32) {
  if (!unknown60->isValid() || !unknown60->isGmkListsCreated()) {
    return;
  }
  if (unknown70.isValid() && !unknown70.updateImmediate()) {
    return;
  }
  unknown410.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
  unknown410.reserve(13);
  bool isOtherMap = !unknown70.isValid();
  for (u32 i = 0; i < unknown002.size(); i++) {
    gmk::GmkType type = static_cast<gmk::GmkType>(unknown002[i].unknown00);
    const gmk::IGmkList *list = unknown60->getGmkList(type);
    if (list == nullptr || !list->isValid()) {
      continue;
    }
    {
      GfGmkLocators group;
      group.unknown28 = type;
      unknown410.push_back(group);
    }
    GfGmkLocators &locators = unknown410.back();
    u32 count = list->getInstNum();
    locators.unknown00.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
    locators.unknown00.reserve(count);
    if (count == 0) {
      continue;
    }
    bool needsFsId = unknown002[i].unknown04;
    for (u32 j = 0; j < count; j++) {
      const gmk::AGmkBase *gmk = list->getInst(j);
      if (gmk == nullptr || !gmk->isValid()) {
        continue;
      }
      if (needsFsId && static_cast<u16>(gmk::getBindedFsId(*gmk)) == 0) {
        continue;
      }
      {
        GfGmkLocator empty(nullptr);
        locators.unknown00.push_back(empty);
      }
      GfGmkLocator &locator = locators.unknown00.back();
      GfGmkLocator::CreateInfo info;
      info.unknown08 = isOtherMap;
      info.unknown00 = gmk;
      locator.create(info);
      if (m_createInfo.unknown10.min.x < m_createInfo.unknown10.max.x && m_createInfo.unknown10.min.y < m_createInfo.unknown10.max.y && m_createInfo.unknown10.min.z < m_createInfo.unknown10.max.z) {
        u32 positionNum = locator.getPosNum();
        if (positionNum != 0) {
          bool isInside = true;
          for (u32 k = 0; k < positionNum; k++) {
            const mm::Vec3 *position = locator.getPos(k);
            if (!m_createInfo.unknown10.unknown011(*position)) {
              isInside = false;
              break;
            }
            if (type != gmk::GMK_TYPE_LANDMARK && m_createInfo.unknown04 > 0 && !isBelongToCurMap(*position)) {
              isInside = false;
              break;
            }
          }
          if (!isInside) {
            locators.unknown00.pop_back();
          }
        }
      }
    }
  }
  unknown438 = nullptr;
}

void GfGmkLocatorAtlas::seqWaitToCreateCurMapGmkSet(f32) {
  gmk::GmkManager *manager = gmk::GmkManager::get();
  if (!manager->unknownf358.empty()) {
    unknown60 = manager->unknownf358[0];
    unknown438 = &GfGmkLocatorAtlas::seqWaitToCreateGmkSet;
  }
}

void GfGmkLocatorAtlas::debugDraw() const {
  if (m_createInfo.unknown10.min.x < m_createInfo.unknown10.max.x && m_createInfo.unknown10.min.y < m_createInfo.unknown10.max.y && m_createInfo.unknown10.min.z < m_createInfo.unknown10.max.z) {
    mm::Mat44 matrix;
    // The scope ends the life of the center before the size is built: the game shares their stack slot (0x71002e01f0: both at sp+48).
    {
      mm::Vec3 center;
      m_createInfo.unknown10.getCenter(center);
      matrix.unknown007(center);
    }
    mm::Vec3 size = m_createInfo.unknown10.max - m_createInfo.unknown10.min;
    mm::Col4 color(mm::Col3::cyan.r, mm::Col3::cyan.g, mm::Col3::cyan.b, 0.4f);
    fw::debug::drawBox(matrix, size, color);
    fw::debug::drawBoxLine(matrix, size, mm::Col4::green);
  }
  u32 count = unknown410.size();
  for (u32 i = 0; i < count; i++) {
    const GfGmkLocators &locators = unknown410[i];
    for (const GfGmkLocator &locator : locators.unknown00) {
      u32 positionNum = locator.getPosNum();
      for (u32 index = 0; index < positionNum; index++) {
        const mm::Vec3 *position = locator.getPos(index);
        mm::Mat44 matrix;
        matrix.unknown007(*position);
        fw::debug::drawAxis(matrix, 1.0f);
        const gmk::AGmkBase *gmk = locator.getBindedGmk();
        mm::Vec2 screen;
        if (gmk != nullptr && gmk::toScreenPos(screen, *position)) {
          mm::Col4 color = mm::Col4::white;
          const char *name = gmk::debugGetGmkTypeName(gmk->getGmkType());
          if (GfGmkLocator::isShop(*gmk)) {
            color = mm::Col4::yellow;
            name = "Shop";
          }
          fw::debug::drawFont(static_cast<int>(screen.x), static_cast<int>(screen.y), color, name);
        }
      }
    }
  }
}

} // namespace gf

template void mm::mtl::Vector<gf::GfGmkLocatorAtlas::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gf::GfGmkLocatorAtlas::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gf::GfGmkLocatorAtlas::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gf::GfGmkLocators>::push_back(const gf::GfGmkLocators &);
template void mm::mtl::Vector<gf::GfGmkLocators>::expand(size_t, size_t);
