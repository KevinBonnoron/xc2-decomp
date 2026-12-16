#include "gf/object/component/behavior/gf_com_behavior_npc.h"

#include <math.h>

#include "ai/ai_state.h"
#include "bdat.h"
#include "framework/coli/coli_object.h"
#include "framework/memory/allocator.h"
#include "framework/message/message_object.h"
#include "framework/navi/navi_manager.h"
#include "framework/object/updatable_object.h"
#include "framework/reference_frame.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/asset/gf_asset_def.h"
#include "gf/asset/gf_asset_manager.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_npc.h"
#include "gf/data/gf_game_flag.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_message.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_tween.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_bdat.h"
#include "gf/menu/object/gf_menu_obj_target_info.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/behavior/npc/gf_npc_state_approach_pc.h"
#include "gf/object/component/behavior/npc/gf_npc_state_area_move.h"
#include "gf/object/component/behavior/npc/gf_npc_state_battle.h"
#include "gf/object/component/behavior/npc/gf_npc_state_idle.h"
#include "gf/object/component/behavior/npc/gf_npc_state_reaction.h"
#include "gf/object/component/behavior/npc/gf_npc_state_talk.h"
#include "gf/object/component/behavior/npc/gf_npc_state_walk.h"
#include "gf/object/component/behavior/plugin/gf_eye_blink_plugin.h"
#include "gf/object/component/behavior/plugin/gf_lip_sync_plugin.h"
#include "gf/object/component/behavior/plugin/gf_plugin.h"
#include "gf/object/component/behavior/plugin/gf_plugin_manager.h"
#include "gf/object/component/gf_com_collider.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/gf_component.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/scom/gf_scom_obj.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_blade.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_npc/gmk_npc.h"
#include "gmk/gmk_npc/gmk_routed_npc.h"
#include "gmk/gmk_route_navi.h"
#include "ml/rand.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/unique_ptr.h"
#include "mm_mtl/vector.h"
#include "navi/nvmsh_ac_obj.h"

