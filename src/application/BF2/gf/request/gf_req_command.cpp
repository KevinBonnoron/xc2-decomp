#include "gf/request/gf_req_command.h"

#include "battle/utility_battle.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_chrdr.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_map.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_object_type.h"
#include "gf/event/gf_event.h"
#include "gf/field/gf_field_gimmick.h"
#include "gf/field/gf_field_manager.h"
#include "gf/field/gf_field_sound.h"
#include "gf/field/gf_fobj_manager.h"
#include "gf/game/gf_game_load.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_player_camera.h"
#include "gf/game/gf_game_ride.h"
#include "gf/game/gf_game_save.h"
#include "gf/game/gf_game_scene.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/gf_allocator.h"
#include "gf/gf_manager.h"
#include "gf/gf_pause.h"
#include "gf/map/gf_map_manager.h"
#include "gf/object/gf_append.h"
#include "gf/object/gf_append_util.h"
#include "gf/object/gf_init_param.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_factory.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_manager.h"
#include "gf/request/gf_req_scom.h"
#include "gf/scom/gf_scom_fade.h"
#include "gf/script/gf_script_manager.h"
#include "ml/time_count.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_list.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"

namespace gf {
struct SDataOption;
struct SDataSave;
struct GF_SCOM_HANDLE;

// Inferred role: parameter of the save requests; original type name unknown.
struct unknown001 : GfReqParam {
  SAVESLOT unknown00; // Inferred role: save slot; original member name unknown.
};

// Inferred role: parameter of the solo party request; original type name unknown.
struct unknown002 : GfReqParam {
  u32 unknown00; // Inferred role: driver; original member name unknown.
};

// Inferred role: parameter of the party blade request; original type name unknown.
struct unknown003 : GfReqParam {
  u32 unknown00; // Inferred role: blade; original member name unknown.
  u32 unknown04; // Inferred role: driver; original member name unknown.
};

// Inferred role: parameter of the change attribute request; original type name unknown.
struct unknown004 : GfReqParam {
  u32 unknown00; // Inferred role: object type; original member name unknown.
  u32 unknown04; // Inferred role: blade; original member name unknown.
  u32 unknown08; // Inferred role: attribute; original member name unknown.
};

// Inferred role: parameter of the wait event request; original type name unknown.
struct unknown005 : GfReqParam {
  f32 unknown00;                  // Inferred role: time; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: handle; original member name unknown.
};

// Inferred role: parameter of the rebuild party weapon request; original type name unknown.
struct unknown014 : GfReqParam {
  u32 unknown00; // Inferred role: party; original member name unknown.
  int unknown04; // Inferred role: blade slot; original member name unknown.
};

// Inferred role: parameter of the player pause request; original type name unknown.
struct unknown006 : GfReqParam {
  f32 unknown00; // Inferred role: time; original member name unknown.
};

// Inferred role: parameter of the tool mode request; original type name unknown.
struct unknown007 : GfReqParam {
  bool unknown00; // Inferred role: tool mode; original member name unknown.
};

// Inferred role: parameter of the start script request; original type name unknown.
struct unknown008 : GfReqParam {
  mm::mtl::FixStr<32> unknown00; // Inferred role: script name; original member name unknown.
  u32 unknown24;                 // Inferred role: script slot; original member name unknown.
  bool unknown28;                // Inferred role: start; original member name unknown.
};

// Inferred role: parameter of the load request; original type name unknown.
struct unknown010 : GfReqParam {
  SAVESLOT unknown00;    // Inferred role: save slot; original member name unknown.
  SDataSave *m_save;     // Inferred role: game data to load; original member name unknown.
  SDataOption *m_option; // Inferred role: option data to load; original member name unknown.
};

// Inferred role: parameter of the change blade with blade set request; original type name unknown.
struct unknown011 : GfReqParam {
  u32 unknown00;  // Inferred role: party; original member name unknown.
  int unknown04;  // Inferred role: blade set; original member name unknown.
  bool unknown08; // Inferred role: force; original member name unknown.
};

// Inferred role: parameter of the change blade with blade request; original type name unknown.
struct unknown012 : GfReqParam {
  u32 unknown00; // Inferred role: party; original member name unknown.
  u32 unknown04; // Inferred role: blade; original member name unknown.
};

// Inferred role: parameter of the change party request; original type name unknown.
struct unknown015 : GfReqParam {
  RQ_SETUP_PARTY m_RQ_SETUP_PARTY; // Inferred role: party; original member name unknown.
};

// Inferred role: parameter of the mapjump request; original type name unknown.
struct unknown019 : GfReqParam {
  GfMapjumpInfo m_mapjumpInfo; // Inferred role: mapjump; original member name unknown.
};

void GfMapjumpInfo::setupForSaveData(u32 mapjumpId, const mm::Vec3 &position, const mm::Vec3 &rotation, bool isStartChapterSave) {
  unknown00 = mapjumpId;
  unknown100 = true;
  f32 rotY = rotation.y;
  GfPartyPosInfo::unknown004 &pos = m_partyPosInfo.unknown00[0];
  pos.unknown00.x = position.x;
  pos.unknown00.y = position.y;
  pos.unknown00.z = position.z;
  pos.unknown10 = rotY;
  pos.unknown14 = true;
  unknown101 = isStartChapterSave;
  unknown108 = 1;
}

RQ_SETUP_BLADE::RQ_SETUP_BLADE() : unknown00(0), unknown02(0) {
  for (u32 slot = 0; slot < 5; slot++) {
    unknown04[slot] = 0;
  }
}

void RQ_SETUP_PARTY::getAllBlade(mm::mtl::FixedVector<u32, 16> &blades) const {
  for (u32 index = 0; index < 10; index++) {
    const Member &member = unknown00[index];
    int setBladeNum = GfDataDriver::getMaxSetBladeNum(member.unknown00);
    for (int slot = 0; slot < setBladeNum; slot++) {
      if (member.unknown08[slot] != 0) {
        blades.push_back(member.unknown08[slot]);
      }
    }
  }
}

// Inferred role: replaces an act blade by its common blade, copying the save data when the common one is not set up; original name unknown.
static u32 unknown009(u32 blade) {
  u32 commonBlade = GfDataBlade::getActBlade2CommonBlade(blade);
  if (commonBlade != blade) {
    SDataBlade &commonData = GfDataBlade::getSDataBlade(commonBlade);
    if (commonData.unknown06 == 0) {
      commonData = GfDataBlade::getSDataBlade(blade);
      commonData.unknown06 = commonBlade;
    }
    blade = commonBlade;
  }
  return blade;
}

void RQ_SETUP_PARTY::replaceActBlade() {
  if (unknownc8 == OBJECT_TYPE_BLADE) {
    unknowncc = unknown009(unknowncc);
  }
  if (unknownd0 == OBJECT_TYPE_BLADE) {
    unknownd4 = unknown009(unknownd4);
  }
  for (u32 index = 0; index < 10; index++) {
    u16 *blade = &unknown00[index].unknown08[0];
    for (u32 slot = 0; slot < 5; slot++, blade++) {
      *blade = unknown009(*blade);
    }
  }
}

u32 GfReqCommand::reqSave(SAVESLOT slot) {
#line 68
  unknown001 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown001();
  param->unknown00 = slot;
  return GfReqManager::addCommand(param, execSave);
}

void GfReqCommand::execSave(const GfReqParam *param) {
  GfGameSave save(static_cast<const unknown001 *>(param)->unknown00);
  save.execGameSaveWithMicroThread();
  save.execOptionSaveWithMicroThread();
}

u32 GfReqCommand::reqSaveOption() {
#line 76
  unknown001 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown001();
  param->unknown00 = SAVESLOT_UNKNOWN_FFFFFFFF;
  return GfReqManager::addCommand(param, execSaveOption);
}

void GfReqCommand::execSaveOption(const GfReqParam *param) {
  GfGameSave save(static_cast<const unknown001 *>(param)->unknown00);
  save.execOptionSaveWithMicroThread();
}

void GfReqCommand::reqLoad(SAVESLOT slot, SDataSave *saveData, SDataOption *optionData) {
#line 85
  unknown010 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown010;
  param->unknown00 = slot;
  param->m_save = saveData;
  param->m_option = optionData;
  GfReqManager::addCommand(param, execLoad);
}

void GfReqCommand::execLoad(const GfReqParam *param) {
  const unknown010 *load = static_cast<const unknown010 *>(param);
  GfGameLoad gameLoad(load->unknown00);
  gameLoad.execGameLoadWithMicroThread(*load->m_save);
  if (load->m_option != nullptr) {
    gameLoad.execOptionLoadWithMicroThread(*load->m_option);
  }
}

u32 GfReqCommand::reqSoloParty(u32 driver) {
#line 95
  unknown002 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown002();
  param->unknown00 = driver;
  return GfReqManager::addCommand(param, execSoloParty);
}

void GfReqCommand::execSoloParty(const GfReqParam *param) {
  RQ_SETUP_PARTY party;
  GfPartyPosInfo posInfo;
  const mm::Vec3 &position = GfGameManager::getControlMoverPosition();
  f32 rotY = GfGameManager::getControlMoverRotation().y;
  posInfo.unknown00[0].unknown00 = position;
  posInfo.unknown00[0].unknown10 = rotY;
  posInfo.unknown00[0].unknown14 = true;
  u32 driver = static_cast<const unknown002 *>(param)->unknown00;
  if (driver <= 1000) {
    party.unknown00[0].unknown00 = driver;
    party.unknown00[0].unknown08[0] = GfBdatChrDr::get()->getChrDrDefBlade1(driver);
    party.unknownc8 = OBJECT_TYPE_PC;
    party.unknowncc = static_cast<const unknown002 *>(param)->unknown00;
    if (static_cast<const unknown002 *>(param)->unknown00 == 2) {
      party.unknown00[0].unknown08[0] = 1057;
    }
  } else {
    party.unknown00[0].unknown00 = 1;
    party.unknown00[0].unknown08[0] = driver;
    party.unknownc8 = OBJECT_TYPE_BLADE;
    party.unknowncc = driver;
  }
  RQ_SETUP_PARTY destroy;
  GF_SCOM_HANDLE *handle = SCOM_DESTROY_PARTY_OBJ::create(destroy);
  while (GfReqSmallCom::get()->isValid(handle)) {
    GfSleep(1);
  }
  GfGameParty::setupRequestData(party);
  handle = SCOM_CREATE_PARTY_OBJ::createPos(posInfo, 1.0f);
  while (GfReqSmallCom::get()->isValid(handle)) {
    GfSleep(1);
  }
}

void GfReqCommand::reqPartyBlade(u32 blade, u32 driver) {
#line 104
  unknown003 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown003();
  param->unknown00 = blade;
  param->unknown04 = driver;
  GfReqManager::addCommand(param, execPartyBlade);
}

void GfReqCommand::execPartyBlade(const GfReqParam *param) {
  const unknown003 *request = static_cast<const unknown003 *>(param);
  if (!GfDataDriver::isEmptySetBlade(request->unknown00, request->unknown04, -1)) {
    DataParamAcc acc(OBJECT_TYPE_PC, request->unknown04, GIMMICK_TYPE_UNKNOWN_0);
    int bladeNum = GfDataDriver::getMaxSetBladeNum(request->unknown04);
    u32 highestBlade = 0;
    for (int slot = 0; slot < bladeNum; slot++) {
      if (slot != acc.getBladeSet(false) && highestBlade < acc.getBlade(slot, false)) {
        highestBlade = acc.getBlade(slot, false);
      }
    }
    if (highestBlade != 0) {
      SCOM_PARTY_ADD::removeBlade(highestBlade, true);
    }
  }
  SCOM_PARTY_ADD::addBlade(request->unknown00, request->unknown04, -1);
}

u32 GfReqCommand::reqRebuildPartyWeapon(u32 blade) {
#line 140
  unknown014 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown014;
  u32 partyId = GfGameParty::getPartyId(OBJECT_TYPE_BLADE, blade);
  if (partyId == PARTY_UNKNOWN_4294967295) {
    return 0xffffffff;
  }
  DataParamAcc acc(GfGameParty::getHandleDriver(partyId));
  int bladeNum = GfDataDriver::getMaxSetBladeNum(acc.getValidDriverId());
  int bladeSlot = -1;
  for (int slot = 0; slot < bladeNum; slot++) {
    if (acc.getBlade(slot, false) == blade) {
      bladeSlot = slot;
      break;
    }
  }
  if (bladeSlot < 0) {
    return 0xffffffff;
  }
  param->unknown00 = partyId;
  param->unknown04 = bladeSlot;
  return GfReqManager::addCommand(param, execRebuildPartyWeapon);
}

void GfReqCommand::reqChangeAttribute(u32 objectType, u32 blade, u32 attribute) {
#line 113
  unknown004 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown004();
  param->unknown00 = objectType;
  param->unknown04 = blade;
  param->unknown08 = attribute;
  GfReqManager::addCommand(param, execChangeAttributeForDebug);
}

void GfReqCommand::execChangeAttributeForDebug(const GfReqParam *) {}

u32 GfReqCommand::reqWaitEvent(f32 time, GF_OBJ_HANDLE *handle) {
#line 125
  unknown005 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown005;
  param->unknown00 = time;
  param->m_GF_OBJ_HANDLE = handle;
  return GfReqManager::addCommand(param, execWaitEvent);
}

void GfReqCommand::execWaitEvent(const GfReqParam *param) {
  ml::TimeCount timer;
  timer.start();
  while (!btl::Utility::IsEnableEventStart()) {
    GfSleep(1);
    if (timer.getSecLap() > 15.0f) {
      break;
    }
  }
  f32 remain = static_cast<const unknown005 *>(param)->unknown00 - 0.5f - timer.getSecLap();
  while (remain > 0.0f) {
    if (!GfPause::isPause(PAUSE_BIT_UNKNOWN_4)) {
      remain -= GfReqManager::getUpdateInfo()->unknown04;
    }
    GfSleep(1);
  }
  f32 elapsed = 0.0f;
  do {
    elapsed += GfReqManager::getUpdateInfo()->unknown04;
    if (elapsed > 1.5f) {
      elapsed = 1.5f;
    }
    GfFobjManager::get()->unknown907c = elapsed / 1.5f * 40.0f;
    GfFobjManager::get()->unknown9080 = true;
    GfSleep(1);
  } while (elapsed < 1.5f);
  GfFobjManager::get()->unknown907c = 1000.0f;
  GfFobjManager::get()->unknown9080 = false;
  GfSleep(1);
  GfFobjManager::get()->unknown907c = 0.0f;
  GfFobjManager::get()->unknown9080 = false;
}

u32 GfReqCommand::reqPlayerPause(f32 time) {
  if (GfReqManager::isExistCommand(execPlayerPause)) {
    return 0xffffffff;
  }
#line 804
  unknown006 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown006;
  param->unknown00 = time;
  return GfReqManager::addCommand(param, execPlayerPause);
}

void GfReqCommand::execPlayerPause(const GfReqParam *param) {
  GfGameScene *scene = GfGameScene::get();
  if (scene != nullptr) {
    f32 time = static_cast<const unknown006 *>(param)->unknown00;
    u32 pause = scene->createPlayerPause();
    while (time > 0.0f) {
      time -= GfReqManager::getUpdateInfo()->unknown04;
      GfSleep(1);
    }
    scene->destroyPlayerPause(pause);
  }
}

void GfReqCommand::reqToolMode(bool isTool) {
#line 835
  unknown007 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown007;
  param->unknown00 = isTool;
  GfReqManager::addCommand(param, execToolMode);
}

void GfReqCommand::execToolMode(const GfReqParam *param) {
  if (static_cast<const unknown007 *>(param)->unknown00) {
    GfManager::setExec(EXEC_STATE_UNKNOWN_4);
  } else {
    GfManager::setExec(EXEC_STATE_UNKNOWN_0);
  }
  u32 mapjumpId = GfMapManager::getMapJumpID();
  if (mapjumpId == 0) {
    mapjumpId = 1;
  }
  GfMapjumpInfo info(mapjumpId);
  GfPlayFactory::createMapjump(info);
}

void GfReqCommand::reqStartScript(u32 slot, const char *name, bool isStart) {
#line 861
  unknown008 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown008;
  param->unknown00 = name;
  param->unknown28 = isStart;
  param->unknown24 = slot;
  GfReqManager::addCommand(param, execStartScript);
}

void GfReqCommand::execStartScript(const GfReqParam *param) {
  const unknown008 *script = static_cast<const unknown008 *>(param);
  GfScriptManager::loadScript(script->unknown24, script->unknown00.c_str());
  if (script->unknown28) {
    GfScriptManager::startScript(script->unknown24);
  }
}

// Inferred role: replaces the blade of a party member by another blade set; original name unknown.
static void unknown013(u32 partyId, int bladeSet) {
  if (GfGameParty::getBladeSetId(partyId, -1) == bladeSet) {
    return;
  }
  GF_OBJ_HANDLE *driver = GfGameParty::getHandleDriver(partyId);
  if (!GfObjUtil::isValid(driver)) {
    return;
  }
  GF_OBJ_HANDLE *newBlade = GfGameParty::getHandleBlade(partyId, bladeSet);
  if (!GfObjUtil::isValid(newBlade)) {
    return;
  }
  if (GfGameRide::testRideOn() && GfGameParty::getPartyId(GfGameParty::getLeader()) == partyId) {
    GfGameRide::setRideOn(false);
  }
  GF_OBJ_HANDLE *oldBlade = GfGameParty::getHandleBlade(partyId, -1);
  GfObjUtil::getMountHandle(driver, GFATTACH_UNKNOWN_0);
  {
    GfObjAcc oldAcc(oldBlade);
    GfObjAcc newAcc(newBlade);
    if (oldAcc.isRebuild() || newAcc.isRebuild()) {
      GfSleep(1);
    }
  }
  GfObjUtil::copyTransformToSetup(oldBlade, newBlade);
  GfGameObj::setupLeaveGameObj(oldBlade, 0.5f);
  GfGameObj::setupLeaveGameObjMount(oldBlade, GFATTACH_UNKNOWN_0, 0.5f);
  GfGameUtil::setBladeSelect(driver, bladeSet);
  GfSelectBlade::resetStartBattleSetId(partyId);
  GfObjSetupBlade *bladeSetup = GfObjUtil::getObjSetup<GfObjSetupBlade>(newBlade);
  if (bladeSetup != nullptr) {
    bladeSetup->unknown70 = false;
  }
  GfGameMount *mount = GfMountManager::getMount(GfObjUtil::getMountHandle(newBlade, GFATTACH_UNKNOWN_0));
  if (mount != nullptr) {
    for (u32 index = 0; index < HANDLE_UNKNOWN_10; index++) {
      GF_OBJ_HANDLE *handle = mount->m_weapon->getCurrentHandles()[index];
      if (handle != unknown020) {
        GfObjSetupWeapon *weaponSetup = GfObjUtil::getObjSetup<GfObjSetupWeapon>(handle);
        if (weaponSetup != nullptr) {
          weaponSetup->unknown70 = false;
        }
      }
    }
  }
  GfGameObj::enterStayObject(newBlade);
  GfGameObj::enterStayObjectMount(newBlade, GFATTACH_UNKNOWN_0);
  GfGameObj::setupEnterGameObj(newBlade, 0.5f);
  GfGameObj::setupEnterGameObjMount(newBlade, GFATTACH_UNKNOWN_0, 0.5f);
  GfObjAcc acc(newBlade);
  acc.setAlphaNormal(1.0f);
  GfMountManager::setAlphaMount(newBlade, GFATTACH_UNKNOWN_0, 1.0f);
  GfSelectBlade::resetDefaultBladeForDebug(driver);
  while (!GfGameObj::isValidGameObj(newBlade, false, nullptr)) {
    GfSleep(1);
  }
}

u32 GfReqCommand::reqChangeBladeWithSetId(u32 partyId, int bladeSet, bool isForce) {
#line 221
  unknown011 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown011;
  param->unknown00 = partyId;
  param->unknown04 = bladeSet;
  param->unknown08 = isForce;
  return GfReqManager::addCommand(param, execChangeBladeWithSetId);
}

void GfReqCommand::execChangeBladeWithSetId(const GfReqParam *param) {
  const unknown011 *change = static_cast<const unknown011 *>(param);
  if (!change->unknown08) {
    f32 time = 0.0f;
    while (GfReqSmallCom::isExistCommandWithoutParallel()) {
      GfSleep(1);
      time += GfReqManager::getUpdateInfo()->unknown04;
      if (time >= 10.0f) {
        break;
      }
    }
  }
  unknown013(change->unknown00, change->unknown04);
}

void GfReqCommand::reqChangeBladeWithBladeId(u32 partyId, u32 blade) {
#line 232
  unknown012 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown012;
  param->unknown00 = partyId;
  param->unknown04 = blade;
  GfReqManager::addCommand(param, execChangeBladeWithBladeId);
}

void GfReqCommand::execChangeBladeWithBladeId(const GfReqParam *param) {
  const unknown012 *change = static_cast<const unknown012 *>(param);
  while (GfReqSmallCom::isExistCommandWithoutParallel()) {
    GfSleep(1);
  }
  GfSleep(30);
  int bladeSet = GfDataBlade::getDriverSetID(change->unknown04);
  unknown013(change->unknown00, bladeSet);
}

u32 GfReqCommand::reqChangeParty(const RQ_SETUP_PARTY_DRIVER &info) {
  RQ_SETUP_PARTY party;
  for (u32 index = 0; index < 10; index++) {
    u32 driver = info.unknown00[index];
    party.unknown00[index].unknown00 = driver;
    if (driver != 0) {
      DataParamAcc acc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
      party.unknown00[index].unknown04 = acc.getBladeSet(false);
      int bladeNum = GfDataDriver::getMaxSetBladeNum(driver);
      for (int slot = 0; slot < bladeNum; slot++) {
        party.unknown00[index].unknown08[slot] = acc.getBlade(slot, false);
      }
    }
  }
  party.unknowncc = info.unknown14;
  party.unknownc8 = OBJECT_TYPE_PC;
  return reqChangeParty(party);
}

u32 GfReqCommand::reqChangeParty(const RQ_SETUP_PARTY &info) {
#line 200
  unknown015 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown015;
  param->m_RQ_SETUP_PARTY = info;
  RQ_SETUP_PARTY &party = param->m_RQ_SETUP_PARTY;
  bool isChange;
  do {
    isChange = false;
    for (u32 index = 0; index < 2; index++) {
      if (party.unknown00[index].unknown00 == 0 && party.unknown00[index + 1].unknown00 != 0) {
        party.unknown00[index] = party.unknown00[index + 1];
        party.unknown00[index + 1].unknown00 = 0;
        isChange = true;
      }
    }
  } while (isChange);
  return GfReqManager::addCommand(param, execChangeParty);
}

void GfReqCommand::execChangeParty(const GfReqParam *param) {
  const unknown015 *request = static_cast<const unknown015 *>(param);
  GfPartyPosInfo current;
  f32 rate;
  {
    DataParamAcc acc(GfGameManager::getPartyLeaderDriver());
    rate = 1.0f;
    if (acc.isValid() && acc.getHpMax(false) != 0) {
      rate = static_cast<f32>(acc.getHp()) / static_cast<f32>(acc.getHpMax(false));
    }
  }
  GfGameParty::getPartyPosition(current);
  RQ_SETUP_PARTY destroy;
  GF_SCOM_HANDLE *handle = SCOM_DESTROY_PARTY_OBJ::create(destroy);
  while (GfReqSmallCom::get()->isValid(handle)) {
    GfSleep(1);
  }
  GfGameParty::setupRequestData(request->m_RQ_SETUP_PARTY);
  if (request->m_RQ_SETUP_PARTY.unknownd8) {
    handle = SCOM_CREATE_PARTY_OBJ::createSavePos(rate);
  } else if (request->m_RQ_SETUP_PARTY.m_partyPosInfo.unknown00[0].unknown14) {
    handle = SCOM_CREATE_PARTY_OBJ::createPos(request->m_RQ_SETUP_PARTY.m_partyPosInfo, rate);
  } else if (current.unknown00[0].unknown14) {
    handle = SCOM_CREATE_PARTY_OBJ::createPos(current, rate);
  } else {
    handle = SCOM_CREATE_PARTY_OBJ::create(rate);
  }
  while (GfReqSmallCom::get()->isValid(handle)) {
    GfSleep(1);
  }
  GfEvent::callPartyChange();
}

u32 GfReqCommand::reqMapjump(const GfMapjumpInfo &info) {
#line 243
  unknown019 *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) unknown019;
  param->m_mapjumpInfo = info;
  return GfReqManager::addCommand(param, execMapjump);
}

