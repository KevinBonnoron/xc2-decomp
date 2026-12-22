#include "gf/asset/gf_asset_setup.h"

#include <string.h>

#include "gf/asset/gf_asset_manager.h"
#include "gf/asset/gf_asset_name.h"
#include "gf/asset/gf_asset_pack.h"
#include "gf/asset/gf_asset_resource.h"
#include "gf/data/gf_bdat_chrenarrange.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_rsc.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_hana.h"
#include "gf/data/gf_data_map.h"
#include "gf/data/gf_data_mob.h"
#include "gf/data/gf_data_npc.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_party.h"
#include "gf/data/gf_data_sound.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_data_weapon.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_init_param.h"
#include "gf/util/gf_util.h"
#include "mm/mm_std_base.h"
#include "mm_mtl/fixed_queue.h"
#include "nn/diag.h"

namespace gf {

namespace {

const int SALVAGE_UNKNOWN_99 = 99;                                  // Inferred role: salvage motion number; original name unknown.
const int UI_UNKNOWN_98 = 98;                                       // Inferred role: ui motion number; original name unknown.
const u32 HANA_UNKNOWN_5 = 5;                                       // Inferred role: hana js attribute; original name unknown.
const u32 HANA_UNKNOWN_1 = 1;                                       // Inferred role: hana jk attribute; original name unknown.
const u32 HANA_JD_UNKNOWN_5 = 5;                                    // Inferred role: hana jd attribute; original name unknown.
const int BDAT_TYPE_UNKNOWN_7 = 7;                                  // Inferred role: bdat type string; original name unknown.
const char *const unknown013 = "np423000";                          // Inferred role: mob event motion; original name unknown.
const char *const unknown014 = "np/np002001";                       // Inferred role: npc event model; original name unknown.
const GfFileIdx FILE_IDX_UNKNOWN_1 = static_cast<GfFileIdx>(1);     // Inferred role: foot step se file index; original name unknown.
const GfFileIdx FILE_IDX_UNKNOWN_2 = static_cast<GfFileIdx>(2);     // Inferred role: foot step se sub file index; original name unknown.
const GfFileIdx FILE_IDX_UNKNOWN_15 = static_cast<GfFileIdx>(15);   // Inferred role: add motion file index; original name unknown.
const GfFileIdx FILE_IDX_UNKNOWN_16 = static_cast<GfFileIdx>(16);   // Inferred role: weapon motion file index; original name unknown.
const GfFileIdx FILE_IDX_UNKNOWN_17 = static_cast<GfFileIdx>(17);   // Inferred role: swt file index; original name unknown.
const GfFileIdx FILE_IDX_UNKNOWN_18 = static_cast<GfFileIdx>(18);   // Inferred role: weapon effect file index; original name unknown.
const GfFileIdx FILE_IDX_UNKNOWN_19 = static_cast<GfFileIdx>(19);   // Inferred role: weapon effect bank file index; original name unknown.
const GfFileIdx FILE_IDX_UNKNOWN_3 = static_cast<GfFileIdx>(3);     // Inferred role: weapon se file index; original name unknown.
const GfFileIdx FILE_IDX_UNKNOWN_39 = static_cast<GfFileIdx>(39);   // Inferred role: event add motion file index; original name unknown.
const GfFileIdx FILE_IDX_UNKNOWN_101 = static_cast<GfFileIdx>(101); // Inferred role: blade swt file index; original name unknown.
const u32 WEAPON_TYPE_UNKNOWN_17 = 17;                              // Inferred role: weapon type with its own motions; original name unknown.
const u32 ATTRIBUTE_UNKNOWN_9 = 9;                                  // Inferred role: attribute num; original name unknown.
// Inferred role: death blow name suffixes; original name unknown.
const char *const unknown015[] = {"01", "02", "03"};

// Inferred role: death blow suffix of an index, "00" outside the table; original name unknown.
const char *unknown016(int index) { return static_cast<u32>(index) < 3 ? unknown015[index] : "00"; }

// Inferred role: death blow suffix of a found index, "00" without one; original name unknown.
const char *unknown021(bool isFound, int index) { return isFound ? unknown015[index] : "00"; }

// Inferred role: replaces the backup asset types of a files info; original name unknown.
void unknown017(GfAssetFilesInfo &info, GfAssetType backup) {
  info.unknown10.clear();
  if (backup != ASSET_TYPE_UNKNOWN_0) {
    info.unknown10.push(backup);
  }
}

// Inferred role: sets the asset type and the backup type of a files info; original name unknown.
void unknown019(GfAssetFilesInfo &info, GfAssetType type, GfAssetType backup) {
  info.unknown08 = type;
  unknown017(info, backup);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Death blow suffix of a driver's weapon: index -1 and false without one. User: GfAssetSetupDriver::setup (0x71001bd9e0). The same tree written in its weapon loop gives 906 instructions against the
// game's 904.
bool findDriverDeathBlowSuffix(int &index, u32 driver, u32 blade, u32 partner) {
  if (blade == BLADE_UNKNOWN_1011 && partner == BLADE_HOMURA) {
    index = 0;
    return true;
  }
  if (partner != 0 || (blade == BLADE_HOMURA && driver == 1 && GfDataParty::isExistBlade(BLADE_UNKNOWN_1011))) {
    index = 2;
    return true;
  }
  if (blade == BLADE_HOMURI && driver == 1) {
    index = 1;
    return true;
  }
  u32 weaponType = GfDataWeapon::getAsmWeaponType(GfDataBlade::getBladeWpnType(blade));
  if (blade == BLADE_HIKARI && driver == 1) {
    index = 0;
    return true;
  }
  if (blade == BLADE_UNKNOWN_1011 && driver == 1 && GfDataParty::isExistBlade(BLADE_HOMURA)) {
    index = 0;
    return true;
  }
  if (blade != BLADE_BYAKKO && driver == 1 && weaponType == 3) {
    index = 0;
    return true;
  }
  if (blade != BLADE_BYAKKO && driver == 2 && weaponType == 3) {
    index = 0;
    return true;
  }
  index = -1;
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Whether a special blade has its own death blow effect. User: unknown022, inlined twice in GfAssetSetupBlade::setup (0x71001bfee8). Written in unknown022, as `if` and `switch` returning 0 or -1:
// 1510 and 1511 instructions against the game's 1509; `return ... ? 0 : -1;` gives 1497.
bool hasOwnDeathBlow(u32 driver, u32 blade) {
  if ((driver == 1 && blade == BLADE_BYAKKO) || (driver == 3 && blade == BLADE_SAIKA) || (driver == 6 && blade == BLADE_KAGUTSUCHI)) {
    return true;
  }
  switch (blade) {
  case BLADE_SUZAKU:
  case BLADE_UNKNOWN_1046:
  case BLADE_UNKNOWN_1047:
  case BLADE_UNKNOWN_1048:
    return true;
  }
  return false;
}

// Inferred role: death blow suffix index of a special blade weapon, -1 without one; original name unknown.
int unknown022(u32 driver, u32 blade) {
  GfDataParty::getDriverPartyID(driver);
  if (hasOwnDeathBlow(driver, blade)) {
    return 0;
  }
  return -1;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Effect bank name of a driver's weapon. User: GfAssetSetupDriver::setup (0x71001bd9e0). Written in the function, the driver id is loaded after getEffPath (12 rows differ).
void formatWeaponEffectBankName(mm::mtl::FixStr<128> &path, u32 driver, u32 blade, const char *effPath, const char *file, u32 attribute) {
  if (GfDataDriver::isNeedAttributeResource(driver, blade)) {
    path.format("%s%s_%s%s", effPath, file, GfDataUtil::getAttributeFileName(attribute), ".wiefb");
  } else {
    path.format("%s%s%s", effPath, file, ".wiefb");
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Death blow effect bank name of a driver's weapon. User: GfAssetSetupDriver::setup (0x71001bd9e0). Written in the function: 905 instructions against the game's 904.
void formatDeathBlowEffectBankName(mm::mtl::FixStr<128> &path, u32 driver, u32 blade, const char *effPath, const char *file, bool isFound, int index, u32 attribute) {
  if (GfDataDriver::isNeedAttributeResourceDeathBlow(driver, blade)) {
    path.format("%s%s_deathblow_%s_%s%s", effPath, file, unknown021(isFound, index), GfDataUtil::getAttributeFileName(attribute), ".wiefb");
  } else {
    path.format("%s%s_deathblow_%s%s", effPath, file, unknown021(isFound, index), ".wiefb");
  }
}

// Inferred role: death blow effect name of a blade; original name unknown.
void unknown025(mm::mtl::FixStr<128> &path, u32 blade, const char *effPath, const char *file, const char *weaponName, int index) {
  GfDataBlade::getSetDriver(blade);
  path.format("%s%s_%s_deathblow_%s%s", effPath, file, weaponName, unknown016(index), ".wieab");
}

// Inferred role: death blow effect bank name of a blade; original name unknown.
void unknown026(mm::mtl::FixStr<128> &path, u32 blade, const char *effPath, const char *file, const char *weaponName, int index) {
  GfDataBlade::getSetDriver(blade);
  if (GfDataBlade::isNeedAttributeResource(blade)) {
    path.format("%s%s_%s_deathblow_%s_%s%s", effPath, file, weaponName, unknown016(index), GfDataUtil::getAttributeFileName(GfDataBlade::getAttribute(blade)), ".wiefb");
  } else {
    path.format("%s%s_%s_deathblow_%s%s", effPath, file, weaponName, unknown016(index), ".wiefb");
  }
}

// Inferred role: creates the asset files under a name; original name unknown.
GfAssetPack *unknown029(GfAssetFilesInfo &info, const mm::mtl::FixStr<128> &name) {
  info.unknown30 = name.c_str();
  return GfAssetManager::createAssetFiles(info);
}

const char *getValidName(const char *name) {
  if (name == nullptr || *name == '\0') {
    return nullptr;
  }
  return name;
}

const char *getRscValue(const GfAssetSetup *setup, u32 table, const char *member) {
  CBdatWrapper rsc = {GfDataBdat::getFP(table)};
  const CBdatWrapper *bdat = setup->m_cBdatWrapper != nullptr ? setup->m_cBdatWrapper : &rsc;
  return reinterpret_cast<const char *>(bdat->getValCheck(member, setup->unknown08, BDAT_TYPE_UNKNOWN_7));
}

// Inferred role: cuts the extension off a file name (a leading dot is kept), false when there is none to cut; original name unknown. Users: GfAssetSetupMapSeamless::setup (0x71001c8718, ignores
// the result) and GfAssetSetupMapMdl::requestCoreResource (0x71001c922c, returns). The game's substring (sp+0x88) sits above the name (sp+0), the slot order of a local of an inlined helper;
// written in the functions (`name = name.substr(0, dot)`, or with a local) the two FixStr slots are swapped (79 and 85 differing lines).
bool unknown003(mm::mtl::FixStr<128> &name) {
  int dot = name.unknown004('.');
  if (dot == -1 || dot == 0) {
    return false;
  }
  name = name.substr(0, dot);
  return true;
}

void unknown001(mm::mtl::FixStr<128> &fileName, const mm::mtl::FixStr<128> &refName, const char *name,
                bool isDeathBlowWeapon) { // Inferred role: makeWeaponFileName; original function name unknown.
  fileName.clear();
  if (!refName.empty()) {
    fileName = refName.c_str();
  } else if (name != nullptr && *name != '\0') {
    fileName = name;
  }

  if (isDeathBlowWeapon) {
    int length = fileName.length();
    int index = -1;
    for (int i = 0; i < length; i++) {
      if (strncmp(fileName.c_str() + i, "wp/", 3) == 0) {
        index = i;
        break;
      }
    }
    if (index != -1) {
      fileName.erase(0, 3);
      fileName.insert(0, "db/", 3);
    }
  }
}

GfAssetType makeMotionAssetName(mm::mtl::FixStr<128> &name, GfAssetType type, const char *motion) {
  NN_ABORT_UNLESS(*motion != '\0');
  if (strstr(motion, unknown013) != nullptr) {
    type = ASSET_TYPE_UNKNOWN_18;
  }
  if (type == ASSET_TYPE_UNKNOWN_18 || type == ASSET_TYPE_UNKNOWN_15) {
    GfAssetSetup::makeAssetNamePrefix(name, type, motion, "Mot");
  } else {
    GfAssetSetup::makeAssetNamePrefix(name, type, motion, "");
  }
  return type;
}

} // namespace

GfAssetSetup::GfAssetSetup() : unknown08(0), m_GF_ASSET_HANDLE(unknown018), m_cBdatWrapper(nullptr), unknownf0(false) { m_initParam = nullptr; }

GfAssetSetup::~GfAssetSetup() {
  for (unknown002 *&resource : unknown20) {
    if (resource != nullptr) {
      delete resource;
      resource = nullptr;
    }
  }
  GfAssetManager::lockEnterRersource(m_GF_ASSET_HANDLE);
  if (m_cBdatWrapper != nullptr) {
    delete m_cBdatWrapper;
    m_cBdatWrapper = nullptr;
  }
}

void GfAssetSetup::setupParam(GF_ASSET_HANDLE *handle, const GfInitParam &param) {
  this->m_GF_ASSET_HANDLE = handle;
  unknown08 = param.m_bladeID;
  m_initParam = &param;
  if (param.m_cBdatWrapper != nullptr) {
    // __LINE__ must be 100 as in the original source: it is the line argument of operator new.
#line 100
    m_cBdatWrapper = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) CBdatWrapper(*param.m_cBdatWrapper);
  }
}

void GfAssetSetup::requestCoreResource(GfAssetPack *pack, GF_ASSET_HANDLE *handle) {
  if (pack == nullptr) {
    return;
  }

  GfAssetFiles &files = pack->m_assetType;

  if (const char *file = getMdlFile(files.m_assetType)) {
    if (!setupReference(pack, file, getMdlSlot())) {
      GfAssetManager::setModelInfo(handle, file);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), file, ".wimdo");
      files.addResource(getMdlSlot(), path.c_str());
    }
  }

  if (const char *file = getArcFile(files.m_assetType)) {
    if (!setupReference(pack, file, getArcSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), file, ".arc");
      files.addResource(getArcSlot(), path.c_str());
    }
  }

  if (const char *file = getMotFile(files.m_assetType)) {
    if (!setupReference(pack, file, getMotSlot())) {
      GfAssetManager::setMotionInfo(handle, file);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), file, ".mot");
      files.addResource(getMotSlot(), path.c_str());
    }
  }

