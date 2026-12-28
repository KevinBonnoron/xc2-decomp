#include "gf/game/gf_game_party.h"

#include "framework/navi/navi_util.h"
#include "fw/fw_coli_check.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_bdat_chrdr.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_manager.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_party.h"
#include "gf/data/gf_object_type.h"
#include "gf/event/gf_event.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_player_formation.h"
#include "gf/game/gf_game_scene.h"
#include "gf/game/gf_game_util.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/gf_allocator.h"
#include "gf/gf_pause.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/pc/gf_com_behavior_pc.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_append.h"
#include "gf/object/gf_init_param.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_command.h"
#include "gf/request/gf_req_scom.h"
#include "gf/request/gf_scom.h"
#include "gf/scom/gf_scom_obj.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/rtti.h"

namespace gf {

constexpr u32 MEMBER_UNKNOWN_10 = 10;        // Inferred role: party member max; original name unknown.
constexpr u32 READY_FRAME_UNKNOWN_2 = 2;     // Inferred role: ready frame member ok; original name unknown.
constexpr u32 READY_FRAME_UNKNOWN_100 = 100; // Inferred role: ready frame max; original name unknown.
constexpr int SLOT_UNKNOWN_3 = 3;            // Inferred role: slot hikari; original name unknown.
constexpr u32 BLADE_UNKNOWN_1012_2 = 1012;   // Inferred role: blade new game; original name unknown.
constexpr u32 BLADE_UNKNOWN_20 = 20;         // Inferred role: blade index list start; original name unknown.
constexpr u32 BLADE_UNKNOWN_422_2 = 422;     // Inferred role: blade index end; original name unknown.

static bool isReadyBlade(const GfObjAcc &objAcc, GF_OBJ_HANDLE *blade) {
  if (GfDataBlade::isDummyBlade(objAcc.getBladeId())) {
    return true;
  }

  if (objAcc.testFlag(OBJ_FLAG_UNKNOWN_8) && GfObjUtil::isLoading(blade)) {
    return true;
  }

  return GfGameObj::isValidGameObj(blade, true, nullptr) || GfGameObj::isEnterGameObj(blade);
}

static bool isInGameObj(GF_OBJ_HANDLE *handle) {
  if (!GfGameObj::isValidGameObj(handle, true, nullptr)) {
    return GfGameObj::isEnterGameObj(handle);
  }

  if (GfObjUtil::isTrinityBlade(handle)) {
    return true;
  }

  GfGamePlayerFormation *formation = GfGamePlayerFormation::get();
  u32 playerId = GfGameUtil::getFormationPlayerID(handle);
  if (playerId == PLAYER_ID_UNKNOWN_4294967295) {
    return false;
  }

  u32 followIndex = formation->unknown1a0[playerId].unknown00;
  return followIndex == PLAYER_ID_UNKNOWN_4294967295 || formation->unknown1a0[followIndex].m_playerHandle != unknown020;
}

static bool isUpdateDriver(const GfMemberInfo &member) {
  GfObjAcc objAcc(member.unknown00);
  return GfGameObj::isValidGameObj(member.unknown00, true, nullptr) || GfGameObj::isEnterGameObj(member.unknown00) || objAcc.isDestroy() || objAcc.isRebuild();
}

GfSelectBlade *GfSelectBlade::s_pThis;
static bool s_isHomuraSelected = true;

GfGameParty::GfGameParty(const GfSetupParam &param) : unknownf4(0), unknownf8(false), m_GF_OBJ_HANDLE(unknown020) {
  initialize(param);
  GfObjManager::addListener(this, OBJEVT_UNKNOWN_0);
}

void GfGameParty::initialize(const GfSetupParam &) {
  unknown108[0] = PARTYOBJ_STATE_UNKNOWN_0;
  unknown108[1] = PARTYOBJ_STATE_UNKNOWN_0;
  unknown108[2] = PARTYOBJ_STATE_UNKNOWN_0;
  unknownd0 = true;
}

GfGameParty::~GfGameParty() { GfObjManager::removeListener(this); }

void GfGameParty::build(const GfSetupParam &param) { new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfGameParty(param); }

void GfGameParty::destroy() {
  GfGameParty *party = get();
  party->finalize();
  delete party;
}

void GfGameParty::finalize() { unknownd0 = false; }

bool GfGameParty::isInitialized() {
  GfGameParty *party = get();
  if (party == nullptr) {
    return false;
  }

  return party->unknownd0;
}

void GfGameParty::update(const fw::UpdateInfo &info) { get()->updatePartyObjReady(info); }

void GfGameParty::updatePartyObjReady(const fw::UpdateInfo &) {
  checkPartyObjReady();
  bool isNotify = false;
  bool isMemberOK = false;
  if (unknownf4 == READY_FRAME_UNKNOWN_2 && !unknownf8) {
    isNotify = true;
    isMemberOK = true;
  } else if (unknownf8) {
    unknownf8 = false;
    unknownf4 = 0;
    isNotify = true;
  }

  if (isNotify) {
    GfEvent::callPartyMemberOK(isMemberOK);
  }

  if (unknownf4 > 0 && unknownf4 < READY_FRAME_UNKNOWN_100) {
    unknownf4++;
  }

  GF_OBJ_HANDLE *leader = GfGameManager::getPartyLeader();
  if (leader != unknown020 && m_GF_OBJ_HANDLE != leader) {
    m_GF_OBJ_HANDLE = leader;
    GfEvent::callChangeLeader(leader);
  }
}

u32 GfGameParty::getPartyId(GF_OBJ_HANDLE *handle) {
  if (handle != unknown020) {
    GfMemberInfo *member = &get()->unknown10[0];
    for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++, member++) {
      if (member->unknown00 == handle || member->unknown30 == handle) {
        return partyId;
      }

      int setBladeNum = GfDataDriver::getMaxSetBladeNum(GfDataParty::getPartyMember(partyId).m_driver);
      for (int slot = 0; slot < setBladeNum; slot++) {
        if (member->unknown08[slot] == handle) {
          return partyId;
        }

        GfWeapon *weapon = GfMountManager::getGfWeapon(member->unknown08[slot], GFATTACH_UNKNOWN_0);
        if (weapon == nullptr) {
          continue;
        }

        if (weapon->isExistHandle(handle)) {
          return partyId;
        }
      }
    }
  }

  return PARTY_UNKNOWN_4294967295;
}

u32 GfGameParty::getDriverBdatId(u32 partyId) {
  if (partyId == PARTY_UNKNOWN_4294967295) {
    return 0;
  }

  return GfDataParty::getPartyMember(partyId).m_driver;
}

u32 GfGameParty::getPartyId(u32 objectType, u32 id) {
  GfMemberInfo *member = &get()->unknown10[0];
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++, member++) {
    int setBladeNum = GfDataDriver::getMaxSetBladeNum(GfDataParty::getPartyMember(partyId).m_driver);
    if (objectType == OBJECT_TYPE_PC) {
      DataParamAcc paramAcc(member->unknown00);
      if (paramAcc.isValid() && paramAcc.getValidDriverId() == id) {
        return partyId;
      }
    }

    for (int slot = 0; slot < setBladeNum; slot++) {
      if (objectType == OBJECT_TYPE_BLADE) {
        DataParamAcc paramAcc(member->unknown08[slot]);
        if (paramAcc.isValid() && paramAcc.getValidBdatId() == id) {
          return partyId;
        }
      }

      if (objectType == OBJECT_TYPE_PC_WEAPON) {
        GfWeapon *weapon = GfMountManager::getGfWeapon(member->unknown08[slot], GFATTACH_UNKNOWN_0);
        for (u32 index = 0; index < HANDLE_UNKNOWN_10; index++) {
          DataParamAcc paramAcc(weapon->getCurrentHandles()[index]);
          if (paramAcc.isValid() && paramAcc.getValidBdatId() == id) {
            return partyId;
          }
        }
      }
    }
  }

  return PARTY_UNKNOWN_4294967295;
}

u32 GfGameParty::getPartyId(GF_MOUNT_HANDLE *mountHandle) {
  GfMemberInfo *member = &get()->unknown10[0];
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++, member++) {
    if (GfObjUtil::getMountHandle(member->unknown00, GFATTACH_UNKNOWN_0) == mountHandle) {
      return partyId;
    }

    int setBladeNum = GfDataDriver::getMaxSetBladeNum(GfDataParty::getPartyMember(partyId).m_driver);
    for (int slot = 0; slot < setBladeNum; slot++) {
      if (GfObjUtil::getMountHandle(member->unknown08[slot], GFATTACH_UNKNOWN_0) == mountHandle) {
        return partyId;
      }

      GfWeapon *weapon = GfMountManager::getGfWeapon(member->unknown08[slot], GFATTACH_UNKNOWN_0);
      for (u32 index = 0; index < HANDLE_UNKNOWN_10; index++) {
        if (GfObjUtil::getMountHandle(weapon->getCurrentHandles()[index], GFATTACH_UNKNOWN_0) == mountHandle) {
          return partyId;
        }
      }
    }
  }

  return PARTY_UNKNOWN_4294967295;
}

u32 GfGameParty::getPartyId(u32 hierarchy) { return getPartyId(getHandleByHierarchy(hierarchy)); }

