#include "gf/field/gf_gmk_locator.h"

#include "bdat.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/object/gf_obj_acc.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_collection.h"
#include "gmk/gmk_enemy/gmk_enemy.h"
#include "gmk/gmk_enemy/gmk_routed_enemy.h"
#include "gmk/gmk_jump.h"
#include "gmk/gmk_kizuna_talk.h"
#include "gmk/gmk_landmark.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_map_gimmick.h"
#include "gmk/gmk_map_jump.h"
#include "gmk/gmk_npc/gmk_npc.h"
#include "gmk/gmk_npc/gmk_routed_npc.h"
#include "gmk/gmk_salvage.h"
#include "gmk/gmk_tbox.h"
#include "gmk/gmk_warp.h"
#include "mm_math/mm_vec3.h"

namespace gf {

struct GF_OBJ_HANDLE; // IWYU pragma: keep

GfGmkLocator::GfGmkLocator(const CreateInfo *info) {
  if (info != nullptr) {
    create(*info);
  }
}

void GfGmkLocator::create(const CreateInfo &info) {
  m_gmkAcc.dispose();
  m_createInfo.unknown00 = nullptr;
  m_createInfo.unknown08 = false;
  m_createInfo.unknown08 = info.unknown08;
  m_createInfo.unknown00 = info.unknown00;
  gmk::GmkAcc::CreateInfo accInfo;
  accInfo.validate(*info.unknown00);
  m_gmkAcc.create(accInfo);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// The enemy and routed enemy cases of getPosNum (0x71002defb4: bdat info test, then the instance count or 1) share this body. As statements of the two arms the routed enemy arm keeps the address of
// m_gmkEnemyInsts (add x8, x19, #80) apart from the pop info offset (85 instructions against the game's 84); the helper is optimised on its own first and gives the single offsets (add x0, x19, #136
// and #232).
template <typename T> static u32 getEnemyPosNum(const T &enemy) {
  if (!enemy.m_gmkEnemyInsts.m_bdatInfo.isPopCondMatched()) {
    return 0;
  }
  int num = enemy.m_gmkEnemyInsts.m_popInfo.getGobInstNum();
  return num != 0 ? num : 1;
}

u32 GfGmkLocator::getPosNum() const {
  const gmk::AGmkBase *gmk = getBindedGmk();
  if (gmk == nullptr || !gmk->isValid()) {
    return 0;
  }
  bool isMatched;
  switch (gmk->getGmkType()) {
  case gmk::GMK_TYPE_ENEMY:
    return getEnemyPosNum(*static_cast<const gmk::GmkEnemy *>(gmk));
  case gmk::GMK_TYPE_ROUTED_ENEMY:
    return getEnemyPosNum(*static_cast<const gmk::GmkRoutedEnemy *>(gmk));
  case gmk::GMK_TYPE_NPC:
    isMatched = static_cast<const gmk::GmkNpc *>(gmk)->isPopCondMatchedExceptDist();
    break;
  case gmk::GMK_TYPE_ROUTED_NPC:
    isMatched = static_cast<const gmk::GmkRoutedNpc *>(gmk)->isPopCondMatchedExceptDist();
    break;
  case gmk::GMK_TYPE_TBOX:
    isMatched = static_cast<const gmk::GmkTbox *>(gmk)->getBdatInfo()->isPopCondMatchedExceptDist();
    break;
  case gmk::GMK_TYPE_LANDMARK:
    isMatched = static_cast<const gmk::GmkLandmark *>(gmk)->getBdatInfo()->isCondMatched();
    break;
  case gmk::GMK_TYPE_COLLECTION:
    isMatched = static_cast<const gmk::GmkCollection *>(gmk)->getBdatInfo()->isPopCondMatchedExceptDist();
    break;
  case gmk::GMK_TYPE_SALVAGE:
    isMatched = static_cast<const gmk::GmkSalvage *>(gmk)->getBdatInfo()->isCondMatched();
    break;
  case gmk::GMK_TYPE_MAP_GIMMICK: {
    const gmk::GmkMapGimmick *mapGimmick = static_cast<const gmk::GmkMapGimmick *>(gmk);
    if (!mapGimmick->isNotSolved()) {
      return 0;
    }
    isMatched = mapGimmick->getBdatInfo()->isPopCondMatched();
    break;
  }
  case gmk::GMK_TYPE_KIZUNA_TALK:
    isMatched = static_cast<const gmk::GmkKizunaTalk *>(gmk)->getBdatInfo()->isCondMatched();
    break;
  case gmk::GMK_TYPE_JUMP:
    isMatched = static_cast<const gmk::GmkJump *>(gmk)->getBdatInfo()->isPopCondMatched();
    break;
  case gmk::GMK_TYPE_WARP:
    isMatched = static_cast<const gmk::GmkWarp *>(gmk)->unknown002()->isPopCondCommonMatched();
    break;
  case gmk::GMK_TYPE_MAP_JUMP:
    return static_cast<const gmk::GmkMapJump *>(gmk)->unknowne0;
  default:
    return 0;
  }
  return isMatched;
}

void GfGmkLocator::dispose() {
  m_gmkAcc.dispose();
  m_createInfo.unknown00 = nullptr;
  m_createInfo.unknown08 = false;
}

const gmk::AGmkBase *GfGmkLocator::getBindedGmk() const {
  if (m_createInfo.unknown08) {
    return m_gmkAcc.m_aGmkBase;
  }
  return m_createInfo.unknown00;
}

// The order of the cases gives the game's block layout (0x71002df11c, 66 instructions: tbox group, jump/warp, routed enemy, npc, routed npc, map gimmick,
// enemy, salvage in the game's address order; the jump table is at 0x7100f69c2c). The layout of a jump-table switch follows the source order of its case
// blocks: 14 of 150 random orders gave the game's bytes, 5 of the 64 single moves of the enum order did (this is one of them).
const mm::Vec3 *GfGmkLocator::getPos(u32 index) const {
  const gmk::AGmkBase *gmk = getBindedGmk();
  GF_OBJ_HANDLE *handle;
  switch (gmk->getGmkType()) {
  case gmk::GMK_TYPE_ENEMY: {
    const gmk::GmkEnemy *enemy = static_cast<const gmk::GmkEnemy *>(gmk);
    if (index >= enemy->m_gmkEnemyInsts.m_popInfo.getGobInstNum()) {
      return &gmk->m_createBaseInfo.m_xform->unknown00;
    }
    handle = enemy->m_gmkEnemyInsts.getGobInst(index);
    break;
  }
  case gmk::GMK_TYPE_ROUTED_ENEMY: {
    const gmk::GmkRoutedEnemy *enemy = static_cast<const gmk::GmkRoutedEnemy *>(gmk);
    if (index >= enemy->m_gmkEnemyInsts.m_popInfo.getGobInstNum()) {
      return &gmk->m_createBaseInfo.m_xform->unknown00;
    }
    handle = enemy->m_gmkEnemyInsts.getGobInst(index);
    break;
  }
  case gmk::GMK_TYPE_LANDMARK:
  case gmk::GMK_TYPE_MAP_JUMP:
    return &gmk->m_createBaseInfo.m_xform->unknown00;
  case gmk::GMK_TYPE_NPC:
    handle = static_cast<const gmk::GmkNpc *>(gmk)->getGobInst();
    break;
  case gmk::GMK_TYPE_ROUTED_NPC:
    handle = static_cast<const gmk::GmkRoutedNpc *>(gmk)->getGobInst();
    break;
  case gmk::GMK_TYPE_TBOX:
  case gmk::GMK_TYPE_COLLECTION:
  case gmk::GMK_TYPE_KIZUNA_TALK:
    handle = static_cast<const gmk::GmkTbox *>(gmk)->unknown48;
    break;
  case gmk::GMK_TYPE_SALVAGE:
    handle = static_cast<const gmk::GmkSalvage *>(gmk)->unknown58;
    break;
  case gmk::GMK_TYPE_MAP_GIMMICK:
    handle = static_cast<const gmk::GmkMapGimmick *>(gmk)->unknown60;
    break;
  case gmk::GMK_TYPE_JUMP:
    return &static_cast<const gmk::GmkJump *>(gmk)->getData()->position;
  case gmk::GMK_TYPE_WARP:
    return &static_cast<const gmk::GmkWarp *>(gmk)->unknown003()->unknown00;
  default:
    return &mm::Vec3::zero;
  }
  GfObjAcc acc(handle);
  if (!acc.isValidTransform()) {
    return &gmk->m_createBaseInfo.m_xform->unknown00;
  }
  return &acc.getWorldTransformNoSync().unknown00;
}

u32 GfGmkLocator::getFsId() const {
  const gmk::AGmkBase *gmk = getBindedGmk();
  if (gmk != nullptr) {
    return gmk::getBindedFsId(*gmk);
  }
  return 0;
}

bool GfGmkLocator::isShop(const gmk::AGmkBase &gmk) {
  gmk::GmkType type = gmk.getGmkType();
  if (type == gmk::GMK_TYPE_NPC || type == gmk::GMK_TYPE_ROUTED_NPC) {
    u16 shop = Bdat::getValCheck(gmk.getBindedBdatFp(), "ShopID", gmk.m_createInfo.unknown18, gmk::BDAT_TYPE_UNKNOWN_2);
    if (shop) {
      // u32 shopId places the zero extension of the u16 column value before the getFP call (and w19, w0, #0xffff, 0x71002df2bc).
      u32 shopId = shop;
      u16 icon = Bdat::getValCheck(GfDataBdat::getFP(BDAT_MNU_SHOP_LIST), "ShopIcon", shopId, gmk::BDAT_TYPE_UNKNOWN_2);
      // The game tests the two icons as one 16 bit range (sub #0x1a3, and #0xffff, cmp #1); a switch keeps the compare 16 bit wide, where
      // `icon != 0x1a3 && icon != 0x1a4` (and the grouped case labels) widen it to 32 bit (and before sub). The cases are separate returns.
      switch (icon) {
      case 0x1a3:
        return false;
      case 0x1a4:
        return false;
      default:
        return true;
      }
    }
  }
  return false;
}

} // namespace gf

template void mm::mtl::Vector<gf::GfGmkLocator>::destroy();
template void mm::mtl::Vector<gf::GfGmkLocator>::expand(size_t, size_t);
template void mm::mtl::Vector<gf::GfGmkLocator>::push_back(const gf::GfGmkLocator &);
template void mm::mtl::Vector<gf::GfGmkLocator>::assign(const mm::mtl::Vector<gf::GfGmkLocator> &);