// Inferred role: destroys the handles of one weapon set of a party blade and waits until they are gone (0x71005bf04c); original name unknown.
static void unknown016(u32 partyId, int slot, bool isAlternate) {
  GfAppendHandles handles = *GfGameParty::getHandleWeapon(partyId, slot);
  handles.unknowna8 = isAlternate;
  mm::mtl::FixedArray<GF_OBJ_HANDLE *, 10> &current = handles.getCurrentHandles();
  for (u32 index = 0; index < 10; index++) {
    GfObjUtil::destroy(current[index]);
  }
  bool isExist;
  do {
    isExist = false;
    for (u32 index = 0; index < 10; index++) {
      GF_OBJ_HANDLE *handle = current[index];
      if (handle != unknown020 && GfObjUtil::isValid(handle)) {
        isExist = true;
        break;
      }
    }
    if (isExist) {
      GfSleep(1);
    }
  } while (isExist);
}

// Inferred role: waits until the handles of one weapon set of a party blade are valid game objects (0x71005bf1dc); original name unknown.
static void unknown017(u32 partyId, int slot, bool isAlternate) {
  GfAppendHandles handles = *GfGameParty::getHandleWeapon(partyId, slot);
  handles.unknowna8 = isAlternate;
  mm::mtl::FixedArray<GF_OBJ_HANDLE *, 10> &current = handles.getCurrentHandles();
  for (int count = 301; count > 1; count--) {
    bool isNotReady = false;
    for (u32 index = 0; index < 10; index++) {
      GF_OBJ_HANDLE *handle = current[index];
      if (handle != unknown020) {
        isNotReady = !GfGameObj::isValidGameObj(handle, true, nullptr);
        if (isNotReady) {
          break;
        }
      }
    }
    if (!isNotReady) {
      break;
    }
    GfSleep(1);
  }
}