  if (const char *file = getEvtMotFile(files.m_assetType)) {
    if (!setupReference(pack, file, getEvtMotSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEvtPath(), file, ".mot");
      files.addResource(getEvtMotSlot(), path.c_str());
    }
  }

  if (const char *file = getEfpFile(files.m_assetType)) {
    if (!setupReference(pack, file, getEfpSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), file, ".wiefp");
      if (!files.addResource(getEfpSlot(), path.c_str())) {
        pack->dispAssetLogForDebug();
      }
    }
  }

  if (const char *file = getEabFile(files.m_assetType)) {
    if (!setupReference(pack, file, getEabSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEffPath(), file, ".wieab");
      files.addResource(getEabSlot(), path.c_str());
    }
  }

  if (const char *file = getEfbFile(files.m_assetType)) {
    if (!setupReference(pack, file, getEfbSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEffPath(), file, ".wiefb");
      files.addResource(getEfbSlot(), path.c_str());
    }
  }

  if (const char *file = getStpFile(files.m_assetType)) {
    mm::mtl::FixStr<128> name;
    GfAssetFilesInfo info;
    info.m_GF_ASSET_HANDLE = handle;
    info.unknown08 = ASSET_TYPE_UNKNOWN_12;
    info.unknown30 = name.c_str();
    makeAssetNamePrefix(name, ASSET_TYPE_UNKNOWN_12, file, "Stp");
    GfAssetPack *stpPack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(stpPack, file, getStpSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getStpPath(), file, ".stp");
      stpPack->m_assetType.addResource(getStpSlot(), path.c_str());
    }
  }

  if (const char *file = getEvtStpFile(files.m_assetType)) {
    mm::mtl::FixStr<128> name;
    GfAssetFilesInfo info;
    info.m_GF_ASSET_HANDLE = handle;
    info.unknown08 = ASSET_TYPE_UNKNOWN_12;
    info.unknown30 = name.c_str();
    makeAssetNamePrefix(name, ASSET_TYPE_UNKNOWN_12, file, "EvtStp");
    GfAssetPack *stpPack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(stpPack, file, getEvtStpSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEvtPath(), file, ".stp");
      stpPack->m_assetType.addResource(getEvtStpSlot(), path.c_str());
    }
  }
}

bool GfAssetSetup::setupReference(GfAssetPack *pack, const char *name, GfFileIdx index) {
  unknown002 *resource = getRefResource(index);
  if (resource == nullptr || resource->unknown88 == nullptr) {
    return false;
  }

  if (pack->getResource(index) == nullptr) {
    GfAssetResource *assetResource = GfAssetResource::create(pack->getAssetName(), name, resource->unknown88, resource->unknown90);
    pack->m_assetType.addResource(index, name);
    pack->setResource(index, assetResource);
  }
  return true;
}

void GfAssetSetup::makeAssetNamePrefix(mm::mtl::FixStr<128> &name, GfAssetType type, const char *file, const char *suffix) {
  name.format("%2d", type);
  if (file != nullptr) {
    name += util::getNoPathExtName(file).c_str();
  }
  if (suffix != nullptr) {
    name += util::getNoPathExtName(suffix).c_str();
  }
}

bool GfAssetSetup::checkValidResource() {
  if (getMdlFile(getAssetType()) != nullptr && *getMdlFile(getAssetType()) != '\0') {
    return true;
  }

  GfAssetManager::destroy(m_GF_ASSET_HANDLE);
  m_GF_ASSET_HANDLE = unknown018;
  return false;
}

GfAssetSetup::unknown002 *GfAssetSetup::getRefResource(u32 index) {
  for (unknown002 *resource : unknown20) {
    if (resource->unknown94 == index) {
      return resource;
    }
  }
  return nullptr;
}

void GfAssetSetup::setRefResource(u32 index, const char *name, void *data, u32 size) {
  unknown002 *resource = getRefResource(index);
  if (resource == nullptr) {
    // __LINE__ must be 282 as in the original source: it is the line argument of operator new.
#line 282
    resource = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown002();
    unknown20.push_back(resource);
    resource->unknown94 = index;
  }
  resource->unknown00 = name;
  resource->unknown88 = data;
  resource->unknown90 = size;
  unknownf0 = true;
}

void GfAssetSetup::makeAssetName(mm::mtl::FixStr<128> &name, GfAssetType type, const char *file) { makeAssetNamePrefix(name, type, file, ""); }

void GfAssetSetup::requestFootStepSePackFile(GfAssetFilesInfo &info, u32 footStep, GfFileIdx firstIndex, GfFileIdx secondIndex) {
  mm::mtl::FixedVector<const char *, 2> files;
  if (!GfDataSound::getFootStepSePackFile(files, footStep)) {
    return;
  }

  mm::mtl::FixStr<128> name;
  info.unknown08 = ASSET_TYPE_UNKNOWN_19;
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  info.unknown30 = name.c_str();
  for (u32 i = 0; i < files.size(); i++) {
    makeAssetNamePrefix(name, info.unknown08, files[i], "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    GfFileIdx index = i == 0 ? firstIndex : secondIndex;
    mm::mtl::FixStr<128> path;
    path.format("%s%s%s", GfAssetPath::getSePack(), files[i], ".xsp");
    pack->m_assetType.addResource(index, path.c_str());
    pack->unknown2b0 = index;
  }
}

void GfAssetSetup::requestWpnSePackFile(GfAssetFilesInfo &info, u32 weaponType, GfFileIdx index) {
  const char *file = GfDataSound::getSeFileByWeaponType(weaponType);
  if (file == nullptr) {
    return;
  }

  mm::mtl::FixStr<128> name;
  info.unknown08 = ASSET_TYPE_UNKNOWN_19;
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  info.unknown30 = name.c_str();
  makeAssetNamePrefix(name, info.unknown08, file, "");
  GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
  GfFileIdx seIndex = static_cast<GfFileIdx>(weaponType + index - 1);
  mm::mtl::FixStr<128> path;
  path.format("%s%s%s", GfAssetPath::getSePack(), file, ".xsp");
  pack->m_assetType.addResource(seIndex, path.c_str());
  pack->unknown2b0 = seIndex;
}

GfAssetSetupDriver::GfAssetSetupDriver() : unknown1fc(FILE_IDX_UNKNOWN_FFFFFFFF) {}

void GfAssetSetupDriver::setup(GF_ASSET_HANDLE *handle, const GfInitParamDriver &param) {
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  unknown019(info, getAssetType(), param.isEvent() ? ASSET_TYPE_UNKNOWN_18 : ASSET_TYPE_UNKNOWN_0);
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  unknown019(info, getAssetTypeMot(), param.isEvent() ? ASSET_TYPE_UNKNOWN_18 : ASSET_TYPE_UNKNOWN_0);
  info.unknown10.push(ASSET_TYPE_UNKNOWN_11);
  if (const char *motion = getMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getMotSlot(), path.c_str());
    }
  }

  info.unknown08 = getAssetTypeEvtMot();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_11);
  if (const char *motion = getEvtMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, getAssetCategoryName());
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, motion, getEvtMotSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEvtPath(), motion, ".mot");
      pack->m_assetType.addResource(getEvtMotSlot(), path.c_str());
    }
  }

  unknown019(info, getAssetTypeMot(), ASSET_TYPE_UNKNOWN_0);
  if (const char *efb = getEfbFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, efb, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, efb, getEfbSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEffPath(), efb, ".wiefb");
      pack->m_assetType.addResource(getEfbSlot(), path.c_str());
    }
  }

  for (u32 i = 0; i < param.unknown98.size(); i++) {
    GfAssetFilesInfo weaponInfo;
    weaponInfo.m_GF_ASSET_HANDLE = handle;
    weaponInfo.unknown40 = param.unknown44;
    weaponInfo.unknown08 = ASSET_TYPE_UNKNOWN_9;
    u32 weaponType = GfDataWeapon::getAsmWeaponType(param.unknown98[i].unknown01);
    if (weaponType == 0) {
      continue;
    }
    u32 animWeaponType = GfDataWeapon::getAsmWeaponType(param.unknown98[i].unknown01);
    if (param.unknown98[i].unknown01 == WEAPON_TYPE_UNKNOWN_17) {
      animWeaponType = param.unknown98[i].unknown01;
    }
    info.unknown08 = ASSET_TYPE_UNKNOWN_16;
    int slot = param.unknown98[i].unknown00;
    if (slot < 0) {
      slot = i;
    }
    u32 attribute = param.unknown98[i].unknown02;
    u32 blade = param.unknown98[i].unknown04;
    u32 partner = param.unknown98[i].unknown06;
    if (!makeAssetNameWpnType(name, info.unknown08, unknown08, weaponType, blade)) {
      continue;
    }
    mm::mtl::FixStr<128> path;
    mm::mtl::FixStr<128> file;
    if (GfDataDriver::getDriverAddAnim(file, unknown08, weaponType)) {
      info.unknown30 = name.c_str();
      GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
      mm::mtl::FixStr<128> animFile;
      GfDataDriver::getDriverAddAnim(animFile, unknown08, animWeaponType);
      if (!setupReference(pack, file.c_str(), static_cast<GfFileIdx>(GfDataDriver::getWeaponAnmFileIdx(weaponType)))) {
        path.format("%s%s%s", getPath(), file.c_str(), ".mot");
        pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getWeaponAnmFileIdx(weaponType)), path.c_str());
        path.format("%s%s%s", getPath(), file.c_str(), ".wiswt");
        pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getWeaponSwtFileIdx(weaponType)), path.c_str());
        path.format("%s%s%s", getEffPath(), animFile.c_str(), ".wieab");
        pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getWeaponEabFileIdx(weaponType)), path.c_str());
      }

      mm::mtl::FixStr<128> effName;
      if (GfDataDriver::isNeedAttributeResource(unknown08, blade)) {
        makeAssetNameWpnTypeEff(effName, weaponInfo.unknown08, unknown08, animWeaponType, blade, attribute);
      } else {
        makeAssetNameWpnType(effName, weaponInfo.unknown08, unknown08, animWeaponType, blade);
      }
      weaponInfo.unknown30 = effName.c_str();
      unknown017(weaponInfo, param.isEvent() ? ASSET_TYPE_UNKNOWN_13 : ASSET_TYPE_UNKNOWN_0);
      GfAssetPack *effPack = GfAssetManager::createAssetFiles(weaponInfo);
      formatWeaponEffectBankName(path, unknown08, blade, getEffPath(), animFile.c_str(), attribute);
      effPack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getWeaponEfbFileIdx(attribute + weaponType * ATTRIBUTE_UNKNOWN_9)), path.c_str());

      int index;
      bool isDeathBlow = findDriverDeathBlowSuffix(index, param.m_bladeID, blade, partner);
      mm::mtl::FixStr<128> deathBlowName;
      deathBlowName.format("%s_deathblow_%s", animFile.c_str(), unknown021(isDeathBlow, index));
      weaponInfo.unknown30 = deathBlowName.c_str();
      unknown019(weaponInfo, ASSET_TYPE_UNKNOWN_12, ASSET_TYPE_UNKNOWN_0);
      GfAssetPack *eabPack = GfAssetManager::createAssetFiles(weaponInfo);
      path.format("%s%s%s", getEffPath(), deathBlowName.c_str(), ".wieab");
      eabPack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEabFileIdx(DBSLOT_UNKNOWN_0, slot)), path.c_str());

      deathBlowName = effName;
      deathBlowName += "_db";
      deathBlowName += unknown021(isDeathBlow, index);
      weaponInfo.unknown30 = deathBlowName.c_str();
      weaponInfo.unknown08 = ASSET_TYPE_UNKNOWN_9;
      unknown019(weaponInfo, ASSET_TYPE_UNKNOWN_9, param.isEvent() ? ASSET_TYPE_UNKNOWN_13 : ASSET_TYPE_UNKNOWN_0);
      GfAssetPack *efbPack = GfAssetManager::createAssetFiles(weaponInfo);
      formatDeathBlowEffectBankName(path, unknown08, blade, getEffPath(), animFile.c_str(), isDeathBlow, index, attribute);
      efbPack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEfbFileIdx(DBSLOT_UNKNOWN_0, slot)), path.c_str());
    }
    requestWpnSePackFile(info, weaponType, FILE_IDX_UNKNOWN_3);
  }

  requestFootStepSePackFile(info, getFootStepId(), FILE_IDX_UNKNOWN_1, FILE_IDX_UNKNOWN_2);
}

