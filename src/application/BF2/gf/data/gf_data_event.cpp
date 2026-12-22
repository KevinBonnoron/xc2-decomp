#include "gf/data/gf_data_event.h"
#include "bdat.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_shop.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_game.h"
#include "gf/data/gf_data_manager.h"
#include "gf/data/gf_game_flag.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixed_array.h"

#include <string.h>

namespace gf {

enum {
  FLAG_UNKNOWN_35423 = 0x8a5f, // Inferred role: flag event play; original name unknown.
  FLAG_UNKNOWN_46786 = 0xb6c2, // Inferred role: flag watched blade quest event; original name unknown.
  FLAG_UNKNOWN_46987 = 0xb78b, // Inferred role: flag watched blade create event; original name unknown.
};

enum {
  EVENT_UNKNOWN_10001 = 10001, // Inferred role: event scenario first; original name unknown.
  EVENT_UNKNOWN_19001 = 19001, // Inferred role: event blade create first; original name unknown.
  EVENT_UNKNOWN_20707 = 20707, // Inferred role: event blade quest first; original name unknown.
};

constexpr u32 EVENT_UNKNOWN_604 = 604;   // Inferred role: event scenario count; original name unknown.
constexpr u32 EVENT_UNKNOWN_58 = 58;     // Inferred role: event blade create count; original name unknown.
constexpr u32 EVENT_UNKNOWN_504 = 504;   // Inferred role: event blade quest count; original name unknown.
constexpr int EVENT_UNKNOWN_2000 = 2000; // Inferred role: event play flag count; original name unknown.

// Inferred role: event list bdat; original type name unknown.
struct unknown067 {
  u32 bdat;
  int playFlagCount;
};

static const unknown067 unknown014[] = {
    // Inferred role: event list bdats; original name unknown.
    {BDAT_EVT_LIST_BF, 100},
    {BDAT_EVT_LIST_BL, 100},
    {BDAT_EVT_LIST_QST01, 100},
    {BDAT_EVT_LIST_FEV01, 100},
    {BDAT_EVT_LIST_TLK01, 100},
};

static const u16 unknown016[] = {
    // Inferred role: save scenario events; original name unknown.
    10001, 10003, 10007, 10008, 10009, 10011, 10012, 10013, 10015, 10018, 10022, 10023, 10025, 10026, 10029, 10032, 10033, 10035, 10037, 10039, 10043, 10044, 10049, 10051, 10052, 10055, 10058,
    10062, 10064, 10067, 10068, 10069, 10072, 10073, 10075, 10076, 10077, 10078, 10079, 10082, 10085, 10086, 10090, 10091, 10092, 10093, 10094, 10095, 10096, 10097, 10098, 10099, 10100, 10102,
    10105, 10106, 10108, 10109, 10110, 10112, 10113, 10114, 10116, 10119, 10125, 10128, 10130, 10131, 10139, 10140, 10141, 10145, 10146, 10148, 10149, 10150, 10151, 10152, 10153, 10154, 10156,
    10157, 10159, 10162, 10163, 10164, 10165, 10168, 10172, 10173, 10174, 10176, 10178, 10179, 10180, 10181, 10182, 10185, 10186, 10188, 10189, 10191, 10195, 10200, 10201, 10202, 10204, 10205,
    10206, 10211, 10212, 10214, 10215, 10216, 10220, 10225, 10230, 10231, 10232, 10233, 10235, 10236, 10237, 10239, 10240, 10242, 10246, 10252, 10253, 10256, 10259, 10261, 10262, 10263, 10264,
    10265, 10266, 10270, 10276, 10277, 10278, 10279, 10280, 10286, 10287, 10289, 10290, 10295, 10297, 10300, 10303, 10304, 10306, 10314, 10318, 10319, 10325, 10326, 10327, 10333, 10334, 10335,
    10336, 10344, 10345, 10348, 10350, 10355, 10360, 10361, 10362, 10363, 10366, 10367, 10370, 10371, 10372, 10376, 10381, 10382, 10384, 10386, 10391, 10392, 10395, 10397, 10399, 10400, 10404,
    10405, 10406, 10410, 10411, 10418, 10428, 10433, 10437, 10439, 10444, 10451, 10456, 10458, 10461, 10463, 10464, 10465, 10468, 10471, 10473, 10485, 10488, 10491, 10494,
};

// Inferred role: bdat id of the event list holding the event; original name unknown.
static u32 unknown001(u32 event) {
  for (const unknown067 *list = unknown014; list != unknown014 + sizeof(unknown014) / sizeof(unknown014[0]); list++) {
    u8 *bdat = GfDataBdat::getFP(list->bdat);
    u32 top = Bdat::getIdTop(bdat);
    u32 end = top + Bdat::getIdCount(bdat);
    if (top <= event && event < end) {
      return list->bdat;
    }
  }

  return 0;
}

int GfDataEvent::getEventPlayFlag(u32 event) {
  if (event == 0) {
    return -1;
  }

  for (int list = 0; list < static_cast<int>(sizeof(unknown014) / sizeof(unknown014[0])); list++) {
    u8 *bdat = GfDataBdat::getFP(unknown014[list].bdat);
    if (static_cast<int>(event) < Bdat::getIdTop(bdat) + Bdat::getIdCount(bdat)) {
      if (Bdat::getIdCount(bdat) >= unknown014[list].playFlagCount) {
        return -1;
      }

      int flag = Bdat::getIdTop(bdat) - event + list * 100;
      if (flag >= EVENT_UNKNOWN_2000) {
        return -1;
      }

      return flag + FLAG_UNKNOWN_35423;
    }
  }

  return -1;
}

int GfDataEvent::getEventType(u32 event) {
  u8 *bdat = GfDataBdat::getFP(unknown001(event));
  if (bdat != nullptr) {
    return static_cast<u8>(Bdat::getValCheck(bdat, "category", event, 1));
  }

  return 0;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Its user is GfDataEvent::getEventID (0x71002b0fc4, 54 instructions). Forms tried without it: the loop written in getEventID with a `found` variable set before a break
// (46 instructions) or with a bool flag (56 instructions).
static u32 findEventID(u8 *bdat, const char *name) {
  u32 top = Bdat::getIdTop(bdat);
  u32 end = top + Bdat::getIdCount(bdat);
  for (u32 id = top; id < end; id++) {
    const char *eventName = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "evtName", id, 7));
    if (eventName == nullptr) {
      continue;
    }
    if (strcmp(eventName, name) == 0) {
      return id;
    }
  }
  return 0;
}

