#include "gmk/gmk_effect.h"

#include "eflib/effect_send_param.h"
#include "framework/effect/effect_manager.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/field/gf_field_manager.h"
#include "gf/field/gf_field_weather.h"
#include "gf/game/gf_game_cond.h"
#include "gf/game/gf_game_manager.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_list_impl.h" // IWYU pragma: keep
#include "gmk/gmk_set.h"
#include "ml/attr_transform.h"
#include "ml/scn.h"
#include "ml/threadval.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"

namespace fw {
class EffectPack;
enum EF_CATEGORY : int;
} // namespace fw

namespace gmk {

template bool TGmkList<GmkEffect, GmkEffect::BdatInfo, 1413695045u, 8u, GmkEffectGobCustom>::initGmkBdatInfo(GmkEffect::BdatInfo &, int &, const AGmkBase &);
template bool TGmkList<GmkEffectLocator, GmkEffectLocator::BdatInfo, 1129072197u, 1u, GmkEffectLocatorGob>::initGmkBdatInfo(GmkEffectLocator::BdatInfo &, int &, const AGmkBase &);

GmkEffect::GmkEffect() : unknown48(0), unknown90(nullptr), unknowna0(nullptr), unknowna8(false), unknownac(0), unknownb0(true), unknownb8(0), unknownc0(false), unknownc1(false) {}

void GmkEffect::debugDraw() const { isValid(); }

void GmkEffect::debugUpdateMmf() {}

void GmkEffect::BdatInfo::create(CBdatWrapper bdat, int id, const AGmkBase &gmk) {
  m_scenarioFlagCond = ScenarioFlagCond(bdat.getValCheck("ScenarioFlagMin", id, BDAT_TYPE_UNKNOWN_2), bdat.getValCheck("ScenarioFlagMax", id, BDAT_TYPE_UNKNOWN_2));
  m_questFlagCond =
      QuestFlagCond(bdat.getValCheck("QuestFlag", id, BDAT_TYPE_UNKNOWN_2), bdat.getValCheck("QuestFlagMin", id, BDAT_TYPE_UNKNOWN_1), bdat.getValCheck("QuestFlagMax", id, BDAT_TYPE_UNKNOWN_1));
  unknown00 = bdat.getValCheck("Condition", id, BDAT_TYPE_UNKNOWN_2);
}

bool GmkEffect::BdatInfo::isPopCondMatched() const {
  if (m_scenarioFlagCond.isEnable() && !m_scenarioFlagCond.isMatch()) {
    return false;
  }
  if (m_questFlagCond.isEnable() && !m_questFlagCond.isMatch()) {
    return false;
  }
  if (unknown00 != 0 && !gf::GfGameCond::isGameCond(unknown00)) {
    return false;
  }
  return true;
}

GmkType GmkEffectLocator::getGmkType() const { return GMK_TYPE; }

bool GmkEffectLocator::isValid() const { return m_createBaseInfo.m_ownerGmkEnemyList != nullptr && m_createInfo.unknown08 != nullptr; }

GmkType GmkEffect::getGmkType() const { return GMK_TYPE; }

void GmkEffect::dispose() {
  unknownb8 &= ~UNKNOWN002_UNKNOWN_0;
  unknownb8 &= ~UNKNOWN002_UNKNOWN_1;
  unknownb8 &= ~UNKNOWN002_UNKNOWN_2;
  if (unknownac != 0) {
    fw::EffectManager::get()->remove(unknownac);
    unknownac = 0;
  }
  AGmkBase::dispose();
  unknown90 = nullptr;
  unknowna0 = nullptr;
}

// 0x71005ff538, 77 instructions. The Data bytes at 0x14..0x22 are bools (the raw `ldrb` of the first time bit and the `ldrb, ldrb, bfi, strh` of the in/out
// door pair need the range of a bool). `weather` is a u8 like the member it is stored to (`strb w9, [x19, #104]`): the chain then keeps `orr w11, w10, #1;
// csel` for the 0x01 bit, a u32 gives `cset; orr` there (InstCombine folds the select of bit 0 only). The in/out door pair is copied from a local, which is
// the two byte loads merged by `bfi` and one `strh`.
void GmkEffect::create(const CreateInfo &info) {
  if (info.unknown10 != nullptr) {
    AGmkBase::create(info);
    const Data *data = getData();
    u32 time = data->unknown19;
    if (data->unknown1a) {
      time |= 2;
    }
    if (data->unknown1b) {
      time |= 4;
    }
    if (data->unknown1c) {
      time |= 8;
    }
    if (data->unknown1d) {
      time |= 0x10;
    }
    if (data->unknown1e) {
      time |= 0x20;
    }
    m_timeCond.unknown08 = time;
    u8 weather = 0;
    if (data->unknown14) {
      weather |= 0x10;
    }
    if (data->unknown15) {
      weather |= 1;
    }
    if (data->unknown16) {
      weather |= 2;
    }
    if (data->unknown17) {
      weather |= 4;
    }
    if (data->unknown18) {
      weather |= 8;
    }
    m_weatherCond.unknown08 = weather;
    InOutDoorCond inOutDoor;
    inOutDoor.unknown08 = data->unknown1f;
    inOutDoor.unknown09 = data->unknown20;
    m_inOutDoorCond = inOutDoor;
    if (data->unknown21 && !data->unknown22) {
      m_cloudCond.unknown08 = CloudCond::TYPE_UNKNOWN_0;
    } else if (!data->unknown21 && data->unknown22) {
      m_cloudCond.unknown08 = CloudCond::TYPE_UNKNOWN_1;
    }
    unknown90 = &GmkEffect::seqValidateResHandle;
  }
}

// 0x71005ff738, 31 instructions. `remove` is written in both arms: with one call in the else arm of `isFadeOut && !unknownc1` the instruction count is the
// same (31) but the shared remove block sits right after the c1 test; with two calls the singleton load is hoisted above the c1 test (both successors start
// with it) and the tail `remove; unknownac = 0` is merged between the dead and fadeOutDead blocks, as in the game.
void GmkEffect::disposeInst(bool isFadeOut) {
  if (unknownac == 0) {
    return;
  }
  if (isFadeOut) {
    if (!unknownc1) {
      if (fw::EffectManager::get()->getDeadFlag(unknownac) == 0) {
        fw::EffectManager::get()->fadeOutDead(unknownac, 5);
      } else {
        fw::EffectManager::get()->dead(unknownac);
      }
    } else {
      fw::EffectManager::get()->remove(unknownac);
    }
  } else {
    fw::EffectManager::get()->remove(unknownac);
  }
  unknownac = 0;
}

// Inferred helper: sets or clears one bit of the matched condition flags; original name unknown. Shared by the three bits of updatePopDepopCond (0x71005ff838, 197
// instructions), where the game keeps `this + 0xb8` in x21 (`add x21, x19, #184` in each block before the bit is written, then `ldr x8, [x21]`). The pointer is a parameter
// because the address is then computed before the branch of the helper: the member helper `unknown001(flag, isSet)` is 192 instructions, the bit-field assignments or
// `|=` / `&= ~` in `if`/`else` 193, and the select forms 202 (measured 2026-12-05).
static void unknown001(u64 *flags, u64 flag, bool isSet) {
  if (isSet) {
    *flags |= flag;
  } else {
    *flags &= ~flag;
  }
}

void GmkEffect::updatePopDepopCond() {
  bool wasInOutDoor = unknownc0;
  unknownc1 = wasInOutDoor != m_inOutDoorCond.isMatch();
  unknownc0 = m_inOutDoorCond.isMatch();
  const BdatInfo *info = getBdatInfo();
  bool isMatched = false;
  if (info->isPopCondMatched() && m_timeCond.isMatch() && m_weatherCond.isMatch() && m_inOutDoorCond.isMatch()) {
    if (m_cloudCond.unknown08 == static_cast<CloudCond::Type>(-1)) {
      isMatched = true;
    } else {
      // Ruling 8: the cloud sea test is CloudCond::isMatch (0x71005ec0dc) written out; the call form is 194 instructions with 41 differing rows (measured 2026-12-05).
      int cloudSea = gf::GfFieldWeather::getCurrentCloudSea();
      if (m_cloudCond.unknown08 != CloudCond::TYPE_UNKNOWN_0) {
        if (m_cloudCond.unknown08 == CloudCond::TYPE_UNKNOWN_1) {
          isMatched = cloudSea == 1;
        }
      } else {
        isMatched = cloudSea == 0;
      }
    }
  }
  unknown001(&unknownb8, UNKNOWN002_UNKNOWN_0, isMatched);
  mm::Vec3 position;
  if (unknowna8) {
    if (ml::Scn::get() == nullptr || ml::Scn::get()->getCam(-1) == nullptr) {
      return;
    }
    position = ml::Scn::get()->getCam(-1)->unknown70.m_front->unknown00.unknown10;
  } else {
    if (gf::GfGameManager::getControlMover() == gf::unknown020) {
      return;
    }
    position = gf::GfObjUtil::getObj(gf::GfGameManager::getControlMover())->getComponent<gf::GfComTransform>()->getPosition();
  }
  bool isPop = m_createBaseInfo.unknown10->unknown0c == SHAPE_TYPE_UNKNOWN_1 || isInsideShape(position, 0.0f);
  unknown001(&unknownb8, UNKNOWN002_UNKNOWN_1, isPop);
  bool isDepop = m_createBaseInfo.unknown10->unknown0c != SHAPE_TYPE_UNKNOWN_1 && !isInsideShape(position, getData()->unknown24);
  unknown001(&unknownb8, UNKNOWN002_UNKNOWN_2, isDepop);
}

void GmkEffect::applyEffectParam(bool isUpdate) const {
  if (unknownac == 0) {
    return;
  }
  effect::SendParam param;
  param.unknown00.unknown011(m_createBaseInfo.m_xform->unknown10);
  mm::Vec3 position = m_createBaseInfo.m_xform->unknown00;
  const Data *data = getData();
  if (data->unknown3c >= 0) {
    IGmkList *list = m_createBaseInfo.m_ownerGmkEnemyList->getCreateInfo().m_gmkSet->unknown1b8[GMK_TYPE_EFFECT_LOCATOR];
    if (list != nullptr && list->isValid()) {
      const AGmkBase *locator = list->getInst(data->unknown3c);
      param.unknown00.unknown011(locator->m_createBaseInfo.m_xform->unknown10);
      position = locator->m_createBaseInfo.m_xform->unknown00;
    }
  }
  if (data->unknown38) {
    getPositionAppliedYSnap(position, position, true);
  }
  param.unknown00.rows[3][0] = position.x + param.unknown00.rows[3][0];
  param.unknown00.rows[3][1] = position.y + param.unknown00.rows[3][1];
  param.unknown00.rows[3][2] = position.z + param.unknown00.rows[3][2];
  param.unknown40 = mm::Col4((data->unknown10 >> 16 & 0xff) * (1.0f / 255.0f), (data->unknown10 >> 8 & 0xff) * (1.0f / 255.0f), (data->unknown10 & 0xff) * (1.0f / 255.0f), 1.0f);
  param.unknown60.x = data->unknown08;
  f32 time = data->unknown0c;
  param.unknown84 = isUpdate ? 0.0f : time;
  param.unknown88 = data->unknown28;
  param.unknown8c = data->unknown2c;
  param.unknown90 = data->unknown30;
  param.unknown94 = data->unknown34;
  param.unknowna3 = unknownb0 && debugIsDispGmkType(getGmkType());
  fw::EffectManager::get()->setParam(unknownac, &param);
}

void GmkEffect::update(f32 deltaTime) {
  debugUpdateMmf();
  if (!isValid()) {
    return;
  }
  updatePopDepopCond();
  if (unknown90) {
    (this->*unknown90)(deltaTime);
  }
}

void GmkEffect::seqValidateResHandle(f32 deltaTime) {
  fw::EffectPack *pack = gf::GfFieldManager::getEffectPack();
  if (pack != nullptr) {
    const char *name = getData()->unknown00;
    unknowna0 = fw::EffectManager::get()->search(name, pack);
    if (unknowna0 != nullptr) {
      unknowna8 = fw::EffectManager::get()->containsCamAxis(unknowna0);
      unknown90 = &GmkEffect::seqUpdate;
    }
  }
}

void GmkEffect::createInst() {
  if (!canCreateGameEntity()) {
    return;
  }
  unknownac = fw::EffectManager::get()->create(unknowna0, true);
  fw::EffectManager::get()->setCategory(unknownac, static_cast<fw::EF_CATEGORY>(1));
  applyEffectParam(false);
}

void GmkEffect::validateDisp() const {
  if (unknownac == 0) {
    return;
  }
  bool isDisp = unknownb0 && debugIsDispGmkType(getGmkType());
  fw::EffectManager::get()->setDisp(unknownac, isDisp);
}

bool GmkEffect::canPopInst() const {
  if (unknownac != 0) {
    return false;
  }
  if (!(unknownb8 & UNKNOWN002_UNKNOWN_0)) {
    return false;
  }
  return (unknownb8 & UNKNOWN002_UNKNOWN_1) != 0;
}

bool GmkEffect::canDepopInst() const {
  if (unknownac == 0) {
    return false;
  }
  if (!(unknownb8 & UNKNOWN002_UNKNOWN_0)) {
    return true;
  }
  return (unknownb8 & UNKNOWN002_UNKNOWN_2) != 0;
}

void GmkEffect::seqUpdate(f32 deltaTime) {
  if (canPopInst()) {
    createInst();
    return;
  }
  if (canDepopInst()) {
    disposeInst(true);
  }
}

} // namespace gmk

template void mm::mtl::Vector<gmk::GmkEffect::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEffect::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEffect::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkEffectLocator::BdatInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEffectLocator::BdatInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEffectLocator::BdatInfo>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkEffectLocator>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEffectLocator>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEffectLocator>::resize(size_t);
template void mm::mtl::Vector<gmk::GmkEffect>::expand(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEffect>::extend(size_t, size_t);
template void mm::mtl::Vector<gmk::GmkEffect>::resize(size_t);
