#pragma once
#include "gf/field/gf_field_time.h"
#include "types.h"

namespace gf {

struct SDataGame;

// Inferred role: save data saved event; original type name unknown.
struct unknown125 {
  unknown125()
      : unknown00(0), unknown02(0), unknown04(0), unknown06(0), unknown08(0), unknown0a(0), unknown0c(0), unknown0e(), unknown20(), unknown2e(), unknown40(), unknown4c(), unknown50(5), unknown52(3),
        unknown54() {}

  u16 unknown00; // Inferred role: event; original member name unknown.
  u16 unknown02; // Inferred role: blade quest driver or blade creator; original member name unknown.
  u16 unknown04; // Inferred role: blade; original member name unknown.
  u16 unknown06; // Inferred role: blade voice; original member name unknown.
  u16 unknown08; // Inferred role: blade attribute; original member name unknown.
  u16 unknown0a; // Inferred role: blade extra parts index; original member name unknown.
  u16 unknown0c;
  u16 unknown0e[9]; // Inferred role: equip weapons of the drivers; original member name unknown.
  u16 unknown20[7];
  u16 unknown2e[9]; // Inferred role: blades of the drivers; original member name unknown.
  u16 unknown40[6];
  GameTime unknown4c; // Inferred role: game time; original member name unknown.
  u16 unknown50;      // Inferred role: map weather; original member name unknown.
  u16 unknown52;      // Inferred role: weather type; original member name unknown.
  u16 unknown54[7];
};

static_assert(sizeof(unknown125) == 0x64, "");

class GfDataEvent {
public:
  static int getEventType(u32 event);
  static int getEventAfterScriptStartID(u32 event);
  static const char *getEventAfterScriptName(u32 event);
  static u32 getEventID(const char *name);
  static const char *getEventName(u32 event);
  static int getEventPlayFlag(u32 event);
  static u32 getMapjumpID(u32 event);
  static bool isBladeCreateEvent(u32 event);
  static bool isBladeQuestEvent(u32 event);
  static bool isScenarioEvent(u32 event);
  static bool isSaveScenarioEvent(u32 event);
  static void setWatchedEventFlag(u32 event);
  static bool isWatchedEventFlag(u32 event);
  static bool isWatchedEventFlag(const SDataGame &dataGame, u32 event);
  static bool isSaveEvent(u32 event);
  static bool isSavedEvent(u32 event, const SDataGame &dataGame);
  static u32 getBladeQuestDriver(u32 event);
};

} // namespace gf