u32 GfDataEvent::getEventID(const char *name) {
  for (u64 i = 0; i < sizeof(unknown014) / sizeof(unknown014[0]); i++) {
    u32 event = findEventID(GfDataBdat::getFP(unknown014[i].bdat), name);
    if (event != 0) {
      return event;
    }
  }
  return 0;
}

u32 GfDataEvent::getMapjumpID(u32 event) {
  if (event == 0) {
    return 0;
  }

  u8 *bdat = GfDataBdat::getFP(unknown001(event));
  if (bdat == nullptr) {
    return 0;
  }

  // The game calls getIdTop and getIdCount here and discards both results (bl at 0x71002b128c and 0x71002b1294). It tests the u16 zone with
  // `and w8, w0, #0xffff; cbz w8` (0x71002b12b4) and zero-extends it again in the loop preheader (`and w23, w21, #0xffff`, 0x71002b12e4): the zero
  // test keeps the i16 compare (see GfAutoTalk::BdatInfo::create); `zone == 0` extends once, `and w22, w0, #0xffff; cbz w22` (54 instructions).
  Bdat::getIdTop(bdat);
  Bdat::getIdCount(bdat);
  u16 zone = Bdat::getValCheck(bdat, "zoneID", event, 2);
  if (!zone) {
    return 0;
  }

  u8 *mapList = GfDataBdat::getFP(BDAT_SYS_MAP_JUMP_LIST);
  u32 top = Bdat::getIdTop(mapList);
  u32 end = top + Bdat::getIdCount(mapList);
  for (u32 index = top; index < end; index++) {
    if (static_cast<u8>(Bdat::getValCheck(mapList, "MapList", index, 1)) == zone) {
      return index;
    }
  }

  return 0;
}

int GfDataEvent::getEventAfterScriptStartID(u32 event) {
  u8 *bdat = GfDataBdat::getFP(unknown001(event));
  if (bdat != nullptr) {
    return Bdat::getValCheck(bdat, "scriptStartId", event, 6);
  }

  return 0;
}

const char *GfDataEvent::getEventAfterScriptName(u32 event) {
  u8 *bdat = GfDataBdat::getFP(unknown001(event));
  if (bdat != nullptr) {
    return reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "scriptName", event, 7));
  }

  return nullptr;
}

