#include "gf/field/gf_field_zone_script.h"

#include "gf/data/gf_data_map.h"
#include "gf/game/gf_game_manager.h"
#include "gf/gf_allocator.h"
#include "gf/scom/gf_scom_script.h"
#include "gf/script/gf_script_manager.h"
#include "mm_mtl/fixstr.h"

namespace gf {

namespace {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// User: GfFieldZoneScript::execScript (0x71002f51c0). Written in the else branch of its user, the function has 37 of 39 instructions.
bool execMapResourceScript() {
  const char *name = GfDataMap::getMapResourceName(GfGameManager::getMapJumpID());
  if (name != nullptr && name[0] != '\0') {
    mm::mtl::FixStr<64> path;
    path.format("fld_%s", name);
    SCOM_SCRIPT::create(SCRIPT_SLOT_UNKNOWN_1, path.c_str(), false);
    return true;
  }
  return false;
}

} // namespace

GfFieldZoneScript::GfFieldZoneScript(const GfSetupParam &param) { initialize(param); }

void GfFieldZoneScript::initialize(const GfSetupParam &) {
  unknown10 = true;
  GfFieldZone::addEvent(this);
}

GfFieldZoneScript::~GfFieldZoneScript() { ; }

void GfFieldZoneScript::build(const GfSetupParam &param) {
  // __LINE__ must be 22 as in the original file: its value changes the instruction order.
#line 22
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfFieldZoneScript(param);
}

void GfFieldZoneScript::destroy() {
  GfFieldZoneScript *script = get();
  script->finalize();
  delete script;
}

void GfFieldZoneScript::finalize() {
  GfFieldZone::addEvent(this);
  unknown10 = false;
}

bool GfFieldZoneScript::isInitialized() {
  if (get() != nullptr) {
    return get()->unknown10;
  }

  return false;
}

void GfFieldZoneScript::update(const fw::UpdateInfo &) {}

// With `if (!execMapResourceScript()) return false;` and `return true;` for the two results, 37 of 39 instructions.
bool GfFieldZoneScript::execScript(const char *script) {
  bool result = false;
  if (script != nullptr && script[0] != '\0') {
    SCOM_SCRIPT::create(SCRIPT_SLOT_UNKNOWN_1, script, false);
    result = true;
  } else if (execMapResourceScript()) {
    result = true;
  }
  return result;
}

void GfFieldZoneScript::destroyScript() { SCOM_SCRIPT::create(SCRIPT_SLOT_UNKNOWN_1, nullptr, false); }

bool GfFieldZoneScript::isExecScriptBusy() {
  if (GfScriptManager::isScriptLoadError(SCRIPT_SLOT_UNKNOWN_1)) {
    return false;
  }

  return !GfScriptManager::isScriptActive(SCRIPT_SLOT_UNKNOWN_1);
}

bool GfFieldZoneScript::isDestroyScriptBusy() {
  if (GfScriptManager::isScriptLoadError(SCRIPT_SLOT_UNKNOWN_1)) {
    return false;
  }

  return GfScriptManager::isScriptActive(SCRIPT_SLOT_UNKNOWN_1);
}

} // namespace gf
