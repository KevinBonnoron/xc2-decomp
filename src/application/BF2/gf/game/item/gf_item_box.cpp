#include "gf/game/item/gf_item_box.h"
#include "gf/event/gf_event.h"
#include "gf/field/gf_field_time.h"
#include "gf/util/gf_item_util.h"
#include "mm_math/mm_math.h"

namespace gf {

enum {
  ITEM_UNKNOWN_64 = 64,              // Inferred role: item type limit; original name unknown.
  ITEM_UNKNOWN_67108863 = 0x3ffffff, // Inferred role: item serial mask; original name unknown.
};

namespace _gfit {

GfItemBox *s_pItemBox;
GfPoolItemBox *s_pItemBoxP;

} // namespace _gfit

static ITEM_BOX_INDEX getItemBoxIndex(ItemType::Type type) {
  switch (type) {
  case ItemType::ITEM_TYPE_UNKNOWN_1:
    return ITEM_BOX_INDEX_UNKNOWN_1;
  case ItemType::ITEM_TYPE_UNKNOWN_2:
    return ITEM_BOX_INDEX_UNKNOWN_2;
  case ItemType::ITEM_TYPE_UNKNOWN_3:
    return ITEM_BOX_INDEX_UNKNOWN_3;
  case ItemType::ITEM_TYPE_UNKNOWN_5:
    return ITEM_BOX_INDEX_UNKNOWN_4;
  case ItemType::ITEM_TYPE_UNKNOWN_6:
    return ITEM_BOX_INDEX_UNKNOWN_5;
  case ItemType::ITEM_TYPE_UNKNOWN_7:
    return ITEM_BOX_INDEX_UNKNOWN_8;
  case ItemType::ITEM_TYPE_UNKNOWN_8:
    return ITEM_BOX_INDEX_UNKNOWN_9;
  case ItemType::ITEM_TYPE_UNKNOWN_9:
    return ITEM_BOX_INDEX_UNKNOWN_10;
  case ItemType::ITEM_TYPE_UNKNOWN_10:
    return ITEM_BOX_INDEX_UNKNOWN_11;
  case ItemType::ITEM_TYPE_UNKNOWN_11:
    return ITEM_BOX_INDEX_UNKNOWN_12;
  case ItemType::ITEM_TYPE_UNKNOWN_12:
    return ITEM_BOX_INDEX_UNKNOWN_13;
  case ItemType::ITEM_TYPE_UNKNOWN_14:
    return ITEM_BOX_INDEX_UNKNOWN_6;
  case ItemType::ITEM_TYPE_UNKNOWN_15:
    return ITEM_BOX_INDEX_UNKNOWN_7;
  case ItemType::ITEM_TYPE_UNKNOWN_16:
    return ITEM_BOX_INDEX_UNKNOWN_14;
  case ItemType::ITEM_TYPE_UNKNOWN_17:
    return ITEM_BOX_INDEX_UNKNOWN_15;
  case ItemType::ITEM_TYPE_UNKNOWN_18:
    return ITEM_BOX_INDEX_UNKNOWN_16;
  case ItemType::ITEM_TYPE_UNKNOWN_19:
    return ITEM_BOX_INDEX_UNKNOWN_17;
  case ItemType::ITEM_TYPE_UNKNOWN_20:
    return ITEM_BOX_INDEX_UNKNOWN_18;
  default:
    return ITEM_BOX_INDEX_UNKNOWN_0;
  }
}

template <u32 N> static void setItems(GfItemBoxBase *itemBoxBase, ItemBox *itemBox, u32 index, unknown117 (&items)[N], u32 maxStock, bool isMulti) {
  itemBoxBase->setItemTypeInfo(itemBox, index, static_cast<GfItemInfo *>(items), static_cast<GfItemInfo *>(items + N), N, sizeof(GfItemInfo), maxStock, isMulti);
}

item_iterator item_iterator::operator++() {
  GfItemInfo *last = m_itemBoxBase->getItemTypeInfo(unknown18)->unknown08;
  if (m_itemInfo != last) {
    do {
      m_itemInfo = reinterpret_cast<GfItemInfo *>(reinterpret_cast<u8 *>(m_itemInfo) + unknown10);
    } while (m_itemInfo != last && m_itemInfo->m_itemID != 0 && m_itemInfo->getType() != unknown18);
  }
  return *this;
}

item_iterator GfItemBoxBase::end(ItemType::Type type) {
  unknown081 *info = getItemTypeInfo(type);
  return item_iterator(this, info->unknown08, info->unknown22, info->m_multi, type);
}

ItemType::Type GfItemInfo::getType() const { return static_cast<ItemType::Type>(m_type); }

GfItemBoxBase::GfItemBoxBase() : unknown300(nullptr) {}

void GfItemBoxBase::setItemBox(ItemBox *itemBox, bool isClear) {
  unknown300 = itemBox;
  if (itemBox == nullptr) {
    return;
  }

  if (isClear) {
    __builtin_memset(itemBox, 0, sizeof(ItemBox));
  }
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_1, itemBox->unknown00, 99, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_2, itemBox->unknown960, 1, false);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_3, itemBox->unknown3390, 1, false);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_4, itemBox->unknown4b00, 99, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_5, itemBox->unknown5460, 99, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_6, itemBox->unknown6bd0, 1, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_7, itemBox->unknown7530, 1, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_8, itemBox->unknown79e0, 999, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_9, itemBox->unknown9150, 99, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_10, itemBox->unknown9ab0, 99, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_11, itemBox->unknownb220, 99, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_12, itemBox->unknownc990, 99, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_13, itemBox->unknownd2f0, 99, true);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_14, itemBox->unknowndc50, 1, false);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_15, itemBox->unknowne5b0, 1, false);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_16, itemBox->unknownef10, 1, false);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_17, itemBox->unknownf870, 1, false);
  setItems(this, itemBox, ITEM_BOX_INDEX_UNKNOWN_18, itemBox->unknown101d0, 1, false);
}