GF_OBJ_HANDLE *GfGameParty::getHandleByHierarchy(u32 hierarchy) {
  if (hierarchy == 0 || get() == nullptr) {
    return unknown020;
  }

  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    unknown123 &partyMember = GfDataParty::getPartyMember(partyId);
    if (partyMember.m_hierarchyDriver == hierarchy) {
      return getHandleDriver(partyId);
    }

    if (partyMember.m_hierarchyBlade == hierarchy) {
      return getHandleBlade(partyId, -1);
    }
  }

  return unknown020;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: takes one step towards the formation slot, drops it onto the ground and tests the walk along the navigation mesh. User: unknown001 below (0x710032c3d0). Tried without it: the body in the loop
// with `next` declared inside and outside it, 197 instructions against 188.
static bool stepOnGround(const mm::Vec3 &current, const mm::Vec3 &step, mm::Vec3 &next) {
  fw::ColiCheckConfig config;
  config.unknown10 = 1;
  config.unknown00 = fw::ColiCheckConfig::FLAG_UNKNOWN_0 | fw::ColiCheckConfig::FLAG_UNKNOWN_3;
  config.unknown04 = 0x80000000;
  mm::Vec3 start;
  mm::Vec3 end;
  next = current + step;
  // Single-use local: the game computes the raised point before it stores the end of the line and stores the start after the result is built.
  mm::Vec3 above = next + mm::Vec3(0.0f, 0.5f, 0.0f);
  end = next;
  {
    fw::TColiCheckResult<256> result;
    start = above;
    if (!fw::ColiCheck::testLine(result, start, end, config)) {
      return false;
    }
    next = result.getPosition(0);
  }
  mm::Vec3 position;
  return fw::NaviUtil::testNaviStraightLine(position, current, next, 3.0f, 1.0f) == 2;
}

// Inferred role: places a party member on the ground between a position and its formation slot around it; original name unknown (0x710032c3d0).
static void unknown001(GF_OBJ_HANDLE *handle, const GfPartyPosInfo::unknown004 &info) {
  GfGamePlayerFormation *formation = GfGamePlayerFormation::get();
  GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
  if (setup == nullptr) {
    return;
  }
  fw::Transform transform;
  transform.unknown00 = info.unknown00;
  f32 angle = info.unknown10 * 0.5f;
  transform.unknown10.unknown001(angle);
  mm::Vec3 target;
  formation->calcTargetTransform(transform, GfGameUtil::getFormationPlayerID(handle), &target);
  mm::Vec3 step((target.x - transform.unknown00.x) * 0.05f, (target.y - transform.unknown00.y) * 0.05f, (target.z - transform.unknown00.z) * 0.05f);
  mm::Vec3 current = transform.unknown00;
  u32 i = 0;
  mm::Vec3 next;
  for (; i < 20; i++) {
    if (!stepOnGround(current, step, next)) {
      break;
    }
    current = next;
  }
  if (i < 20) {
    if (i == 0) {
      current = current - step * 0.1f;
    }
    mm::Vec3 rotation(0.0f, info.unknown10, 0.0f);
    setup->unknown20 = current;
    setup->unknown30 = rotation;
  } else {
    mm::Vec3 rotation(0.0f, info.unknown10, 0.0f);
    setup->unknown20 = transform.unknown00;
    setup->unknown30 = rotation;
  }
}

void GfGameParty::setupPartyPositionByPartyPosition(const GfPartyPosInfo &info) {
  u32 hierarchy = 1;
  for (const GfPartyPosInfo::unknown004 *pos = info.unknown00; pos != info.unknown00 + 6; pos++) {
    GF_OBJ_HANDLE *handle = getHandleByHierarchy(hierarchy);
    GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
    if (setup != nullptr) {
      if (!pos->unknown14) {
        unknown001(handle, info.unknown00[0]);
      } else {
        mm::Vec3 rotation(0.0f, pos->unknown10, 0.0f);
        setup->unknown20 = pos->unknown00;
        setup->unknown30 = rotation;
      }
    }
    hierarchy++;
  }
}

void GfGameParty::refreshPartyMemberPosition() {
  GfPartyPosInfo info;
  const mm::Vec3 &position = GfGameManager::getControlMoverPosition();
  f32 rotationY = GfGameManager::getControlMoverRotation().y;
  GfPartyPosInfo::unknown004 &first = info.unknown00[0];
  first.unknown00 = position;
  first.unknown10 = rotationY;
  first.unknown14 = true;
  u32 hierarchy = 1;
  for (const GfPartyPosInfo::unknown004 &pos : info.unknown00) {
    GF_OBJ_HANDLE *handle = getHandleByHierarchy(hierarchy);
    GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
    if (setup != nullptr) {
      if (!pos.unknown14) {
        unknown001(handle, first);
      } else {
        mm::Vec3 angle(0.0f, pos.unknown10, 0.0f);
        setup->unknown20 = pos.unknown00;
        setup->unknown30 = angle;
      }
      if (hierarchy > 1 && GfGameManager::getControlMover() != handle) {
        SCOM_OBJ_WARP_POS::create(handle, setup->unknown20, setup->unknown30, true);
      }
    }
    hierarchy++;
  }
}

GF_OBJ_HANDLE *GfGameParty::getHandleMover(u32 partyId) {
  if (partyId == 0) {
    return GfGameManager::getControlMover();
  }

  return getHandleDriver(partyId);
}

GF_OBJ_HANDLE *GfGameParty::getHandleDriver(u32 partyId) {
  GfGameParty *party = get();
  if (partyId == PARTY_UNKNOWN_4294967295 || party == nullptr) {
    return unknown020;
  }

  return party->unknown10[partyId].unknown00;
}

GF_OBJ_HANDLE *GfGameParty::getHandleDriverByBdatID(u32 driver) {
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    if (GfDataParty::getPartyMember(partyId).m_driver == driver) {
      return getHandleDriver(partyId);
    }
  }

  return unknown020;
}

GF_OBJ_HANDLE *GfGameParty::getHandleBlade(u32 partyId, int slot) {
  GfGameParty *party = get();
  if (partyId == PARTY_UNKNOWN_4294967295 || party == nullptr) {
    return unknown020;
  }

  if (slot < 0) {
    slot = GfDataDriver::getBladeSet(GfDataParty::getPartyMember(partyId).m_driver);
    if (slot < 0) {
      return unknown020;
    }
  }

  return party->unknown10[partyId].unknown08[slot];
}

GF_OBJ_HANDLE *GfGameParty::getHandleDriverByHierarchy(u32 hierarchy) {
  GF_OBJ_HANDLE *handle = getHandleByHierarchy(hierarchy);
  if (handle == unknown020) {
    return unknown020;
  }

  return getHandleDriver(getPartyId(handle));
}

u32 GfGameParty::getHierarchyByHandle(GF_OBJ_HANDLE *handle) {
  u32 partyId = getPartyId(handle);
  if (partyId == PARTY_UNKNOWN_4294967295) {
    return 0;
  }

  unknown123 &partyMember = GfDataParty::getPartyMember(partyId);
  if (getHandleDriver(partyId) == handle) {
    return partyMember.m_hierarchyDriver;
  }

  if (getHandleBlade(partyId, -1) == handle) {
    return partyMember.m_hierarchyBlade;
  }

  GfObjAcc objAcc(handle);
  u32 type = objAcc.getType();
  u32 hierarchy = partyMember.m_hierarchyBlade;
  if (type != OBJECT_TYPE_BLADE) {
    hierarchy = 0;
  }

  return hierarchy;
}

u32 GfGameParty::getHierarchyDriver(u32 partyId) { return GfDataParty::getPartyMember(partyId).m_hierarchyDriver; }

u32 GfGameParty::getHierarchyBlade(u32 partyId) { return GfDataParty::getPartyMember(partyId).m_hierarchyBlade; }

u32 GfGameParty::getPartyMemberNum() {
  GfDataManager::getDataGame();
  u32 memberNum = 0;
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    if (getDriverBdatId(partyId) == 0) {
      continue;
    }

    int bladeSet = GfDataDriver::getBladeSet(getDriverBdatId(partyId));
    memberNum += bladeSet >= 0 ? 2 : 1;
    int setBladeNum = GfDataDriver::getMaxSetBladeNum(getDriverBdatId(partyId));
    for (int slot = 0; slot < setBladeNum; slot++) {
      if (slot != bladeSet && getBladeBdatId(partyId, slot) != 0) {
        memberNum++;
      }
    }
  }

  return memberNum;
}

int GfGameParty::getBladeSetId(u32 partyId, int slot) {
  if (slot >= 0) {
    return slot;
  }

  return GfDataDriver::getBladeSet(getDriverBdatId(partyId));
}

u32 GfGameParty::getBladeBdatId(u32 partyId, int slot) {
  DataParamAcc paramAcc(OBJECT_TYPE_PC, getDriverBdatId(partyId), GIMMICK_TYPE_UNKNOWN_0);
  return paramAcc.getBlade(slot, false);
}

