#include "event/mdlstm_data.h"

#include "bdat.h"
#include "gf/data/gf_data_util.h"
#include <string.h>

namespace event {

// Inferred role: reads an s16 column; original name unknown.
static inline s16 unknown001(u8 *table, const char *name, int id) { return Bdat::getValCheck(table, name, id, 5); }

// Inferred role: true when the scenario flag is inside the range of the row; original name unknown.
static inline bool unknown061(u8 *table, int id) {
  int min = Bdat::getValCheck(table, "scenarioMin", id, 6);
  if (min > 0 && min > gf::GfDataUtil::getScenarioFlag()) {
    return false;
  }
  int max = Bdat::getValCheck(table, "scenarioMax", id, 6);
  if (max > 0 && gf::GfDataUtil::getScenarioFlag() >= max) {
    return false;
  }
  return true;
}

// Inferred role: fills info from the row when its resource is part of name; original name unknown.
static inline bool unknown062(MdlstmData::Info &info, const char *name, u8 *table, int row, u32 kind) {
  const char *resource = reinterpret_cast<const char *>(Bdat::getValCheck(table, "resource", row, 7));
  int id = unknown001(table, "id", row);
  if (resource[0] && strstr(name, resource)) {
    info.unknown00 = resource;
    info.unknown84 = kind;
    info.unknown88 = id;
    return true;
  }
  return false;
}

void MdlstmData::clear() { unknown08.clear(); }

void MdlstmData::addReplaceInfo(const Info &info) { unknown08.push_back(info); }

bool MdlstmData::getReplaceInfo(Info &info, const char *name) {
  size_t num = unknown08.size();
  for (size_t i = 0; i < num; i++) {
    const char *resource = unknown08[i].unknown00.c_str();
    if (resource[0] != '\0' && strstr(name, resource) != nullptr) {
      info.unknown00 = unknown08[i].unknown00;
      info.unknown84 = unknown08[i].unknown84;
      info.unknown88 = unknown08[i].unknown88;
      info.unknown8c = unknown08[i].unknown8c;
      info.unknown90 = unknown08[i].unknown90;
      return true;
    }
  }
  u8 *table = Bdat::getFP("EVT_cutscene_pc");
  int top = Bdat::getIdTop(table);
  int count = Bdat::getIdCount(table);
  for (int i = 0; i < count; i++) {
    int row = top + i;
    if (!unknown061(table, row)) {
      continue;
    }
    if (unknown062(info, name, table, row, 1)) {
      return true;
    }
  }
  table = Bdat::getFP("EVT_cutscene_bl");
  top = Bdat::getIdTop(table);
  count = Bdat::getIdCount(table);
  for (int i = 0; i < count; i++) {
    if (unknown062(info, name, table, top + i, 2)) {
      return true;
    }
  }
  table = Bdat::getFP("EVT_cutscene_en");
  top = Bdat::getIdTop(table);
  count = Bdat::getIdCount(table);
  for (int i = 0; i < count; i++) {
    if (unknown062(info, name, table, top + i, 4)) {
      return true;
    }
  }
  table = Bdat::getFP("EVT_cutscene_wp");
  top = Bdat::getIdTop(table);
  count = Bdat::getIdCount(table);
  for (int i = 0; i < count; i++) {
    int row = top + i;
    int id = unknown001(table, "id", row);
    int blade = unknown001(table, "blade", row);
    if (!(id > 0 && blade > 0)) {
      continue;
    }
    if (!unknown061(table, row)) {
      continue;
    }
    const char *right = reinterpret_cast<const char *>(Bdat::getValCheck(table, "resourceR", row, 7));
    if (right[0] && strstr(name, right)) {
      info.unknown00 = right;
      info.unknown84 = 5;
      info.unknown88 = id;
      info.unknown8c = blade;
      info.unknown90 = false;
      return true;
    }
    const char *left = reinterpret_cast<const char *>(Bdat::getValCheck(table, "resourceL", row, 7));
    if (left[0] && strstr(name, left)) {
      info.unknown00 = left;
      info.unknown84 = 5;
      info.unknown88 = id;
      info.unknown8c = blade;
      info.unknown90 = true;
      return true;
    }
  }
  return false;
}

} // namespace event