void GfReqCommand::execRebuildPartyWeapon(const GfReqParam *param) {
  const unknown014 *request = static_cast<const unknown014 *>(param);
  GfWeapon *weapon = GfGameParty::getHandleWeapon(request->unknown00, request->unknown04);
  if (weapon != nullptr) {
    bool isAlternate = weapon->unknowna8;
    unknown016(request->unknown00, request->unknown04, isAlternate);
    unknown016(request->unknown00, request->unknown04, !isAlternate);
    weapon->unknowna8 = isAlternate;
  }
  GF_OBJ_HANDLE *driver = GfGameParty::getHandleDriver(request->unknown00);
  GF_OBJ_HANDLE *blade = GfGameParty::getHandleBlade(request->unknown00, request->unknown04);
  DataParamAcc bladeAcc(blade);
  if (bladeAcc.getEquipWeapon(-1, false) != 0) {
    DataParamAcc driverAcc(GfGameParty::getHandleDriver(request->unknown00));
    GfAppendUtil::setupPartyBlade(GFATTACH_UNKNOWN_0, driver, driverAcc.getEquipWeapon(-1, false), driverAcc.getValidDriverId(), driverAcc.getBlade(-1, false));
    GfInitParamWeapon initParam;
    initParam.unknown003(request->unknown00,
                         request->unknown04,
                         bladeAcc.getEquipWeapon(-1, false),
                         driver,
                         blade,
                         GfGameParty::getHandleDriver(request->unknown00),
                         driverAcc.getBladeSet(false) == request->unknown04);
    GfObjFactory::createDriverWeapon(initParam);
    GfMountManager::resetMountType(driver, GFATTACH_UNKNOWN_0);
    GfMountManager::setMountType(driver, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_2);
    GfSleep(1);
    GfSleep(1);
    int bladeSet = driverAcc.getBladeSet(false);
    if (bladeSet == request->unknown04) {
      GfWeapon *current = GfGameParty::getHandleWeapon(request->unknown00, bladeSet);
      if (current != nullptr) {
        bool isAlternate = current->unknowna8;
        unknown017(request->unknown00, request->unknown04, isAlternate);
        unknown017(request->unknown00, request->unknown04, !isAlternate);
        current->unknowna8 = isAlternate;
      }
      GfMountManager::execMount(driver, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_2);
    }
  }
}