u32 GfGameParty::getHierarchyMax() {
  u32 hierarchyMax = 0;
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    unknown123 &partyMember = GfDataParty::getPartyMember(partyId);
    if (hierarchyMax < partyMember.m_hierarchyDriver) {
      hierarchyMax = partyMember.m_hierarchyDriver;
    }

    if (hierarchyMax < partyMember.m_hierarchyBlade) {
      hierarchyMax = partyMember.m_hierarchyBlade;
    }
  }

  return hierarchyMax;
}

GF_OBJ_HANDLE *GfGameParty::getHandleBladeByBdatID(u32 blade) {
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    if (getBladeBdatId(partyId, -1) == blade) {
      return getHandleBlade(partyId, -1);
    }
  }

  return unknown020;
}

GfWeapon *GfGameParty::getHandleWeapon(u32 partyId, int slot) { return GfMountManager::getGfWeapon(getHandleBlade(partyId, getBladeSetId(partyId, slot)), GFATTACH_UNKNOWN_0); }

void GfGameParty::destroyHandleWeapon(u32 partyId, int slot) {
  GfWeapon *weapon = GfMountManager::getGfWeapon(getHandleBlade(partyId, getBladeSetId(partyId, slot)), GFATTACH_UNKNOWN_0);
  if (weapon == nullptr) {
    return;
  }

  weapon->unknowna8 = true;
  for (u32 index = 0; index < HANDLE_UNKNOWN_10; index++) {
    GfObjUtil::destroy(weapon->getCurrentHandles()[index]);
    weapon->getCurrentHandles()[index] = unknown020;
  }

  weapon->unknowna8 = false;
  for (u32 index = 0; index < HANDLE_UNKNOWN_10; index++) {
    GfObjUtil::destroy(weapon->getCurrentHandles()[index]);
    weapon->getCurrentHandles()[index] = unknown020;
  }
}

GF_MOUNT_HANDLE *GfGameParty::getMountHandle(u32 partyId, int slot) {
  GfObjAcc objAcc(getHandleBlade(partyId, slot));
  return objAcc.getMountHandle(GFATTACH_UNKNOWN_0);
}

bool GfGameParty::isExistObj() {
  GfGameParty *party = get();
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    GF_OBJ_HANDLE *driver = party->unknown10[partyId].unknown00;
    if (driver != unknown020) {
      GfObjAcc objAcc(driver);
      if (objAcc.isDestroy()) {
        return true;
      }
    }

    int bladeSet = GfDataDriver::getBladeSet(GfDataParty::getPartyMember(partyId).m_driver);
    if (bladeSet >= 0) {
      GF_OBJ_HANDLE *blade = party->unknown10[partyId].unknown08[bladeSet];
      if (blade != unknown020) {
        GfObjAcc objAcc(blade);
        if (objAcc.isDestroy()) {
          return true;
        }
      }
    }
  }

  return false;
}

bool GfGameParty::isMemberEmpty() { return GfDataParty::empty(); }

bool GfGameParty::isReadyObj() {
  if (GfReqSmallCom::isExistCommand(SCOM_TYPE_CREATE_PARTY_OBJ)) {
    return false;
  }

  if (GfDataParty::empty()) {
    return true;
  }

  GfMemberInfo *member = &get()->unknown10[0];
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++, member++) {
    if (member->unknown00 != unknown020 && !GfGameObj::isValidGameObj(member->unknown00, true, nullptr) && !GfGameObj::isEnterGameObj(member->unknown00)) {
      return false;
    }

    int setBladeNum = GfDataDriver::getMaxSetBladeNum(GfDataParty::getPartyMember(partyId).m_driver);
    for (int slot = 0; slot < setBladeNum; slot++) {
      if (member->unknown08[slot] == unknown020) {
        continue;
      }

      GfObjAcc objAcc(member->unknown08[slot]);
      if (GfDataBlade::isDummyBlade(objAcc.getBladeId())) {
        continue;
      }

      if (objAcc.testFlag(OBJ_FLAG_UNKNOWN_8) && GfObjUtil::isLoading(member->unknown08[slot])) {
        continue;
      }

      if (!GfGameObj::isValidGameObj(member->unknown08[slot], true, nullptr) && !GfGameObj::isEnterGameObj(member->unknown08[slot])) {
        return false;
      }
    }
  }

  return GfGameManager::getControlMover() != unknown020;
}

bool GfGameParty::isReadyAllObjDisplay(bool isCheckLeader) {
  if (GfReqSmallCom::isExistCommand(SCOM_TYPE_CREATE_PARTY_OBJ) || GfDataParty::empty()) {
    return false;
  }

  u32 objNum = 0;
  GfMemberInfo *member = &unknown10[0];
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++, member++) {
    if (member->unknown00 != unknown020) {
      objNum++;
      if (!GfGameObj::isValidGameObj(member->unknown00, true, nullptr) && !GfGameObj::isEnterGameObj(member->unknown00)) {
        return false;
      }
    }

    DataParamAcc paramAcc(member->unknown00);
    int bladeSet = paramAcc.getBladeSet(false);
    if (bladeSet < 0) {
      continue;
    }

    GF_OBJ_HANDLE *blade = member->unknown08[bladeSet];
    if (blade != unknown020) {
      objNum++;
      GfObjAcc objAcc(blade);
      if (!isReadyBlade(objAcc, blade)) {
        return false;
      }
    }
  }

  if (objNum == 0) {
    return false;
  }

  if (isCheckLeader && GfGameManager::getPartyLeader() == unknown020) {
    return false;
  }

  return true;
}

void GfGameParty::setPartyObjState(u32 partyId, PARTYOBJ_STATE state) {
  PARTYOBJ_STATE oldState = unknown108[partyId];
  if (oldState == state) {
    return;
  }

  unknown108[partyId] = state;
  if (state == PARTYOBJ_STATE_UNKNOWN_2) {
    GfEvent::callPartyIDMemberOK(true, partyId);
  } else if (oldState == PARTYOBJ_STATE_UNKNOWN_2) {
    GfEvent::callPartyIDMemberOK(false, partyId);
  }
}

void GfGameParty::listenerGfObj(OBJEVT event, GF_OBJ_HANDLE *handle, u32 objectType) {
  if (objectType != OBJECT_TYPE_PC && objectType != OBJECT_TYPE_BLADE && objectType != OBJECT_TYPE_PC_WEAPON) {
    return;
  }

  switch (event) {
  case OBJEVT_UNKNOWN_1:
    entryHandle(handle, objectType);
    break;
  case OBJEVT_UNKNOWN_2:
    if (GfPause::isPause(PAUSE_BIT_UNKNOWN_0) && getHandleByHierarchy(1) == handle) {
      GfGameScene *scene = GfGameScene::get();
      if (scene != nullptr) {
        scene->setCameraAvtivateOneTime();
      }
    }
    break;
  case OBJEVT_UNKNOWN_3:
    destroyedObject(handle);
    break;
  case OBJEVT_UNKNOWN_4:
    removeHandle(handle);
    break;
  default:
    break;
  }
}

void GfGameParty::entryHandle(GF_OBJ_HANDLE *handle, u32 objectType) {
  switch (objectType) {
  case OBJECT_TYPE_PC: {
    GfObjSetupDriver *setup = mm::mtl::dynamicCast<GfObjSetupDriver>(GfObjManager::getObjInfo(handle)->unknown30);
    if (setup->unknown14 != PARTY_UNKNOWN_4294967295) {
      unknown10[setup->unknown14].unknown00 = handle;
    }
    break;
  }
  case OBJECT_TYPE_BLADE: {
    GfObjSetupBlade *setup = mm::mtl::dynamicCast<GfObjSetupBlade>(GfObjManager::getObjInfo(handle)->unknown30);
    if (setup->unknown14 == PARTY_UNKNOWN_4294967295) {
      break;
    }

    int slot = getBladeSetId(setup->unknown14, setup->unknown6c);
    GfMemberInfo &member = unknown10[setup->unknown14];
    if (GfObjUtil::isTrinityBlade(handle)) {
      member.unknown30 = handle;
    } else {
      member.unknown08[slot] = handle;
    }
    break;
  }
  case OBJECT_TYPE_PC_WEAPON: {
    GfObjSetupWeapon *setup = mm::mtl::dynamicCast<GfObjSetupWeapon>(GfObjManager::getObjInfo(handle)->unknown30);
    if (setup->unknown14 == PARTY_UNKNOWN_4294967295) {
      break;
    }

    int slot = getBladeSetId(setup->unknown14, setup->unknown6c);
    GfWeapon *weapon = GfMountManager::getGfWeapon(getHandleBlade(setup->unknown14, slot), GFATTACH_UNKNOWN_0);
    GfAppend *append = GfObjUtil::getAppend(handle, GFATTACH_UNKNOWN_0);
    if (append != nullptr && setup->unknown14 != PARTY_UNKNOWN_4294967295) {
      u16 index = append->getMountIndex();
      weapon->getCurrentHandles()[index] = handle;
    }
    break;
  }
  }
}

void GfGameParty::destroyedObject(GF_OBJ_HANDLE *handle) {
  switch (GfObjUtil::getObjType(handle)) {
  case OBJECT_TYPE_PC:
    destroyObjDriver(handle);
    break;
  case OBJECT_TYPE_BLADE:
    destroyObjBlade(handle);
    break;
  }

  if (m_GF_OBJ_HANDLE == handle) {
    m_GF_OBJ_HANDLE = unknown020;
  }

  setPartyStateForDestroyObj(handle);
}