bool GfAssetSetupDriver::makeAssetNameWpnType(mm::mtl::FixStr<128> &name, GfAssetType type, u32 driver, u32 weaponType, u32 blade) {
  name = "";
  mm::mtl::FixStr<128> anim;
  if (GfDataDriver::getDriverAddAnim(anim, driver, weaponType) && !anim.empty()) {
    mm::mtl::FixStr<32> suffix;
    if (blade < 10) {
      suffix.format("_bl000%d", blade);
    } else if (blade < 100) {
      suffix.format("_bl00%d", blade);
    } else if (blade < 1000) {
      suffix.format("_bl0%d", blade);
    } else {
      suffix.format("_bl%2d", blade);
    }
    makeAssetNamePrefix(name, type, anim.c_str(), suffix.c_str());
    return true;
  }
  return false;
}

bool GfAssetSetupDriver::makeAssetNameWpnTypeEff(mm::mtl::FixStr<128> &name, GfAssetType type, u32 driver, u32 weaponType, u32 blade, u32 attribute) {
  name = "";
  mm::mtl::FixStr<128> anim;
  if (GfDataDriver::getDriverAddAnim(anim, driver, weaponType) && !anim.empty()) {
    mm::mtl::FixStr<32> suffix;
    suffix.format("_%s", GfDataUtil::getAttributeFileName(attribute));
    makeAssetNamePrefix(name, type, anim.c_str(), suffix.c_str());
    return true;
  }
  return false;
}

u32 GfAssetSetupDriver::getFootStepId() const {
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
  return dataParamAcc.getFootStep();
}

const char *GfAssetSetupDriver::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = GfGameUtil::getDriverModel(unknown08);
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupDriver::getArcFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getArcSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = GfGameUtil::getDriverModel(unknown08);
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupDriver::getMotFile(GfAssetType type) {
  if (getAssetTypeMot() == type) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    return getValidName(dataParamAcc.getMotionResourceName());
  }
  return nullptr;
}

const char *GfAssetSetupDriver::getEfpFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupDriver::getEabFile(GfAssetType type) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_PC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
  return dataParamAcc.getEffectResourceName();
}

const char *GfAssetSetupDriver::getEfbFile(GfAssetType type) {
  if (getAssetTypeMot() == type) {
    return getEabFile(type);
  }
  return nullptr;
}

const char *GfAssetSetupDriver::getEfTailFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_16) {
    return getEabFile(ASSET_TYPE_UNKNOWN_16);
  }
  return nullptr;
}

const char *GfAssetSetupDriver::getStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    return getValidName(dataParamAcc.getMotionResourceName());
  }
  return nullptr;
}

const char *GfAssetSetupDriver::getPath() const { return GfAssetPath::getMdoModel(); }

void GfAssetSetupDriver::changeResoueceEffName(mm::mtl::FixStr<128> &name) {
  GfAssetName assetName(name.c_str());
  name = assetName.getName();
}

const char *GfAssetSetupEventDriver::getEvtMotFile(GfAssetType type) {
  if (getAssetTypeEvtMot() == type) {
    unknown002 *resource = getRefResource(getEvtMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    return getValidName(dataParamAcc.getMotionResourceName());
  }
  return nullptr;
}

const char *GfAssetSetupEventDriver::getEvtStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    return getValidName(dataParamAcc.getMotionResourceName());
  }
  return nullptr;
}

const char *GfAssetSetupEventDriver::getEvtPath() const { return GfAssetPath::getEvt(); }

void GfAssetSetupSalvage::setup(GF_ASSET_HANDLE *handle, const GfInitParamDriver &param) {
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  info.unknown08 = getAssetType();
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  info.unknown08 = getAssetTypeMot();
  if (const char *motion = getMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getMotSlot(), path.c_str());
    }
  }

  info.unknown08 = getAssetTypeMot();
  if (const char *efb = getEfbFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, efb, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, efb, getEfbSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEffPath(), efb, ".wiefb");
      pack->m_assetType.addResource(getEfbSlot(), path.c_str());
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_16;
  if (const char *motion = getSalvageMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, getAssetCategoryName());
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, motion, getSalvageMotSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getSalvageMotSlot(), path.c_str());
    }
  }

  info.unknown08 = getAssetType();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  if (const char *stp = getSalvageStpFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, stp, getAssetCategoryName());
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, stp, getSalvageStpSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getStpPath(), stp, ".stp");
      pack->m_assetType.addResource(getSalvageStpSlot(), path.c_str());
    }
  }

  requestFootStepSePackFile(info, getFootStepId(), FILE_IDX_UNKNOWN_1, FILE_IDX_UNKNOWN_2);
}

const char *GfAssetSetupSalvage::getMdlFile(GfAssetType type) { return GfGameUtil::getSalvageDriverModel(unknown08); }

const char *GfAssetSetupSalvage::getArcFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupSalvage::getSalvageMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_16) {
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    const char *motion = getValidName(dataParamAcc.getMotionResourceName());
    static mm::mtl::FixStr<128> s_motion;
    s_motion.clear();
    s_motion.format("%s_%d", motion, SALVAGE_UNKNOWN_99);
    return s_motion.c_str();
  }
  return nullptr;
}

const char *GfAssetSetupSalvage::getSalvageStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    const char *motion = getValidName(dataParamAcc.getMotionResourceName());
    static mm::mtl::FixStr<128> s_stp;
    s_stp.clear();
    s_stp.format("%s_%d", motion, SALVAGE_UNKNOWN_99);
    return s_stp.c_str();
  }
  return nullptr;
}

// 1.0.0: 0x71001bf604, 449 instructions. The prologue (name, GfAssetFilesInfo, handle) is written out as in the other setup functions of this file (GfAssetSetupNpc::setup, GfAssetSetupMob::setup...).
void GfAssetSetupDriverForUi::setup(GF_ASSET_HANDLE *handle, const GfInitParamDriver &param) {
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  info.unknown08 = getAssetType();
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  info.unknown08 = getAssetTypeMot();
  if (const char *motion = getMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getMotSlot(), path.c_str());
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_18;
  if (const char *motion = getUiMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, motion, getUiMotSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getUiMotSlot(), path.c_str());
    }
  }

  info.unknown08 = getAssetType();
  if (const char *stp = getUiStpFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, stp, getAssetCategoryName());
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, stp, getUiStpSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getStpPath(), stp, ".stp");
      pack->m_assetType.addResource(getUiStpSlot(), path.c_str());
    }
  }

  info.unknown08 = getAssetTypeMot();
  if (const char *efb = getEfbFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, efb, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, efb, getEfbSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEffPath(), efb, ".wiefb");
      pack->m_assetType.addResource(getEfbSlot(), path.c_str());
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_18;
  for (u32 i = 0; i < param.unknown98.size(); i++) {
    u32 weaponType = GfDataWeapon::getAsmWeaponType(param.unknown98[i].unknown01);
    int slot = param.unknown98[i].unknown00;
    // The game checks the index of a third read of the weapon before the test of weaponType (0x71001bfb54, after the checks at 0x71001bfb18 and 0x71001bfb38) and loads nothing for it: the
    // attribute is read and not used (ruling 5; without it the function has 442 instructions against the game's 449).
    u32 attribute = param.unknown98[i].unknown02;
    u32 blade = param.unknown98[i].unknown04;
    if (weaponType == 0) {
      continue;
    }
    if (slot < 0) {
      slot = i;
    }
    if (!makeAssetNameWpnType(name, info.unknown08, unknown08, weaponType, blade)) {
      continue;
    }
    info.unknown30 = name.c_str();
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    mm::mtl::FixStr<128> file;
    if (!GfDataDriver::getDriverAddAnim(file, unknown08, weaponType)) {
      continue;
    }
    if (!setupReference(pack, file.c_str(), static_cast<GfFileIdx>(GfDataDriver::getWeaponAnmFileIdx(slot)))) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), file.c_str(), ".mot");
      pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getWeaponAnmFileIdx(slot)), path.c_str());
      path.format("%s%s%s", getEffPath(), file.c_str(), ".wieab");
      pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getWeaponEabFileIdx(slot)), path.c_str());
    }
  }

  requestFootStepSePackFile(info, getFootStepId(), FILE_IDX_UNKNOWN_1, FILE_IDX_UNKNOWN_2);
}

const char *GfAssetSetupDriverForUi::getUiMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_18) {
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    const char *motion = getValidName(dataParamAcc.getMotionResourceName());
    static mm::mtl::FixStr<128> s_motion;
    s_motion.clear();
    s_motion.format("%s_%d", motion, UI_UNKNOWN_98);
    return s_motion.c_str();
  }
  return nullptr;
}

const char *GfAssetSetupDriverForUi::getUiStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    DataParamAcc dataParamAcc(OBJECT_TYPE_PC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    const char *motion = getValidName(dataParamAcc.getMotionResourceName());
    static mm::mtl::FixStr<128> s_stp;
    s_stp.clear();
    s_stp.format("%s_%d", motion, UI_UNKNOWN_98);
    return s_stp.c_str();
  }
  return nullptr;
}

GfAssetSetupBlade::GfAssetSetupBlade() : unknown1fc(false) {}

