#include "event/status_manager.h"

#include <stdarg.h>
#include <stdio.h>

#include "bdat.h"
#include "event/chara_obj.h"
#include "event/debug_manager.h"
#include "event/env_manager.h"
#include "event/hide_manager.h"
#include "event/lod_manager.h"
#include "event/manager.h"
#include "event/mercenaries_manager.h"
#include "event/object.h"
#include "event/object_chara.h"
#include "event/object_manager.h"
#include "event/quest_manager.h"
#include "event/ui_manager.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_game_flag.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/event/gf_game_event.h"
#include "gf/game/gf_game_cond.h"
#include "gf/request/gf_req_scom.h"
#include "gf/scom/gf_scom_achiev.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/singleton.h"

namespace event {

u32 StatusManager::getHomuriFlag() const { return gf::GfGameFlag::getLocal(1, gf::FLAG_UNKNOWN_35323); }

StatusManager::StatusManager() : unknown18(0) {}

void StatusManager::init() {
  unknown20.clear();
  unknown18 = 0;
  gf::GfGameEvent::setCancelFlag(false);
}

void StatusManager::clear() {
  unknown20.clear();
  unknown18 = 0;
}

constexpr u32 STATS_UNKNOWN_69 = 0x45;    // Inferred role: stats rinne gold; original name unknown.
constexpr u32 BLADE_UNKNOWN_1032 = 0x408; // Inferred role: blade of the rinne gold stats; original name unknown.

// Inferred role: result text of the log lines of judge; original name unknown.
static const char *unknown001(bool isOk) { return isOk ? "OK" : "NG"; }

// Erased arguments (ruling of 2026-11-13): the game never sets the this and tag registers (x0, x1) before its calls to log, which is
// defined in this unit and reads neither, so clang drops them. The tag the original passed cannot be checked; nullptr is passed.
// The game checks the singleton guard again for the second getState of the range tests (cases 5 and 31), as written here.
bool StatusManager::judge(EVT_judge type, int id, int value0, int value1, int value2, bool &result) {
  result = false;
  switch (type) {
  case 1:
    result = static_cast<u32>(id) <= gf::GfDataUtil::getScenarioFlag();
    log(nullptr, "%d <= scenario  (%s)", id, unknown001(result));
    return true;
  case 2:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    if (!mm::mtl::Singleton<QuestManager>::getPtr()->entry(id, &result)) {
      return false;
    }
    log(nullptr, "quest[%d].state = %d  (%s)", id, result, unknown001(result));
    return true;
  case 3:
    result = value0 <= mm::mtl::Singleton<QuestManager>::getPtr()->getState(id);
    log(nullptr, "%d <= quest[%d].state  (%s)", value0, id, unknown001(result));
    return true;
  case 5:
    result = value0 <= mm::mtl::Singleton<QuestManager>::getPtr()->getState(id) && mm::mtl::Singleton<QuestManager>::getPtr()->getState(id) <= value1;
    log(nullptr, "%d <= quest[%d].state <= %d  (%s)", value0, id, value1, unknown001(result));
    return true;
  case 8:
    result = (value1 != 0) == mm::mtl::Singleton<QuestManager>::getPtr()->getComp(id, value0);
    log(nullptr, "quest[%d].comp[%d] == %d  (%s)", id, value0, value1, unknown001(result));
    return true;
  case 11:
    result = value0 <= gf::GfGameFlag::getLocal(8, id + 0x848);
    log(nullptr, "%d <= town8[%d]  (%s)", value0, id, unknown001(result));
    return true;
  case 13:
    result = value0 <= gf::GfGameFlag::getLocal(4, id + 0x1fa);
    log(nullptr, "%d <= town4[%d]  (%s)", value0, id, unknown001(result));
    return true;
  case 15:
    result = gf::GfGameFlag::getLocal(1, id + 0xc327) == value0;
    log(nullptr, "%d == town1[%d]  (%s)", value0, id, unknown001(result));
    return true;
  case 17:
    result = value0 <= gf::GfGameFlag::getLocal(8, id + 0x8ad);
    log(nullptr, "%d <= sys8[%d]  (%s)", value0, id, unknown001(result));
    return true;
  case 19:
    result = value0 <= gf::GfGameFlag::getLocal(4, id + 0x20b);
    log(nullptr, "%d <= sys4[%d]  (%s)", value0, id, unknown001(result));
    return true;
  case 21:
    result = gf::GfGameFlag::getLocal(1, id + 0x89fa) == value0;
    log(nullptr, "%d == sys1[%d]  (%s)", value0, id, unknown001(result));
    return true;
  case 23:
    result = value0 <= gf::GfGameFlag::getLocal(8, id + 0x8af);
    log(nullptr, "%d <= hanyou[%d]  (%s)", value0, id, unknown001(result));
    return true;
  case 25:
    result = gf::GfGameFlag::getLocal(1, id + 0xd651) == 1;
    log(nullptr, "1 == meet[%d]  (%s)", id, unknown001(result));
    return true;
  case 26:
    result = gf::GfGameCond::isGameCond(id);
    log(nullptr, "1 == condition[%d]  (%s)", id, unknown001(result));
    return true;
  case 27:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    if (!mm::mtl::Singleton<UIManager>::getPtr()->execFieldSkill(id, result)) {
      return false;
    }
    log(nullptr, "skill[%d].play()  (%s)", id, unknown001(result));
    return true;
  case 28:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    if (!mm::mtl::Singleton<UIManager>::getPtr()->openShopUI(id, result)) {
      return false;
    }
    log(nullptr, "shop[%d].play()  (%s)", id, unknown001(result));
    return true;
  case 29:
    result = value0 <= mm::mtl::Singleton<MercenariesManager>::getPtr()->getState(id);
    log(nullptr, "%d <= merce[%d].state  (%s)", value0, id, unknown001(result));
    return true;
  case 31:
    result = value0 <= mm::mtl::Singleton<MercenariesManager>::getPtr()->getState(id) && mm::mtl::Singleton<MercenariesManager>::getPtr()->getState(id) <= value1;
    log(nullptr, "%d <= merce[%d].state <= %d  (%s)", value0, id, value1, unknown001(result));
    return true;
  default:
    return true;
  }
}

void StatusManager::log(const char *tag, const char *format, ...) {
  char buffer[512];
  va_list args;
  va_start(args, format);
  vsnprintf(buffer, sizeof(buffer), format, args);
  va_end(args);
}

// Inferred macro name; macros leave no trace in the binary. Every log line of change is also shown as a debug message with the same text.
#define STATUS_LOG(...)                                                                                                                                                                                \
  do {                                                                                                                                                                                                 \
    log(nullptr, __VA_ARGS__);                                                                                                                                                                         \
    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage(__VA_ARGS__);                                                                                                                              \
  } while (0)

// Inferred role: text of a bool in the log lines of change; original name unknown.
static const char *unknown034(bool value) { return value ? "true" : "false"; }

// Erased arguments as in judge: the game sets neither the this nor the tag register before its calls to log.
bool StatusManager::change(EVT_change type, int id, int value0, int value1, int value2, const char *string0) {
  bool isOrdered = false;
  switch (type) {
  case 1:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    STATUS_LOG("scenario = %d", id);
    gf::GfDataUtil::setScenarioFlag(id);
    return true;
  case 2:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    if (!mm::mtl::Singleton<QuestManager>::getPtr()->entry(id, &isOrdered)) {
      return false;
    }
    log(nullptr, "quest[%d].state = %d", id, isOrdered);
    return true;
  case 3:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    if (!mm::mtl::Singleton<QuestManager>::getPtr()->setComp(id, value0, value1 != 0)) {
      return false;
    }
    log(nullptr, "quest[%d].comp[%d] = %d", id, value0, value1);
    return true;
  case 6:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    log(nullptr, "town8[%d] %s %d", id, math2str(value1), value0);
    setGameFlag8(id + 0x848, value0, value1);
    return true;
  case 9:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    log(nullptr, "town4[%d] %s %d", id, math2str(value1), value0);
    setGameFlag4(id + 0x1fa, value0, value1);
    return true;
  case 12:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    log(nullptr, "town1[%d] = %d", id, value0);
    setGameFlag1(id + 0xc327, value0);
    return true;
  case 14:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    log(nullptr, "sys8[%d] %s %d", id, math2str(value1), value0);
    setGameFlag8(id + 0x8ad, value0, value1);
    return true;
  case 17:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    log(nullptr, "sys4[%d] %s %d", id, math2str(value1), value0);
    setGameFlag4(id + 0x20b, value0, value1);
    return true;
  case 20:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    log(nullptr, "sys1[%d] = %d", id, value0);
    setGameFlag1(id + 0x89fa, value0);
    return true;
  case 22:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    log(nullptr, "hanyou[%d] %s %d", id, math2str(value1), value0);
    setGameFlag8(id + 0x8af, value0, value1);
    return true;
  case 25:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    log(nullptr, "kizuna[%d] %s %d", id, math2str(value1), value0);
    setGameFlag2(id + 1, value0, value1);
    return true;
  case 28:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    log(nullptr, "meet[%d] = 1", id);
    setGameFlag1(id + 0xd651, 1);
    return true;
  case 29:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    if (!mm::mtl::Singleton<UIManager>::getPtr()->openCommonUI(id)) {
      return false;
    }
    log(nullptr, "sysmsg[%d].open()", id);
    return true;
  case 30:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    if (!mm::mtl::Singleton<QuestManager>::getPtr()->disp(id, false)) {
      return false;
    }
    log(nullptr, "quest[%d].dispEntry()", id);
    return true;
  case 31:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    if (!mm::mtl::Singleton<QuestManager>::getPtr()->disp(id, true)) {
      return false;
    }
    log(nullptr, "quest[%d].dispResult()", id);
    return true;
  case 32:
    log(nullptr, "next[%d]", id);
    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("next event [%d]", id);
    mm::mtl::PtrSingleton<Manager>::get()->nextEvent(id);
    return true;
  case 33:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    STATUS_LOG("cancel[%s]", unknown034(id != 0));
    gf::GfGameEvent::setCancelFlag(id != 0);
    return true;
  case 34:
    STATUS_LOG("npc[%d].hide(%s)", id, unknown034(value0 != 0));
    mm::mtl::Singleton<HideManager>::getPtr()->hideObj(HideManager::OBJ_TYPE_UNKNOWN_1, id, value0 != 0);
    return true;
  case 36:
    STATUS_LOG("npcroute[%d].hide(%s)", id, unknown034(value0 != 0));
    mm::mtl::Singleton<HideManager>::getPtr()->hideObj(HideManager::OBJ_TYPE_UNKNOWN_2, id, value0 != 0);
    return true;
  case 38:
    STATUS_LOG("mapobj[%d].hide(%s)", id, unknown034(value0 != 0));
    mm::mtl::Singleton<HideManager>::getPtr()->hideObj(HideManager::OBJ_TYPE_UNKNOWN_3, id, value0 != 0);
    return true;
  case 40:
    STATUS_LOG("efflv[%d].hide(%s)", id, unknown034(value0 != 0));
    mm::mtl::Singleton<HideManager>::getPtr()->hideObj(HideManager::OBJ_TYPE_UNKNOWN_4, id, value0 != 0);
    return true;
  case 42:
    STATUS_LOG("se[%d].hide(%s)", id, unknown034(value0 != 0));
    mm::mtl::Singleton<HideManager>::getPtr()->hideObj(HideManager::OBJ_TYPE_UNKNOWN_5, id, value0 != 0);
    return true;
  case 44:
    STATUS_LOG("lod[%d].hide(%s)", id, unknown034(value0 != 0));
    mm::mtl::Singleton<HideManager>::getPtr()->hideObj(HideManager::OBJ_TYPE_UNKNOWN_6, id, value0 != 0);
    return true;
  case 46:
    STATUS_LOG("lod[%d].anim(%s %s)", id, unknown034(value0 != 0), unknown034(value1 != 0));
    mm::mtl::Singleton<LodManager>::getPtr()->playAnm(id, value0 != 0, value1 != 0);
    return true;
  case 49:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    if (!mm::mtl::Singleton<UIManager>::getPtr()->openRewardUI(id)) {
      return false;
    }
    STATUS_LOG("rewarditem[%d].add()", id);
    return true;
  case 50:
    STATUS_LOG("parts[%d].get(%s).off()", id, string0);
    setExtDisp(id, string0, false);
    return true;
  case 52:
    STATUS_LOG("parts[%d].get(%s).on()", id, string0);
    setExtDisp(id, string0, true);
    return true;
  case 54:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    STATUS_LOG("money += %d", value0);
    addMoney(value0);
    return true;
  case 55:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    STATUS_LOG("blade[%d].trust += %d", id, value0);
    addTrustPoint(id, value0);
    return true;
  case 57:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    STATUS_LOG("marce[%d].state = 1", id);
    mm::mtl::Singleton<MercenariesManager>::getPtr()->entryable(id);
    return true;
  case 58:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    STATUS_LOG("marce[%d].state = 3", id);
    mm::mtl::Singleton<MercenariesManager>::getPtr()->finish(id);
    return true;
  case 59: {
    f32 value = value0;
    STATUS_LOG("chara[bdat=%d].extParam( %s, %.2f )", id, string0, value);
    setExtParam(id, string0, value);
    return true;
  }
  case 62:
    STATUS_LOG("loadFieldEnvironment()");
    mm::mtl::Singleton<EnvManager>::getPtr()->loadFieldEnvironment();
    return true;
  case 63:
    STATUS_LOG("wpnParts[%d].get(%s).off()", id, string0);
    setExtDispWeapon(id, string0, false);
    return true;
  case 65:
    STATUS_LOG("wpnParts[%d].get(%s).on()", id, string0);
    setExtDispWeapon(id, string0, true);
    return true;
  case 67:
    if (mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
      return true;
    }
    STATUS_LOG("rinne_gold += %d", value0);
    gf::SCOM_ACHIEV_INC::addTotalCount(STATS_UNKNOWN_69, value0);
    gf::SCOM_ACHIEV_INC::create(STATS_UNKNOWN_69, value0, BLADE_UNKNOWN_1032);
    return true;
  default:
    return true;
  }
}

const char *StatusManager::math2str(u32 math) const {
  if (math == MATH_EQUAL) {
    return "=";
  }
  if (math == MATH_ADD) {
    return "+=";
  }
  return "";
}

void StatusManager::setGameFlag8(u32 flag, int value, u32 math) const {
  switch (math) {
  case MATH_EQUAL:
    gf::GfGameFlag::setLocal(8, flag, mm::clamp(value, 0, 255));
    break;
  case MATH_ADD:
    gf::GfGameFlag::setLocal(8, flag, mm::clamp(static_cast<int>(gf::GfGameFlag::getLocal(8, flag)) + value, 0, 255));
    break;
  }
}

void StatusManager::setGameFlag4(u32 flag, int value, u32 math) const {
  switch (math) {
  case MATH_EQUAL:
    gf::GfGameFlag::setLocal(4, flag, mm::clamp(value, 0, 15));
    break;
  case MATH_ADD:
    gf::GfGameFlag::setLocal(4, flag, mm::clamp(static_cast<int>(gf::GfGameFlag::getLocal(4, flag)) + value, 0, 15));
    break;
  }
}

void StatusManager::setGameFlag1(u32 flag, int value) const { gf::GfGameFlag::setLocal(1, flag, mm::clamp(value, 0, 1)); }

void StatusManager::setGameFlag2(u32 flag, int value, u32 math) const {
  switch (math) {
  case MATH_EQUAL:
    gf::GfGameFlag::setLocal(2, flag, mm::clamp(value, 0, 3));
    break;
  case MATH_ADD:
    gf::GfGameFlag::setLocal(2, flag, mm::clamp(static_cast<int>(gf::GfGameFlag::getLocal(2, flag)) + value, 0, 3));
    break;
  }
}

void StatusManager::setExtDisp(u32 chara, const char *name, bool isDisp) const {
  ObjectChara *object = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_PC, chara);
  if (object == nullptr) {
    object = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_BLADE, chara);
  }
  if (object == nullptr) {
    object = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_NPC, chara);
  }
  if (object == nullptr) {
    object = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_ENEMY, chara);
  }
  if (object != nullptr && object->getType() == OBJTYPE_UNKNOWN_2) {
    object->getCharaObj()->setExtDisp(name, isDisp);
  }
}