void GfGameParty::removeHandle(GF_OBJ_HANDLE *handle) {
  switch (GfObjUtil::getObjType(handle)) {
  case OBJECT_TYPE_PC: {
    GfObjSetupDriver *setup = mm::mtl::dynamicCast<GfObjSetupDriver>(GfObjManager::getObjInfo(handle)->unknown30);
    if (setup->unknown14 != PARTY_UNKNOWN_4294967295) {
      unknown10[setup->unknown14].unknown00 = unknown020;
    }
    break;
  }
  case OBJECT_TYPE_BLADE: {
    GfObjSetupBlade *setup = mm::mtl::dynamicCast<GfObjSetupBlade>(GfObjManager::getObjInfo(handle)->unknown30);
    if (setup->unknown14 == PARTY_UNKNOWN_4294967295) {
      break;
    }

    GfMemberInfo &member = unknown10[setup->unknown14];
    if (GfObjUtil::isTrinityBlade(handle)) {
      member.unknown30 = unknown020;
    } else {
      member.unknown08[getBladeSetId(setup->unknown14, setup->unknown6c)] = unknown020;
    }
    break;
  }
  case OBJECT_TYPE_PC_WEAPON: {
    GfObjSetupWeapon *setup = mm::mtl::dynamicCast<GfObjSetupWeapon>(GfObjManager::getObjInfo(handle)->unknown30);
    if (setup->unknown14 == PARTY_UNKNOWN_4294967295) {
      break;
    }

    int slot = getBladeSetId(setup->unknown14, setup->unknown6c);
    GfWeapon *weapon = GfMountManager::getGfWeapon(getHandleBlade(setup->unknown14, slot), GFATTACH_UNKNOWN_0);
    if (weapon == nullptr) {
      break;
    }

    GfAppend *append = GfObjUtil::getAppend(handle, GFATTACH_UNKNOWN_0);
    if (append != nullptr) {
      u16 index = append->getMountIndex();
      weapon->getCurrentHandles()[index] = unknown020;
    }
    break;
  }
  }
}

void GfGameParty::gevGameObjEnter(GF_OBJ_HANDLE *handle) {
  GfGameParty *party = get();
  switch (GfObjUtil::getObjType(handle)) {
  case OBJECT_TYPE_PC:
    party->buildObjDriver(handle);
    break;
  case OBJECT_TYPE_BLADE:
    party->buildObjBlade(handle);
    break;
  case OBJECT_TYPE_PC_WEAPON:
    party->buildObjWeapon(handle);
    break;
  }

  if (GfObjUtil::getObjType(handle) == OBJECT_TYPE_PC && GfObjUtil::getObjSetup(handle)->unknown1c == unknown030_1) {
    GfEvent::callPartyDriver(handle, GfObjUtil::getObjSetup(handle)->unknown14, true);
  }
}

void GfGameParty::createdObject(GF_OBJ_HANDLE *handle) {
  switch (GfObjUtil::getObjType(handle)) {
  case OBJECT_TYPE_PC:
    buildObjDriver(handle);
    break;
  case OBJECT_TYPE_BLADE:
    buildObjBlade(handle);
    break;
  case OBJECT_TYPE_PC_WEAPON:
    buildObjWeapon(handle);
    break;
  }
}

void GfGameParty::gevGameObjLeave(GF_OBJ_HANDLE *handle) {
  if (GfObjUtil::getObjType(handle) == OBJECT_TYPE_PC && GfObjUtil::getObjSetup(handle)->unknown1c == unknown030_1) {
    GfEvent::callPartyDriver(handle, GfObjUtil::getObjSetup(handle)->unknown14, false);
  }
}

void GfGameParty::gevPartyIDMemberOK(bool isOK, u32 partyId) {
  if (isOK) {
    GfGameScene *scene = GfGameScene::get();
    if (scene != nullptr) {
      scene->setRideOn(partyId);
    }
  }
}

void GfGameParty::setupBattleStart(u32 partyId) {
  DataParamAcc paramAcc(getHandleDriver(partyId));
  GfSelectBlade::s_pThis->unknown14[partyId] = paramAcc.getBladeSet(false);
}

void GfSelectBlade::setupBattleStart(u32 partyId) {
  DataParamAcc paramAcc(GfGameParty::getHandleDriver(partyId));
  s_pThis->unknown14[partyId] = paramAcc.getBladeSet(false);
}

void GfGameParty::buildObjDriver(GF_OBJ_HANDLE *handle) {
  GfObjSetupDriver *setup = mm::mtl::dynamicCast<GfObjSetupDriver>(GfObjManager::getObjInfo(handle)->unknown30);
  if (setup->unknown14 != PARTY_UNKNOWN_4294967295 && unknown10[setup->unknown14].unknown00 == unknown020) {
    unknown10[setup->unknown14].unknown00 = handle;
  }
}

void GfGameParty::buildObjBlade(GF_OBJ_HANDLE *handle) {
  GfObjSetupBlade *setup = mm::mtl::dynamicCast<GfObjSetupBlade>(GfObjManager::getObjInfo(handle)->unknown30);
  if (setup->unknown14 == PARTY_UNKNOWN_4294967295) {
    return;
  }

  int slot = getBladeSetId(setup->unknown14, setup->unknown6c);
  GfMemberInfo &member = unknown10[setup->unknown14];
  if (GfObjUtil::isTrinityBlade(handle)) {
    if (member.unknown30 == unknown020) {
      member.unknown30 = unknown020;
    }
  } else if (member.unknown08[slot] == unknown020) {
    member.unknown08[slot] = handle;
  }
}

void GfGameParty::buildObjWeapon(GF_OBJ_HANDLE *handle) {
  GfObjSetupWeapon *setup = mm::mtl::dynamicCast<GfObjSetupWeapon>(GfObjManager::getObjInfo(handle)->unknown30);
  if (setup->unknown14 == PARTY_UNKNOWN_4294967295) {
    return;
  }

  GfWeapon *weapon = GfMountManager::getGfWeapon(handle, GFATTACH_UNKNOWN_0);
  GfAppend *append = GfObjUtil::getAppend(handle, GFATTACH_UNKNOWN_0);
  if (weapon == nullptr || append == nullptr) {
    return;
  }

  if (weapon->getHandle(setup->unknown78, append->getMountIndex()) == unknown020) {
    u16 index = append->getMountIndex();
    weapon->getCurrentHandles()[index] = handle;
  }
}

void GfGameParty::destroyObjDriver(GF_OBJ_HANDLE *handle) { mm::mtl::dynamicCast<GfObjSetupDriver>(GfObjManager::getObjInfo(handle)->unknown30); }

void GfGameParty::destroyObjBlade(GF_OBJ_HANDLE *handle) {
  GfObjSetupBlade *setup = mm::mtl::dynamicCast<GfObjSetupBlade>(GfObjManager::getObjInfo(handle)->unknown30);
  if (setup->unknown14 == PARTY_UNKNOWN_4294967295) {
    return;
  }

  getBladeSetId(setup->unknown14, setup->unknown6c);
  GfObjUtil::isTrinityBlade(handle);
}

void GfGameParty::setPartyStateForDestroyObj(GF_OBJ_HANDLE *handle) {
  GfObjAcc objAcc(handle);
  u32 partyId = objAcc.getPartyID();
  if (partyId != PARTY_UNKNOWN_4294967295) {
    setPartyObjState(partyId, PARTYOBJ_STATE_UNKNOWN_0);
  }
}

void GfGameParty::checkPartyObjReady() {
  if (unknownf4 != 0) {
    if (!isReadyAllObjDisplay(false)) {
      unknownf8 = true;
    }
  } else if (isReadyAllObjDisplay(true)) {
    unknownf4 = 1;
  }

  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    if (unknown10[partyId].unknown00 == unknown020) {
      setPartyObjState(partyId, PARTYOBJ_STATE_UNKNOWN_0);
      continue;
    }

    if (!isUpdateDriver(unknown10[partyId])) {
      setPartyObjState(partyId, PARTYOBJ_STATE_UNKNOWN_1);
      continue;
    }

    DataParamAcc paramAcc(unknown10[partyId].unknown00);
    int bladeSet = paramAcc.getBladeSet(false);
    if (bladeSet < 0) {
      setPartyObjState(partyId, PARTYOBJ_STATE_UNKNOWN_2);
      continue;
    }

    GF_OBJ_HANDLE *blade = unknown10[partyId].unknown08[bladeSet];
    if (blade == unknown020) {
      continue;
    }

    GfObjAcc objAcc(blade);
    if (GfDataBlade::isDummyBlade(objAcc.getBladeId())) {
      setPartyObjState(partyId, PARTYOBJ_STATE_UNKNOWN_2);
    } else if (objAcc.testFlag(OBJ_FLAG_UNKNOWN_8) && GfObjUtil::isLoading(blade)) {
      setPartyObjState(partyId, PARTYOBJ_STATE_UNKNOWN_1);
    } else if (GfGameObj::isValidGameObj(blade, true, nullptr) || GfGameObj::isEnterGameObj(blade) || objAcc.isDestroy() || objAcc.isRebuild()) {
      if (paramAcc.getHp() != 0) {
        setPartyObjState(partyId, PARTYOBJ_STATE_UNKNOWN_2);
      } else {
        setPartyObjState(partyId, PARTYOBJ_STATE_UNKNOWN_1);
      }
    } else {
      setPartyObjState(partyId, PARTYOBJ_STATE_UNKNOWN_1);
    }
  }
}

