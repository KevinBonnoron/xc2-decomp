#include "gf/field/gf_gmk_locator.h"

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_manager.h"

namespace gf {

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