void GfAssetSetupBlade::setup(GF_ASSET_HANDLE *handle, const GfInitParamBlade &param) {
  setupParam(handle, param);
  unknown1fc = param.unknowna4;
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  unknown019(info, getAssetType(), param.isEvent() ? ASSET_TYPE_UNKNOWN_18 : ASSET_TYPE_UNKNOWN_0);
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), getRetargetMotFile(info.unknown08));
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  unknown019(info, getAssetTypeMot(), param.isEvent() ? ASSET_TYPE_UNKNOWN_18 : ASSET_TYPE_UNKNOWN_0);
  if (const char *motion = getRetargetMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getRetargetMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getRetargetMotSlot(), path.c_str());
      const char *addMotion = GfDataBlade::getResourceNameAddMotion(unknown08);
      if (addMotion != nullptr && *addMotion != '\0' && strcmp(motion, addMotion) != 0) {
        path.format("%s%s%s", getPath(), addMotion, ".mot");
        pack->m_assetType.addResource(getMotSlot(), path.c_str());
      }
    }
  }

  info.unknown08 = getAssetTypeEventMot();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_11);
  if (const char *motion = getEvtMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, "Evt");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, motion, getEvtMotSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEvtPath(), motion, ".mot");
      pack->m_assetType.addResource(getEvtMotSlot(), path.c_str());
      const char *addMotion = GfDataBlade::getResourceNameAddMotion(unknown08);
      if (addMotion != nullptr && *addMotion != '\0' && strcmp(motion, addMotion) != 0) {
        path.format("%s%s%s", getEvtPath(), addMotion, ".mot");
        pack->m_assetType.addResource(FILE_IDX_UNKNOWN_39, path.c_str());
      }
    }
  }

  unknown019(info, getAssetTypeMot(), param.isEvent() ? ASSET_TYPE_UNKNOWN_18 : ASSET_TYPE_UNKNOWN_0);
  if (const char *motion = getUiMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, getAssetCategoryName());
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, motion, getUiMotSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getUiMotSlot(), path.c_str());
    }
  }

  unknown019(info, getAssetTypeEfb(), param.isEvent() ? ASSET_TYPE_UNKNOWN_13 : ASSET_TYPE_UNKNOWN_0);
  if (const char *efb = getEfbFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, efb, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, efb, getEfbSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEffPath(), efb, ".wiefb");
      pack->m_assetType.addResource(getEfbSlot(), path.c_str());
    }
  }

  mm::mtl::FixStr<16> weaponName;
  u32 weaponType = GfDataWeapon::getAsmWeaponType(GfDataBlade::getBladeWpnType(unknown08));
  if (weaponType >= 10) {
    weaponName.format("%d", weaponType);
  } else {
    weaponName.format("0%d", weaponType);
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_12;
  info.unknown10.clear();
  {
    mm::mtl::FixStr<128> path;
    const char *efbFile = getEfbFile(getAssetTypeEfb());
    path.format("%s%s_%s%s", getEffPath(), efbFile, weaponName.c_str(), ".wieab");
    name = util::getNoPathExtName(path.c_str()).c_str();
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getWeaponEabFileIdx(-1)), path.c_str());
  }

  info.unknown08 = getAssetTypeEfb();
  unknown019(info, getAssetTypeEfb(), param.isEvent() ? ASSET_TYPE_UNKNOWN_13 : ASSET_TYPE_UNKNOWN_0);
  const char *efb = getEfbFile(info.unknown08);
  makeAssetNamePrefix(name, info.unknown08, efb, "");
  name += "_";
  name += weaponName.c_str();
  if (GfDataBlade::isNeedAttributeResource(unknown08)) {
    name += "_";
    name += GfDataUtil::getAttributeFileName(GfDataBlade::getAttribute(unknown08));
  }
  if (GfDataBlade::isNeedAttributeResource(unknown08)) {
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    mm::mtl::FixStr<128> path;
    path.format("%s%s_%s_%s%s", getEffPath(), efb, weaponName.c_str(), GfDataUtil::getAttributeFileName(GfDataBlade::getAttribute(unknown08)), ".wiefb");
    pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getWeaponEfbFileIdx(-1)), path.c_str());
  }

  if (!param.m_allWeapon) {
    {
      int index = unknown022(GfDataBlade::getSetDriver(unknown08), unknown08);
      mm::mtl::FixStr<128> path;
      unknown025(path, unknown08, getEffPath(), efb, weaponName.c_str(), index);
      mm::mtl::FixStr<64> fileName;
      fileName = util::getNoPathExtName(path.c_str());
      info.unknown30 = fileName.c_str();
      unknown019(info, ASSET_TYPE_UNKNOWN_12, param.isEvent() ? ASSET_TYPE_UNKNOWN_13 : ASSET_TYPE_UNKNOWN_0);
      GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
      pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEabFileIdx(DBSLOT_UNKNOWN_0, -1)), path.c_str());
    }
    {
      int index = unknown022(GfDataBlade::getSetDriver(unknown08), unknown08);
      mm::mtl::FixStr<128> deathBlowName = name;
      deathBlowName += "_";
      deathBlowName += unknown016(index);
      info.unknown30 = deathBlowName.c_str();
      unknown019(info, getAssetTypeEfb(), param.isEvent() ? ASSET_TYPE_UNKNOWN_13 : ASSET_TYPE_UNKNOWN_0);
      GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
      mm::mtl::FixStr<128> path;
      unknown026(path, unknown08, getEffPath(), efb, weaponName.c_str(), index);
      pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEfbFileIdx(DBSLOT_UNKNOWN_0, -1)), path.c_str());
    }
    u32 driver = GfDataBlade::getSetDriver(unknown08);
    u32 blade = unknown08;
    u32 member = GfDataParty::getDriverPartyID(driver);
    if ((driver == 1 && blade == BLADE_UNKNOWN_1011 && GfDataParty::isExistBlade(member, BLADE_HOMURA)) ||
        (driver == 1 && blade == BLADE_HOMURA && GfDataParty::isExistBlade(member, BLADE_UNKNOWN_1011))) {
      mm::mtl::FixStr<128> deathBlowName = name;
      deathBlowName += "_tri";
      GfAssetPack *pack = unknown029(info, deathBlowName);
      mm::mtl::FixStr<128> path;
      unknown025(path, unknown08, getEffPath(), efb, weaponName.c_str(), 0);
      pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEabFileIdx(DBSLOT_UNKNOWN_1, -1)), path.c_str());
      unknown026(path, unknown08, getEffPath(), efb, weaponName.c_str(), 0);
      pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEfbFileIdx(DBSLOT_UNKNOWN_1, -1)), path.c_str());
      unknown025(path, unknown08, getEffPath(), efb, weaponName.c_str(), 1);
      pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEabFileIdx(DBSLOT_UNKNOWN_2, -1)), path.c_str());
      unknown026(path, unknown08, getEffPath(), efb, weaponName.c_str(), 1);
      pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEfbFileIdx(DBSLOT_UNKNOWN_2, -1)), path.c_str());
    }
  } else {
    for (int i = 0; i < 3; i++) {
      mm::mtl::FixStr<128> deathBlowName = name;
      deathBlowName += "_";
      deathBlowName += unknown016(i - 1);
      GfAssetPack *pack = unknown029(info, deathBlowName);
      mm::mtl::FixStr<128> path;
      path.format("%s%s_%s_deathblow_%s%s", getEffPath(), efb, weaponName.c_str(), unknown016(i - 1), ".wieab");
      pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDebugAppendDeathBlowEabFileIdx(i)), path.c_str());
      u32 blade = unknown08;
      const char *effPath = getEffPath();
      bool isNeed = GfDataBlade::isNeedAttributeResource(blade);
      const char *suffix = unknown016(i - 1);
      if (isNeed) {
        path.format("%s%s_%s_deathblow_%s_%s%s", effPath, efb, weaponName.c_str(), suffix, GfDataUtil::getAttributeFileName(GfDataBlade::getAttribute(blade)), ".wiefb");
      } else {
        path.format("%s%s_%s_deathblow_%s%s", effPath, efb, weaponName.c_str(), suffix, ".wiefb");
      }
      pack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDebugAppendDeathBlowEfbFileIdx(i)), path.c_str());
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_9;
  if (const char *motion = getSwtFile(getAssetTypeMot())) {
    mm::mtl::FixStr<128> swtName;
    {
      DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, unknown08, GIMMICK_TYPE_UNKNOWN_0);
      u32 motionWeaponType = GfDataWeapon::getAsmWeaponType(dataParamAcc.getWeaponType(-1, false));
      if (motionWeaponType < 10) {
        swtName.format("%s_0%d", motion, motionWeaponType);
      } else {
        swtName.format("%s_%d", motion, motionWeaponType);
      }
    }
    {
      mm::mtl::FixStr<16> prefix;
      if (info.unknown08 < 10) {
        prefix.format(" %d", info.unknown08);
      } else {
        prefix.format("%d", info.unknown08);
      }
      name.format("%s%s", prefix.c_str(), util::getFilePtrFromPath(swtName.c_str()));
    }
    info.unknown30 = name.c_str();
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    mm::mtl::FixStr<128> path;
    path.format("%s%s%s", getPath(), swtName.c_str(), ".wiswt");
    pack->m_assetType.addResource(FILE_IDX_UNKNOWN_101, path.c_str());
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_19;
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  if (const char *sePack = getSePackFile()) {
    makeAssetNamePrefix(name, info.unknown08, sePack, "");
    info.unknown30 = name.c_str();
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    pack->unknown2b0 = FILE_IDX_UNKNOWN_0;
    if (!setupReference(pack, sePack, FILE_IDX_UNKNOWN_0)) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getSePackPath(), sePack, ".xsp");
      pack->m_assetType.addResource(FILE_IDX_UNKNOWN_0, path.c_str());
    }
  }

  requestFootStepSePackFile(info, getFootStepId(), FILE_IDX_UNKNOWN_1, FILE_IDX_UNKNOWN_2);
}

const char *GfAssetSetupBlade::getSwtFile(GfAssetType type) { return getRetargetMotFile(type); }

const char *GfAssetSetupBlade::getSePackFile() const {
  const char *sePack = GfDataBlade::getSePack(unknown08);
  if (sePack == nullptr || *sePack == '\0') {
    sePack = nullptr;
  }
  return sePack;
}

u32 GfAssetSetupBlade::getFootStepId() const {
  DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, unknown08, GIMMICK_TYPE_UNKNOWN_0);
  return dataParamAcc.getFootStep();
}

const char *GfAssetSetupBlade::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = GfGameUtil::getBladeModel(unknown08, false);
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupBlade::getArcFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getArcSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = GfGameUtil::getBladeModel(unknown08, false);
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupBlade::getRetargetMotFile(GfAssetType type) {
  if (getAssetTypeMot() == type) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = GfGameUtil::getBladeMotion(unknown08, false);
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupBlade::getEfpFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupBlade::getEabFile(GfAssetType type) {
  DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, unknown08, GIMMICK_TYPE_UNKNOWN_0);
  return dataParamAcc.getEffectResourceName();
}

const char *GfAssetSetupBlade::getEfbFile(GfAssetType type) {
  if (getAssetTypeEfb() == type || type == ASSET_TYPE_UNKNOWN_18) {
    return getEabFile(type);
  }
  return nullptr;
}

const char *GfAssetSetupBlade::getStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    return getValidName(dataParamAcc.getMotionResourceName());
  }
  return nullptr;
}

const char *GfAssetSetupBlade::getPath() const { return GfAssetPath::getMdoModel(); }

bool GfAssetSetupBlade::makeAssetNameWpnType(mm::mtl::FixStr<128> &name, u32 blade, u32 weaponType) {
  name = "";
  mm::mtl::FixStr<128> anim;
  u32 creator = GfDataBlade::getCreator(blade);
  if (GfDataDriver::getDriverAddAnim(anim, creator == 0 ? 1 : creator, weaponType) && !anim.empty()) {
    makeAssetNamePrefix(name, ASSET_TYPE_UNKNOWN_16, anim.c_str(), "");
    return true;
  }
  return false;
}

const char *GfAssetSetupEventBlade::getEvtMotFile(GfAssetType type) {
  if (getAssetTypeEventMot() == type) {
    unknown002 *resource = getRefResource(getEvtMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = GfGameUtil::getBladeMotion(unknown08, !unknown1fc);
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupEventBlade::getEvtStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    return getValidName(dataParamAcc.getMotionResourceName());
  }
  return nullptr;
}

const char *GfAssetSetupEventBlade::getEvtPath() const { return GfAssetPath::getEvt(); }

const char *GfAssetSetupEventBlade::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = GfGameUtil::getBladeModel(unknown08, !unknown1fc);
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupEventBlade::getArcFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getArcSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = GfGameUtil::getBladeModel(unknown08, !unknown1fc);
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupEventBlade::getRetargetMotFile(GfAssetType type) {
  if (getAssetTypeMot() == type) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = GfGameUtil::getBladeMotion(unknown08, !unknown1fc);
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupBladeForUi::getUiMotFile(GfAssetType type) {
  if (getAssetTypeMot() == type) {
    DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    const char *motion = getValidName(dataParamAcc.getMotionResourceName());
    static mm::mtl::FixStr<128> s_motion;
    s_motion.clear();
    s_motion.format("%s_%d", motion, UI_UNKNOWN_98);
    return s_motion.c_str();
  }
  return nullptr;
}

const char *GfAssetSetupBladeForUi::getUiStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    DataParamAcc dataParamAcc(OBJECT_TYPE_BLADE, unknown08, GIMMICK_TYPE_UNKNOWN_0);
    const char *motion = getValidName(dataParamAcc.getMotionResourceName());
    static mm::mtl::FixStr<128> s_stp;
    s_stp.clear();
    s_stp.format("%s_%d", motion, UI_UNKNOWN_98);
    return s_stp.c_str();
  }
  return nullptr;
}

GfAssetSetupEnemy::GfAssetSetupEnemy() : m_initParamEnemy(nullptr) {}

void GfAssetSetupEnemy::makeEnemyEffectAssetName(mm::mtl::FixStr<128> &name, const GfInitParamEnemy &param, u32 attribute) {
  makeAssetNamePrefix(name, ASSET_TYPE_UNKNOWN_13, getEabFile(ASSET_TYPE_UNKNOWN_13), "");
  if (attribute != 0) {
    mm::mtl::FixStr<16> weaponName;
    if (GfDataBlade::getBladeWpnType(param.getBladeID()) != 0) {
      u32 weaponType = GfDataWeapon::getAsmWeaponType(GfDataBlade::getBladeWpnType(param.getBladeID()));
      if (weaponType >= 10) {
        weaponName.format("%d", weaponType);
      } else {
        weaponName.format("0%d", weaponType);
      }
      name += "_";
      name += weaponName.c_str();
    }
    name += "_";
    name += GfDataUtil::getAttributeFileName(attribute);
  }
}

u32 GfAssetSetupEnemy::getEnemyAttribute(const GfInitParamEnemy &param) {
  u32 attribute = GfBdatChrEnArrange::get()->getChrEnArrangeBladeAtr(param.getEnArrangeID());
  u32 blade = param.getBladeID();
  if (attribute != 0) {
    return attribute;
  }

  if (GfDataBlade::getCommonBladeName(getMdlFile(getAssetType())) || GfBdatChrEnArrange::get()->getChrEnArrangeDriverLev(param.getEnArrangeID()) != 0) {
    attribute = GfDataBlade::getAttribute(blade);
    if (attribute != 0) {
      return attribute;
    }
  }

  if (!GfDataHana::isValid(param.getBladeID())) {
    return 0;
  }

  attribute = GfDataBlade::getAttribute(blade);
  if (attribute == 0) {
    if (blade == BLADE_UNKNOWN_1005) {
      attribute = HANA_UNKNOWN_5;
    } else if (blade == BLADE_UNKNOWN_1006) {
      attribute = HANA_UNKNOWN_1;
    } else if (blade == BLADE_UNKNOWN_1007) {
      attribute = HANA_JD_UNKNOWN_5;
    }
  }
  return attribute;
}