u32 GfGameParty::isExistDriver(u32 driver) {
  GfGameParty *party = get();
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    GF_OBJ_HANDLE *handle = party->unknown10[partyId].unknown00;
    if (handle != unknown020) {
      GfObjAcc objAcc(handle);
      if (objAcc.getDriverId() == driver) {
        return partyId + 1;
      }
    }
  }

  return 0;
}

// Ruling 8 (P4): walks the party like isExistObj and isExistDriver, written out again. A file-local template taking the inner check (a lambda over the member and
// the party id, the loop returning partyId + 1) does not match any of the three: isExistObj 90 instructions against the game's 80 (0x710032857c), isExistDriver 33
// against 46 (0x7100329838) and isExistBlade 116 against 139 (0x71003298f0); the last two already differ in the stack frame of the first instruction.
bool GfGameParty::isExistBlade(u32 blade) {
  if (blade == 0) {
    return false;
  }

  GfGameParty *party = get();
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    GF_OBJ_HANDLE *driver = party->unknown10[partyId].unknown00;
    if (driver != unknown020) {
      DataParamAcc paramAcc(driver);
      int setBladeNum = GfDataDriver::getMaxSetBladeNum(paramAcc.getValidDriverId());
      for (int slot = 0; slot < setBladeNum; slot++) {
        if (paramAcc.getBlade(slot, false) == blade) {
          return true;
        }
      }
    }
  }

  return false;
}

u32 GfGameParty::getPartySetBladeNum() {
  u32 bladeNum = 0;
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    GF_OBJ_HANDLE *driver = getHandleDriver(partyId);
    if (driver == unknown020) {
      continue;
    }

    DataParamAcc paramAcc(driver);
    int setBladeNum = GfDataDriver::getMaxSetBladeNum(paramAcc.getValidDriverId());
    for (int slot = 0; slot < setBladeNum; slot++) {
      u32 blade = paramAcc.getBlade(slot, false);
      if (blade != 0) {
        bladeNum++;
      }
    }
  }

  return bladeNum;
}

u32 GfGameParty::getPartySetBlade(u32 index) {
  u32 bladeIndex = 0;
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    GF_OBJ_HANDLE *driver = getHandleDriver(partyId);
    if (driver == unknown020) {
      continue;
    }

    DataParamAcc paramAcc(driver);
    int setBladeNum = GfDataDriver::getMaxSetBladeNum(paramAcc.getValidDriverId());
    for (int slot = 0; slot < setBladeNum; slot++) {
      u32 blade = paramAcc.getBlade(slot, false);
      if (blade != 0) {
        if (bladeIndex == index) {
          return blade;
        }
        bladeIndex++;
      }
    }
  }

  return 0;
}

void GfGameParty::getCurrentPartyInfo(RQ_SETUP_PARTY &info) {
  for (u32 partyId = 0; partyId < MEMBER_UNKNOWN_10; partyId++) {
    RQ_SETUP_PARTY::Member &member = info.unknown00[partyId];
    member.unknown00 = GfDataParty::getPartyMember(partyId).m_driver;
    member.unknown04 = GfDataDriver::getBladeSet(GfDataParty::getPartyMember(partyId).m_driver);
    int setBladeNum = GfDataDriver::getMaxSetBladeNum(member.unknown00);
    for (int slot = 0; slot < setBladeNum; slot++) {
      member.unknown08[slot] = getBladeBdatId(partyId, slot);
    }
  }

  unknown124 *dataParty = GfDataParty::getSDataParty();
  info.unknownc8 = dataParty->unknown3c;
  info.unknownd0 = dataParty->unknown44;
  info.unknowncc = dataParty->m_leaderBdatID;
  info.unknownd4 = dataParty->unknown48;
}

void GfGameParty::getCurrentPartyInfo(RQ_SETUP_PARTY_DRIVER &info) {
  for (u32 partyId = 0; partyId < MEMBER_UNKNOWN_10; partyId++) {
    info.unknown00[partyId] = GfDataParty::getPartyMember(partyId).m_driver;
  }

  info.unknown14 = GfDataParty::getSDataParty()->m_leaderBdatID;
}

u16 GfGameParty::getPartyGauge() { return GfDataParty::getSDataParty()->m_partyGauge; }

void GfGameParty::setPartyGauge(u16 partyGauge) { GfDataParty::getSDataParty()->m_partyGauge = partyGauge; }

void GfGameParty::gevChangeBlade(GF_OBJ_HANDLE *handle, int, int) {
  u32 partyId = getPartyId(handle);
  if (partyId == PARTY_UNKNOWN_4294967295) {
    return;
  }

  GF_OBJ_HANDLE *driver = getHandleDriver(partyId);
  if (driver == unknown020) {
    return;
  }

  OPTMNT mountType = GfMountManager::getMountType(driver, GFATTACH_UNKNOWN_0);
  GfMountManager::removeMountHandle(driver, GFATTACH_UNKNOWN_0);
  GfMountManager::addMountHandle(GfObjUtil::getMountHandle(getHandleBlade(partyId, -1), GFATTACH_UNKNOWN_0), driver);
  GfMountManager::setMountType(driver, GFATTACH_UNKNOWN_0, mountType);
}

void GfGameParty::setPartyLeader(GF_OBJ_HANDLE *handle) {
  unknown124 *dataParty = GfDataParty::getSDataParty();
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    GF_OBJ_HANDLE *driver = getHandleDriver(partyId);
    GF_OBJ_HANDLE *blade = getHandleBlade(partyId, -1);
    if (driver == handle || blade == handle) {
      DataParamAcc paramAcc(handle);
      dataParty->m_leaderBdatID = paramAcc.getObjType() == OBJECT_TYPE_PC ? paramAcc.getValidDriverId() : paramAcc.getValidBdatId();
      dataParty->unknown3c = paramAcc.getObjType();
      recalcHierarchy();
      GfEvent::callPartyChange();
      return;
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: checks the new leader and returns its kind (-1 not usable, 1 blade, 0 otherwise). User: GfGameParty::setPartyLeader(u32, u32) (0x710032a8a4, 158 instructions). Forms tried: the tests in the
// function (if chain, switch, negated tests: 156, 3 wrong targets) and 14 bool or two-state forms of the helper (157 to 159).
static inline int getLeaderKind(u32 objectType, u32 id) {
  if (id == 0) {
    return -1;
  }
  if (objectType == OBJECT_TYPE_PC) {
    if (!GfGameParty::isExistDriver(id)) {
      return -1;
    }
  } else if (objectType == OBJECT_TYPE_BLADE) {
    if (!GfGameParty::isExistBlade(id)) {
      return -1;
    }
    return 1;
  }
  return 0;
}

bool GfGameParty::setPartyLeader(u32 objectType, u32 id) {
  int kind = getLeaderKind(objectType, id);
  if (kind < 0) {
    return false;
  }
  bool isBlade = kind == 1;

  GfDataManager::getDataGame();
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    unknown123 &partyMember = GfDataParty::getPartyMember(partyId);
    if (objectType == OBJECT_TYPE_PC && partyMember.m_driver == id) {
      setPartyLeader(getHandleDriver(partyId));
      return false;
    } else if (isBlade) {
      u32 driver = partyMember.m_driver;
      u32 currentBlade = getBladeBdatId(partyId, -1);
      if (currentBlade == id) {
        setPartyLeader(getHandleBlade(partyId, -1));
        return false;
      }

      int setBladeNum = GfDataDriver::getMaxSetBladeNum(driver);
      for (int slot = 0; slot < setBladeNum; slot++) {
        u32 blade = getBladeBdatId(partyId, slot);
        if (blade == currentBlade || blade != id) {
          continue;
        }

        if (GfPlayFactory::createResetBladeForBladeSwitch(partyId, slot)) {
          SCOM_PARTY_LEADER::create(objectType, id);
          return true;
        }
      }
    }
  }

  return false;
}

void GfGameParty::recalcHierarchy() {
  unknown124 *dataParty = GfDataParty::getSDataParty();
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    unknown123 &partyMember = GfDataParty::getPartyMember(partyId);
    partyMember.m_hierarchyDriver = 0;
    partyMember.m_hierarchyBlade = 0;
  }

  u32 leaderPartyId = 0;
  switch (dataParty->unknown3c) {
  case OBJECT_TYPE_PC:
    for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
      unknown123 &partyMember = GfDataParty::getPartyMember(partyId);
      if (getDriverBdatId(partyId) == dataParty->m_leaderBdatID) {
        partyMember.m_hierarchyDriver = 1;
        leaderPartyId = partyId;
        break;
      }
    }
    break;
  case OBJECT_TYPE_BLADE:
    for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
      unknown123 &partyMember = GfDataParty::getPartyMember(partyId);
      if (getBladeSetId(partyId, -1) >= 0 && getBladeBdatId(partyId, -1) == dataParty->m_leaderBdatID) {
        partyMember.m_hierarchyBlade = 1;
        leaderPartyId = partyId;
        break;
      }
    }
    break;
  default:
    for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
      if (getDriverBdatId(partyId) != 0) {
        dataParty->unknown3c = OBJECT_TYPE_PC;
        dataParty->m_leaderBdatID = getDriverBdatId(partyId);
        for (u32 hierarchyPartyId = 0; hierarchyPartyId < PARTY_UNKNOWN_3; hierarchyPartyId++) {
          unknown123 &partyMember = GfDataParty::getPartyMember(hierarchyPartyId);
          if (partyMember.m_hierarchyDriver == 0) {
            partyMember.m_hierarchyDriver = 1;
            leaderPartyId = hierarchyPartyId;
            break;
          }
        }
        break;
      }
    }
    break;
  }

  u32 hierarchy = 1;
  unknown123 &leaderMember = GfDataParty::getPartyMember(leaderPartyId);
  if (leaderMember.m_driver != 0) {
    if (leaderMember.m_hierarchyDriver == 0) {
      if (leaderMember.m_hierarchyBlade == 0) {
        DataParamAcc paramAcc(OBJECT_TYPE_PC, leaderMember.m_driver, GIMMICK_TYPE_UNKNOWN_0);
        if (paramAcc.isScenarioMask()) {
          leaderMember.m_hierarchyBlade = 2;
          leaderMember.m_hierarchyDriver = 3;
        } else {
          leaderMember.m_hierarchyDriver = 2;
          leaderMember.m_hierarchyBlade = 3;
        }
        hierarchy = 3;
      } else {
        hierarchy = 2;
        leaderMember.m_hierarchyDriver = hierarchy;
      }
    } else if (leaderMember.m_hierarchyBlade == 0) {
      hierarchy = 2;
      leaderMember.m_hierarchyBlade = hierarchy;
    }
  }

  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    unknown123 &partyMember = GfDataParty::getPartyMember(partyId);
    if (partyMember.m_driver == 0) {
      continue;
    }

    if (partyMember.m_hierarchyDriver == 0) {
      if (partyMember.m_hierarchyBlade == 0) {
        DataParamAcc paramAcc(OBJECT_TYPE_PC, partyMember.m_driver, GIMMICK_TYPE_UNKNOWN_0);
        if (paramAcc.isScenarioMask()) {
          partyMember.m_hierarchyBlade = hierarchy + 1;
          partyMember.m_hierarchyDriver = hierarchy + 2;
        } else {
          partyMember.m_hierarchyDriver = hierarchy + 1;
          partyMember.m_hierarchyBlade = hierarchy + 2;
        }
        hierarchy += 2;
      } else {
        partyMember.m_hierarchyDriver = ++hierarchy;
      }
    } else if (partyMember.m_hierarchyBlade == 0) {
      partyMember.m_hierarchyBlade = ++hierarchy;
    }
  }
}

