#pragma once
#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/gf_allocator.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_enemy/gmk_enemy.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_set.h"
#include "gmk/gmk_squad.h"
#include "ml/rand.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace gmk {

static u8 unknown201(const CBdatWrapper &bdat, const char *column, int id) { return bdat.getValCheck(column, id, BDAT_TYPE_UNKNOWN_1); }

static u16 unknown202(const CBdatWrapper &bdat, const char *column, int id) { return bdat.getValCheck(column, id, BDAT_TYPE_UNKNOWN_2); }

void GmkEnemyInsts::PopInfo::create(const CreateInfo &info) {
  static const char *const columns[4][5] = {
      {"ene1ID", "ene1Lv", "ene1Per", "ene1num", "ene1move"},
      {"ene2ID", "ene2Lv", "ene2Per", "ene2num", "ene2move"},
      {"ene3ID", "ene3Lv", "ene3Per", "ene3num", "ene3move"},
      {"ene4ID", "ene4Lv", "ene4Per", "ene4num", "ene4move"},
  };
  dispose();
  unknown00 = info.unknown00.getFlagVal("flag", info.unknown08, "ene_priority") != 0;
  unknown01 = info.unknown00.getValCheck("pop_act_type", info.unknown08, BDAT_TYPE_UNKNOWN_1);
  u8 *arrange = gf::GfDataBdat::getFP(gf::BDAT_CHR_EN_ARRANGE);
  u8 *param = gf::GfDataBdat::getFP(gf::BDAT_CHR_EN_PARAM);
  u8 *resource = gf::GfDataBdat::getFP(gf::BDAT_RSC_EN);
  u8 *move = gf::GfDataBdat::getFP(gf::BDAT_FLD_ENACT_MOVE);
  for (u32 i = 0; i < 4; i++) {
    PopEnemyInfo &enemy = m_popEnemyInfo[i];
    static_cast<unknown205 &>(enemy) = unknown205();
    enemy.unknown00 = unknown202(info.unknown00, columns[i][0], info.unknown08);
    if (enemy.unknown00 == 0) {
      continue;
    }
    u16 paramId = Bdat::getValCheck(arrange, "ParamID", enemy.unknown00, BDAT_TYPE_UNKNOWN_2);
    u16 resourceId = Bdat::getValCheck(param, "ResourceID", paramId, BDAT_TYPE_UNKNOWN_2);
    u8 genus = Bdat::getValCheck(resource, "TypeGenus", resourceId, BDAT_TYPE_UNKNOWN_1);
    if (info.unknown0c != 0 && info.unknown0c != genus) {
      continue;
    }
    enemy.unknown07 = genus;
    enemy.unknown02 = info.unknown00.getValCheck(columns[i][1], info.unknown08, BDAT_TYPE_UNKNOWN_4);
    enemy.unknown03 = info.unknown00.getValCheck(columns[i][2], info.unknown08, BDAT_TYPE_UNKNOWN_1);
    u8 num = unknown201(info.unknown00, columns[i][3], info.unknown08);
    for (u8 j = 0; j < num; j++) {
      u32 chance = static_cast<int>(ml::mtRandf1() * 100.0f);
      if (enemy.unknown03 >= chance) {
        enemy.unknown04++;
      }
    }
    if (enemy.unknown04 == 0) {
      continue;
    }
#line 442
    enemy.unknown10 = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) mm::mtl::Vector<gf::GF_OBJ_HANDLE *>();
    enemy.unknown10->setAllocator(gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0));
    enemy.unknown10->reserve(enemy.unknown04);
#line 446
    enemy.unknown18 = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) mm::mtl::Vector<gf::GF_OBJ_HANDLE *>();
    enemy.unknown18->setAllocator(gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0));
    enemy.unknown18->reserve(enemy.unknown04);
    enemy.unknown05 = unknown201(info.unknown00, columns[i][4], info.unknown08);
    if (enemy.unknown05 == 0) {
      enemy.unknown05 = unknown201(resource, "FldMoveType", resourceId);
      if (enemy.unknown05 == 0) {
        enemy.unknown05 = Bdat::getIdTop(move);
      }
    }
    enemy.unknown06 = Bdat::getValCheck(resource, "ActType", resourceId, BDAT_TYPE_UNKNOWN_1);
    enemy.unknown08 = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(resource, "ChestHeight", resourceId, BDAT_TYPE_UNKNOWN_2))) * 0.01f;
    enemy.unknown0c = enemy.unknown06 != 3;
  }
  unknown02 = 1;
}

void GmkEnemyInsts::createSquad(u16 squadId, u32 memberNum, f32 scale) {
  disposeSquad();
  if (squadId != 0) {
    GmkSquad::CreateInfo info;
    info.unknown00 = m_createInfo.m_aGmkBase->m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet->m_createInfo.unknown04;
    info.unknown04 = squadId - 1;
    info.unknown08 = memberNum;
    // __LINE__ must be 1279 as in the original file: it is the line argument of operator new.
#line 1279
    m_gmkSquad = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GmkSquad(&info);
    m_gmkSquad->addRef();
    m_gmkSquad->unknown2c = scale;
  }
}

} // namespace gmk
