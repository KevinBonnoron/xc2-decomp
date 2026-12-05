#include "gf/game/gf_game_util_shop.h"

#include "gf/data/gf_bdat_quest.h"
#include "gf/data/gf_bdat_shop.h"
#include "gf/data/gf_data_develop.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/request/gf_req_scom.h"
#include "gf/util/gf_item_util.h"

namespace gf {

enum {
  SHOP_TYPE_UNKNOWN_1 = 1, // Inferred role: change shop; original enumerator name unknown.
  SHOP_TYPE_UNKNOWN_2 = 2, // Inferred role: inn; original enumerator name unknown.
};

void GfGameUtilShop::execPayInn(u32 shop, u32 money, bool isDouble) {
  GfBdatShop *bdatShop = GfBdatShop::get();
  u32 price = money;
  if (bdatShop->getShopListShopType(shop) == SHOP_TYPE_UNKNOWN_2) {
    price = bdatShop->getShopInnPrice(bdatShop->getShopListTableID(shop)) << isDouble;
  }
  SCOM_ADD_MONEY::create(-money);
  u32 zone = GfGameManager::getMapZoneID();
  f32 rate = static_cast<f32>(QuestListAcc::get()->getFLD_DevelopmentLevelValue(1)) / 10000.0f;
  SCOM_ADD_DEVELOP::create(zone, static_cast<u32>(static_cast<f32>(price) * rate));
}

u32 GfGameUtilShop::getNeedMoneyForInn(u32 shop) {
  GfBdatShop *bdatShop = GfBdatShop::get();
  if (bdatShop->getShopListShopType(shop) != SHOP_TYPE_UNKNOWN_2) {
    return 0;
  }
  u32 price = bdatShop->getShopInnPrice(bdatShop->getShopListTableID(shop));
  int level = GfDataDevelop::getLevel(GfGameManager::getMapZoneID());
  if (level != 0) {
    price -= static_cast<u32>(static_cast<f32>(price) * static_cast<f32>(bdatShop->getShopListDiscount(shop, level - 1)) * 0.01f);
  }
  return price == 0 ? 1 : price;
}

bool GfGameUtilShop::getChangeTask(ShopTaskInfo &info, u32 shop) {
  GfBdatShop *bdatShop = GfBdatShop::get();
  if (bdatShop->getShopListShopType(shop) != SHOP_TYPE_UNKNOWN_1) {
    return false;
  }
  info.unknown48 = bdatShop->getShopListTableID(shop);
  for (u32 i = 0; i < 8; i++) {
    u32 taskSet = bdatShop->getShopChangeDefTaskSet(info.unknown48, i);
    if (taskSet != 0) {
      info.unknown00.push_back(taskSet);
    }
  }
  for (u32 i = 0; i < 8; i++) {
    u32 taskSet = bdatShop->getShopChangeAddTaskSet(info.unknown48, i);
    if (taskSet != 0) {
      u32 condition = bdatShop->getShopChangeAddCondition(info.unknown48, i);
      if (condition == 0 || GfGameCond::isGameCond(condition)) {
        info.unknown00.push_back(taskSet);
      }
    }
  }
  return info.unknown00.size() != 0;
}

// `continue` for the empty slot keeps the game's loop shape: the exit of the loop body is a state tested with `cmp w8, #2` after the five unrolled copies (the nested
// `if (item != 0) { ... return false; }` with the same loop gives 108 instructions against the game's 105, the first difference at +0x34).
bool GfGameUtilShop::hasChangeItem(u32 task) {
  GfBdatShop *bdatShop = GfBdatShop::get();
  for (u32 i = 0; i < 5; i++) {
    u32 item = bdatShop->getShopChangeTaskSetItem(task, i);
    if (item == 0) {
      continue;
    }
    u32 number = bdatShop->getShopChangeTaskSetNumber(task, i);
    if (number == 0) {
      number = 1;
    }
    if (GfItemUtil::getItemBoxCount(item) < number) {
      return false;
    }
  }
  return true;
}

} // namespace gf