void GfItemBoxBase::setItemTypeInfo(ItemBox *itemBox, u32 index, GfItemInfo *first, GfItemInfo *last, u32 capacity, u32 itemSize, u32 maxStock, bool isMulti) {
  unknown081 &info = m_itemTypeInfo[index];
  info.unknown00 = first;
  info.unknown08 = last;
  info.unknown20 = capacity;
  info.unknown22 = itemSize;
  info.unknown24 = maxStock;
  info.m_multi = isMulti;
  setSerialInfo(itemBox, index);
}

void GfItemBoxBase::setupSerial(ItemBox *itemBox) {
  if (itemBox == nullptr) {
    return;
  }

  for (u32 index = ITEM_BOX_INDEX_UNKNOWN_1; index < ITEM_BOX_INDEX_UNKNOWN_19; index++) {
    setSerialInfo(itemBox, index);
  }
}

void GfItemBoxBase::setSerialInfo(ItemBox *itemBox, u32 index) { m_itemTypeInfo[index].m_serialInfo = &itemBox->unknown122a0[index]; }

unknown081 *GfItemBoxBase::getItemTypeInfo(ItemType::Type type) { return &m_itemTypeInfo[getItemBoxIndex(type)]; }

const unknown081 *GfItemBoxBase::getItemTypeInfo(ItemType::Type type) const { return &m_itemTypeInfo[getItemBoxIndex(type)]; }

item_iterator GfItemBoxBase::begin(ItemType::Type type) {
  if (type >= ITEM_UNKNOWN_64) {
    return item_iterator(nullptr, nullptr, 0, false, type);
  }

  unknown081 *info = getItemTypeInfo(type);
  item_iterator it(this, info->unknown00, info->unknown22, info->m_multi, type);
  item_iterator last = end(type);
  for (; it != last; ++it) {
    if (it->m_itemID == 0 || it->getType() == type) {
      return it;
    }
  }
  return last;
}

bool GfItemBoxBase::isMulti(ItemType::Type type) { return getItemTypeInfo(type)->m_multi; }

void GfItemBoxBase::setEquipFlag(u32 item, GfItemHandle handle, bool isEquip) {
  if (item == 0) {
    return;
  }

  GfItemInfo *info = findItemHandle(item, handle);
  if (info != nullptr) {
    info->unknown03_6 = isEquip;
  }
}

GfItemInfo *GfItemBoxBase::findItemHandle(u32 item, GfItemHandle handle) {
  ItemType::Type type;
  u32 index;
  GfDataItem::getItemType(type, index, item);
  for (item_iterator it = begin(type), last = end(type); it != last; ++it) {
    if (it->getType() == type && it->m_itemID == index && it->getHandle().value == handle.value) {
      return &*it;
    }
  }
  return nullptr;
}

GfItemHandle GfItemInfo::getHandle() const {
  GfItemHandle handle;
  handle.bits.unknown00_0 = m_type;
  handle.bits.unknown00_6 = unknown08_0;
  return handle;
}