void GfAssetSetupEnemy::getEnemyEabFileName(mm::mtl::FixStr<128> &name, const GfInitParamEnemy &param, GfAssetType type) {
  const char *eab = getEabFile(type);
  if (eab != nullptr && strstr(eab, "en/") != nullptr) {
    name.format("%s%s%s", getEffPath(), eab, ".wieab");
    return;
  }

  u32 blade = param.getBladeID();
  if (!GfDataBlade::isRegularBlade(blade) || param.unknown08 == unknown030_5 || GfDataHana::isValid(blade)) {
    name.format("%s%s%s%s", getEffPath(), eab, GfDataBlade::getBaseEabWeaponName(blade), ".wieab");
  } else {
    name.format("%s%s%s%s", getEffPath(), eab, GfDataBlade::getBaseEfbWeaponName(blade), ".wieab");
  }
}

void GfAssetSetupEnemy::getEnemyEfbFileName(mm::mtl::FixStr<128> &name, const GfInitParamEnemy &param, GfAssetType type, u32 attribute) {
  u32 blade = param.getBladeID();
  const char *efb = getEfbFile(type);
  if ((efb == nullptr || strstr(efb, "en/") == nullptr) && (!GfDataBlade::isRegularBlade(blade) || param.unknown08 != unknown030_5 || GfDataHana::isValid(blade))) {
    u32 baseAttribute = blade == BLADE_SAIKA ? 0 : attribute;
    name.format("%s%s%s%s%s", getEffPath(), efb, GfDataBlade::getBaseEfbWeaponName(blade), GfDataBlade::getBaseEfbAttributeName(blade, baseAttribute), ".wiefb");
    return;
  }

  name.format("%s%s%s", getEffPath(), efb, ".wiefb");
}

void GfAssetSetupEnemy::setup(GF_ASSET_HANDLE *handle, const GfInitParamEnemy &param) {
  m_initParamEnemy = &param;
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  info.unknown08 = getAssetType();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  info.unknown08 = getAssetTypeArc();
  if (const char *arc = getArcFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, arc, "En");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getArcSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), arc, ".arc");
      pack->m_assetType.addResource(getArcSlot(), path.c_str());
    }
  }

  info.unknown08 = getAssetTypeMot();
  if (const char *motion = getRetargetMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getRetargetMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getRetargetMotSlot(), path.c_str());
      if (const char *addMotion = GfDataEnemy::getAddMotionName(unknown08)) {
        path.format("%s%s%s", getPath(), addMotion, ".mot");
        pack->m_assetType.addResource(getMotSlot(), path.c_str());
      }
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_18;
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_11);
  if (const char *eventMotion = getEvtMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, eventMotion, "Evt");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getEvtMotSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEvtPath(), eventMotion, ".mot");
      pack->m_assetType.addResource(getEvtMotSlot(), path.c_str());
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_13;
  u32 blade = param.getBladeID();
  u32 attribute = getEnemyAttribute(param);
  makeEnemyEffectAssetName(name, param, attribute);
  GfAssetPack *effectPack = GfAssetManager::createAssetFiles(info);
  if (!setupReference(effectPack, name.c_str(), getEabSlot())) {
    mm::mtl::FixStr<128> path;
    getEnemyEabFileName(path, param, info.unknown08);
    effectPack->m_assetType.addResource(getEabSlot(), path.c_str());
  }
  if (const char *efb = getEfbFile(info.unknown08)) {
    if (!setupReference(effectPack, name.c_str(), getEfbSlot())) {
      mm::mtl::FixStr<128> path;
      getEnemyEfbFileName(path, param, info.unknown08, attribute);
      effectPack->m_assetType.addResource(getEfbSlot(), path.c_str());
    }
    if (param.unknown08 == unknown030_5) {
      if (attribute == 0) {
        mm::mtl::FixStr<16> weaponName;
        if (GfDataBlade::getBladeWpnType(blade) != 0) {
          u32 weaponType = GfDataWeapon::getAsmWeaponType(GfDataBlade::getBladeWpnType(blade));
          if (weaponType >= 10) {
            weaponName.format("%d", weaponType);
          } else {
            weaponName.format("0%d", weaponType);
          }
          name += "_";
          name += weaponName.c_str();
        }
      }
      name += "Db";
      GfAssetPack *deathBlowPack = GfAssetManager::createAssetFiles(info);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s_deathblow_%s%s", getEffPath(), efb, GfDataBlade::getDeathBlowWeaponName(blade), "00", ".wieab");
      deathBlowPack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEabFileIdx(DBSLOT_UNKNOWN_0, 0)), path.c_str());
      if (attribute == 0) {
        path.format("%s%s%s_deathblow_%s%s", getEffPath(), efb, GfDataBlade::getDeathBlowWeaponName(blade), "00", ".wiefb");
      } else {
        path.format("%s%s%s_deathblow_%s%s%s", getEffPath(), efb, GfDataBlade::getDeathBlowWeaponName(blade), "00", GfDataBlade::getBaseEfbAttributeName(blade, attribute), ".wiefb");
      }
      deathBlowPack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEfbFileIdx(DBSLOT_UNKNOWN_0, 0)), path.c_str());
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_13;
  {
    const char *motion = getSwtFile(getAssetTypeMot());
    mm::mtl::FixStr<128> motionName;
    mm::mtl::FixStr<128> swtPath;
    u32 enArrange = param.m_enArrangeID;
    if (motion == nullptr || strstr(motion, "en/") == nullptr) {
      DataParamAcc dataParamAcc(OBJECT_TYPE_ENEMY, enArrange, GIMMICK_TYPE_UNKNOWN_0);
      u32 weaponType = GfDataWeapon::getAsmWeaponType(dataParamAcc.getWeaponType(-1, false));
      if (weaponType == 0) {
        motionName.format("%s", motion, weaponType);
      } else if (weaponType < 10) {
        motionName.format("%s_0%d", motion, weaponType);
      } else {
        motionName.format("%s_%d", motion, weaponType);
      }
    } else {
      motionName = motion;
    }
    mm::mtl::FixStr<16> weaponName;
    if (param.unknown08 == unknown030_5) {
      MM_VERIFY(GfDataBlade::getBladeWpnType(blade));
      u32 weaponType = GfDataWeapon::getAsmWeaponType(GfDataBlade::getBladeWpnType(blade));
      if (weaponType >= 10) {
        weaponName.format("%d", weaponType);
      } else {
        weaponName.format("0%d", weaponType);
      }
    }
    makeAssetNamePrefix(name, info.unknown08, motionName.c_str(), "");
    if (!weaponName.empty()) {
      name += "_";
      name += weaponName.c_str();
    }
    name += "Swt";
    GfAssetPack *swtPack = GfAssetManager::createAssetFiles(info);
    if (param.unknown08 == unknown030_5) {
      swtPath.format("%s%s%s%s", getPath(), motionName.c_str(), GfDataBlade::getDeathBlowWeaponName(blade), ".wiswt");
    } else {
      swtPath.format("%s%s%s", getPath(), motionName.c_str(), ".wiswt");
    }
    swtPack->m_assetType.addResource(FILE_IDX_UNKNOWN_17, swtPath.c_str());
  }

  u32 driverWeaponType = GfDataWeapon::getAsmWeaponType(GfDataEnemy::getWeaponType(param.m_enArrangeID));
  if (driverWeaponType != 0) {
    info.unknown08 = ASSET_TYPE_UNKNOWN_16;
    if (makeAssetNameWpnType(name, param.m_enArrangeID, driverWeaponType)) {
      GfAssetPack *driverPack = GfAssetManager::createAssetFiles(info);
      mm::mtl::FixStr<128> path;
      mm::mtl::FixStr<128> animName;
      if (GfDataEnemy::getDriverAddAnim(animName, param.m_enArrangeID, driverWeaponType)) {
        if (!setupReference(driverPack, animName.c_str(), FILE_IDX_UNKNOWN_16)) {
          path.format("%s%s%s", getPath(), animName.c_str(), ".mot");
          driverPack->m_assetType.addResource(FILE_IDX_UNKNOWN_16, path.c_str());
        }
        mm::mtl::FixStr<128> modelName;
        mm::mtl::FixStr<128> effectName;
        GfDataEnemy::getDriverEffect(modelName, effectName, param.m_enArrangeID, driverWeaponType);
        info.unknown08 = ASSET_TYPE_UNKNOWN_13;
        makeAssetNamePrefix(name, info.unknown08, animName.c_str(), "");
        GfAssetPack *driverEffectPack = GfAssetManager::createAssetFiles(info);
        const char *effect = blade == BLADE_UNKNOWN_1103 ? animName.c_str() : modelName.c_str();
        path.format("%s%s%s", getEffPath(), effect, ".wiefb");
        driverEffectPack->m_assetType.addResource(FILE_IDX_UNKNOWN_19, path.c_str());
        path.format("%s%s%s", getEffPath(), effect, ".wieab");
        driverEffectPack->m_assetType.addResource(FILE_IDX_UNKNOWN_18, path.c_str());
        path.format("%s%s_deathblow_%s%s", getEffPath(), effectName.c_str(), "00", ".wieab");
        driverEffectPack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEabFileIdx(DBSLOT_UNKNOWN_0, 0)), path.c_str());
        if (!GfDataHana::isValid(blade)) {
          path.format("%s%s_deathblow_%s%s", getEffPath(), effectName.c_str(), "00", ".wiefb");
        } else {
          path.format("%s%s_deathblow_%s%s%s", getEffPath(), effectName.c_str(), "00", GfDataBlade::getBaseEfbAttributeName(blade, attribute), ".wiefb");
        }
        driverEffectPack->m_assetType.addResource(static_cast<GfFileIdx>(GfDataDriver::getDeathBlowEfbFileIdx(DBSLOT_UNKNOWN_0, 0)), path.c_str());
      }
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_19;
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  if (const char *sePack = getSePackFile()) {
    makeAssetNamePrefix(name, info.unknown08, sePack, "");
    GfAssetPack *sePackAsset = GfAssetManager::createAssetFiles(info);
    sePackAsset->unknown2b0 = FILE_IDX_UNKNOWN_0;
    if (!setupReference(sePackAsset, sePack, FILE_IDX_UNKNOWN_0)) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getSePackPath(), sePack, ".xsp");
      sePackAsset->m_assetType.addResource(FILE_IDX_UNKNOWN_0, path.c_str());
    }
  }
  requestFootStepSePackFile(info, getFootStepId(), FILE_IDX_UNKNOWN_1, FILE_IDX_UNKNOWN_2);
}

const char *GfAssetSetupEnemy::getSwtFile(GfAssetType type) { return getRetargetMotFile(type); }

bool GfAssetSetupEnemy::makeAssetNameWpnType(mm::mtl::FixStr<128> &name, u32 driver, u32 number) {
  name = "";
  mm::mtl::FixStr<128> anim;
  if (GfDataEnemy::getDriverAddAnim(anim, driver, number) && !anim.empty()) {
    makeAssetNamePrefix(name, ASSET_TYPE_UNKNOWN_16, anim.c_str(), "en");
    return true;
  }
  return false;
}

const char *GfAssetSetupEnemy::getSePackFile() const {
  const char *sePack = GfDataEnemy::getSePack(unknown08);
  if (sePack == nullptr || *sePack == '\0') {
    sePack = nullptr;
  }
  return sePack;
}

u32 GfAssetSetupEnemy::getFootStepId() const {
  DataParamAcc dataParamAcc(OBJECT_TYPE_ENEMY, m_initParamEnemy->getEnArrangeID(), GIMMICK_TYPE_UNKNOWN_0);
  return dataParamAcc.getFootStep();
}

const char *GfAssetSetupEnemy::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  return getValidName(getRscValue(this, BDAT_RSC_EN, "Model"));
}

const char *GfAssetSetupEnemy::getArcFile(GfAssetType type) {
  if (getAssetTypeArc() == type) {
    return getMdlFile(type);
  }
  return nullptr;
}

const char *GfAssetSetupEnemy::getMotFile(GfAssetType type) {
  if (getAssetTypeMot() == type) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    return getValidName(getRscValue(this, BDAT_RSC_EN, "Model"));
  }
  return nullptr;
}

const char *GfAssetSetupEnemy::getRetargetMotFile(GfAssetType type) {
  if (getAssetTypeMot() == type) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    return getValidName(getRscValue(this, BDAT_RSC_EN, "Motion"));
  }
  return nullptr;
}

