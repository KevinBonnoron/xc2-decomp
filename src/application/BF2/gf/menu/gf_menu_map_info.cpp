// Original file name from the game string C:/Monolithsoft/BF2/prog/application/BF2/gf/menu/gf_menu_map_info.cpp.
#include "gf/menu/gf_menu_map_info.h"

#include <string.h>

#include "bdat.h"
#include "framework/resource/common_resource.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_map.h"
#include "gf/field/gf_field_gimmick.h"
#include "gf/field/gf_gmk_locator.h"
#include "gf/field/gf_gmk_locator_atlas.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/gf_allocator.h"
#include "gf/menu/gf_menu_fullscreen.h"
#include "gf/menu/gf_menu_location.h"
#include "gf/menu/object/gf_menu_obj_minimap2.h"
#include "gf/object/gf_obj_acc.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_npc/gmk_npc.h"
#include "mm_math/mm_aabb.h"
#include "mm_math/mm_pnt.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/str_util.h"

namespace gf {

GfMenuMapInfo::GfMenuMapInfo(const GfSetupParam &param) : unknown08(false), unknown60(-1), unknown64(-1), unknown6c(0), unknown70(0), unknown74(0), unknown78(0) { initialize(param); }

void GfMenuMapInfo::initialize(const GfSetupParam &param) {
  u8 *bdat = Bdat::getFP("MNU_MapInfoFile");
  mm::mtl::FixStr<128> path;
  u32 count = Bdat::getIdCount(bdat);
  if (count != 0) {
    unknown10.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
    unknown10.reserve(count);
    unknown38.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
    for (int i = 0; i < 5; i++) {
      unknown80[i].setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
      unknown80[i].reserve(64, 16);
    }
    for (int i = 0; i < Bdat::getIdCount(bdat); i++) {
      path.format("/menu/minimap/%s.mi", Bdat::getVal(bdat, "file_name", Bdat::getIdTop(bdat) + i).valueString);
      mm::mtl::unknown002(path);
      fw::CommonResource *resource = fw::CommonResource::request(getAllocator(ALLOCATOR_UNKNOWN_0), path.c_str(), 10, false);
      if (resource != nullptr) {
        unknown10.push_back(resource);
      }
    }
    unknown08 = true;
  }
}

GfMenuMapInfo::~GfMenuMapInfo() {}

void GfMenuMapInfo::build(const GfSetupParam &param) {
// __LINE__ must be 92 as in the original file: it is the line argument of operator new.
#line 92
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfMenuMapInfo(param);
}

void GfMenuMapInfo::destroy() {
  GfMenuMapInfo *info = get();
  info->finalize();
  delete info;
}

void GfMenuMapInfo::finalize() {
  if (unknown10.capacity() != 0) {
    for (u32 i = 0; i < unknown10.size(); i++) {
      if (unknown10[i] != nullptr) {
        unknown10[i]->release();
        unknown10[i] = nullptr;
      }
    }
    unknown10.destroy();
  }
  if (unknown38.capacity() != 0) {
    for (u32 i = 0; i < unknown38.size(); i++) {
      if (unknown38[i].unknown00 != nullptr) {
        unknown38[i].unknown00->release();
        unknown38[i].unknown00 = nullptr;
      }
    }
    unknown38.destroy();
  }
  for (int i = 0; i < 5; i++) {
    unknown80[i].destroy();
  }
  unknown08 = false;
}

namespace {

// Inferred role: locator type of a locator group and the mini icon list it fills; original name unknown.
struct unknown003 {
  u32 unknown00; // Inferred role: locator type; original member name unknown.
  u32 unknown04; // Inferred role: mini icon list; original member name unknown.
};

const unknown003 unknown004[] = {{0, 2}, {1, 3}, {3, 4}};

} // namespace

void GfMenuMapInfo::postUpdate(const fw::UpdateInfo &) {
  GfMenuMapInfo *info = get();
  if (info == nullptr || info->unknown60 == -1 || isLoading() || GfMenuFullScreen::isOpen() || GfGameManager::isEvent(false)) {
    return;
  }
  u32 areaCount = getMapAreaCount(info->unknown60);
  mm::Vec3 position = GfGameManager::getControlMoverPosition();
  int previous = info->unknown64;
  // best is declared before insideCount: written after it JumpThreading tests best first (664 instructions against the game's 661).
  int best = -1;
  u32 insideCount = 0;
  u16 priority = 0xffff;
  if (previous != -1) {
    MapAreaInfo area;
    if (getMapArea(info->unknown60, info->unknown64, area) && position.x > area.unknown20 && position.x < area.unknown2c && position.y > area.unknown24 && position.y < area.unknown30 &&
        position.z > area.unknown28 && position.z < area.unknown34) {
      priority = info->unknown38[info->unknown64].unknown08;
      insideCount = 1;
    }
  }
  for (u32 i = 0; i < areaCount; i++) {
    MapAreaInfo area;
    if (info->unknown38[i].unknown08 != 0xffff && i != info->unknown64 && getMapArea(info->unknown60, i, area) && position.x > area.unknown20 && position.x < area.unknown2c &&
        position.y > area.unknown24 && position.y < area.unknown30 && position.z > area.unknown28 && position.z < area.unknown34) {
      if (info->unknown38[i].unknown08 <= priority) {
        priority = info->unknown38[i].unknown08;
        insideCount++;
        best = i;
      }
    }
  }
  if (insideCount < 2) {
    if (best == -1) {
      best = info->unknown64;
    }
  }
  if (insideCount == 1) {
    info->unknown68 = -1;
  }
  if (previous != best && best != -1 && (info->unknown68 == -1 || info->unknown68 != best)) {
    if (insideCount > 1) {
      info->unknown68 = info->unknown64;
    }
    info->unknown64 = best;
    GfMenuObjMinimap2::changeMap();
    MapAreaInfo area;
    getMapArea(info->unknown60, info->unknown64, area);
    mm::Aabb bounds;
    bounds.set(mm::Vec3(area.unknown20, area.unknown24, area.unknown28), mm::Vec3(area.unknown2c, area.unknown30, area.unknown34));
    GfGmkLocatorAtlas::CreateInfo createInfo;
    createInfo.unknown00 = info->unknown7c;
    createInfo.unknown04 = info->unknown38[best].unknown14;
    createInfo.unknown10.min = bounds.min;
    createInfo.unknown10.max = bounds.max;
    GfFieldGimmick::get()->m_gmkLocatorAtlas.create(createInfo);
  }
  int current = info->unknown64;
  if (current != -1 && static_cast<size_t>(current) < info->unknown38.size()) {
    MapAreaInfo area;
    const unknown002 *segment = static_cast<const unknown002 *>(info->unknown38[current].unknown00->getAssetData());
    if (segment != nullptr) {
      int previousX = info->unknown6c;
      int previousY = info->unknown70;
      getMapArea(info->unknown60, current, area);
      // depth is computed right after width, before the ratios: with width, ratioX, column, depth the position x and the max z of the area swap
      // between s1 and s2 at 0x71003c7414 (16 differing lines).
      f32 width = area.unknown2c - area.unknown20;
      f32 depth = area.unknown34 - area.unknown28;
      f32 ratioX = (position.x - area.unknown20) / width;
      u32 column = ratioX * segment->unknown08;
      f32 ratioZ = (position.z - area.unknown28) / depth;
      info->unknown6c = column;
      info->unknown70 = static_cast<u32>(ratioZ * segment->unknown0c);
      // Both pixel sizes are read once: the game stores them (0x150, 0x152) and multiplies the ratios by them.
      u32 pixelWidth = segment->unknown08 * segment->unknown00 - segment->unknown10;
      u32 pixelHeight = segment->unknown0c * segment->unknown04 - segment->unknown12;
      info->unknown150 = pixelWidth;
      info->unknown152 = pixelHeight;
      info->unknown154 = segment->unknown10;
      info->unknown156 = segment->unknown12;
      info->unknown74 = static_cast<int>(ratioX * pixelWidth) - segment->unknown00 / 2 - info->unknown6c * segment->unknown00;
      info->unknown78 = static_cast<int>(ratioZ * pixelHeight) - (segment->unknown04 * info->unknown70 + segment->unknown04 / 2);
      info->unknown74 += segment->unknown10;
      info->unknown78 += segment->unknown12;
      info->unknown6c--;
      info->unknown70--;
      if (previous == current && (previousY != info->unknown70 || previousX != info->unknown6c)) {
        GfMenuObjMinimap2::changeMap();
      }
      info->unknown148 = static_cast<f32>(info->unknown150) / width;
      info->unknown14c = static_cast<f32>(info->unknown152) / depth;
      // Reference to the atlas for the loops: the const Vector::operator[] asserts (vector.h 0x159, 0x15a) are in the game's loop. update() below
      // fetches GfFieldGimmick::get() again.
      const GfGmkLocatorAtlas &atlas = GfFieldGimmick::get()->m_gmkLocatorAtlas;
      if (atlas.m_createInfo.unknown00 > 0 && !atlas.unknown438) {
        u32 count = atlas.unknown410.size();
        for (u32 i = 0; i < 5; i++) {
          info->unknown80[i].clear();
        }
        for (u32 i = 0; i != count; i++) {
          const GfGmkLocators &locators = atlas.unknown410[i];
          for (const GfGmkLocator &locator : locators.unknown00) {
            const gmk::AGmkBase *gimmick = locator.getBindedGmk();
            if (gimmick != nullptr) {
              gmk::GmkType type = gimmick->getGmkType();
              u32 posNum = locator.getPosNum();
              if (posNum != 0) {
                if (type == gmk::GMK_TYPE_NPC) {
                  for (u32 j = 0; j < posNum; j++) {
                    // Copy of the position: the game loads x, y, z (ldp s13, s12 and ldr s11 at 0x71003c76d0) before the getGobInst call and keeps them
                    // across it and the GfObjAcc calls.
                    const mm::Vec3 locatorPos = *locator.getPos(j);
                    u32 attribute = 0;
                    // GfObjAcc in its own scope: the game's acc (sp+128) shares its slot with the icon (str w8, [sp, #128] at 0x71003c7710).
                    {
                      GfObjAcc acc(static_cast<const gmk::GmkNpc *>(gimmick)->getGobInst());
                      if (acc.isValid()) {
                        attribute = acc.getAttribute();
                      }
                    }
                    // kind as a value that is tested again: the game computes the cset (0x71003c7700) before the cbz (0x71003c7708) and uses the cset for
                    // the umaddl; `(attribute & 5) != 0` as the condition folds to the constant 1.
                    u32 kind;
                    if ((attribute & 5) != 0) {
                      kind = 1;
                    } else {
                      kind = 0;
                    }
                    if (kind != 0) {
                      MiniIcon icon;
                      // The game stores only the type and the position of this icon (`str w8, [sp, #128]` at 0x71003c7710, no store at #132): the map id is left as it is and the copy into the
                      // list carries it, nothing here reads it (`icon.unknown04 = 0` gives `stp w8, wzr, [sp, #128]`, first difference at 0x71003c7718).
                      icon.unknown00 = kind;
                      // Stored per member, as the data loop below does: icon.unknown10 = mm::Vec3(...) leaves the three position registers in the
                      // order s11, s12, s13 (the game has s13, s12, s11 for x, y, z at 0x71003c76d0; 4 differing lines).
                      icon.unknown10.x = locatorPos.x - area.unknown20;
                      icon.unknown10.y = locatorPos.y - area.unknown24;
                      icon.unknown10.z = locatorPos.z - area.unknown28;
                      info->unknown80[kind].push_back(icon);
                    }
                  }
                } else {
                  for (u32 j = 0; j < posNum; j++) {
                    locator.getPos(j);
                  }
                }
              }
            }
          }
        }
      }
      GfFieldGimmick::get()->m_gmkLocatorAtlas.update(0.0f);
      u32 map = GfGameManager::getMapID();
      for (u32 i = 2; i < 5; i++) {
        info->unknown80[i].clear();
      }
      MapAreaInfo currentArea;
      getMapArea(info->unknown60, current, currentArea);
      for (u32 i = 0; i < 3; i++) {
        u32 locatorType = unknown004[i].unknown00;
        u32 locatorCount = GfMenuLocation::getLocatorDataNum(locatorType);
        for (u32 j = 0; j < locatorCount; j++) {
          GfMenuLocation::LocatorData data;
          if (GfMenuLocation::getLocatorData(locatorType, j, data, 0, true) && data.unknown1c == map && data.unknown00.x > currentArea.unknown20 && data.unknown00.x < currentArea.unknown2c &&
              data.unknown00.y > currentArea.unknown24 && data.unknown00.y < currentArea.unknown30 && data.unknown00.z > currentArea.unknown28 && data.unknown00.z < currentArea.unknown34) {
            MiniIcon icon;
            icon.unknown10.x = data.unknown00.x - currentArea.unknown20;
            icon.unknown00 = data.unknown14 == 0x1c7 ? 2 : 3;
            icon.unknown04 = map;
            icon.unknown10.y = data.unknown00.y - currentArea.unknown24;
            icon.unknown10.z = data.unknown00.z - currentArea.unknown28;
            info->unknown80[unknown004[i].unknown04].push_back(icon);
          }
        }
      }
    }
  }
}

void GfMenuMapInfo::setCurrentMap(u32 map) {
  GfMenuMapInfo *info = get();
  if (info == nullptr) {
    return;
  }
  int previous = info->unknown60;
  const char *name = GfDataMap::getMapResourceNameByMapID(map);
  info->unknown7c = map;
  int index = getMapInfoIndex(name);
  if (index != previous) {
    info->unknown60 = index;
    info->unknown64 = -1;
    if (info->unknown38.capacity() != 0) {
      for (u32 i = 0; i < info->unknown38.size(); i++) {
        if (info->unknown38[i].unknown00 != nullptr) {
          info->unknown38[i].unknown00->release();
          info->unknown38[i].unknown00 = nullptr;
        }
      }
      info->unknown38.destroy();
    }
    if (info->unknown60 != -1) {
      u8 *bdat = GfDataBdat::getFP(BDAT_MNU_MAP_INFO);
      int top = Bdat::getIdTop(bdat);
      u32 areaCount = getMapAreaCount(info->unknown60);
      mm::mtl::FixStr<128> path;
      info->unknown38.setAllocator(getAllocator(ALLOCATOR_UNKNOWN_0));
      info->unknown38.reserve(areaCount);
      for (u32 i = 0; i < areaCount; i++) {
        MapAreaInfo area;
        if (getMapArea(info->unknown60, i, area)) {
          path.format("/menu/minimap/%s_map.seg", area.unknown00);
          mm::mtl::unknown002(path);
          fw::CommonResource *resource = fw::CommonResource::request(getAllocator(ALLOCATOR_UNKNOWN_0), path.c_str(), 10, false);
          if (resource != nullptr) {
            SegInfo seg;
            seg.unknown00 = resource;
            seg.unknown08 = 0xffff;
            seg.unknown0a = false;
            seg.unknown10 = 0;
            seg.unknown14 = 0;
            const char *secondName = nullptr;
            for (int j = 0; j < Bdat::getIdCount(bdat); j++) {
              int row = top + j;
              if (strcmp(Bdat::getVal(bdat, "level_name", row).valueString, area.unknown00) == 0) {
                seg.unknown08 = Bdat::getVal(bdat, "level_priority", row).valueU16;
                seg.unknown0c = Bdat::getVal(bdat, "condition", row).valueU16;
                if (seg.unknown0c != 0) {
                  secondName = Bdat::getVal(bdat, "level_name2", row).valueString;
                }
                seg.unknown14 = row;
              }
            }
            if (secondName != nullptr) {
              for (u32 k = 0; k != areaCount; k++) {
                if (getMapArea(info->unknown60, k, area) && strcmp(secondName, area.unknown00) == 0) {
                  seg.unknown10 = k;
                }
              }
            }
            // Decision 62: for an area no row names, the condition is never written and push_back copies it (w24 is set only at 0x71003c80b0, past the strcmp at 0x71003c807c, and is stored at
            // 0x71003c81ec). Against 518 instructions, `seg.unknown0c = 0;` before the loop gives 515.
            info->unknown38.push_back(seg);
          }
        }
      }
    }
  }
  for (u32 i = 0; i < info->unknown38.size(); i++) {
    if (info->unknown38[i].unknown0c != 0) {
      bool previousResult = info->unknown38[i].unknown0a;
      info->unknown38[i].unknown0a = GfGameCond::isGameCond(info->unknown38[i].unknown0c);
      if (previousResult != info->unknown38[i].unknown0a) {
        GfMenuObjMinimap2::changeMap();
        break;
      }
    }
  }
}

int GfMenuMapInfo::getMapInfoIndex(const char *name) {
  GfMenuMapInfo *info = get();
  int index = -1;
  if (name != nullptr && info != nullptr && name[0] != '\0') {
    mm::mtl::FixStr<128> path;
    path.format("/menu/minimap/%s.mi", name);
    mm::mtl::unknown002(path);
    for (u32 i = 0; i < info->unknown10.size(); i++) {
      const char *assetName = info->unknown10[i]->getAssetName();
      if (info->unknown10[i]->valid() && strcmp(assetName, path.c_str()) == 0) {
        index = i;
        break;
      }
    }
  }
  return index;
}

bool GfMenuMapInfo::isInitialized() {
  if (get() != nullptr && get()->unknown08) {
    return !isLoading();
  }

  return false;
}

bool GfMenuMapInfo::isLoading() {
  GfMenuMapInfo *info = get();
  if (info != nullptr) {
    if (info->unknown10.capacity() != 0 && info->unknown10.size() != 0) {
      for (u32 i = 0; i < info->unknown10.size(); i++) {
        if (!info->unknown10[i]->valid()) {
          return true;
        }
      }
    }
    if (info->unknown38.capacity() != 0 && info->unknown38.size() != 0) {
      for (u32 i = 0; i < info->unknown38.size(); i++) {
        if (!info->unknown38[i].unknown00->valid()) {
          return true;
        }
      }
    }
  }

  return false;
}

u32 GfMenuMapInfo::getMapAreaCount(int index) {
  GfMenuMapInfo *info = get();
  if (info == nullptr) {
    return -1;
  }
  if (index < info->unknown10.size() && info->unknown10[index]->valid()) {
    return static_cast<const unknown001 *>(info->unknown10[index]->getAssetData())->unknown04;
  }

  return 0;
}

bool GfMenuMapInfo::getMapArea(int index, u32 areaIndex, MapAreaInfo &area) {
  GfMenuMapInfo *info = get();
  if (info != nullptr && index < info->unknown10.size() && info->unknown10[index]->valid()) {
    const unknown001 *data = static_cast<const unknown001 *>(info->unknown10[index]->getAssetData());
    if (areaIndex < data->unknown04) {
      area = data->m_mapAreaInfo[areaIndex];
      return true;
    }
  }

  return false;
}

const GfMenuMapInfo::MapAreaInfo *GfMenuMapInfo::getMapArea(int index, u32 areaIndex) {
  GfMenuMapInfo *info = get();
  if (info != nullptr && index < info->unknown10.size() && info->unknown10[index]->valid()) {
    const unknown001 *data = static_cast<const unknown001 *>(info->unknown10[index]->getAssetData());
    return areaIndex < data->unknown04 ? &data->m_mapAreaInfo[areaIndex] : nullptr;
  }

  return nullptr;
}

bool GfMenuMapInfo::getMapAreaFromName(int index, const char *name, MapAreaInfo &area) {
  GfMenuMapInfo *info = get();
  if (info != nullptr && index < info->unknown10.size() && info->unknown10[index]->valid()) {
    const unknown001 *data = static_cast<const unknown001 *>(info->unknown10[index]->getAssetData());
    for (u32 i = 0; i < data->unknown04; i++) {
      if (strcmp(data->m_mapAreaInfo[i].unknown00, name) == 0) {
        area = data->m_mapAreaInfo[i];
        return true;
      }
    }
  }

  return false;
}

const GfMenuMapInfo::MapAreaInfo *GfMenuMapInfo::getMapAreaFromName(int index, const char *name) {
  GfMenuMapInfo *info = get();
  if (info != nullptr && index < info->unknown10.size() && info->unknown10[index]->valid()) {
    const unknown001 *data = static_cast<const unknown001 *>(info->unknown10[index]->getAssetData());
    for (u32 i = 0; i < data->unknown04; i++) {
      if (strcmp(data->m_mapAreaInfo[i].unknown00, name) == 0) {
        return &data->m_mapAreaInfo[i];
      }
    }
  }

  return nullptr;
}

bool GfMenuMapInfo::isValid() {
  GfMenuMapInfo *info = get();
  if (info == nullptr || isLoading()) {
    return false;
  }

  return info->unknown60 != -1 && info->unknown64 != -1;
}

bool GfMenuMapInfo::getMapSegImageOffs(mm::Pnt<s16> &offset) {
  GfMenuMapInfo *info = get();
  if (isValid()) {
    offset.x = info->unknown74;
    offset.y = info->unknown78;
    return true;
  }

  return false;
}

bool GfMenuMapInfo::getMiniIconList(u32 type, const mm::mtl::Vector<MiniIcon> **list) {
  GfMenuMapInfo *info = get();
  if (type < 5 && info != nullptr) {
    *list = &info->unknown80[type];
    return true;
  }
  return false;
}

bool GfMenuMapInfo::getMapRatio(f32 &x, f32 &y) {
  GfMenuMapInfo *info = get();
  if (info != nullptr) {
    x = info->unknown148;
    y = info->unknown14c;
    return true;
  }

  return false;
}

bool GfMenuMapInfo::getMapSize(s16 &left, s16 &top, s16 &right, s16 &bottom) {
  GfMenuMapInfo *info = get();
  if (info != nullptr) {
    left = info->unknown150;
    top = info->unknown152;
    right = info->unknown154;
    bottom = info->unknown156;
    return true;
  }

  return false;
}

bool GfMenuMapInfo::getCurMapAreaInfo(MapAreaInfo &area) {
  GfMenuMapInfo *info = get();
  if (info != nullptr) {
    getMapArea(info->unknown60, info->unknown64, area);
    return true;
  }

  return false;
}

bool GfMenuMapInfo::getMapSegImageName(u32 x, u32 y, mm::mtl::FixStr<64> &name) {
  GfMenuMapInfo *info = get();
  const u32 indices[] = {y, x};
  for (u32 index : indices) {
    if (index >= 3) {
      return false;
    }
  }
  if (!isValid()) {
    return false;
  }

  int area = info->unknown64;
  if (info->unknown38[area].unknown0a) {
    area = info->unknown38[area].unknown10;
  }
  const auto *bytes = static_cast<const u8 *>(info->unknown38[area].unknown00->getAssetData());
  const auto *data = reinterpret_cast<const unknown002 *>(bytes);
  if (data == nullptr) {
    return false;
  }

  const u8 *tiles = bytes + sizeof(*data);
  const int row = info->unknown70 + static_cast<int>(y);
  const int column = info->unknown6c + static_cast<int>(x);
  const int width = data->unknown08;
  if (column >= 0) {
    const int height = data->unknown0c;
    if (row >= 0 && column < width && row < height) {
      const int tileColumn = width - column - 1;
      const int tileRow = height - row - 1;
      if (tiles[tileColumn + tileRow * static_cast<u32>(width)] != 0) {
        MapAreaInfo mapArea;
        getMapArea(info->unknown60, area, mapArea);
        name.format("%s_map_%02d%02d", mapArea.unknown00, tileColumn, tileRow);
        return true;
      }
    }
  }

  name = "mnu093_dummy";
  return true;
}

} // namespace gf

template mm::mtl::PtrSingleton<gf::GfMenuMapInfo>::~PtrSingleton();
template void mm::mtl::Vector<gf::GfMenuMapInfo::MiniIcon>::expand(size_t, size_t);
template void mm::mtl::Vector<gf::GfMenuMapInfo::MiniIcon>::push_back(const gf::GfMenuMapInfo::MiniIcon &);
template void mm::mtl::Vector<gf::GfMenuMapInfo::SegInfo>::expand(size_t, size_t);