u32 GfItemBoxBase::getSerial(ItemType::Type type) { return *getItemTypeInfo(type)->m_serialInfo; }

u32 GfItemBoxBase::updateSerialLocal(ItemType::Type type) {
  u32 *serial = getItemTypeInfo(type)->m_serialInfo;
  u32 next = (*serial + 1) & ITEM_UNKNOWN_67108863;
  if (next == 0) {
    next++;
  }
  *serial = next;
  return next;
}

void GfItemBoxBase::setSerial(ItemType::Type type, u32 serial) {
  unknown081 *info = getItemTypeInfo(type);
  *info->m_serialInfo = serial & ITEM_UNKNOWN_67108863;
}

bool GfItemBoxBase::findSerial(ItemType::Type type, u32 serial) {
  for (item_iterator it = begin(type), last = end(type); it != last; ++it) {
    if (it->m_itemID != 0 && it->unknown08_0 == serial) {
      return true;
    }
  }
  return false;
}

void GfItemBoxBase::clear() {
  for (u32 type = ItemType::ITEM_TYPE_UNKNOWN_1; type <= ItemType::ITEM_TYPE_UNKNOWN_20; type++) {
    ItemType::Type itemType = static_cast<ItemType::Type>(type);
    for (item_iterator it = begin(itemType), last = end(itemType); it != last; ++it) {
      *it = GfItemInfo();
    }
  }
}

GfItemInfo *GfItemBoxBase::findItem(u32 item) {
  ItemType::Type type;
  u32 index;
  GfDataItem::getItemType(type, index, item);
  for (item_iterator it = begin(type), last = end(type); it != last; ++it) {
    if (it->getType() == type && it->m_itemID == index) {
      return &*it;
    }
  }
  return nullptr;
}

void GfItemInfo::setType(ItemType::Type type) { this->m_type = type; }

bool GfItemBoxBase::addItem(u32 item, GfItemHandle &handle) {
  ItemType::Type type;
  u32 index;
  GfDataItem::getItemType(type, index, item);
  u32 stock = GfItemUtil::getEnableStock(item);
  if (getItemBoxIndex(type) == ITEM_BOX_INDEX_UNKNOWN_0) {
    return false;
  }

  handle.value = 0;
  item_iterator it = begin(type);
  item_iterator last = end(type);
  u32 time = 0;
  if (GfFieldTime::get() != nullptr) {
    time = GfFieldTime::get()->getElapseTime().unknown002();
  }
  if (isMulti(type)) {
    for (; it != last; ++it) {
      if (it->m_itemID != 0 && it->m_itemID == index && it->getType() == type) {
        if (it->unknown02_3 >= stock) {
          return false;
        }
        it->setCount(it->unknown02_3 + 1);
        it->unknown04 = time;
        handle = it->getHandle();
        return true;
      }
    }
  }

  for (it = begin(type); it != last; ++it) {
    if (it->m_itemID == 0) {
      u32 serial;
      do {
        serial = updateSerialLocal(type);
      } while (findSerial(type, serial));
      it->m_itemID = index;
      it->m_type = type;
      it->unknown02_3 = 1;
      it->unknown04 = time;
      it->unknown08_0 = serial;
      handle = it->getHandle();
      return true;
    }
  }
  return false;
}

bool GfItemBoxBase::canAddItem(u32 item) {
  ItemType::Type type;
  u32 index;
  GfDataItem::getItemType(type, index, item);
  u32 stock = GfItemUtil::getEnableStock(item);
  if (getItemBoxIndex(type) == ITEM_BOX_INDEX_UNKNOWN_0) {
    return false;
  }

  item_iterator it = begin(type);
  GfItemInfo *last = getItemTypeInfo(type)->unknown08;
  if (isMulti(type)) {
    for (; it.m_itemInfo != last; ++it) {
      if (it->m_itemID != 0 && it->m_itemID == index && it->getType() == type) {
        return it->unknown02_3 < stock;
      }
    }
  }

  for (it = begin(type); it.m_itemInfo != last; ++it) {
    if (it->m_itemID == 0) {
      return true;
    }
  }
  return false;
}