const char *GfAssetSetupEnemy::getEfpFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupEnemy::getEabFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_13) {
    const char *effect = GfBdatRsc::get()->getRscEnComp_Eff(unknown08);
    if (effect == nullptr || *effect == '\0') {
      effect = GfBdatRsc::get()->getRscEnEffectPack(unknown08);
      if (effect == nullptr || *effect == '\0') {
        return getEfpFile(ASSET_TYPE_UNKNOWN_13);
      }
    }
    return effect;
  }
  return nullptr;
}

const char *GfAssetSetupEnemy::getEfbFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_13) {
    return getEabFile(ASSET_TYPE_UNKNOWN_13);
  }
  return nullptr;
}

const char *GfAssetSetupEnemy::getStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    return getValidName(getRscValue(this, BDAT_RSC_EN, "Motion"));
  }
  return nullptr;
}

const char *GfAssetSetupEnemy::getPath() const { return "/model/"; }

GfAssetSetupEnemyBlade::GfAssetSetupEnemyBlade() {}

const char *GfAssetSetupEnemyBlade::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  return GfDataBlade::getResourceNameModel(m_initParamEnemy->m_bladeID);
}

const char *GfAssetSetupEnemyBlade::getMotFile(GfAssetType type) {
  if (getAssetTypeMot() != type) {
    return nullptr;
  }
  unknown002 *resource = getRefResource(getMotSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  return GfDataBlade::getResourceNameMotion(m_initParamEnemy->m_bladeID);
}

const char *GfAssetSetupEnemyBlade::getRetargetMotFile(GfAssetType type) {
  if (getAssetTypeMot() != type) {
    return nullptr;
  }
  unknown002 *resource = getRefResource(getMotSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  return GfDataBlade::getResourceNameMotion(m_initParamEnemy->m_bladeID);
}

const char *GfAssetSetupEnemyBlade::getPath() const { return GfAssetPath::getMdoModel(); }

void GfAssetSetupEventEnemy::setup(GF_ASSET_HANDLE *handle, const GfInitParamEnemy &param) {
  m_initParamEnemy = &param;
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  info.unknown08 = getAssetType();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "Mdl");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  info.unknown08 = getAssetTypeArc();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  if (const char *arc = getArcFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, arc, "EV");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getArcSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), arc, ".arc");
      pack->m_assetType.addResource(getArcSlot(), path.c_str());
    }
  }

  info.unknown08 = getAssetTypeMot();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  if (const char *motion = getRetargetMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, "Mot");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getRetargetMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getRetargetMotSlot(), path.c_str());
    }
  }

  const char *retargetMotion = getRetargetMotFile(info.unknown08);
  const char *addMotion = GfDataEnemy::getAddMotionName(unknown08);
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  if (retargetMotion != nullptr && addMotion != nullptr && strcmp(retargetMotion, addMotion) != 0) {
    makeAssetNamePrefix(name, info.unknown08, addMotion, "Mot");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    mm::mtl::FixStr<128> path;
    path.format("%s%s%s", getPath(), addMotion, ".mot");
    pack->m_assetType.addResource(getMotSlot(), path.c_str());
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_18;
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_11);
  if (const char *eventMotion = getEvtMotFile(ASSET_TYPE_UNKNOWN_0)) {
    makeAssetNamePrefix(name, info.unknown08, eventMotion, "Evt");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getEvtMotSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEvtPath(), eventMotion, ".mot");
      pack->m_assetType.addResource(getEvtMotSlot(), path.c_str());
      if (const char *eventAddMotion = GfDataEnemy::getAddMotionName(unknown08)) {
        makeAssetNamePrefix(name, info.unknown08, eventAddMotion, "Evt");
        GfAssetPack *addPack = GfAssetManager::createAssetFiles(info);
        path.format("%s%s%s", getEvtPath(), eventAddMotion, ".mot");
        addPack->m_assetType.addResource(getAddMotSlot(), path.c_str());
      }
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_13;
  info.unknown10.clear();
  if (const char *eab = getEabFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, eab, "Eff");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getEabSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEffPath(), eab, ".wieab");
      pack->m_assetType.addResource(getEabSlot(), path.c_str());
    }
    if (const char *efb = getEfbFile(info.unknown08)) {
      if (!setupReference(pack, name.c_str(), getEfbSlot())) {
        mm::mtl::FixStr<128> path;
        path.format("%s%s%s", getEffPath(), efb, ".wiefb");
        pack->m_assetType.addResource(getEfbSlot(), path.c_str());
      }
    }
  }

  requestFootStepSePackFile(info, getFootStepId(), FILE_IDX_UNKNOWN_1, FILE_IDX_UNKNOWN_2);
}

const char *GfAssetSetupEventEnemy::getEvtMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_0) {
    unknown002 *resource = getRefResource(getEvtMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    return getValidName(getRscValue(this, BDAT_RSC_EN, "Motion"));
  }
  return nullptr;
}

const char *GfAssetSetupEventEnemy::getEvtStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    return getValidName(getRscValue(this, BDAT_RSC_EN, "Model"));
  }
  return nullptr;
}

const char *GfAssetSetupEventEnemy::getEvtPath() const { return GfAssetPath::getEvt(); }

GfAssetSetupNpc::GfAssetSetupNpc() {}

void GfAssetSetupNpc::setup(GF_ASSET_HANDLE *handle, const GfInitParamNpc &param) {
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  info.unknown08 = getAssetType();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  info.unknown08 = getAssetTypeArc();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  if (const char *arc = getArcFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, arc, "NP");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getArcSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), arc, ".arc");
      pack->m_assetType.addResource(getArcSlot(), path.c_str());
    }
  }

  info.unknown08 = getAssetTypeMot();
  if (const char *motion = getRetargetMotFile(info.unknown08)) {
    GfAssetType motionType = makeMotionAssetName(name, info.unknown08, motion);
    info.unknown08 = motionType;
    info.unknown10.clear();
    info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getRetargetMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getRetargetMotSlot(), path.c_str());
    }
  }

  info.unknown08 = getAssetTypeMot();
  const char *retargetMotion = getRetargetMotFile(info.unknown08);
  const char *addMotion = GfDataNpc::getAddMotionName(unknown08);
  if (retargetMotion != nullptr && addMotion != nullptr && strcmp(retargetMotion, addMotion) != 0) {
    info.unknown08 = makeMotionAssetName(name, info.unknown08, addMotion);
    GfAssetType motionType = makeMotionAssetName(name, info.unknown08, addMotion);
    info.unknown08 = motionType;
    info.unknown10.clear();
    info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    mm::mtl::FixStr<128> path;
    path.format("%s%s%s", getPath(), addMotion, ".mot");
    pack->m_assetType.addResource(getMotSlot(), path.c_str());
  }

  if (strstr(getMdlFile(info.unknown08), unknown014) != nullptr) {
    info.unknown08 = ASSET_TYPE_UNKNOWN_18;
    info.unknown10.clear();
    if (const char *eventMotion = getEvtMotFile(ASSET_TYPE_UNKNOWN_0)) {
      makeAssetNamePrefix(name, info.unknown08, eventMotion, "Evt");
      GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
      if (!setupReference(pack, name.c_str(), getEvtMotSlot())) {
        mm::mtl::FixStr<128> path;
        path.format("%s%s%s", getEvtPath(), eventMotion, ".mot");
        pack->m_assetType.addResource(getEvtMotSlot(), path.c_str());
        if (const char *eventAddMotion = GfDataNpc::getAddMotionName(unknown08)) {
          path.format("%s%s%s", getEvtPath(), eventAddMotion, ".mot");
          pack->m_assetType.addResource(FILE_IDX_UNKNOWN_15, path.c_str());
        }
      }
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_13;
  info.unknown10.clear();
  if (const char *eab = getEabFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, eab, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getEabSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEffPath(), eab, ".wieab");
      pack->m_assetType.addResource(getEabSlot(), path.c_str());
    }
    if (const char *efb = getEfbFile(info.unknown08)) {
      if (!setupReference(pack, name.c_str(), getEfbSlot())) {
        mm::mtl::FixStr<128> path;
        path.format("%s%s%s", getEffPath(), efb, ".wiefb");
        pack->m_assetType.addResource(getEfbSlot(), path.c_str());
      }
    }
  }

  requestFootStepSePackFile(info, getFootStepId(), FILE_IDX_UNKNOWN_1, FILE_IDX_UNKNOWN_2);
}

u32 GfAssetSetupNpc::getFootStepId() const {
  DataParamAcc dataParamAcc(OBJECT_TYPE_NPC, unknown08, GIMMICK_TYPE_UNKNOWN_0);
  return dataParamAcc.getFootStep();
}

const char *GfAssetSetupNpc::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = GfDataNpc::getModelName(unknown08);
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupNpc::getArcFile(GfAssetType type) {
  if (getAssetTypeArc() == type) {
    return getMdlFile(type);
  }
  return nullptr;
}

const char *GfAssetSetupNpc::getMotFile(GfAssetType type) {
  if (getAssetTypeMot() == type) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = GfDataNpc::getMotionName(unknown08);
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupNpc::getEfpFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupNpc::getRetargetMotFile(GfAssetType type) {
  if (getAssetTypeMot() == type) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = GfDataNpc::getMotionName(unknown08);
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupNpc::getStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    const char *motion = GfDataNpc::getMotionName(unknown08);
    if (motion != nullptr && *motion == '\0') {
      motion = nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupNpc::getPath() const { return "/model/"; }

const char *GfAssetSetupNpc::getEvtMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_0 && GfDataNpc::isNeedResourceEvent(unknown08)) {
    unknown002 *resource = getRefResource(getEvtMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = GfDataNpc::getMotionName(unknown08);
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupNpc::getEabFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_13) {
    return GfDataNpc::getEffectName(unknown08);
  }
  return nullptr;
}

const char *GfAssetSetupNpc::getEfbFile(GfAssetType type) { return getEabFile(type); }

const char *GfAssetSetupNpc::getEvtPath() const { return GfAssetPath::getEvt(); }

void GfAssetSetupEventNpc::setup(GF_ASSET_HANDLE *handle, const GfInitParamNpc &param) {
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  info.unknown08 = getAssetType();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  info.unknown10.push(ASSET_TYPE_UNKNOWN_11);
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "Mdl");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  info.unknown08 = getAssetTypeArc();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_18);
  info.unknown10.push(ASSET_TYPE_UNKNOWN_11);
  if (const char *arc = getArcFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, arc, "EV");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getArcSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), arc, ".arc");
      pack->m_assetType.addResource(getArcSlot(), path.c_str());
    }
  }

  info.unknown08 = getAssetTypeMot();
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_11);
  if (const char *motion = getRetargetMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, "Mot");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getRetargetMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getRetargetMotSlot(), path.c_str());
    }
  }

  const char *retargetMotion = getRetargetMotFile(info.unknown08);
  const char *addMotion = GfDataNpc::getAddMotionName(unknown08);
  if (retargetMotion != nullptr && addMotion != nullptr && strcmp(retargetMotion, addMotion) != 0) {
    makeAssetNamePrefix(name, info.unknown08, addMotion, "Mot");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    mm::mtl::FixStr<128> path;
    path.format("%s%s%s", getPath(), addMotion, ".mot");
    pack->m_assetType.addResource(getMotSlot(), path.c_str());
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_18;
  info.unknown10.clear();
  info.unknown10.push(ASSET_TYPE_UNKNOWN_11);
  if (const char *eventMotion = getEvtMotFile(ASSET_TYPE_UNKNOWN_0)) {
    makeAssetNamePrefix(name, info.unknown08, eventMotion, "Evt");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getEvtMotSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEvtPath(), eventMotion, ".mot");
      pack->m_assetType.addResource(getEvtMotSlot(), path.c_str());
      if (const char *eventAddMotion = GfDataNpc::getAddMotionName(unknown08)) {
        makeAssetNamePrefix(name, info.unknown08, eventAddMotion, "Evt");
        GfAssetPack *addPack = GfAssetManager::createAssetFiles(info);
        path.format("%s%s%s", getEvtPath(), eventAddMotion, ".mot");
        addPack->m_assetType.addResource(FILE_IDX_UNKNOWN_15, path.c_str());
      }
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_13;
  info.unknown10.clear();
  if (const char *eab = getEabFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, eab, "Eff");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getEabSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEffPath(), eab, ".wieab");
      pack->m_assetType.addResource(getEabSlot(), path.c_str());
    }
    if (const char *efb = getEfbFile(info.unknown08)) {
      if (!setupReference(pack, name.c_str(), getEfbSlot())) {
        mm::mtl::FixStr<128> path;
        path.format("%s%s%s", getEffPath(), efb, ".wiefb");
        pack->m_assetType.addResource(getEfbSlot(), path.c_str());
      }
    }
  }

  requestFootStepSePackFile(info, getFootStepId(), FILE_IDX_UNKNOWN_1, FILE_IDX_UNKNOWN_2);
}