void GfGameParty::createPartyStatusProperty(u32 partyId, u32, u32 hp) {
  GfGameParty *party = get();
  if (party == nullptr) {
    return;
  }

  party->unknown10[partyId].unknown38 = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfStatusProperty(hp);
}

GfStatusProperty *GfGameParty::getPartyStatusProperty(u32 partyId) {
  GfGameParty *party = get();
  if (party == nullptr) {
    return nullptr;
  }

  return party->unknown10[partyId].unknown38.get();
}

// Inferred role: unsets the blades of the old party member that the new request does not keep for the same driver; original name unknown.
static inline void unknown004(const RQ_SETUP_PARTY::Member &old, const RQ_SETUP_PARTY::Member &member) {
  if (old.unknown00 != 0) {
    int setBladeNum = GfDataDriver::getMaxSetBladeNum(old.unknown00);
    for (int slot = 0; slot < setBladeNum; slot++) {
      u32 blade = old.unknown08[slot];
      if (blade != 0 && (member.unknown08[slot] != blade || member.unknown00 != old.unknown00)) {
        GfDataDriver::unsetBlade(blade);
      }
    }
  }
}

void GfGameParty::setupRequestData(const RQ_SETUP_PARTY &info) {
  RQ_SETUP_PARTY request = info;
  request.replaceActBlade();
  {
    RQ_SETUP_PARTY_DRIVER current = {};
    getCurrentPartyInfo(current);
    for (u32 driver = DRIVER_UNKNOWN_1; driver < 10; driver++) {
      u32 newState = 0;
      u32 oldState = 0;
      for (u32 index = 0; index < 10; index++) {
        if (request.unknown00[index].unknown00 == driver) {
          newState = index < 3 ? 1 : 2;
        }
        if (current.unknown00[index] == driver) {
          oldState = index < 3 ? 1 : 2;
        }
      }
      if (oldState != newState) {
        if (oldState == 1 && newState == 0) {
          GfDataDriver::setActivateUnuse(driver);
        } else if (oldState == 1 && newState == 2) {
          GfDataDriver::setActivateReserver(driver, PARTY_UNKNOWN_4294967295);
        }
      }
    }
  }
  for (u32 index = 0; index < 10; index++) {
    u32 driver = request.unknown00[index].unknown00;
    if (driver != 0) {
      if (index < 3) {
        GfDataDriver::setActivateParty(driver, index);
      } else {
        GfDataDriver::setActivateReserver(driver, index);
      }
    }
  }
  unknown124 *dataParty = GfDataParty::getSDataParty();
  dataParty->m_leaderBdatID = request.unknowncc;
  dataParty->unknown48 = request.unknownd4;
  dataParty->unknown3c = request.unknownc8;
  dataParty->unknown44 = request.unknownc8;
  if (dataParty->m_leaderBdatID == 0) {
    for (u32 index = 0; index < 3; index++) {
      if (request.unknown00[index].unknown00 != 0) {
        dataParty->unknown3c = OBJECT_TYPE_PC;
        dataParty->m_leaderBdatID = request.unknown00[index].unknown00;
        break;
      }
    }
  }
  RQ_SETUP_PARTY current;
  getCurrentPartyInfo(current);
  bool isHikari = GfDataBlade::isHikariCurrent();
  for (u32 index = 0; index < 10; index++) {
    unknown004(current.unknown00[index], request.unknown00[index]);
  }
  for (u32 index = 0; index < 10; index++) {
    RQ_SETUP_PARTY::Member &member = request.unknown00[index];
    if (member.unknown00 != 0) {
      int setBladeNum = GfDataDriver::getMaxSetBladeNum(current.unknown00[index].unknown00);
      for (int slot = 0; slot < setBladeNum; slot++) {
        u32 blade = member.unknown08[slot];
        if (blade != 0) {
          if (GfDataBlade::isActivateUnuse(blade)) {
            GfGameUtil::execActivateReserverForBlade(blade);
            GfDataBlade::setActivateDriver(blade, slot, member.unknown00, 0);
          }
          if (!GfGameManager::isScenarioGame()) {
            u32 setDriver = GfDataBlade::getSetDriver(blade);
            if (setDriver != 0 && member.unknown00 != setDriver) {
              GfDataDriver::unsetBlade(blade);
            }
          }
          GfDataDriver::setBlade(member.unknown00, blade, slot);
        }
      }
      DataParamAcc paramAcc(OBJECT_TYPE_PC, member.unknown00, GIMMICK_TYPE_UNKNOWN_0);
      paramAcc.setBladeSet(member.unknown04);
    }
  }
  if (dataParty->unknown3c == OBJECT_TYPE_BLADE) {
    DataParamAcc paramAcc(OBJECT_TYPE_PC, request.unknown00[0].unknown00, GIMMICK_TYPE_UNKNOWN_0);
    if (paramAcc.getBlade(-1, false) != dataParty->m_leaderBdatID) {
      paramAcc.setBladeSet(GfDataBlade::getDriverSetID(dataParty->m_leaderBdatID));
    }
  }
  if (isHikari != GfDataBlade::isHikariCurrent() && GfDataDriver::getSetIdByBlade(DRIVER_UNKNOWN_1, BLADE_HOMURA) >= 0 && GfDataDriver::getSetIdByBlade(DRIVER_UNKNOWN_1, BLADE_HIKARI) >= 0) {
    GfDataBlade::setHikariCurrent(isHikari);
  }
  recalcHierarchy();
}

void GfGameParty::setupNewGameParty() {
  RQ_SETUP_PARTY info;
  info.unknown00[0].unknown00 = DRIVER_UNKNOWN_1;
  info.unknown00[0].unknown04 = 0;
  info.unknown00[0].unknown08[0] = BLADE_UNKNOWN_1012_2;
  setupRequestData(info);
}

void GfGameParty::setDebugData(u32, bool, bool) {}

bool GfGameParty::isBtlLeaderDirver() { return GfObjUtil::isBattle(getLeaderDriver()); }

GF_OBJ_HANDLE *GfGameParty::getLeaderDriver() { return getHandleDriver(getPartyId(getHandleByHierarchy(1))); }