// decItem (0x710035dea8, 176 instructions): `take` is `mm::min(count, have)`. min returns a reference: with it the masked `have` stays the operand of the
// subtraction and the zero test of `left` is the game's `cbnz` on the unmasked difference; `count < have ? count : have` folds the test into
// `cmp have, take` (178 instructions). The tests are written `id != 0 && id == index && type == type && !equip`, the order of canAddItem and countItem
// with the equip bit last: the compiler then places the equip bit test between the id and the type tests as the game does (`!equip` before the type
// test gives 11 differing rows, the other 22 orders 40 or more).
bool GfItemBoxBase::decItem(u32 item, u32 count) {
  if (item == 0 || count == 0) {
    return false;
  }

  ItemType::Type type;
  u32 index;
  GfDataItem::getItemType(type, index, item);
  item_iterator it = begin(type);
  GfItemInfo *last = getItemTypeInfo(type)->unknown08;
  if (isMulti(type)) {
    for (; it.m_itemInfo != last; ++it) {
      if (it->m_itemID != 0 && it->m_itemID == index && it->getType() == type && !it->unknown03_6) {
        u32 have = it->unknown02_3;
        u32 take = mm::min(count, have);
        u32 left = have - take;
        it->unknown02_3 = left;
        count -= take;
        if (left == 0) {
          *it = GfItemInfo();
        }
        if (count == 0) {
          return true;
        }
      }
    }
    return false;
  }

  GfItemInfo *found = last;
  for (it = begin(type); it.m_itemInfo != last; ++it) {
    if (it->m_itemID != 0 && it->m_itemID == index && it->getType() == type && !it->unknown03_6) {
      if (found == last || found->unknown04 < it->unknown04) {
        found = it.m_itemInfo;
      }
    }
  }
  if (found == last) {
    return false;
  }
  *found = GfItemInfo();
  return true;
}

void GfItemBoxBase::makeItem(GfItemInfo &info, u32 item) {
  ItemType::Type type;
  u32 index;
  GfDataItem::getItemType(type, index, item);
  info = GfItemInfo();
  if (GfFieldTime::get() != nullptr) {
    GfFieldTime::get()->getGameTime();
  }
  info.m_type = type;
  info.m_itemID = index;
  info.unknown02_3 = 1;
  info.unknown04 = 0;
}

int GfItemBoxBase::countItem(u32 item) {
  ItemType::Type type;
  u32 index;
  GfDataItem::getItemType(type, index, item);
  int count = 0;
  item_iterator it = begin(type);
  item_iterator last = end(type);
  if (item != 0) {
    for (; it != last; ++it) {
      if (it->m_itemID != 0 && it->m_itemID == index && it->getType() == type) {
        count += it->unknown02_3;
      }
    }
  }
  return count;
}

int GfItemBoxBase::countItemWithoutEquip(u32 item) {
  ItemType::Type type;
  u32 index;
  GfDataItem::getItemType(type, index, item);
  int count = 0;
  item_iterator it = begin(type);
  item_iterator last = end(type);
  if (item != 0) {
    for (; it != last; ++it) {
      const GfItemInfo &info = *it;
      const bool isUsable = info.m_itemID != 0 && !info.unknown03_6;
      if (isUsable && info.m_itemID == index && info.getType() == type) {
        count += info.unknown02_3;
      }
    }
  }
  return count;
}

GfItemHandle GfItemBoxBase::getNoEquipItemHandle(u32 item) {
  if (item != 0) {
    ItemType::Type type;
    u32 index;
    GfDataItem::getItemType(type, index, item);
    for (item_iterator it = begin(type), last = end(type); it != last; ++it) {
      if (it->getType() == type && it->m_itemID == index && !it->unknown03_6) {
        return it->getHandle();
      }
    }
  }
  return GfItemHandle(0);
}

int GfItemBoxBase::countItemCategory(ItemType::Type type) {
  int count = 0;
  for (item_iterator it = begin(type), last = end(type); it != last; ++it) {
    if (it->m_itemID != 0) {
      count += it->unknown02_3;
    }
  }
  return count;
}

int GfItemBoxBase::maxStockItem(u32 item) {
  if (item == 0) {
    return 0;
  }

  ItemType::Type type = GfDataItem::getItemType(item);
  unknown081 *info = getItemTypeInfo(type);
  if (!isMulti(type)) {
    return info->unknown20;
  }
  return info->unknown24;
}

u32 GfItemBoxBase::getItemTime(u32 item) {
  if (item == 0) {
    return 0;
  }

  GfItemInfo *info = findItem(item);
  return info != nullptr ? info->unknown04 : 0;
}

u32 GfItemBoxBase::getItemTime(u32 item, GfItemHandle handle) {
  if (item == 0) {
    return 0;
  }

  GfItemInfo *info = findItemHandle(item, handle);
  return info != nullptr ? info->unknown04 : 0;
}