const char *GfAssetSetupEventNpc::getMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_0) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = GfDataNpc::getMotionName(unknown08);
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupEventNpc::getEvtMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_0) {
    unknown002 *resource = getRefResource(getEvtMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = GfDataNpc::getMotionName(unknown08);
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupEventNpc::getEvtStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    const char *motion = GfDataNpc::getMotionName(unknown08);
    if (motion != nullptr && *motion == '\0') {
      motion = nullptr;
    }
    return motion;
  }
  return nullptr;
}

GfAssetSetupMob::GfAssetSetupMob() {}

void GfAssetSetupMob::setup(GF_ASSET_HANDLE *handle, const GfInitParamMob &param) {
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "Mdl");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  info.unknown08 = ASSET_TYPE_UNKNOWN_0;
  if (const char *motion = getRetargetMotFile(ASSET_TYPE_UNKNOWN_0)) {
    GfAssetType motionType = makeMotionAssetName(name, ASSET_TYPE_UNKNOWN_15, motion);
    info.unknown08 = motionType;
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getRetargetMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getRetargetMotSlot(), path.c_str());
    }
  }

  const char *retargetMotion = getRetargetMotFile(ASSET_TYPE_UNKNOWN_0);
  const char *addMotion = GfDataMob::getAddMotionName(unknown08);
  if (retargetMotion != nullptr && addMotion != nullptr && strcmp(retargetMotion, addMotion) != 0) {
    GfAssetType motionType = makeMotionAssetName(name, ASSET_TYPE_UNKNOWN_15, addMotion);
    info.unknown08 = motionType;
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    mm::mtl::FixStr<128> path;
    path.format("%s%s%s", getPath(), addMotion, ".mot");
    pack->m_assetType.addResource(getMotSlot(), path.c_str());
  }

  requestFootStepSePackFile(info, getFootStepId(), FILE_IDX_UNKNOWN_1, FILE_IDX_UNKNOWN_2);
}

u32 GfAssetSetupMob::getFootStepId() const {
  DataParamAcc dataParamAcc(OBJECT_TYPE_MOB, unknown08, GIMMICK_TYPE_UNKNOWN_0);
  return dataParamAcc.getFootStep();
}

const char *GfAssetSetupMob::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  return getValidName(getRscValue(this, BDAT_RSC_MOB_LIST, "Model"));
}

const char *GfAssetSetupMob::getArcFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMob::getMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_0) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    return getValidName(getRscValue(this, BDAT_RSC_MOB_LIST, "Motion"));
  }
  return nullptr;
}

const char *GfAssetSetupMob::getRetargetMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_0) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = GfDataMob::getMotionName(unknown08);
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupMob::getStpFile(GfAssetType type) { return nullptr; }

const char *GfAssetSetupMob::getPath() const { return "/model/"; }

const char *GfAssetSetupMob::getEfpFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMob::getEabFile(GfAssetType type) {
  if (getAssetType() == type) {
    return GfDataMob::getEffectName(unknown08);
  }
  return nullptr;
}

const char *GfAssetSetupMob::getEfbFile(GfAssetType type) { return getEabFile(type); }

void GfAssetSetupEventMob::setup(GF_ASSET_HANDLE *handle, const GfInitParamMob &param) {
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "Mdl");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  if (const char *motion = getMdlFile(ASSET_TYPE_UNKNOWN_0)) {
    info.unknown08 = ASSET_TYPE_UNKNOWN_18;
    makeAssetNamePrefix(name, info.unknown08, motion, "Mot");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getRetargetMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEvtPath(), motion, ".mot");
      pack->m_assetType.addResource(getRetargetMotSlot(), path.c_str());
    }
  }

  if (const char *motion = getMdlFile(ASSET_TYPE_UNKNOWN_0)) {
    info.unknown08 = ASSET_TYPE_UNKNOWN_18;
    makeAssetNamePrefix(name, info.unknown08, motion, "Mot");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getMotSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getMotSlot(), path.c_str());
    }
  }

  if (strcmp(getMdlFile(ASSET_TYPE_UNKNOWN_0), getMotFile(ASSET_TYPE_UNKNOWN_0)) != 0) {
    const char *motion = getMotFile(ASSET_TYPE_UNKNOWN_0);
    info.unknown08 = ASSET_TYPE_UNKNOWN_18;
    makeAssetNamePrefix(name, info.unknown08, motion, "Mot");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), FILE_IDX_UNKNOWN_15)) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(FILE_IDX_UNKNOWN_15, path.c_str());
    }
  }

  requestFootStepSePackFile(info, getFootStepId(), FILE_IDX_UNKNOWN_1, FILE_IDX_UNKNOWN_2);
}

const char *GfAssetSetupEventMob::getEvtStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    return getValidName(getRscValue(this, BDAT_RSC_MOB_LIST, "Motion"));
  }
  return nullptr;
}

const char *GfAssetSetupEventMob::getEvtPath() const { return "/event/"; }

GfAssetSetupGimmick::GfAssetSetupGimmick() : unknown1fc(0) {}

void GfAssetSetupGimmick::setup(GF_ASSET_HANDLE *handle, const GfInitParamGimmick &param) {
  setupParam(handle, param);
  unknown1fc = param.unknown48;
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(name, getAssetType(), getMdlFile(getAssetType()), "");
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  info.unknown30 = name.c_str();
  info.unknown08 = ASSET_TYPE_UNKNOWN_17;
  if (const char *motion = getMotFile(info.unknown08)) {
    const char *efbName = getEfbFile(info.unknown08);
    makeAssetNamePrefix(name, info.unknown08, motion, efbName);
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getMotSlot(), path.c_str());
    }
    if (const char *efb = getEfbFile(info.unknown08)) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getEffPath(), efb, ".wiefb");
      pack->m_assetType.addResource(getEfbSlot(), path.c_str());
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_18;
  const char *eventMotion = getEvtMotFile(info.unknown08);
  if (eventMotion == nullptr) {
    return;
  }
  makeAssetNamePrefix(name, info.unknown08, eventMotion, "Evt");
  GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
  if (setupReference(pack, name.c_str(), getEvtMotSlot())) {
    return;
  }
  mm::mtl::FixStr<128> path;
  path.format("%s%s%s", getEvtPath(), eventMotion, ".mot");
  pack->m_assetType.addResource(getEvtMotSlot(), path.c_str());
}

const char *GfAssetSetupGimmick::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = reinterpret_cast<const char *>(m_cBdatWrapper->getValCheck("Model", unknown08, BDAT_TYPE_UNKNOWN_7));
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupGimmick::getArcFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupGimmick::getMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_17) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = reinterpret_cast<const char *>(m_cBdatWrapper->getValCheck("Motion", unknown08, BDAT_TYPE_UNKNOWN_7));
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupGimmick::getEfpFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupGimmick::getEabFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getEabSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const CBdatWrapper *rsc = m_cBdatWrapper;
  const char *effect = reinterpret_cast<const char *>(rsc->getValCheck("Comp_Eff", unknown08, BDAT_TYPE_UNKNOWN_7));
  if (effect == nullptr || *effect == '\0') {
    effect = getValidName(reinterpret_cast<const char *>(rsc->getValCheck("Model", unknown08, BDAT_TYPE_UNKNOWN_7)));
  }
  return effect;
}

const char *GfAssetSetupGimmick::getEfbFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_17) {
    return getEabFile(ASSET_TYPE_UNKNOWN_17);
  }
  return nullptr;
}

const char *GfAssetSetupGimmick::getStpFile(GfAssetType type) {
  if (getAssetType() == type) {
    const char *motion = reinterpret_cast<const char *>(m_cBdatWrapper->getValCheck("Motion", unknown08, BDAT_TYPE_UNKNOWN_7));
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupGimmick::getPath() const { return "/model/"; }

GfAssetSetupMapObj::GfAssetSetupMapObj() {}

void GfAssetSetupMapObj::setup(GF_ASSET_HANDLE *handle, const GfInitParamMapObj &param) {
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);

  info.unknown08 = ASSET_TYPE_UNKNOWN_11;
  if (const char *motion = getMotFile(info.unknown08)) {
    makeAssetNamePrefix(name, info.unknown08, motion, "");
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    if (!setupReference(pack, name.c_str(), getMotSlot())) {
      GfAssetManager::setMotionInfo(handle, motion);
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), motion, ".mot");
      pack->m_assetType.addResource(getMotSlot(), path.c_str());
    }
  }

  info.unknown08 = ASSET_TYPE_UNKNOWN_18;
  const char *eventMotion = getEvtMotFile(info.unknown08);
  if (eventMotion == nullptr) {
    return;
  }
  makeAssetNamePrefix(name, info.unknown08, eventMotion, "Evt");
  GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
  if (setupReference(pack, name.c_str(), getEvtMotSlot())) {
    return;
  }
  mm::mtl::FixStr<128> path;
  path.format("%s%s%s", getEvtPath(), eventMotion, ".mot");
  pack->m_assetType.addResource(getEvtMotSlot(), path.c_str());
}

const char *GfAssetSetupMapObj::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = reinterpret_cast<const char *>(m_cBdatWrapper->getValCheck("Model", unknown08, BDAT_TYPE_UNKNOWN_7));
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupMapObj::getArcFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapObj::getMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_11) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = reinterpret_cast<const char *>(m_cBdatWrapper->getValCheck("Motion", unknown08, BDAT_TYPE_UNKNOWN_7));
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupMapObj::getEabFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapObj::getPath() const { return "/model/"; }

GfAssetSetupFobj::GfAssetSetupFobj() {}

void GfAssetSetupFobj::setup(GF_ASSET_HANDLE *handle, const GfInitParamFobj &param) {
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), getMotFile(info.unknown08));
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);
}

const char *GfAssetSetupFobj::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = reinterpret_cast<const char *>(m_cBdatWrapper->getValCheck("mdo", unknown08, BDAT_TYPE_UNKNOWN_7));
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupFobj::getEabFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupFobj::getPath() const { return "/model/oj/"; }

GfAssetSetupWeapon::GfAssetSetupWeapon() {}

void GfAssetSetupWeapon::setup(GF_ASSET_HANDLE *handle, const GfInitParamWeapon &param) {
  setupParam(handle, param);
  m_append = param.m_append;
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "");
  if (param.unknown83) {
    name += "DBW";
  }
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);
}

const char *GfAssetSetupWeapon::getMdlFile(GfAssetType type) {
  static mm::mtl::FixStr<128> s_model;
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr) {
    unknown001(s_model, resource->unknown00, m_append.getModelName(), m_initParam->unknown83);
  } else {
    mm::mtl::FixStr<128> empty;
    unknown001(s_model, empty, m_append.getModelName(), m_initParam->unknown83);
  }
  return s_model.empty() ? nullptr : s_model.c_str();
}

const char *GfAssetSetupWeapon::getArcFile(GfAssetType type) {
  static mm::mtl::FixStr<128> s_arc;
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr) {
    unknown001(s_arc, resource->unknown00, m_append.getModelName(), m_initParam->unknown83);
  } else {
    mm::mtl::FixStr<128> empty;
    unknown001(s_arc, empty, m_append.getModelName(), m_initParam->unknown83);
  }
  return s_arc.empty() ? nullptr : s_arc.c_str();
}

const char *GfAssetSetupWeapon::getMotFile(GfAssetType type) {
  static mm::mtl::FixStr<128> s_motion;
  unknown002 *resource = getRefResource(getMotSlot());
  if (resource != nullptr) {
    unknown001(s_motion, resource->unknown00, m_append.getMotionName(), m_initParam->unknown83);
  } else {
    mm::mtl::FixStr<128> empty;
    unknown001(s_motion, empty, m_append.getMotionName(), m_initParam->unknown83);
  }
  return s_motion.empty() ? nullptr : s_motion.c_str();
}

const char *GfAssetSetupWeapon::getEfpFile(GfAssetType type) {
  static mm::mtl::FixStr<128> s_efp;
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr) {
    unknown001(s_efp, resource->unknown00, m_append.getModelName(), m_initParam->unknown83);
  } else {
    mm::mtl::FixStr<128> empty;
    unknown001(s_efp, empty, m_append.getModelName(), m_initParam->unknown83);
  }
  return s_efp.empty() ? nullptr : s_efp.c_str();
}

const char *GfAssetSetupWeapon::getStpFile(GfAssetType type) { return getValidName(m_append.getModelName()); }

const char *GfAssetSetupWeapon::getPath() const { return GfAssetPath::getMdoModel(); }

GfAssetSetupWeaponEventCS::GfAssetSetupWeaponEventCS() {}