void GfGameParty::judgeRandomTalkWarp() {
  GfGamePlayerFormation *formation = GfGamePlayerFormation::get();
  if (formation == nullptr) {
    return;
  }

  bool isFar[GfGamePlayerFormation::PLAYER_UNKNOWN_6] = {};
  GF_OBJ_HANDLE *leader = formation->unknown1a0[0].m_playerHandle;
  for (u32 i = 1; i < GfGamePlayerFormation::PLAYER_UNKNOWN_6; i++) {
    u32 follow = formation->unknown1a0[i].unknown00;
    if (follow != PLAYER_ID_UNKNOWN_4294967295) {
      if (formation->unknown1a0[follow].m_playerHandle == leader) {
        isFar[i] = formation->isFarRandomTalk(formation->unknown1a0[i].m_playerHandle);
      } else {
        isFar[i] = isFar[follow];
      }
    }
  }

  for (u32 i = 1; i < GfGamePlayerFormation::PLAYER_UNKNOWN_6; i++) {
    const mm::Vec3 &position = formation->unknown80[i];
    if (isFar[i]) {
      GfObj *obj = GfObjUtil::getObj(formation->unknown1a0[i].m_playerHandle);
      if (obj != nullptr) {
        MsgPcFieldWarp message;
        message.m_transform = formation->getFollowTransform(formation->unknown1a0[i].unknown00);
        message.m_transform.unknown00 = position;
        message.unknown30 = false;
        obj->sendMessage(obj, message);
      }
    }
  }
}

bool GfGameParty::isExistMismatchScenarioMask(u32 partyId) {
  for (u32 memberPartyId = 0; memberPartyId < PARTY_UNKNOWN_3; memberPartyId++) {
    if (partyId != PARTY_UNKNOWN_4294967295 && partyId != memberPartyId) {
      continue;
    }

    GF_OBJ_HANDLE *driver = getHandleDriver(memberPartyId);
    if (driver == unknown020) {
      continue;
    }

    if (GfGameObj::isValidGameObj(driver, true, nullptr) == GfDataDriver::isScenarioMask(GfDataParty::getPartyMember(memberPartyId).m_driver)) {
      return true;
    }
  }

  return false;
}

u32 GfGameParty::getLeaderLevel() {
  unknown124 *dataParty = GfDataParty::getSDataParty();
  u32 driver = 0;
  if (dataParty->unknown3c == OBJECT_TYPE_PC) {
    driver = dataParty->m_leaderBdatID;
  } else if (dataParty->unknown3c == OBJECT_TYPE_BLADE) {
    driver = getDriverBdatId(getPartyId(OBJECT_TYPE_BLADE, dataParty->m_leaderBdatID));
  }

  DataParamAcc paramAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
  return paramAcc.getLevel(false);
}

u32 GfGameParty::getLeaderBdatID() { return GfDataParty::getSDataParty()->m_leaderBdatID; }

GF_OBJ_HANDLE *GfGameParty::getLeader() { return getHandleByHierarchy(1); }

bool GfGameParty::isLeaderBattle() {
  GfObjAcc objAcc(getLeader());
  DataParamAcc paramAcc(getLeader());
  return objAcc.isBattle() && paramAcc.getHp() != 0;
}

bool GfGameParty::isLeaderBlade() {
  GfObjAcc objAcc(getLeader());
  return objAcc.getType() == OBJECT_TYPE_BLADE;
}

bool GfGameParty::isMemberBattle() {
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    if (GfDataDriver::isScenarioMask(GfDataParty::getDriver(partyId))) {
      continue;
    }

    GfObjAcc objAcc(getHandleDriver(partyId));
    if (objAcc.isBattle()) {
      return true;
    }
  }

  return false;
}

bool GfGameParty::reviveMembere() {
  if (GfGameManager::isGameOver()) {
    return false;
  }

  bool isRevived = false;
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    GfObj *obj = GfObjUtil::getObj(getHandleDriver(partyId));
    if (obj == nullptr) {
      continue;
    }

    DataParamAcc paramAcc(obj->unknownf8);
    if (paramAcc.getHp() == 0) {
      MsgObjectHealHp message(0, HEAL_TYPE_UNKNOWN_1);
      message.unknown21 = true;
      obj->sendMessage(obj, message);
      isRevived = true;
    }
  }

  return isRevived;
}

bool GfGameParty::isLeader(u32 objectType, u32 id) {
  GfObjAcc objAcc(getLeader());
  return objAcc.getType() == objectType && objAcc.getBdatId() == id;
}

GfComTransform *GfGameParty::getLeaderTransform() {
  GfObj *obj = GfObjUtil::getObj(GfGameManager::getControlMover());
  if (obj == nullptr) {
    return nullptr;
  }

  return obj->getComponent<GfComTransform>();
}

GfObj *GfGameParty::getLeaderTransformObj() { return GfObjUtil::getObj(GfGameManager::getControlMover()); }

bool GfGameParty::isLeaderDriver(GF_OBJ_HANDLE *handle) {
  if (handle == unknown020) {
    return false;
  }

  return getLeaderDriver() == handle;
}

bool GfGameParty::isPartyMemberInGameObj() {
  GfGameParty *party = get();
  if (party == nullptr) {
    return true;
  }

  GfMemberInfo *member = &party->unknown10[0];
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++, member++) {
    if (member->unknown00 == unknown020) {
      continue;
    }

    if (!isInGameObj(member->unknown00)) {
      return false;
    }

    DataParamAcc paramAcc(member->unknown00);
    int bladeSet = paramAcc.getBladeSet(false);
    if (bladeSet < 0) {
      continue;
    }

    GF_OBJ_HANDLE *blade = member->unknown08[bladeSet];
    GfObjAcc objAcc(blade);
    if (objAcc.isValid() && !isInGameObj(blade) && !objAcc.testFlag(OBJ_FLAG_UNKNOWN_26)) {
      return false;
    }
  }

  return true;
}

void GfGameParty::getPartyPosition(GfPartyPosInfo &info) {
  GfPartyPosInfo defaultInfo;
  info = defaultInfo;
  for (u32 index = 0; index < 6; index++) {
    GfObjAcc objAcc(getHandleByHierarchy(index + 1));
    info.unknown00[index].unknown14 = objAcc.getObjPosRot(info.unknown00[index].unknown00, info.unknown00[index].unknown10);
  }
}

GfMemberInfo::GfMemberInfo() { clear(); }

void GfMemberInfo::clear() {
  unknown00 = unknown020;
  for (int slot = SET_UNKNOWN_5 - 1; slot >= 0; slot--) {
    unknown08[slot] = unknown020;
  }
  unknown30 = unknown020;
}

GfMemberInfo::~GfMemberInfo() { clear(); }

GfSelectBlade::GfSelectBlade() {
  s_pThis = this;
  for (int partyId = 0; partyId < 3; partyId++) {
    for (int index = 0; index < 3; index++) {
      unknown00[partyId].m_defBladeIndexForDebug[index] = index;
    }
  }
  for (int partyId = 0; partyId < 3; partyId++) {
    unknown00[partyId].unknown00 = 0;
    for (int index = 0; index < 2; index++) {
      unknown00[partyId].m_changeBladeIndexForDebug[index] = index + 1;
    }
  }
  unknown14[0] = -1;
  unknown14[1] = -1;
  unknown14[2] = -1;
}

GfSelectBlade::~GfSelectBlade() { s_pThis = nullptr; }

bool GfSelectBlade::isNeedFieldBladeChange(u32 partyId) {
  if (partyId == PARTY_UNKNOWN_4294967295) {
    return false;
  }

  int startBattleSetId = getStartBattleSetId(partyId);
  if (startBattleSetId < 0) {
    return false;
  }

  u32 driver = GfDataParty::getPartyMember(partyId).m_driver;
  if (driver == 0) {
    return false;
  }

  return GfDataDriver::getBladeSet(driver) != startBattleSetId;
}

int GfSelectBlade::getStartBattleSetId(u32 partyId) {
  if (s_pThis == nullptr) {
    return -1;
  }

  return s_pThis->unknown14[partyId];
}

int GfSelectBlade::getNeedFieldBladeChange(u32 partyId) {
  if (partyId == PARTY_UNKNOWN_4294967295) {
    return 0;
  }

  return s_pThis->unknown00[partyId].m_defBladeIndexForDebug[0];
}

void GfSelectBlade::resetStartBattleSetId(u32 partyId) {
  if (s_pThis != nullptr) {
    s_pThis->unknown14[partyId] = -1;
  }
}

int GfSelectBlade::resetCurrentBlade(GF_OBJ_HANDLE *handle) {
  u32 partyId = GfGameParty::getPartyId(handle);
  if (partyId == PARTY_UNKNOWN_4294967295) {
    return -1;
  }

  unknown005 &member = s_pThis->unknown00[partyId];
  member.unknown00 = member.m_defBladeIndexForDebug[0];
  member.m_changeBladeIndexForDebug[0] = member.m_defBladeIndexForDebug[1];
  member.m_changeBladeIndexForDebug[1] = member.m_defBladeIndexForDebug[2];
  return member.unknown00;
}