void StatusManager::setExtDispWeapon(u32 chara, const char *name, bool isDisp) const {
  ObjectChara *object = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_PC, chara);
  if (object == nullptr) {
    object = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_BLADE, chara);
  }
  if (object != nullptr && object->getType() == OBJTYPE_UNKNOWN_2) {
    object->getCharaObj()->setExtDispWeapon(name, isDisp);
  }
}

void StatusManager::setExtParam(u32 chara, const char *name, f32 value) const {
  ObjectChara *object = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_PC, chara);
  if (object == nullptr) {
    object = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_BLADE, chara);
  }
  if (object == nullptr) {
    object = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_NPC, chara);
  }
  if (object == nullptr) {
    object = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByID(gf::OBJECT_TYPE_ENEMY, chara);
  }
  if (object != nullptr && object->getType() == OBJTYPE_UNKNOWN_2) {
    object->getCharaObj()->setExtParam(name, value);
  }
}

bool StatusManager::changeFromBdat(u32 id) {
  if ((unknown18 & FLAG_UNKNOWN_0) == 0) {
    unknown20.clear();
    if (id != 0) {
      int row = id;
      u8 *list = Bdat::getFP("EVT_listList");
      int listTop = Bdat::getIdTop(list);
      u32 listCount = Bdat::getIdCount(list);
      for (u32 i = 0; i < listCount; i++) {
        const char *seat = Bdat::getVal(list, "chgSeat", listTop + i).valueString;
        if (*seat == 0) {
          continue;
        }
        u8 *bdat = Bdat::getFP(seat);
        int top = Bdat::getIdTop(bdat);
        int count = Bdat::getIdCount(bdat);
        int index = row - top;
        if (index < 0 || count <= index) {
          continue;
        }
        Bdat::getVal(bdat, "chgName", row);
        do {
          unknown20.push_back({static_cast<EVT_change>(Bdat::getVal(bdat, "chgType", row).valueS8),
                               Bdat::getVal(bdat, "id", row).unknown00,
                               Bdat::getVal(bdat, "value0", row).unknown00,
                               Bdat::getVal(bdat, "value1", row).unknown00,
                               0,
                               Bdat::getVal(bdat, "string0", row).valueString});
          row++;
        } while (row < top + count && *Bdat::getVal(bdat, "chgName", row).valueString == 0);
        break;
      }
    }
    unknown18 |= FLAG_UNKNOWN_0;
  }
  while (!unknown20.empty()) {
    const unknown003 &item = unknown20.front();
    if (!change(item.unknown00, item.unknown04, item.unknown08, item.unknown0c, item.unknown10, item.unknown18)) {
      return false;
    }
    unknown20.erase(unknown20.begin());
  }
  unknown18 &= ~FLAG_UNKNOWN_0;
  return true;
}

void StatusManager::addMoney(int money) const { gf::SCOM_ADD_MONEY::create(money); }

void StatusManager::addTrustPoint(u32 blade, int point) const { gf::SCOM_ADD_TRUST::create(blade, point); }

u32 StatusManager::getDriverByBladeId(u32 blade) const { return gf::GfDataBlade::getCreator(blade); }

void StatusManager::setHomuriFlag(int flag) {
  if (!mm::mtl::PtrSingleton<Manager>::get()->isEndFadeOut()) {
    gf::GfDataBlade::setHomuriNameHikari(flag != 0);
  }
}

void StatusManager::OnEventProc(MSG_TYPE type) {
  switch (type) {
  case MSG_TYPE_UNKNOWN_4:
    init();
    break;
  case MSG_TYPE_UNKNOWN_12:
    clear();
    break;
  default:
    break;
  }
}

} // namespace event