void GfAssetSetupWeaponEventCS::setup(GF_ASSET_HANDLE *handle, const GfInitParamWeapon &param) {
  GfAssetSetupWeapon::setup(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  info.unknown08 = ASSET_TYPE_UNKNOWN_18;
  const char *eventMotion = getEvtMotFile(info.unknown08);
  if (eventMotion == nullptr) {
    return;
  }
  makeAssetNamePrefix(name, ASSET_TYPE_UNKNOWN_18, eventMotion, "Evt");
  GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
  if (setupReference(pack, eventMotion, getEvtMotSlot())) {
    return;
  }
  mm::mtl::FixStr<128> path;
  path.format("%s%s%s", getEvtPath(), eventMotion, ".mot");
  pack->m_assetType.addResource(getEvtMotSlot(), path.c_str());
}

const char *GfAssetSetupWeaponEventCS::getEvtMotFile(GfAssetType type) {
  if (type == ASSET_TYPE_UNKNOWN_18) {
    return getMotFile(ASSET_TYPE_UNKNOWN_18);
  }
  return nullptr;
}

const char *GfAssetSetupWeaponEventCS::getEvtPath() const { return "/event/mot/"; }

GfAssetSetupEnWeapon::GfAssetSetupEnWeapon() {}

void GfAssetSetupEnWeapon::setup(GF_ASSET_HANDLE *handle, const GfInitParamEnWeapon &param) {
  setupParam(handle, param);
  m_append = param.m_append;
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), getMotFile(info.unknown08));
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);
}

const char *GfAssetSetupEnWeapon::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = m_append.getModelName();
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupEnWeapon::getArcFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupEnWeapon::getMotFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMotSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *motion = m_append.getMotionName();
  if (motion == nullptr || *motion == '\0') {
    return nullptr;
  }
  return motion;
}

const char *GfAssetSetupEnWeapon::getEfpFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupEnWeapon::getStpFile(GfAssetType type) { return getValidName(m_append.getModelName()); }

const char *GfAssetSetupEnWeapon::getPath() const { return GfAssetPath::getMdoModel(); }

GfAssetSetupBelonging::GfAssetSetupBelonging() {}

void GfAssetSetupBelonging::setup(GF_ASSET_HANDLE *handle, const GfInitParamBelonging &param) {
  setupParam(handle, param);
  m_append = param.m_append;
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), getMotFile(info.unknown08));
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);
}

const char *GfAssetSetupBelonging::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = m_append.getModelName();
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupBelonging::getArcFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupBelonging::getMotFile(GfAssetType type) {
  if (getMotSlot() >= 0) {
    unknown002 *resource = getRefResource(getMotSlot());
    if (resource != nullptr && !resource->unknown00.empty()) {
      return resource->unknown00.c_str();
    }
    const char *motion = m_append.getMotionName();
    if (motion == nullptr || *motion == '\0') {
      return nullptr;
    }
    return motion;
  }
  return nullptr;
}

const char *GfAssetSetupBelonging::getPath() const { return GfAssetPath::getMdoModel(); }

GfAssetSetupExtra::GfAssetSetupExtra() {}

void GfAssetSetupExtra::setup(GF_ASSET_HANDLE *handle, const GfInitParamExtra &param) {
  setupParam(handle, param);
  m_append = param.m_append;
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), getMotFile(info.unknown08));
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);
}

const char *GfAssetSetupExtra::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = m_append.getModelName();
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupExtra::getArcFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupExtra::getMotFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMotSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *motion = m_append.getMotionName();
  if (motion == nullptr || *motion == '\0') {
    return nullptr;
  }
  return motion;
}

const char *GfAssetSetupExtra::getStpFile(GfAssetType type) { return getValidName(m_append.getModelName()); }

const char *GfAssetSetupExtra::getPath() const { return GfAssetPath::getMdoModel(); }

GfAssetSetupMapSeamless::GfAssetSetupMapSeamless() : unknown1fc(false) {}

// 1.0.0: 0x71001c8718, 180 instructions. The prologue (name, GfAssetFilesInfo, handle) is written out as in the other setup functions of this file (GfAssetSetupMapMdl::setup,
// GfAssetSetupNpc::setup...).
void GfAssetSetupMapSeamless::setup(GF_ASSET_HANDLE *handle, const GfInitParamMapSeamless &param) {
  setupParam(handle, param);
  unknown1fc = param.unknown90;
  if (param.unknown98 != nullptr) {
    // The default constructor stores the terminator first (0x71001c879c `strb wzr, [sp]`), the copy follows.
    mm::mtl::FixStr<128> name;
    name = param.unknown98;
    unknown003(name);
    unknown200 = name;
  }
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> prefix;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = prefix.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(prefix, info.unknown08, getMdlFile(info.unknown08), "");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);
}

const char *GfAssetSetupMapSeamless::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = unknown1fc ? GfDataMap::getMapResourceNameByMapID(unknown08) : GfDataMap::getMapResourceName(unknown08);
  model = getValidName(model);
  if (!unknown200.empty()) {
    model = unknown200.c_str();
  }
  return model;
}

const char *GfAssetSetupMapSeamless::getColFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapSeamless::getNaviFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapSeamless::getEfbFile(GfAssetType type) {
  unknown284 = util::getFilePtrFromPath(getMdlFile(type));
  if (!unknown284.empty()) {
    int last = unknown284.length() - 1;
    if (unknown284.c_str()[last] == 'a') {
      unknown284.resize(last);
    }
    unknown284 += "_pack";
  }
  return unknown284.c_str();
}

const char *GfAssetSetupMapSeamless::getGIblFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapSeamless::getLIblFile(GfAssetType type) { return getMdlFile(type); }

void GfAssetSetupMapSeamless::requestCoreResource(GfAssetPack *pack, GF_ASSET_HANDLE *handle) {
  if (pack == nullptr) {
    return;
  }

  GfAssetFiles &files = pack->m_assetType;

  if (const char *file = getMdlFile(getAssetType())) {
    if (!setupReference(pack, file, getMdlSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), file, ".wismhd");
      files.addResource(getMdlSlot(), path.c_str());
    }
  }

  if (const char *file = getColFile(getAssetType())) {
    if (!setupReference(pack, file, getColSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), file, ".wiidcm");
      files.addResource(getColSlot(), path.c_str());
    }
  }

  if (const char *file = getNaviFile(getAssetType())) {
    if (!setupReference(pack, file, getNaviSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), file, ".winvhe");
      files.addResource(getNaviSlot(), path.c_str());
    }
  }

  if (const char *file = getEfbFile(getAssetType())) {
    if (!setupReference(pack, file, getEpkSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("/effect/ma/%s%s", file, ".wiefb");
      files.addResource(getEpkSlot(), path.c_str());
    }
  }

  if (const char *file = getGIblFile(getAssetType())) {
    if (!setupReference(pack, file, getGIblSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s%s", getPath(), file, ".wiibl");
      files.addResource(getGIblSlot(), path.c_str());
    }
  }

  if (const char *file = getLIblFile(getAssetType())) {
    if (!setupReference(pack, file, getLIblSlot())) {
      mm::mtl::FixStr<128> path;
      path.format("%s%s_libl%s", getPath(), file, ".wilgt");
      files.addResource(getLIblSlot(), path.c_str());
    }
  }
}

const char *GfAssetSetupMapSeamless::getPath() const { return unknown200.empty() ? GfAssetPath::getMdoMap() : ""; }

GfAssetSetupMapMdl::GfAssetSetupMapMdl() {}

void GfAssetSetupMapMdl::setup(GF_ASSET_HANDLE *handle, const GfInitParamMap &param) {
  setupParam(handle, param);
  m_path = param.unknown90.c_str();
  if (!checkValidResource()) {
    return;
  }

  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown40 = param.unknown44;
  info.unknown08 = getAssetType();
  info.unknown30 = util::getFilePtrFromPath(getPath());
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);
}

void GfAssetSetupMapMdl::requestCoreResource(GfAssetPack *pack, GF_ASSET_HANDLE *handle) {
  if (pack == nullptr) {
    return;
  }

  GfAssetFiles &files = pack->m_assetType;
  mm::mtl::FixStr<128> name;
  name = getPath();
  if (!unknown003(name)) {
    return;
  }
  const char *path = m_path.c_str();

  if (strstr(path, ".wimdo")) {
    if (!setupReference(pack, getMdlFile(getAssetType()), getMdlSlot())) {
      files.addResource(getMdlSlot(), path);
    }
  } else if (strstr(path, ".wiidcm")) {
    if (!setupReference(pack, getColFile(getAssetType()), getColSlot())) {
      mm::mtl::FixStr<128> file;
      file.format("%s%s", name.c_str(), ".wiidcm");
      files.addResource(getColSlot(), file.c_str());
    }
  } else if (strstr(path, ".wilod")) {
    if (!setupReference(pack, getLodFile(getAssetType()), getLodSlot())) {
      mm::mtl::FixStr<128> file;
      file.format("%s%s", name.c_str(), ".wilod");
      files.addResource(getLodSlot(), file.c_str());
    }
  } else if (strstr(path, ".wimpf")) {
    if (!setupReference(pack, getMpfFile(getAssetType()), getMpfSlot())) {
      mm::mtl::FixStr<128> file;
      file.format("%s%s", name.c_str(), ".wimpf");
      files.addResource(getMpfSlot(), file.c_str());
    }
  } else if (strstr(path, ".wilgt")) {
    if (!setupReference(pack, getLgtFile(getAssetType()), getLgtSlot())) {
      mm::mtl::FixStr<128> file;
      file.format("%s%s", name.c_str(), ".wilgt");
      files.addResource(getLgtSlot(), file.c_str());
    }
  } else if (strstr(path, ".wiibl")) {
    if (!setupReference(pack, getGIblFile(getAssetType()), getGIblSlot())) {
      mm::mtl::FixStr<128> file;
      file.format("%s%s", name.c_str(), ".wiibl");
      files.addResource(getGIblSlot(), file.c_str());
    }
  } else if (strstr(path, ".wiaco")) {
    if (!setupReference(pack, getAcoFile(getAssetType()), getAcoSlot())) {
      mm::mtl::FixStr<128> file;
      file.format("%s%s", name.c_str(), ".wiaco");
      files.addResource(getAcoSlot(), file.c_str());
    }
  } else if (strstr(path, ".wiclp")) {
    // The game passes the aco slot to setupReference here (0x71001c97b0 reads vtable +0x1a0) and the clp slot to addResource (0x71001c9800, +0x1a8).
    if (!setupReference(pack, getClpFile(getAssetType()), getAcoSlot())) {
      mm::mtl::FixStr<128> file;
      file.format("%s%s", name.c_str(), ".wiclp");
      files.addResource(getClpSlot(), file.c_str());
    }
  }
}

const char *GfAssetSetupMapMdl::getMdlFile(GfAssetType type) { return "exist"; }

const char *GfAssetSetupMapMdl::getColFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapMdl::getLodFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapMdl::getMpfFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapMdl::getLgtFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapMdl::getGIblFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapMdl::getAcoFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapMdl::getClpFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupMapMdl::getPath() const { return m_path.c_str(); }

GfAssetSetupEventObj::GfAssetSetupEventObj() {}

void GfAssetSetupEventObj::setup(GF_ASSET_HANDLE *handle, const GfInitParamEventObj &param) {
  setupParam(handle, param);
  if (param.m_cBdatWrapper != nullptr) {
    // __LINE__ must be 5106 as in the original source: it is the line argument of operator new.
#line 5106
    m_cBdatWrapper = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) CBdatWrapper(*param.m_cBdatWrapper);
  }
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown08 = getAssetType();
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), getMotFile(info.unknown08));
  name += "Evt";
  if (unknownf0) {
    name += "Out";
  }
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);
}

const char *GfAssetSetupEventObj::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  return nullptr;
}

const char *GfAssetSetupEventObj::getArcFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getArcSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  return nullptr;
}

const char *GfAssetSetupEventObj::getEfpFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getEfpSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  return nullptr;
}

const char *GfAssetSetupEventObj::getEabFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getEabSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  return nullptr;
}

const char *GfAssetSetupEventObj::getEfbFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getEfbSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  return nullptr;
}

GfAssetSetupUiObj::GfAssetSetupUiObj() {}

void GfAssetSetupUiObj::setup(GF_ASSET_HANDLE *handle, const GfInitParamUiObj &param) {
  setupParam(handle, param);
  if (!checkValidResource()) {
    return;
  }

  mm::mtl::FixStr<128> name;
  GfAssetFilesInfo info;
  info.m_GF_ASSET_HANDLE = handle;
  info.unknown30 = name.c_str();
  info.unknown40 = param.unknown44;
  info.unknown08 = getAssetType();
  makeAssetNamePrefix(name, info.unknown08, getMdlFile(info.unknown08), "");
  GfAssetPack *corePack = GfAssetManager::createAssetFiles(info);
  requestCoreResource(corePack, handle);
}

const char *GfAssetSetupUiObj::getMdlFile(GfAssetType type) {
  unknown002 *resource = getRefResource(getMdlSlot());
  if (resource != nullptr && !resource->unknown00.empty()) {
    return resource->unknown00.c_str();
  }
  const char *model = GfBdatRsc::get()->getRSC_MapObjListModel(unknown08);
  if (model == nullptr || *model == '\0') {
    return nullptr;
  }
  return model;
}

const char *GfAssetSetupUiObj::getArcFile(GfAssetType type) { return getMdlFile(type); }

const char *GfAssetSetupUiObj::getPath() const { return "/model/"; }

} // namespace gf