void GfSelectBlade::resetDefaultBladeForDebug(GF_OBJ_HANDLE *handle) {
  u32 partyId = GfGameParty::getPartyId(handle);
  GfSelectBlade *selectBlade = s_pThis;
  if (partyId == PARTY_UNKNOWN_4294967295) {
    return;
  }

  unknown005 &member = selectBlade->unknown00[partyId];
  int bladeSet = GfGameParty::getBladeSetId(partyId, -1);
  if (bladeSet < 0) {
    return;
  }

  switch (bladeSet) {
  case 0:
    member.m_defBladeIndexForDebug[0] = 0;
    member.m_defBladeIndexForDebug[1] = 1;
    member.m_defBladeIndexForDebug[2] = 2;
    break;
  case 1:
    member.m_defBladeIndexForDebug[0] = 1;
    member.m_defBladeIndexForDebug[1] = 0;
    member.m_defBladeIndexForDebug[2] = 2;
    break;
  case 2:
    member.m_defBladeIndexForDebug[0] = 2;
    member.m_defBladeIndexForDebug[1] = 0;
    member.m_defBladeIndexForDebug[2] = 1;
    break;
  }

  member.unknown00 = member.m_defBladeIndexForDebug[0];
  member.m_changeBladeIndexForDebug[0] = member.m_defBladeIndexForDebug[1];
  member.m_changeBladeIndexForDebug[1] = member.m_defBladeIndexForDebug[2];
}

int GfSelectBlade::getCurrentBladeIndex(GF_OBJ_HANDLE *handle) {
  u32 partyId = GfGameParty::getPartyId(handle);
  if (partyId == PARTY_UNKNOWN_4294967295) {
    return -1;
  }

  return s_pThis->unknown00[partyId].unknown00;
}

int GfSelectBlade::getChangeBladeIndex(GF_OBJ_HANDLE *handle, CHANGE_BLADE changeBlade) {
  u32 partyId = GfGameParty::getPartyId(handle);
  if (partyId == PARTY_UNKNOWN_4294967295) {
    return -1;
  }

  return s_pThis->unknown00[partyId].m_changeBladeIndexForDebug[changeBlade];
}

void GfSelectBlade::setBladeSetID(GF_OBJ_HANDLE *handle, int slot) {
  DataParamAcc paramAcc(handle);
  if (paramAcc.isValid() && paramAcc.getObjType() == OBJECT_TYPE_PC && paramAcc.getBdatId() == DRIVER_UNKNOWN_1 && paramAcc.getBlade(SLOT_UNKNOWN_3, false) == BLADE_HIKARI &&
      paramAcc.getBlade(slot, false) == BLADE_HOMURA) {
    if (paramAcc.getBlade(-1, false) == BLADE_HIKARI) {
      paramAcc.setBladeSet(slot);
      s_isHomuraSelected = true;
    } else if (paramAcc.getBlade(-1, false) == BLADE_HOMURA) {
      paramAcc.setBladeSet(SLOT_UNKNOWN_3);
      s_isHomuraSelected = false;
    } else if (s_isHomuraSelected) {
      paramAcc.setBladeSet(slot);
    } else {
      paramAcc.setBladeSet(SLOT_UNKNOWN_3);
    }
  } else {
    paramAcc.setBladeSet(slot);
  }
}

int GfSelectBlade::getBladeSetID(GF_OBJ_HANDLE *handle, int slot) {
  DataParamAcc paramAcc(handle);
  if (paramAcc.isValid() && paramAcc.getObjType() == OBJECT_TYPE_PC && paramAcc.getBdatId() == DRIVER_UNKNOWN_1 && paramAcc.getBlade(SLOT_UNKNOWN_3, false) == BLADE_HIKARI &&
      paramAcc.getBlade(slot, false) == BLADE_HOMURA) {
    if (paramAcc.getBlade(-1, false) == BLADE_HIKARI) {
      for (int homuraSlot = 0; homuraSlot < SLOT_UNKNOWN_3; homuraSlot++) {
        if (paramAcc.getBlade(homuraSlot, false) == BLADE_HOMURA) {
          return homuraSlot;
        }
      }
    } else if (paramAcc.getBlade(-1, false) == BLADE_HOMURA) {
      return SLOT_UNKNOWN_3;
    }
  }

  return slot;
}

int GfSelectBlade::getDefBladeIndexForDebug(u32 partyId, int index) { return s_pThis->unknown00[partyId].m_defBladeIndexForDebug[index]; }

int GfSelectBlade::getChangeBladeIndexForDebug(u32 partyId, int index) { return s_pThis->unknown00[partyId].m_changeBladeIndexForDebug[index]; }

static void unknown001(mm::mtl::FixedVector<u16, 16> &drivers) { // Inferred role: getPartyDriverList; original function name unknown.
  for (u32 partyId = 0; partyId < PARTY_UNKNOWN_3; partyId++) {
    u32 driver = GfDataParty::getDriver(partyId);
    if (driver != 0 && !GfDataDriver::isDummyDriver(driver)) {
      drivers.push_back(driver);
    }
  }
}

static void getReserverDriverList(mm::mtl::FixedVector<u16, 16> &drivers) {
  for (u32 partyId = PARTY_UNKNOWN_3; partyId < MEMBER_UNKNOWN_10; partyId++) {
    u32 driver = GfDataParty::getDriver(partyId);
    if (driver != 0 && !GfDataDriver::isDummyDriver(driver)) {
      drivers.push_back(driver);
    }
  }
}

bool GfPartySelect::getDriverList(mm::mtl::FixedVector<u16, 16> &drivers, LIST_TYPE listType, u32) {
  switch (listType) {
  case LIST_TYPE_UNKNOWN_0:
    unknown001(drivers);
    break;
  case LIST_TYPE_UNKNOWN_1:
    getReserverDriverList(drivers);
    break;
  case LIST_TYPE_UNKNOWN_2:
    unknown001(drivers);
    getReserverDriverList(drivers);
    break;
  case LIST_TYPE_UNKNOWN_5: {
    GfBdatChrDr *bdatChrDr = GfBdatChrDr::get();
    u32 start = bdatChrDr->getChrDrStart();
    u32 end = bdatChrDr->getChrDrEnd();
    for (u32 driver = start; driver < end; driver++) {
      if (GfDataDriver::isActivateUnuse(driver) && !GfDataDriver::isDummyDriver(driver)) {
        drivers.push_back(driver);
      }
    }
    break;
  }
  case LIST_TYPE_UNKNOWN_6:
    GfGameUtil::getDriverAcceList(drivers);
    break;
  default:
    break;
  }

  return !drivers.empty();
}

static void unknown002(mm::mtl::FixedVector<u16, 422> &blades, u32 driver) { // Inferred role: getPartyBladeList; original function name unknown.
  DataParamAcc paramAcc(OBJECT_TYPE_PC, driver, GIMMICK_TYPE_UNKNOWN_0);
  for (int slot = 0; slot < GfDataDriver::getMaxSetBladeNum(driver); slot++) {
    u32 blade = paramAcc.getBlade(slot, false);
    if (GfDataBlade::isActivateDriver(blade) && !GfDataBlade::isDummyBlade(blade) && GfDataParty::isExistBlade(blade)) {
      blades.push_back(blade);
    }
  }
}

static void unknown003(mm::mtl::FixedVector<u16, 422> &blades, u32 driver) { // Inferred role: getReserverBladeList; original function name unknown.
  for (u32 index = 0; index < BLADE_UNKNOWN_422_2; index++) {
    u32 blade = GfDataBlade::getBladeID(index);
    if (blade == 0 || !GfDataBlade::isActivateReserver(blade) || GfDataBlade::isDummyBlade(blade)) {
      continue;
    }

    DataParamAcc paramAcc(OBJECT_TYPE_BLADE, blade, GIMMICK_TYPE_UNKNOWN_0);
    if (GfDataBlade::getCreator(blade) == driver) {
      blades.push_back(blade);
    }
  }
}

bool GfPartySelect::getBladeList(mm::mtl::FixedVector<u16, 422> &blades, u32 driver, LIST_TYPE listType, u32) {
  switch (listType) {
  case LIST_TYPE_UNKNOWN_0:
    unknown002(blades, driver);
    break;
  case LIST_TYPE_UNKNOWN_2:
    unknown002(blades, driver);
    unknown003(blades, driver);
    break;
  case LIST_TYPE_UNKNOWN_1:
    unknown003(blades, driver);
    break;
  case LIST_TYPE_UNKNOWN_3:
    for (u32 index = BLADE_UNKNOWN_20; index < BLADE_UNKNOWN_422_2; index++) {
      u32 blade = GfDataBlade::getBladeID(index);
      if (blade != 0 && !GfDataBlade::isActivateMercenaryTeam(blade) && !GfDataBlade::isActivateUnuse(blade) && !GfDataBlade::isDummyBlade(blade)) {
        blades.push_back(blade);
      }
    }
    break;
  case LIST_TYPE_UNKNOWN_4:
    for (u32 index = 0; index < BLADE_UNKNOWN_422_2; index++) {
      u32 blade = GfDataBlade::getBladeID(index);
      if (blade != 0 && GfDataBlade::isActivateMercenaryTeam(blade) && !GfDataBlade::isDummyBlade(blade)) {
        blades.push_back(blade);
      }
    }
    break;
  default:
    break;
  }

  return !blades.empty();
}

} // namespace gf
