#include "gf/data/gf_bdat_lookat.h"

#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_party.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_util.h"

namespace gf {

GfBdatLookAt::Impl::Impl() : unknown468(0.0f), unknown46c(0.0f), unknown470(0.0f) {}

GfBdatLookAt::Impl::~Impl() {}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling
// build gives a symbol. Role: reads the columns of one look type row; single user GfBdatLookAt::Impl::build (0x7100259184). Without it (reference, pointer,
// row pointer plus index, `*&info.unknown00`: 265 instructions against 268) the address of the row is computed after the call which reads "Radius".
static void readLookInfo(GfBdatLookAt::unknown001 &info, u8 *bdat, u32 id) {
  info.unknown00 = Bdat::unknown008(bdat, "Radius", id);
  info.unknown04 = Bdat::unknown008(bdat, "UpperHeight", id);
  info.unknown08 = Bdat::unknown008(bdat, "LowerHeight", id);
  info.unknown0c = Bdat::unknown008(bdat, "LookTime", id);
  info.unknown10 = Bdat::unknown008(bdat, "Interval", id);
  info.unknown14 = Bdat::getValCheck(bdat, "Priority", id, 4);
}

void GfBdatLookAt::Impl::build() {
  static const u32 unknown024[] = {0xffffffff, // Inferred role: bdat of the look types per category; original name unknown.
                                   0xffffffff,
                                   BDAT_FLD_LOOK_SET_DR,
                                   BDAT_FLD_LOOK_SET_BL,
                                   0xffffffff,
                                   BDAT_FLD_LOOK_SET_EN,
                                   BDAT_FLD_LOOK_SET_NPC,
                                   BDAT_FLD_LOOK_SET_MOB,
                                   0xffffffff,
                                   0xffffffff,
                                   0xffffffff,
                                   0xffffffff,
                                   0xffffffff,
                                   0xffffffff,
                                   0,
                                   0};
  for (u32 category = 0; category < 16; category++) {
    if (unknown024[category] != 0xffffffff) {
      CategoryTable &table = unknown000[category];
      u8 *bdat = GfDataBdat::getFP(unknown024[category]);
      u32 top = Bdat::getIdTop(bdat);
      u32 count = Bdat::getIdCount(bdat);
      u32 minRefId = 0xffffffff;
      u32 maxRefId = 0;
      for (u32 id = top; id < top + count; id++) {
        u32 refId = static_cast<u16>(Bdat::getValCheck(bdat, "RefID", id, 2));
        minRefId = refId < minRefId ? refId : minRefId;
        maxRefId = refId > maxRefId ? refId : maxRefId;
      }
      table.unknown00.resize(maxRefId - minRefId + 1);
      table.unknown28 = minRefId;
      table.unknown2c = true;
      for (u32 id = top; id < top + count; id++) {
        u32 refId = static_cast<u16>(Bdat::getValCheck(bdat, "RefID", id, 2));
        CharactorInfo &info = table.unknown00[refId - table.unknown28];
        info.unknown02 = Bdat::getValCheck(bdat, "Chara", id, 2);
        switch (category) {
        case 2:
        case 3:
          info.unknown00 = Bdat::getValCheck(bdat, "LookType", id, 2);
          break;
        }
      }
    }
  }
  for (u32 bdatId = BDAT_FLD_LOOK_TYPE000; bdatId <= BDAT_FLD_LOOK_TYPE002; bdatId++) {
    u8 *bdat = GfDataBdat::getFP(bdatId);
    u32 top = Bdat::getIdTop(bdat);
    u32 count = Bdat::getIdCount(bdat);
    for (u32 id = top; id < top + count; id++) {
      unknown001 &info = unknown300[bdatId - BDAT_FLD_LOOK_TYPE000][Bdat::getValCheck(bdat, "Chara", id, 2) & 0xffff];
      readLookInfo(info, bdat, id);
      unknown468 = unknown468 > info.unknown00 ? unknown468 : info.unknown00;
      unknown46c = unknown46c > info.unknown04 ? unknown46c : info.unknown04;
      unknown470 = unknown470 > info.unknown08 ? unknown470 : info.unknown08;
    }
  }
}

#line 80
GfBdatLookAt::GfBdatLookAt() {
  unknown28.reset(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) Impl());
  unknown28->build();
}

#line 90
void GfBdatLookAt::bdatRefresh() {
  unknown28.reset(new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) Impl());
  unknown28->build();

  if (GfGameParty::get() != nullptr) {
    for (u32 hierarchy = 0; hierarchy < 6; hierarchy++) {
      GfObj *obj = GfObjUtil::getObj(GfGameParty::getHandleByHierarchy(hierarchy));
      if (obj != nullptr) {
        MsgDebugNotifyReloadLookAtBdat message;
        sendMessage(obj, message);
      }
    }
  }
}

const GfBdatLookAt::CharactorInfo *GfBdatLookAt::Impl::getCharactorInfo(u32 category, u32 refId) const {
  const CategoryTable &table = unknown000[category];
  if (table.unknown2c) {
    int index = refId - table.unknown28;
    if (index >= 0 && static_cast<size_t>(index) < table.unknown00.size()) {
      return &table.unknown00[index];
    }
  }
  return nullptr;
}

const GfBdatLookAt::unknown001 *GfBdatLookAt::Impl::getLookInfo(u32 category, u32 charaCategory) const {
  const unknown001 *info = nullptr;
  if (charaCategory < 5 && category < 3) {
    info = &unknown300[category][charaCategory];
  }
  return info;
}

const GfBdatLookAt::CharactorInfo &GfBdatLookAt::getCharactorInfo(u32 category, u32 refId) const {
  static const CharactorInfo unknown022; // Inferred role: default info; original name unknown.
  const CharactorInfo *info = nullptr;
  if (unknown28) {
    info = unknown28->getCharactorInfo(category, refId);
  }
  if (info != nullptr) {
    return *info;
  }
  return unknown022;
}

const GfBdatLookAt::unknown001 &GfBdatLookAt::getLookInfo(u32 category, u32 charaCategory, u32 target, u32 targetRefId) const {
  static const unknown001 unknown023; // Inferred role: default info; original name unknown.
  const unknown001 *result = &unknown023;
  if (target != 8) {
    const CharactorInfo &character = getCharactorInfo(category, charaCategory);
    const CharactorInfo &targetCharacter = getCharactorInfo(target, targetRefId);
    const unknown001 *info = nullptr;
    if (unknown28) {
      info = unknown28->getLookInfo(character.unknown00, targetCharacter.unknown02);
    }
    if (info != nullptr) {
      result = info;
    }
  }
  return *result;
}

f32 GfBdatLookAt::getMaxRadius() {
  if (unknown28) {
    return unknown28->unknown468;
  }
  return 50.0f;
}

f32 GfBdatLookAt::getMaxUpper() {
  if (unknown28) {
    return unknown28->unknown46c;
  }
  return 5.0f;
}

f32 GfBdatLookAt::getMaxLower() {
  if (unknown28) {
    return unknown28->unknown470;
  }
  return 5.0f;
}

u32 GfBdatLookAt::getCharaType(u32 category, u32 refId) {
  if (unknown28) {
    return getCharactorInfo(category, refId).unknown02;
  }
  return 0;
}

} // namespace gf

template mm::mtl::PtrSingleton<gf::GfBdatLookAt>::~PtrSingleton();

template void mm::mtl::Vector<gf::GfBdatLookAt::CharactorInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gf::GfBdatLookAt::CharactorInfo>::resize(size_t);