namespace gf {
constexpr int unknown001 = 0xa396; // Inferred role: first game flag of the talk bonus states; original name unknown.

// Inferred role: talk state of each MsgGameTalkAction action; original name unknown.
static const char *const unknown009[] = {"S_talkA_00", "S_talkA_01", "S_talkA_02", "S_idle"};
// Inferred role: talk command of each MsgGameTalkAction action, none for the actions that only set the state; original name unknown.
static const char *const unknown010[] = {"C_talkA_00", nullptr, "C_talkA_02", nullptr};

void GfComBehaviorNpc::BdatInfo::create(const CBdatWrapper &bdat, int id, const GfComBehaviorNpc &npc) {
  unknown00 = bdat.getValCheck("ShopID", id, gmk::BDAT_TYPE_UNKNOWN_2);
  u16 closeRange = bdat.getValCheck("CloseRange", id, gmk::BDAT_TYPE_UNKNOWN_2);
  unknown04 = static_cast<f32>(closeRange * closeRange);
  unknown08 = static_cast<f32>(static_cast<u16>(bdat.getValCheck("MoveSpeed", id, gmk::BDAT_TYPE_UNKNOWN_2)));
  u16 reactionRange = bdat.getValCheck("ReactionRange", id, gmk::BDAT_TYPE_UNKNOWN_2);
  unknown0c = static_cast<f32>(reactionRange * reactionRange);
  unknown10_0 = bdat.getValCheck("ReactionPercent", id, gmk::BDAT_TYPE_UNKNOWN_2);
  unknown12_0 = bdat.getValCheck("ReactionMot", id, gmk::BDAT_TYPE_UNKNOWN_2);
  unknown14 = bdat.getValCheck("BattleReaction", id, gmk::BDAT_TYPE_UNKNOWN_2);
  unknown16 = bdat.getValCheck("BattleMot", id, gmk::BDAT_TYPE_UNKNOWN_2);

  gmk::AGmkBase *gmk = npc.getBindedGmkInst();
  switch (gmk->getGmkType()) {
  case gmk::GMK_TYPE_NPC:
  case gmk::GMK_TYPE_ROUTED_NPC:
    unknown18 = bdat.getValCheck("EventID", id, gmk::BDAT_TYPE_UNKNOWN_2);
    break;
  case gmk::GMK_TYPE_BLADE:
    if (static_cast<gmk::GmkBlade *>(gmk)->unknown50 != 0) {
      unknown18 = GfDataBlade::getNormalTalk(static_cast<gmk::GmkBlade *>(gmk)->unknown50);
    }
    break;
  default:
    break;
  }

  if (unknown18 != 0) {
    u8 *talk = GfDataBdat::getFP(BDAT_EVT_LIST_TLK01);
    if (Bdat::getIdTop(talk) <= unknown18 && unknown18 < Bdat::getIdTop(talk) + Bdat::getIdCount(talk) && unknown00 == 0) {
      unknown1a = true;
    }
  }
}

int GfComBehaviorNpc::BdatInfo::getTalkBonusFlagId() const {
  u8 *talk = GfDataBdat::getFP(BDAT_EVT_LIST_TLK01);
  u16 event = unknown18;
  return event + gf::unknown001 - Bdat::getIdTop(talk);
}

bool GfComBehaviorNpc::BdatInfo::isIconTalkBonus() const {
  if (!unknown1a) {
    return false;
  }
  return GfGameFlag::getLocal(1, getTalkBonusFlagId()) == 0;
}

void GfComBehaviorNpc::BdatInfo::setTalkBonusFlag() const { GfGameFlag::setLocal(1, getTalkBonusFlagId(), 1); }

f32 GfComBehaviorNpc::BdatInfo::getDistYThreshold() { return 2.0f; }

bool GfComBehaviorNpc::LocalSteerIsTargetNotPlayer::operator()(const GfFieldLocalSteer &steer, GF_OBJ_HANDLE *handle) const { return GfGameManager::getPartyLeader() != handle; }

void GfComBehaviorNpc::procMsgPcFieldNotifyAction(fw::MessageObject *sender, MsgPcFieldNotifyAction &message) {
  switch (message.unknown08) {
  case 0:
    if (!unknown100 && GfGameManager::isTalkOK() && getStateId() != npc::STATE_ID_UNKNOWN_6) {
      unknown100 = true;
      m_gameDepopMeter.unknown20 = false;
      setStateId(npc::STATE_ID_UNKNOWN_6);
    }
    break;
  case 1:
    if (unknown100) {
      unknown100 = false;
      m_gameDepopMeter.unknown20 = true;
    }
    break;
  }
}

void GfComBehaviorNpc::procMsgActivateComponentDebugWindow(fw::MessageObject *sender, MsgDebugActivateComponentWindow &message) {}

void GfComBehaviorNpc::procMsgPcFieldGetAccessType(fw::MessageObject *sender, MsgPcFieldGetAccessType &message) {
  message.unknown08 = 2;
  message.unknown0c = false;
  if (unknown100 || !GfGameManager::isTalkOK() || getStateId() == npc::STATE_ID_UNKNOWN_6) {
    return;
  }

  gmk::AGmkBase *gmk = getBindedGmkInst();
  if (gmk == nullptr) {
    return;
  }

  gmk::GmkType type = gmk->getGmkType();
  if (type == gmk::GMK_TYPE_NPC) {
    message.unknown0c = static_cast<gmk::GmkNpc *>(gmk)->isPopCondMatchedExceptDist();
  } else if (type == gmk::GMK_TYPE_ROUTED_NPC) {
    message.unknown0c = static_cast<gmk::GmkRoutedNpc *>(gmk)->isPopCondMatchedExceptDist();
  } else if (type == gmk::GMK_TYPE_BLADE) {
    message.unknown0c = gmk->isValid() && static_cast<gmk::GmkBlade *>(gmk)->getBdatInfo()->isPopCommonCondMatched();
  }
}

void GfComBehaviorNpc::procMsgPcGetLookPoint(fw::MessageObject *sender, MsgPcGetLookPoint &message) {
  if (unknown1b8.get() != nullptr) {
    message.unknown10 = unknown1b8->getSyncedWorldTransform().unknown00;
    message.unknown20 = true;
  }
}

void GfComBehaviorNpc::procMsgGameTalkAction(fw::MessageObject *sender, MsgGameTalkAction &message) {
  GfComAsm *comAsm = unknown08->getComponent<GfComAsm>();
  if (comAsm == nullptr) {
    return;
  }

  if (message.isDirect) {
    message.isSuccess = comAsm->setState(unknown009[message.action], ANIM_LAYER_UNKNOWN_0);
  } else {
    if (unknown010[message.action] != nullptr) {
      message.isSuccess = comAsm->execCmd(unknown010[message.action], ANIM_LAYER_UNKNOWN_0);
    }
    if (!message.isSuccess) {
      // The game computes the state name and drops it, likely the argument of a debug message removed from the release build.
      MM_VERIFY(comAsm->getStateName(ANIM_LAYER_UNKNOWN_0) != nullptr ? comAsm->getStateName(ANIM_LAYER_UNKNOWN_0) : "");
      if (unknown010[message.action] != nullptr) {
        message.isSuccess = comAsm->setState(unknown009[message.action], ANIM_LAYER_UNKNOWN_0);
      }
    }
  }
}

void GfComBehaviorNpc::procMsgGameLipAction(fw::MessageObject *sender, MsgGameLipAction &message) {
  switch (message.action) {
  case 0: {
    LipSyncPlugin *plugin = unknown001<LipSyncPlugin>(2);
    if (plugin != nullptr) {
      plugin->unknown21 = true;
    }
    break;
  }
  case 1: {
    LipSyncPlugin *plugin = unknown001<LipSyncPlugin>(2);
    if (plugin != nullptr) {
      plugin->unknown21 = false;
    }
    break;
  }
  }
}

void GfComBehaviorNpc::procMsgGameSetLipWeight(fw::MessageObject *sender, MsgGameSetLipWeight &message) {
  LipSyncPlugin *plugin = unknown001<LipSyncPlugin>(2);
  if (plugin != nullptr) {
    plugin->setWeight(message.unknown08);
  }
}

void GfComBehaviorNpc::procMsgObjectGetVelocity(fw::MessageObject *sender, MsgObjectGetVelocity &message) { message.unknown10 = unknownf0; }

gmk::GmkRouteNavi *GfComBehaviorNpc::getGmkRouteNavi() const {
  gmk::AGmkBase *gmk = getBindedGmkInst();
  if (gmk != nullptr && gmk->getGmkType() == gmk::GMK_TYPE_ROUTED_NPC) {
    return static_cast<gmk::GmkRoutedNpc *>(gmk)->m_gmkRouteNavi;
  }

  return nullptr;
}

const mm::Vec3 &GfComBehaviorNpc::getPos() const { return unknown08->getComponent<GfComTransform>()->unknown001()->getSyncedWorldTransform().unknown00; }

const mm::Quat &GfComBehaviorNpc::getRot() const { return unknown08->getComponent<GfComTransform>()->unknown001()->getSyncedWorldTransform().unknown10; }

void GfComBehaviorNpc::disposeNaviMeshObj() {
  fw::NaviManager::get()->releaseObject(unknownb8);
  unknownb8 = nullptr;
}

gmk::AGmkBase *GfComBehaviorNpc::getBindedGmkInst() const { return gmk::getBindedGmkInst(static_cast<GfObj *>(unknown08)->unknownf8); }

void GfComBehaviorNpc::setGoalPos(const mm::Vec3 &position) { unknownc0 = position; }

const mm::mtl::RTTI *GfComBehaviorNpc::getRTTI() const { return &m_rtti; }

GfComAsm *GfComBehaviorNpc::getComAsm() const { return unknown08->getComponent<GfComAsm>(); }

bool GfComBehaviorNpc::isNullNpc() const { return !GfAssetManager::isExist(GfObjUtil::getAssetHandle(static_cast<GfObj *>(unknown08)->unknownf8), static_cast<GfFileIdx>(6)); }

fw::ColiMoveObject *GfComBehaviorNpc::getColiObject() const {
  GfComCollider *collider = unknown08->getComponent<GfComCollider>();
  if (collider != nullptr) {
    fw::ColiObject *coli = collider->unknown18[0];
    if (coli != nullptr) {
      return mm::mtl::dynamicCast<fw::ColiMoveObject>(coli);
    }
  }

  return nullptr;
}

void GfComBehaviorNpc::disposeFsm() {
  if (!unknown190) {
    unknown190 = true;
    m_hfsm.cleanup();
  }
}

u32 GfComBehaviorNpc::getStateId() const {
  if (m_hfsm.m_pState != nullptr) {
    return m_hfsm.m_pState->m_state;
  }

  return ai::INVALID_STATE_ID;
}

bool GfComBehaviorNpc::isStateCondMatch(npc::STATE_ID stateId) {
  switch (stateId) {
  case npc::STATE_ID_UNKNOWN_0:
  case npc::STATE_ID_UNKNOWN_1:
    return true;
  case npc::STATE_ID_UNKNOWN_2: {
    gmk::AGmkBase *gmkInst = getBindedGmkInst();
    if (gmkInst != nullptr) {
      switch (gmkInst->getGmkType()) {
      case gmk::GMK_TYPE_MOB:
      case gmk::GMK_TYPE_NPC:
        return gmkInst->m_createBaseInfo.unknown10->unknown0c != gmk::SHAPE_TYPE_UNKNOWN_1;
      default:
        break;
      }
    }
    break;
  }
  case npc::STATE_ID_UNKNOWN_3:
    return npc::StateApproachPc::isCondMatch(*this);
  case npc::STATE_ID_UNKNOWN_4: {
    // The game keeps the six tests as one value that is tested once (the failing tests share the clear of unknown101 at 0x71005346dc, and the 4.0f test
    // jumps into it at 0x71005346e0); written as one `if` condition the function is 83 instructions against the game's 85 (measured with the unit as it is).
    bool isOutOfReaction =
        !gmk::isPlayerExist() || !(0.0f < m_bdatInfo.unknown0c) || m_bdatInfo.unknown12_0 == 0 || m_bdatInfo.unknown10_0 == 0 || m_bdatInfo.unknown0c < unknowne0 || 4.0f < unknowne4;
    if (isOutOfReaction) {
      unknown101 = false;
    } else if (!unknown101) {
      unknown101 = true;
      return ml::mtRandf1() < static_cast<f32>(m_bdatInfo.unknown10_0) * 0.01f;
    }
    break;
  }
  case npc::STATE_ID_UNKNOWN_5:
    return npc::StateBattle<GfComBehaviorNpc>::isCondMatch(*this);
  case npc::STATE_ID_UNKNOWN_6:
    if (GfGameManager::isTalkOK()) {
      return getStateId() != npc::STATE_ID_UNKNOWN_6;
    }
    break;
  }
  return false;
}

void GfComBehaviorNpc::setStateId(npc::STATE_ID stateId) {
  if (getStateId() != stateId) {
    initStateId(stateId);
  }
}

void GfComBehaviorNpc::initStateId(npc::STATE_ID stateId) {
  m_hfsm.setState(stateId);
  validateLocalSteer(stateId);
}

void GfComBehaviorNpc::validateLocalSteer(npc::STATE_ID stateId) {
  GfFieldLocalSteer::CreateInfo info;
  info.unknown08 = 2.0f;
  info.unknown0c = 1.0f;
  info.unknown10 = 0.5f;
  info.unknown14 = true;
  info.m_GF_OBJ_HANDLE = static_cast<GfObj *>(unknown08)->unknownf8;
  info.unknown18 = stateId == npc::STATE_ID_UNKNOWN_3 ? &m_localSteerIsTargetNotPlayer : nullptr;
  m_fieldLocalSteer.create(info);
}

int GfComBehaviorNpc::getNexStateId() {
  gmk::AGmkBase *gmkInst = getBindedGmkInst();
  mm::Vec3 start;
  if (gmkInst != nullptr) {
    start = gmkInst->m_createBaseInfo.m_xform->unknown00;
  } else {
    start = getPos();
  }
  if (isStateCondMatch(npc::STATE_ID_UNKNOWN_4)) {
    return npc::STATE_ID_UNKNOWN_4;
  }
  if (isStateCondMatch(npc::STATE_ID_UNKNOWN_3)) {
    return npc::STATE_ID_UNKNOWN_3;
  }
  if (isStateCondMatch(npc::STATE_ID_UNKNOWN_2)) {
    return npc::STATE_ID_UNKNOWN_2;
  }
  const mm::Vec3 &position = getPos();
  mm::Vec3 difference(start.x - position.x, 0.0f, start.z - position.z);
  return difference.x * difference.x + difference.y * difference.y + difference.z * difference.z > 0.000001f ? 1 : -1;
}

void GfComBehaviorNpc::disposeMenuObj() {
  if (m_menuCallContext != nullptr) {
    GfMenuObjTargetInfo::close(m_menuCallContext);
    mm::mtl::safeRelease(m_menuCallContext);
  }
}

void GfComBehaviorNpc::createMenuObj() {
  disposeMenuObj();
  m_menuCallContext = GfMenuCallContext::create();
  GfObjSetupNpc *setup = GfObjUtil::getObjSetup<GfObjSetupNpc>(static_cast<GfObj *>(unknown08)->unknownf8);
  GfMenuObjTargetInfo::OpenOtherParam param;
  param.m_GF_OBJ_HANDLE = static_cast<GfObj *>(unknown08)->unknownf8;
  // The four statements of the offset are written out as in GfComBehaviorGmk::createMenuObj (0x710052ab0c) and GfComBehaviorEnemy::createMenuObj: a static helper for them also gives 95
  // instructions (measured), so it is not proven and takes no name (AGENTS.md).
  int offsetId = GfGameUtil::getUiOffsetId(param.m_GF_OBJ_HANDLE);
  param.m_menuOffset.unknown10 = nullptr;
  param.m_menuOffset.unknown00 = mm::Vec3::zero;
  GfMenuBdat::getMenuOffset(offsetId, param.m_menuOffset);
  param.unknown40 = m_bdatInfo.unknown00;
  GfDataNpc::getName(param.unknown30, param.unknown38, setup->unknown10);
  GfMenuObjTargetInfo::openOther(m_menuCallContext, param);
}

void GfComBehaviorNpc::setActivateCollison(bool isActivate) {
  fw::ColiMoveObject *coli = getColiObject();
  if (coli != nullptr) {
    coli->setActivate(isActivate);
  }
}

void GfComBehaviorNpc::createFsm() {
  disposeFsm();
  m_hfsm.beginSetup(this, 7, 1);
  m_hfsm.registerState<npc::StateIdle>(npc::STATE_ID_UNKNOWN_0, -1);
  m_hfsm.registerState<npc::StateWalk>(npc::STATE_ID_UNKNOWN_1, -1);
  m_hfsm.registerState<npc::StateAreaMove<GfComBehaviorNpc>>(npc::STATE_ID_UNKNOWN_2, -1);
  m_hfsm.registerState<npc::StateApproachPc>(npc::STATE_ID_UNKNOWN_3, -1);
  m_hfsm.registerState<npc::StateReaction<GfComBehaviorNpc>>(npc::STATE_ID_UNKNOWN_4, -1);
  m_hfsm.registerState<npc::StateBattle<GfComBehaviorNpc>>(npc::STATE_ID_UNKNOWN_5, -1);
  m_hfsm.registerState<npc::StateTalk>(npc::STATE_ID_UNKNOWN_6, -1);
  m_hfsm.endSetup();
  unknown190 = false;
}

void GfComBehaviorNpc::validateBindedGmkInstInfo(bool param1) {
  gmk::AGmkBase *gmkInst = getBindedGmkInst();
  if (gmkInst == nullptr) {
    return;
  }
  // Ruling 3: the game keeps the wrapper at sp+0x10 (0x7100534db0) and reuses that slot for the CreateInfo of the inlined validateLocalSteer (0x7100534eb4); without the block the
  // function has the same 348 instructions with another frame layout and the first difference at the prologue (measured).
  {
    CBdatWrapper bdat{gmkInst->getBindedBdatFp()};
    m_bdatInfo.create(bdat, gmkInst->m_createInfo.unknown18, *this);
  }
  m_fieldMoveSpeed.setSpeedKmph(m_bdatInfo.unknown08 * 3.6f, 1.0f);
  u32 stateId = npc::STATE_ID_UNKNOWN_1;
  gmk::GmkRouteNavi *routeNavi = getGmkRouteNavi();
  if (routeNavi != nullptr) {
    fw::ColiMoveObject *coli = getColiObject();
    if (coli != nullptr) {
      const fw::unknown031 *shape = coli->unknowne8.get();
      if (shape != nullptr && shape->unknown00 == fw::unknown031::TYPE_UNKNOWN_3) {
        routeNavi->unknown68 = static_cast<const fw::unknown134 *>(shape)->unknown08;
        routeNavi->unknown6c = static_cast<const fw::unknown134 *>(shape)->unknown04;
      } else {
        mm::Vec3 minimum;
        mm::Vec3 maximum;
        coli->getAABB(minimum, maximum);
        routeNavi->unknown68 = sqrtf((maximum.x - minimum.x) * (maximum.x - minimum.x) + (maximum.z - minimum.z) * (maximum.z - minimum.z)) * 0.5f;
        routeNavi->unknown6c = maximum.y - minimum.y;
      }
    }
  } else {
    int nextStateId = getNexStateId();
    stateId = nextStateId == -1 ? npc::STATE_ID_UNKNOWN_0 : nextStateId;
  }
  if (param1 || m_hfsm.m_pState == nullptr || m_hfsm.m_pState->m_state != stateId) {
    initStateId(static_cast<npc::STATE_ID>(stateId));
  }
  u8 *bdatFp = gmkInst->getBindedBdatFp();
  int id = gmkInst->m_createInfo.unknown18;
  bool isTalkable;
  if (gmkInst->getGmkType() == gmk::GMK_TYPE_BLADE || Bdat::getFlagVal(bdatFp, "flag", id, "Talkable") != 0) {
    isTalkable = m_bdatInfo.unknown18 != 0;
  } else {
    isTalkable = false;
  }
  GfObj *obj = static_cast<GfObj *>(unknown08);
  obj->unknown110 = isTalkable ? obj->unknown110 | 5 : obj->unknown110 & ~5u;
  if (isTalkable || static_cast<u16>(Bdat::getValCheck(bdatFp, "QuestID", id, gmk::BDAT_TYPE_UNKNOWN_2))) {
    createMenuObj();
    GfComModel *model = unknown08->getComponent<GfComModel>();
    if (model != nullptr) {
      unknown1b8 = model->createBoneReferenceFrame("JU_neck");
      if (unknown1b8.get() == nullptr) {
        unknown1b8 = model->createBoneReferenceFrame("JU_spA");
      }
    }
    if (unknown1b8.get() == nullptr) {
      unknown1b8 = unknown08->getComponent<GfComTransform>()->unknown001();
    }
  } else {
    disposeMenuObj();
  }
  CBdatWrapper lookBdat{gmkInst->getBindedBdatFp()};
  // The game loads the bdat id (ldr w3, [x20, #56] at 0x7100535258) between the load of the object and the load of its handle.
  int lookId = gmkInst->m_createInfo.unknown18;
  m_fieldLookIk.create(static_cast<GfObj *>(unknown08)->unknownf8, lookBdat, lookId);
}

void GfComBehaviorNpc::createNaviMeshObj() {
  disposeNaviMeshObj();
  unknownb8 = fw::NaviManager::get()->createObject();
  if (unknownb8 != nullptr) {
    unknownb8->setMeshNum(0);
    unknownb8->unknown10 |= 2;
  }
}

GfComBehaviorNpc::GfComBehaviorNpc()
    : m_bdatInfo(), unknownb8(nullptr), unknownc0(mm::Vec3::zero), unknownd0(mm::Quat::identity), unknowne0(1.0e12f), unknowne4(1.0e12f), unknownf0(mm::Vec3::zero), unknown100(false),
      unknown101(false), m_hfsm(fw::Allocator::getProcAllocator()), unknown190(true), unknown198(nullptr), m_listener(), m_menuCallContext(nullptr), unknown1b8(), m_gameStuckMeter(nullptr),
      m_gameDepopMeter(nullptr), m_fieldMoveSpeed(nullptr), m_fieldLookIk(unknown020) {
  createNaviMeshObj();
}

void GfComBehaviorNpc::cleanup() {
  disposeFsm();
  disposeMenuObj();
  if (unknown1b8.get() != nullptr) {
    GfComModel *model = unknown08->getComponent<GfComModel>();
    if (model != nullptr) {
      const char *bone = nullptr;
      if (model->getBoneReferenceFrame("JU_neck").get() != nullptr) {
        bone = "JU_neck";
      } else if (model->getBoneReferenceFrame("JU_spA").get() != nullptr) {
        bone = "JU_spA";
      }
      if (bone != nullptr) {
        model->destroyBoneReferenceFrame(bone);
      }
    }
    unknown1b8 = nullptr;
  }
  m_pluginManager.cleanup();
}

bool GfComBehaviorNpc::recieveMessage(fw::MessageObject *sender, fw::Message &message) {
  bool isHandled = false;
  switch (message.unknown00) {
  case MSG_UNKNOWN_16777219:
    isHandled = true;
    break;
  case MSG_UNKNOWN_16777224:
    procMsgPcGetLookPoint(sender, static_cast<MsgPcGetLookPoint &>(message));
    isHandled = true;
    break;
  case MSG_UNKNOWN_16777228:
    procMsgPcFieldGetAccessType(sender, static_cast<MsgPcFieldGetAccessType &>(message));
    isHandled = true;
    break;
  case MSG_UNKNOWN_16777229:
    procMsgPcFieldNotifyAction(sender, static_cast<MsgPcFieldNotifyAction &>(message));
    isHandled = true;
    break;
  case MSG_GAME_UNKNOWN_16777261:
    procMsgGameTalkAction(sender, static_cast<MsgGameTalkAction &>(message));
    isHandled = true;
    break;
  case MSG_GAME_UNKNOWN_16777262:
    procMsgGameLipAction(sender, static_cast<MsgGameLipAction &>(message));
    isHandled = true;
    break;
  case MSG_GAME_UNKNOWN_16777263:
    procMsgGameSetLipWeight(sender, static_cast<MsgGameSetLipWeight &>(message));
    isHandled = true;
    break;
  case MSG_UNKNOWN_16777286:
    procMsgObjectGetVelocity(sender, static_cast<MsgObjectGetVelocity &>(message));
    isHandled = true;
    break;
  }
  return isHandled;
}

void GfComBehaviorNpc::setup() {
  cleanup();
  m_pluginManager.beginSetup(*this, 4);
  m_pluginManager.unknown001<EyeBlinkPlugin>(1, true);
  m_pluginManager.unknown001<LipSyncPlugin>(2, true);
  m_pluginManager.endSetup();
  Plugin *plugin = m_pluginManager.unknown28[2];
  if (plugin != nullptr) {
    plugin->setActivate(true);
  }
  gmk::AGmkBase *gmk = getBindedGmkInst();
  if (gmk != nullptr && gmk::hasEyeBlink(*gmk)) {
    GfObjUtil::setEnableEyeBlink(static_cast<GfObj *>(unknown08)->unknownf8, true);
  }
  init(false);
  createFsm();
  {
    GfFieldMoveSpeed::CreateInfo moveSpeedInfo;
    moveSpeedInfo.m_GF_OBJ_HANDLE = static_cast<GfObj *>(unknown08)->unknownf8;
    m_fieldMoveSpeed.create(moveSpeedInfo);
  }
  validateBindedGmkInstInfo(false);
  fw::ColiMoveObject *coli = getColiObject();
  if (coli != nullptr) {
    GfGameStuckMeter::CreateInfo stuckInfo;
    // The game really clears the value before setColiObj (1.0.0: str wzr, [sp, #24] at 0x7100534b74, right before the call), although it is set again below.
    stuckInfo.unknown10 = 0.0f;
    stuckInfo.setColiObj(coli);
    stuckInfo.unknown10 = stuckInfo.unknown00 * stuckInfo.unknown00;
    m_gameStuckMeter.create(stuckInfo);
  }
  GfGameDepopMeter::CreateInfo depopInfo;
  depopInfo.unknown08 = true;
  depopInfo.m_GF_OBJ_HANDLE = static_cast<GfObj *>(unknown08)->unknownf8;
  m_gameDepopMeter.create(depopInfo);
}

void GfComBehaviorNpc::update(const fw::UpdateInfo &info) {
  if (!unknown100) {
    m_fieldLookIk.update(info.unknown04);
  }
  unknownf0.z = 0.0f;
  unknownf0.x = 0.0f;
  fw::ColiMoveObject *coli = getColiObject();
  if (coli == nullptr || coli->testAttribute(fw::COLI_ATRR_UNKNOWN_0) || coli->unknown30 == 0) {
    unknownf0.y = 0.0f;
  } else {
    unknownf0.y += info.unknown04 * -9.8f;
  }
  if (gmk::isPlayerExist()) {
    GfObjAcc acc(static_cast<GfObj *>(unknown08));
    const mm::Vec3 &position = acc.getWorldTransform().unknown00;
    mm::Vec3 delta = gmk::getPlayerPos() - position;
    unknowne4 = delta.y * delta.y;
    delta.y = 0.0f;
    unknowne0 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
  }
  if (npc::StateBattle<GfComBehaviorNpc>::isCondMatch(*this) && (m_hfsm.m_pState == nullptr || m_hfsm.m_pState->m_state != npc::STATE_ID_UNKNOWN_5)) {
    m_hfsm.setState(npc::STATE_ID_UNKNOWN_5);
    GfFieldLocalSteer::CreateInfo steerInfo;
    steerInfo.unknown08 = 2.0f;
    steerInfo.unknown0c = 1.0f;
    steerInfo.unknown10 = 0.5f;
    steerInfo.unknown14 = true;
    steerInfo.m_GF_OBJ_HANDLE = static_cast<GfObj *>(unknown08)->unknownf8;
    steerInfo.unknown18 = nullptr;
    m_fieldLocalSteer.create(steerInfo);
  }
  if (GfGameManager::isBattle() && m_bdatInfo.unknown14 == 1) {
    GfObjAcc acc(static_cast<GfObj *>(unknown08)->unknownf8);
    if (!acc.testFlag(OBJ_FLAG_UNKNOWN_17)) {
      SCOM_DESTROY_GAME_OBJ::create(static_cast<GfObj *>(unknown08)->unknownf8, 1.0f, false);
    }
  }
  m_hfsm.update(&info);
  coli = getColiObject();
  if (coli != nullptr) {
    coli->setDir(mm::Vec3(info.unknown04 * unknownf0.x, info.unknown04 * unknownf0.y, info.unknown04 * unknownf0.z));
  }
  m_gameStuckMeter.update(info.unknown04);
  unknown2e0.update(info.unknown04);
  m_pluginManager.update(info);
  if (unknownf0.x != 0.0f && unknownf0.z != 0.0f) {
    GfFieldLocalSteer::UpdateInfo steerUpdate;
    steerUpdate.unknown00 = unknownc0;
    steerUpdate.unknown10 = info.unknown04;
    m_fieldLocalSteer.castRay(unknownc0);
    m_fieldLocalSteer.update(steerUpdate);
  } else {
    m_fieldLocalSteer.unknown28.unknown10 = 0.0f;
    m_fieldLocalSteer.unknown28.unknown14 = 0.0f;
    m_fieldLocalSteer.unknown28.unknown08 = 0.0f;
    m_fieldLocalSteer.unknown28.unknown0c = 0.0f;
  }
  updateNaviMeshObj(info.unknown04);
}

GfComBehaviorNpc::~GfComBehaviorNpc() {
  cleanup();
  disposeNaviMeshObj();
}

void GfComBehaviorNpc::updateNaviMeshObj(f32 deltaTime) {
  if (unknownb8 != nullptr && (unknownb8->unknown10 & 2) != 0) {
    const mm::Vec3 &position = getPos();
    unknownb8->setBeginPos(position);
    unknownb8->setEndPos(unknownc0);
    unknownb8->setMoveSpd(m_bdatInfo.unknown08 * deltaTime);
  }
}

void GfComBehaviorNpc::init(bool param1) {
  fw::ColiMoveObject *coli = getColiObject();
  if (coli != nullptr) {
    coli->setState(fw::COLI_STATE_UNKNOWN_1);
    if (param1) {
      coli->setColiType(fw::COLI_TYPE_UNKNOWN_1);
      coli->setPriority(200);
      coli->setState(fw::COLI_STATE_UNKNOWN_0);
    } else {
      coli->setColiType(fw::COLI_TYPE_UNKNOWN_0);
      coli->setPriority(900);
      coli->clearState(fw::COLI_STATE_UNKNOWN_0);
    }

    if (coli->unknowne8.get() != nullptr && coli->unknowne8.get()->unknown00 == fw::unknown031::TYPE_UNKNOWN_5) {
      coli->setPriority(900);
    }
  }

  if (unknownb8 != nullptr) {
    if (param1) {
      unknownb8->unknown10 |= 2;
    } else {
      unknownb8->unknown10 &= ~2;
    }
  }
}

void GfComBehaviorNpc::execTurnCmd(f32 angle) {
  angle += m_fieldLocalSteer.m_createInfo.m_GF_OBJ_HANDLE == unknown020 ? 0.0f : m_fieldLocalSteer.getCurAngle();
  unknown2e0.create(TFieldExecCmdTurn<GfComAsm>::CreateInfo(static_cast<GfObj *>(unknown08)->unknownf8, angle));
}

void GfComBehaviorNpc::execTurnCmd(f32 angle, f32 param2, f32 param3, f32 param4) {
  TFieldExecCmdTurn<GfComAsm>::CreateInfo info;
  info.unknown00 = static_cast<GfObj *>(unknown08)->unknownf8;
  info.unknown08 = (m_fieldLocalSteer.m_createInfo.m_GF_OBJ_HANDLE == unknown020 ? 0.0f : m_fieldLocalSteer.getCurAngle()) + angle;
  info.unknown0c = param3;
  info.unknown14 = param2;
  info.unknown18 = param4;
  unknown2e0.create(info);
}

void GfComBehaviorNpc::execTurnCmdToPos(const mm::Vec3 &position) {
  const mm::Vec3 &current = getPos();
  f32 angle = atan2f(position.x - current.x, position.z - current.z);
  angle += m_fieldLocalSteer.m_createInfo.m_GF_OBJ_HANDLE == unknown020 ? 0.0f : m_fieldLocalSteer.getCurAngle();
  unknown2e0.create(TFieldExecCmdTurn<GfComAsm>::CreateInfo(static_cast<GfObj *>(unknown08)->unknownf8, angle));
}

// 0x71005358fc (307 instructions): the speed is multiplied inside the `if` and the angle is computed before the transform is fetched; `setup->unknown40` instead of getScaleX()
// loads the float literal before the isKindOf test (first difference at +0x1cc, the same as the Mob copy). `half` stays a local (the average passed to unknown001 inline in the call: 308
// instructions); `goalAngle` places its atan2f call before the one of `angle`.
void GfComBehaviorNpc::moveToGoal(f32 deltaTime) {
  m_fieldMoveSpeed.update(deltaTime);
  updateNaviMeshObj(deltaTime);
  mm::Vec3 direction(0.0f, 0.0f, 0.0f);
  if (!getMoveVec(direction, unknownb8)) {
    direction = unknownc0 - getPos();
    direction.y = 0.0f;
  }

  if (!direction.unknown003()) {
    direction.unknown001();
    GfObjSetupNpc *setup = mm::mtl::dynamicCast<GfObjSetupNpc>(GfObjManager::getObjInfo(static_cast<GfObj *>(unknown08)->unknownf8)->unknown30);
    direction *= m_fieldMoveSpeed.unknown10 * 0.2777778f * setup->getScaleX();
  }

  unknownf0.x = direction.x;
  unknownf0.z = direction.z;
  if (m_fieldLocalSteer.m_createInfo.m_GF_OBJ_HANDLE != unknown020) {
    m_fieldLocalSteer.apply(unknownf0, unknownf0);
  }

  f32 goalAngle = atan2f(unknownf0.x, unknownf0.z);
  mm::Vec3 front = unknown08->getComponent<GfComTransform>()->unknown001()->unknown003().unknown10.rotate(mm::Vec3::unitZ);
  f32 angle = atan2f(front.x, front.z);
  f32 half = (angle + mm::unknown003(goalAngle - angle) * 0.1f) * 0.5f;
  unknownd0.unknown001(half);
  unknown08->getComponent<GfComTransform>()->unknown001()->unknown003().unknown10 = unknownd0;
}

void GfComBehaviorNpc::execTurnCmdToGoal() {
  mm::Vec3 position;
  if (getMoveVec(position, unknownb8)) {
    position += getPos();
  } else {
    position = unknownc0;
  }

  execTurnCmdToPos(position);
}

bool GfComBehaviorNpc::isArrivedToGoal() const {
  if (m_fieldLocalSteer.isTimeOutCollide()) {
    return true;
  }
  fw::ColiMoveObject *coli = getColiObject();
  if (coli == nullptr) {
    return false;
  }
  f32 height;
  f32 radius;
  const fw::unknown031 *shape = coli->unknowne8.get();
  if (shape != nullptr && shape->unknown00 == fw::unknown031::TYPE_UNKNOWN_3) {
    const fw::unknown134 *character = static_cast<const fw::unknown134 *>(shape);
    height = character->unknown04;
    radius = character->unknown08;
  } else {
    mm::Vec3 min;
    mm::Vec3 max;
    // The game ignores the result of the call (0x71005361b4) and reads min and max, which getAABB leaves unset when it returns false.
    coli->getAABB(min, max);
    f32 dx = max.x - min.x;
    f32 dz = max.z - min.z;
    radius = sqrtf(dx * dx + dz * dz) * 0.5f;
    height = max.y - min.y;
  }
  const mm::Vec3 &position = getPos();
  if (!(height < unknownc0.y - position.y)) {
    mm::Vec3 diff(unknownc0.x - position.x, 0.0f, unknownc0.z - position.z);
    f32 distanceSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    return !(radius * radius < distanceSq);
  }

  return false;
}

void GfComBehaviorNpc::Listener::onWkStandbyLogout() { m_comBehaviorNpc->unknown198 = nullptr; }

} // namespace gf

template bool gf::npc::StateBattle<gf::GfComBehaviorNpc>::isCondMatch(const gf::GfComBehaviorNpc &);