void GfReqCommand::execMapjump(const GfReqParam *param) {
  const GfMapjumpInfo &mapjump = static_cast<const unknown019 *>(param)->m_mapjumpInfo;
  MapjumpCallbackInfo callback;
  callback.unknown10 = mapjump.unknown108;
  callback.unknown0c = mapjump.unknown100;
  u32 prevMap = GfMapManager::getMapID();
  u32 mapJumpId = mapjump.unknown00;
  if (mapJumpId == 0) {
    u32 map = mapjump.unknown04;
    if (map != 0) {
      callback.unknown04 = map;
      mapJumpId = GfDataMap::getMapJumpID(map);
      callback.unknown00 = mapJumpId;
      GfDataMap::getMapResourceName(mapJumpId);
    }
  } else {
    callback.unknown00 = mapJumpId;
    callback.unknown04 = GfDataMap::getMapID(mapJumpId);
    if (callback.unknown04 == 0) {
      mapJumpId = 0xffffffff;
      callback.unknown00 = 0xffffffff;
    }
    GfDataMap::getMapResourceName(mapJumpId);
  }
  callback.unknown08 = prevMap;
  GfEvent::unknown003(GEV_UNKNOWN_1, callback);
  if (!mapjump.unknown102) {
    SCOM_FADE::create(1, 30, mm::Col4::black);
    SCOM_FADE::create(2, 30, mm::Col4::black);
    if (GfFieldSound::get() != nullptr) {
      GfFieldSound::get()->setCategorySeFadeoutForMapjump(1.0f);
    }
  }
  SCOM_LOADING::create(30, true);
  if (!mapjump.unknown102) {
    GfSleep(30);
    if (GfFieldSound::get() != nullptr) {
      GfFieldSound::get()->destroyCategorySeForMapjump();
    }
  }
  GfEvent::unknown003(GEV_UNKNOWN_2, callback);
  {
    RQ_SETUP_PARTY party;
    SCOM_DESTROY_PARTY_OBJ::create(party);
  }
  while (GfGameParty::isExistObj()) {
    GfSleep(1);
  }
  SCOM_DESTROY_FIELD_OBJ::create();
  while (GfFieldManager::isExistObj()) {
    GfSleep(1);
  }
  for (GF_OBJ_HANDLE *const &handle : *GfGameObj::getList(OBJECT_TYPE_ENEMY)) {
    GfObjUtil::destroy(handle);
  }
  if (prevMap != 0 && GfMapManager::getMapJumpID() != 0xffffffff) {
    SCOM_DESTROY_GMK_SET::create(prevMap);
  }
  GfFieldManager::destroyMapScript();
  while (GfFieldManager::isDestroyMapScriptBusy()) {
    GfSleep(1);
  }
  if (callback.unknown04 != prevMap) {
    GfEvent::unknown003(GEV_UNKNOWN_3, callback);
    if (GfFieldSound::get() != nullptr) {
      GfFieldSound::get()->destroyMapSound();
    }
    SCOM_DESTROY_MAP_OBJ::create();
    while (GfMapManager::isExistObj()) {
      GfSleep(1);
    }
    GfSleep(3);
    if (callback.unknown04 != prevMap) {
      GfObjManager *objManager = GfObjManager::get();
      if (objManager != nullptr) {
        objManager->destroyAllObj(true);
        while (objManager->isExistGfObj(true)) {
          GfSleep(1);
        }
      }
    }
  }
  GfSleep(5);
  GfEvent::unknown003(GEV_UNKNOWN_4, callback);
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setPlayerCameraPause(true);
  }
  GfGameManager::setMapID(callback.unknown00, callback.unknown04);
  if (callback.unknown00 != 0xffffffff) {
    SCOM_CREATE_MAP_OBJ::create(callback.unknown00, callback.unknown04);
    if (GfFieldSound::get() != nullptr) {
      GfFieldSound::get()->createMapSound();
    }
    while (!GfMapManager::isMapReady()) {
      if (GfManager::isDestroyNow()) {
        callback.unknown00 = 0xffffffff;
        break;
      }
      GfSleep(1);
    }
    if (GfFieldSound::get() != nullptr) {
      GfFieldSound::get()->waitLoadMapSound();
    }
    GfEvent::callGameMapModel(GfMapManager::getGfObjHandle(), true);
    GfSleep(2);
  }
  GfEvent::unknown003(GEV_UNKNOWN_5, callback);
  if (callback.unknown04 != 0 && callback.unknown00 != 0xffffffff && GfFieldGimmick::getBdatIdFrom_FLD_maplist_To_RSC_GmkSetList(callback.unknown04) > 0) {
    GF_SCOM_HANDLE *handle = SCOM_CREATE_GMK_SET::create(callback.unknown04);
    while (GfReqSmallCom::get()->isValid(handle)) {
      GfSleep(1);
    }
    while (!GfFieldGimmick::isGmkSetReady()) {
      GfSleep(1);
    }
  }
  if (GfFieldManager::execMapScript(mapjump.unknown10.c_str())) {
    while (GfFieldManager::isExecMapScriptBusy()) {
      GfSleep(1);
    }
  }
  bool isPartyCreate = GfGameManager::isPartyCreateForMapjump();
  if (callback.unknown00 != 0xffffffff && isPartyCreate) {
    GfMapjumpInfo info(mapjump.unknown00);
    info.unknown100 = mapjump.unknown100;
    const GfPartyPosInfo &partyPosInfo = mapjump.m_partyPosInfo;
    info.m_partyPosInfo = partyPosInfo;
    info.unknown103 = mapjump.unknown103;
    if (mapjump.unknown00 == 0) {
      SCOM_CREATE_PARTY_OBJ::createPos(partyPosInfo, 1.0f);
    } else {
      SCOM_CREATE_PARTY_OBJ::create(info);
    }
    while (!GfGameParty::isReadyObj()) {
      GfSleep(1);
    }
    GfSleep(10);
    GfGamePlayerCamera::resetCameraForSceneJump();
  }
  if (GfGameManager::isWaitGimmickPopForMapjump()) {
    GfFieldGimmick *gimmick = GfFieldGimmick::get();
    gimmick->unknownf4ac.unknown00 = true;
    gimmick->unknownf4ac.unknown02 = false;
    gimmick->unknownf4ac.unknown01 = false;
    gimmick->unknownf4ac.unknown04 = 0.0f;
    do {
      GfSleep(1);
    } while (!GfFieldGimmick::get()->unknownf4ac.unknown02);
    GfFieldGimmick::get()->unknownf4ac.unknown00 = false;
  }
  SCOM_LOADING::create(0, false);
  if (!mapjump.unknown101) {
    SCOM_FADE::create(0, 30, mm::Col4::zero);
    SCOM_FADE::create(1, 30, mm::Col4::zero);
    SCOM_FADE::create(2, 30, mm::Col4::zero);
  }
  if (GfFieldSound::get() != nullptr) {
    GfFieldSound::get()->setCategorySeFadeinForMapjump(1.0f);
  }
  if (mapjump.unknown104) {
    SCOM_FIELD_VOICE::createSkipTravel(callback.unknown04 == prevMap);
  }
  if (GfGameScene::get() != nullptr) {
    GfGameScene::get()->setPlayerCameraPause(false);
  }
  if (mapjump.unknown100) {
    GfGamePlayerCamera::resetCameraLoad();
  }
  GfEvent::unknown003(GEV_UNKNOWN_6, callback);
  GfEvent::unknown003(GEV_UNKNOWN_7, callback);
}