const char *GfDataEvent::getEventName(u32 event) {
  u8 *bdat = GfDataBdat::getFP(unknown001(event));
  const char *name = nullptr;
  if (bdat != nullptr) {
    name = reinterpret_cast<const char *>(Bdat::getValCheck(bdat, "evtName", event, 7));
  }
  if (name == nullptr) {
    name = "";
  }

  return name;
}

bool GfDataEvent::isBladeCreateEvent(u32 event) { return event - EVENT_UNKNOWN_19001 < EVENT_UNKNOWN_58; }

bool GfDataEvent::isBladeQuestEvent(u32 event) { return event - EVENT_UNKNOWN_20707 < EVENT_UNKNOWN_504; }

bool GfDataEvent::isScenarioEvent(u32 event) { return event - EVENT_UNKNOWN_10001 < EVENT_UNKNOWN_604; }

bool GfDataEvent::isSaveScenarioEvent(u32 event) {
  for (u32 index = 0; index < sizeof(unknown016) / sizeof(unknown016[0]); index++) {
    if (unknown016[index] == event) {
      return true;
    }
  }

  return false;
}

void GfDataEvent::setWatchedEventFlag(u32 event) {
  GfBdatShop *bdatShop = GfBdatShop::get();
  u32 flagBase;
  if (isBladeQuestEvent(event)) {
    flagBase = FLAG_UNKNOWN_46786;
  } else if (isBladeCreateEvent(event)) {
    flagBase = FLAG_UNKNOWN_46987;
  } else {
    return;
  }

  u32 theater = bdatShop->getMNU_EventTheaterStart();
  u32 end = bdatShop->getMNU_EventTheaterEnd();
  while (true) {
    if (theater >= end) {
      return;
    }

    if (bdatShop->getMNU_EventTheaterevent_id(theater) == event) {
      break;
    }

    theater++;
  }

  if (theater == 0) {
    return;
  }

  u32 flagIndex = bdatShop->getMNU_EventTheaterflag_index(theater);
  if (flagIndex == 0) {
    return;
  }

  GfGameFlag::setLocal(1, flagIndex + flagBase, 1);
}

bool GfDataEvent::isWatchedEventFlag(u32 event) { return isWatchedEventFlag(*GfDataManager::getDataGame(), event); }

bool GfDataEvent::isWatchedEventFlag(const SDataGame &dataGame, u32 event) {
  GfBdatShop *bdatShop = GfBdatShop::get();
  u32 flagBase;
  if (isBladeQuestEvent(event)) {
    flagBase = FLAG_UNKNOWN_46786;
  } else if (isBladeCreateEvent(event)) {
    flagBase = FLAG_UNKNOWN_46987;
  } else {
    return false;
  }

  u32 theater = bdatShop->getMNU_EventTheaterStart();
  u32 end = bdatShop->getMNU_EventTheaterEnd();
  while (true) {
    if (theater >= end) {
      return false;
    }

    if (bdatShop->getMNU_EventTheaterevent_id(theater) == event) {
      break;
    }

    theater++;
  }

  if (theater == 0) {
    return false;
  }

  u32 flagIndex = bdatShop->getMNU_EventTheaterflag_index(theater);
  if (flagIndex == 0) {
    return false;
  }

  return dataGame.m_gameFlag.unknown00.unknown005(flagIndex + flagBase);
}

bool GfDataEvent::isSaveEvent(u32 event) {
  if (isBladeCreateEvent(event) || isBladeQuestEvent(event)) {
    return true;
  }

  return isSaveScenarioEvent(event);
}

bool GfDataEvent::isSavedEvent(u32 event, const SDataGame &dataGame) {
  for (u32 index = 0; index < dataGame.unknown10ae84.unknownc350; index++) {
    if (dataGame.unknown10ae84.unknown00[index].unknown00 == event) {
      return true;
    }
  }

  return false;
}

u32 GfDataEvent::getBladeQuestDriver(u32 event) {
  GfBdatShop *bdatShop = GfBdatShop::get();
  u32 theater = bdatShop->getMNU_EventTheaterStart();
  u32 end = bdatShop->getMNU_EventTheaterEnd();
  for (; theater < end; theater++) {
    if (bdatShop->getMNU_EventTheaterevent_id(theater) == event) {
      u32 blade = bdatShop->getMNU_EventTheaterblade_id(theater);
      if (blade == 0) {
        return blade;
      }

      return GfDataBlade::getSDataBlade(blade).unknown02;
    }
  }

  return 0;
}

} // namespace gf