bool GfItemBoxBase::existItem(u32 item) {
  ItemType::Type type;
  u32 index;
  GfDataItem::getItemType(type, index, item);
  item_iterator it = begin(type);
  item_iterator last = end(type);
  if (item != 0) {
    for (; it != last; ++it) {
      if (it->m_itemID != 0 && it->m_itemID == index && it->getType() == type) {
        return true;
      }
    }
  }
  return false;
}

u32 GfItemBoxBase::getBoxIndex(const GfItemInfo *info) {
  if (info == nullptr || info->m_itemID == 0) {
    return -1;
  }

  unknown081 *typeInfo = getItemTypeInfo(info->getType());
  return static_cast<u64>(reinterpret_cast<const u8 *>(info) - reinterpret_cast<const u8 *>(typeInfo->unknown00)) / typeInfo->unknown22;
}

GfItemInfo *GfItemBoxBase::getItem(ItemType::Type type, u32 index) {
  unknown081 *info = getItemTypeInfo(type);
  if (info->unknown00 == nullptr) {
    return nullptr;
  }
  return reinterpret_cast<GfItemInfo *>(reinterpret_cast<u8 *>(info->unknown00) + info->unknown22 * index);
}

void GfItemBoxBase::removeItem(GfItemInfo *info) {
  if (info != nullptr) {
    *info = GfItemInfo();
  }
}

int GfItemBoxBase::getFreeSlotCount(ItemType::Type type) {
  int count = 0;
  for (item_iterator it = begin(type), last = end(type); it != last; ++it) {
    if (it->m_itemID == 0) {
      count++;
    }
  }
  return count;
}

u32 GfItemBoxBase::getFreeStackCount(u32 item) {
  ItemType::Type type = GfDataItem::getItemType(item);
  if (isMulti(type)) {
    unknown081 *info = getItemTypeInfo(type);
    int count = countItem(item);
    if (count != 0) {
      return info->unknown24 - count;
    }
    if (getFreeSlotCount(type) != 0) {
      return info->unknown24;
    }
  } else if (getFreeSlotCount(type) != 0) {
    return getItemTypeInfo(type)->unknown24;
  }
  return 0;
}

GfItemInfo::GfItemInfo() {
  m_itemID = 0;
  m_type = 0;
  unknown02_3 = 0;
  _00_29 = 0;
  unknown03_6 = 0;
  _00_31 = 0;
  unknown04 = 0;
  unknown08_0 = 0;
  _08_26 = 0;
}

GfItemInfo::GfItemInfo(const GfItemInfo &other) : unknown117(other) {}

u16 GfItemInfo::getMaxStock() const {
  ItemType::Type itemType = getType();
  if (itemType == ItemType::ITEM_TYPE_UNKNOWN_0) {
    return 0;
  }
  return GfItemBox::get()->getItemTypeInfo(itemType)->unknown24;
}

u16 GfItemInfo::getItemID() const { return GfDataItem::getItemStartID(getType()) + m_itemID - 1; }

void GfItemInfo::setItemID(u16 item) { m_itemID = item - GfDataItem::getItemStartID(getType()); }

GfItemHandle GfItemBox::addItem(u32 item) {
  GfItemHandle handle(0);
  if (get()->GfItemBoxBase::addItem(item, handle)) {
    GfEvent::callItemAdd(item, 1);
    return handle;
  }

  ItemType::Type type = GfDataItem::getItemType(item);
  if (get()->isMulti(type) || !GfPoolItemBox::get()->addItem(item, handle)) {
    handle = GfItemHandle(0);
  }
  return handle;
}

bool GfItemBox::addItem(u32 item, u32 count) {
  int itemCount = get()->countItem(item);
  if (GfItemUtil::getEnableStock(item) - itemCount < count) {
    return false;
  }

  GfItemBox *itemBox = get();
  for (u32 i = 0; i < count; i++) {
    GfItemHandle handle(0);
    if (!itemBox->canAddItem(item) || !itemBox->GfItemBoxBase::addItem(item, handle)) {
      return false;
    }
  }
  return true;
}

bool GfItemBox::decItem(u32 item, u32 count) {
  if (count == 0) {
    return false;
  }
  return get()->GfItemBoxBase::decItem(item, count);
}

bool GfItemBox::decItemForNewGame(u32 item, u32 count) {
  if (count == 0) {
    return false;
  }
  return get()->GfItemBoxBase::decItem(item, count);
}

void GfPoolItemBox::initialize(ItemBox *itemBox) {
  get()->setItemBox(&get()->unknown310, true);
  get()->setupSerial(itemBox);
}

} // namespace gf