u32 GfReqCommand::reqDestroyGf() {
#line 756
  GfReqParam *param = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfReqParam;
  u32 handle = GfReqManager::addCommand(param, execDestroyGf);
  GfReqManager::terminateCommand();
  return handle;
}

void GfReqCommand::execDestroyGf(const GfReqParam *) {
  SCOM_FADE::create(1, 30, mm::Col4::black);
  GfSleep(30);
  RQ_SETUP_PARTY party;
  SCOM_DESTROY_PARTY_OBJ::create(party);
  while (GfGameParty::isExistObj()) {
    GfSleep(1);
  }
  GfObjManager *objManager = GfObjManager::get();
  if (objManager != nullptr) {
    for (int layer = 12; layer >= 0; layer--) {
      objManager->destroyLayerObj(layer);
      while (objManager->isExistLayerObj(layer)) {
        GfSleep(1);
      }
    }
    objManager = GfObjManager::get();
    if (objManager != nullptr) {
      objManager->destroyAllObj(false);
      while (objManager->isExistGfObj(false)) {
        GfSleep(1);
      }
    }
  }
}

u32 GfReqCommand::reqDebugPartyNum(u32) { return 0xffffffff; }

void GfReqCommand::execPartyNumForDebug(const GfReqParam *) {}

u32 GfReqCommand::reqDebugPartyInBlade(bool) { return 0xffffffff; }

void GfReqCommand::execPartyInBladeForDebug(const GfReqParam *) {}

} // namespace gf
