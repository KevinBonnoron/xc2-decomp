#include "event/chara_obj.h"

#include <math.h>

#include "bdat.h"
#include "event/alpha_manager.h"
#include "event/alpha_obj.h"
#include "event/attach_actor_base.h"
#include "event/attach_actor_cs.h"
#include "event/attach_actor_gf.h"
#include "event/chara_facial_util.h"
#include "event/chara_manager.h"
#include "event/chara_util.h"
#include "event/cmd_param.h"
#include "event/cmd_variable.h"
#include "event/debug_manager.h"
#include "event/group_manager.h"
#include "event/i_attach_actor.h"
#include "event/light_manager.h"
#include "event/manager.h"
#include "event/mdlstm_manager.h"
#include "event/memory_manager.h"
#include "event/model_manager.h"
#include "event/model_obj.h"
#include "event/model_util.h"
#include "event/offscr_manager.h"
#include "event/skip_manager.h"
#include "event/tar_axis.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_object_type.h"
#include "gf/event/gf_evt_model.h"
#include "gf/game/gf_game_party.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"

namespace event {

// 0x71000bd624, 592 instructions: every command and player is built inline (their constructors are the inline constructors of the headers, or the
// out of line ones that clang inlines here); the Vec3 members are constants (0, 0, 0), not Vec3::zero copies, because the game stores them with
// wzr/xzr. The reuse flag is read from the CharaManager singleton (guard, constructor and atexit inlined at 0x71000bdee8).
CharaObj::CharaObj(const char *name)
    : unknownca0(), unknownca4(0), m_name(name), unknowncec(static_cast<CHARA_TYPE>(0)), unknowncf0(0), unknownd38(0), unknownd3c(0), unknownd40(gf::unknown020), unknownd48(nullptr),
      m_modelObj(nullptr), m_iAttachActor(nullptr), m_eyeOffset(0.0f), m_pos(0.0f, 0.0f, 0.0f), unknown2fc0(0.0f, 0.0f, 0.0f), m_rot(0.0f, 0.0f, 0.0f), unknown2fe0(0.0f, 0.0f, 0.0f), m_frameInfo(),
      unknown3048(1.0f), unknown304c() {
  unknown3054 = mm::mtl::Singleton<CharaManager>::getPtr()->getReuseFlag();
}

const char *CharaObj::getName() const { return m_name.c_str(); }

// 0x71000bdf6c, 589 instructions (D2; the deleting D0 at 0x71000bec48 is the compiler's). The players are released in the order of the game (the
// dys updater after the ik updater), then the model by state. The game's jump table (0x7100f67dbc) has five entries for the states 2 to 6:
// 2, 3 and 6 share the ModelManager call (0x71000be0b4), but states 4 and 5 each have their own inlined MdlstmManager::dispose (0x71000be524 and
// 0x71000be6c0). A merged `case 4: case 5:` gives one copy (487 instructions instead of 589), so the two cases keep separate, identical bodies.
CharaObj::~CharaObj() {
  if (m_iAttachActor != nullptr) {
    delete m_iAttachActor;
    m_iAttachActor = nullptr;
  }
  m_charaPartUpdater.destroy();
  m_charaEffectPlayer.destroy();
  m_charaWinkPlayer.destroy();
  m_charaWeightPlayer.destroy();
  m_charaLensPlayer.destroy();
  m_charaTarPlayerMot.destroy();
  m_charaTarPlayer.destroy();
  m_charaIKUpdater.destroy();
  m_charaDysUpdater.destroy();
  switch (unknownca4) {
  case STATE_UNKNOWN_2:
  case STATE_UNKNOWN_3:
  case STATE_UNKNOWN_6:
    mm::mtl::Singleton<ModelManager>::getPtr()->destroyModel(m_modelObj, unknown3054);
    break;
  case STATE_UNKNOWN_4:
    mm::mtl::Singleton<MdlstmManager>::getPtr()->dispose(m_modelObj);
    break;
  case STATE_UNKNOWN_5:
    mm::mtl::Singleton<MdlstmManager>::getPtr()->dispose(m_modelObj);
    break;
  }
}

// 0x71000bec6c, 135 instructions: the Euler angles are written straight into the member, one angle per branch, which the out-parameter
// mm::quatToEuler does (the by-value form `m_rot = mm::quatToEuler(...)` costs six more instructions). The game reads the four
// components of the quaternion once from the getRotation() result (0x71000becfc); only a copy of the quaternion gives its register
// assignment (binding the returned reference directly gives s11 where the game has s14 at 0x71000bed00).
void CharaObj::createGfObj(gf::GF_OBJ_HANDLE *handle) {
  unknownd3c = 0;
  m_eyeOffset = 1.5f;
  unknownd40 = handle;
  gf::GfComTransform *transform = gf::GfObjUtil::getObj(handle)->getComponent<gf::GfComTransform>();
  m_pos = transform->getPosition();
  mm::Quat rotation = transform->getRotation();
  mm::quatToEuler(rotation, m_rot);
  unknownca4 = STATE_UNKNOWN_1;
  unknownd48 = nullptr;
}

void CharaObj::createGfObj(CHARA_TYPE type, u32 id, u32 param3, u32 param4) {
  // The game loads CharaManager::unknown10 before the first call (0x71000bef20, ldr w25) and tests
  // the bit later (0x71000bf12c, ubfx): this local places that load (ruling 2, P2).
  bool isUseHood = mm::mtl::Singleton<CharaManager>::getPtr()->isUseHood();
  if (param3 != 0) {
    mm::mtl::Singleton<OffscrManager>::getPtr()->createScreen(param3);
    mm::mtl::Singleton<LightManager>::getPtr()->loadOffScrLight(param3);
  }
  if (mm::mtl::Singleton<CharaManager>::getPtr()->isOffscrMode()) {
    param3 = mm::mtl::Singleton<CharaManager>::getPtr()->getOffscrID();
  }
  unknownd3c = param3;
  unknowncec = type;
  m_eyeOffset = 1.5f;
  unknowncf0 = id;
  if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode()) {
    unknownca4 = STATE_UNKNOWN_5;
    return;
  }
  ModelObj::OPTION option;
  option.unknown05 = isUseHood;
  option.unknown00 = param4;
  switch (type) {
  case CHARA_TYPE_UNKNOWN_1:
    // Second store of the same value, kept on purpose (ruling 5, P3): the game stores the OPTION
    // word before the switch (0x71000bf140, str w21,[sp,#8]) and again at the start of case 1
    // (0x71000bf15c); no other case stores it.
    option.unknown00 = param4;
    m_modelObj = mm::mtl::Singleton<ModelManager>::getPtr()->createModel(MODEL_TYPE_UNKNOWN_1, id, option, false, unknownd3c, unknown3054);
    break;
  case CHARA_TYPE_UNKNOWN_2:
    m_modelObj = mm::mtl::Singleton<ModelManager>::getPtr()->createModel(MODEL_TYPE_UNKNOWN_2, id, option, false, unknownd3c, unknown3054);
    break;
  case CHARA_TYPE_UNKNOWN_3:
    m_modelObj = mm::mtl::Singleton<ModelManager>::getPtr()->createModel(MODEL_TYPE_UNKNOWN_3, id, option, false, unknownd3c, unknown3054);
    break;
  case CHARA_TYPE_UNKNOWN_5:
    m_modelObj = mm::mtl::Singleton<ModelManager>::getPtr()->createModel(MODEL_TYPE_UNKNOWN_4, id, option, false, unknownd3c, unknown3054);
    break;
  }
  unknownca4 = STATE_UNKNOWN_2;
}

void CharaObj::createModel(const char *model, u32 param2, u32 param3) {
  if (param3 != 0) {
    mm::mtl::Singleton<OffscrManager>::getPtr()->createScreen(param3);
    mm::mtl::Singleton<LightManager>::getPtr()->loadOffScrLight(param3);
  }
  if (mm::mtl::Singleton<CharaManager>::getPtr()->isOffscrMode()) {
    param3 = mm::mtl::Singleton<CharaManager>::getPtr()->getOffscrID();
  }
  unknownd3c = param3;
  unknowncf4 = model;
  unknownd38 = param2;
  if (!mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode()) {
    m_modelObj = mm::mtl::Singleton<ModelManager>::getPtr()->createModel(model, false, unknownd3c, unknown3054);
    unknownca4 = STATE_UNKNOWN_3;
  } else {
    unknownca4 = STATE_UNKNOWN_4;
  }
}

void CharaObj::createGhost() {
  if (!mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode()) {
    m_modelObj = mm::mtl::Singleton<ModelManager>::getPtr()->createModel(unknown3054);
  }
  unknownca4 = STATE_UNKNOWN_6;
}

void CharaObj::clear() {
  unknown1738.eraseAll();
  unknown2088.eraseAll();
  unknown29d8.eraseAll();
}

void CharaObj::start() {
  if (unknownca4 == STATE_UNKNOWN_1) {
    return;
  }
  mm::mtl::Singleton<GroupManager>::getPtr()->push(this);
  if (unknownd40 != gf::unknown020) {
    mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(unknownd40, ALPHA_ATTR_UNKNOWN_1, 1.0f, 1.0f);
  }
  m_charaDysUpdater.resetDynamics(0);
  if (unknownca4 == STATE_UNKNOWN_5 || unknownca4 == STATE_UNKNOWN_2) {
    playWink(0, -1.0f, false, 0.0f, 0.0f, -1, true, true);
  }
}

void CharaObj::end() {
  clear();
  if (unknownca4 != STATE_UNKNOWN_1) {
    if (unknownd40 != gf::unknown020) {
      mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(unknownd40, ALPHA_ATTR_UNKNOWN_1, 0.0f, 1.0f);
    }
    mm::mtl::Singleton<GroupManager>::getPtr()->pop(this);
  }
}

void CharaObj::playWink(int type, f32 frame, bool isLoop, f32 lensX, f32 lensY, int lensType, bool isDirect, bool isAuto) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  unknown2088.erase(&m_charaPlayWink);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setS32(type);
  param.val(2).setF32(frame);
  param.val(3).setBool(isLoop);
  param.val(4).setF32(lensX);
  param.val(5).setF32(lensY);
  param.val(6).setS32(lensType);
  param.val(7).setBool(isDirect);
  param.val(8).setBool(isAuto);
  unknown2088.push_back(&m_charaPlayWink, param);
}

// 0x71000c00e0, 665 instructions.
void CharaObj::update(const FrameInfo &info) {
  if (!unknownca0.test(FLAG_UNKNOWN_3)) {
    initModel();
  }
  if (unknownca4 == STATE_UNKNOWN_1) {
    gf::GfObj *obj = gf::GfObjUtil::getObj(unknownd40);
    if (obj != nullptr) {
      gf::GfComTransform *transform = obj->getComponent<gf::GfComTransform>();
      m_pos = transform->getPosition();
      // The copies of the quaternion are the game's, as in createGfObj (without the two copies of this function: 663 instructions against 665).
      mm::Quat rotation = transform->getRotation();
      mm::quatToEuler(rotation, m_rot);
      unknown2fc0 = m_pos;
      unknown2fe0 = m_rot;
    }
  }
  unknown2ff0.unknown011(m_rot);
  // The game loads the position as one 64-bit and one 32-bit word before the first store of the translation row (0x71000c0398): this copy places those
  // loads (ruling 2). With setTrans(m_pos) the loads come after the rotation stores: 665 instructions, first difference at +0x29c (fneg against fmul).
  mm::Vec3 position = m_pos;
  unknown2ff0.setTrans(position);
  if (m_iAttachActor != nullptr) {
    if (unknownca0.test(FLAG_UNKNOWN_0)) {
      static_cast<AttachActorBase *>(m_iAttachActor)->setTransform(unknown2ff0);
    }
    if (unknownca0.test(FLAG_UNKNOWN_1)) {
      static_cast<AttachActorBase *>(m_iAttachActor)->setTransform(unknown2ff0);
    }
  }
  if (unknownca0.test(FLAG_UNKNOWN_3)) {
    gf::GfObj *obj = nullptr;
    if (unknownd40 != gf::unknown020) {
      obj = gf::GfObjUtil::getObj(unknownd40);
    }
    if (obj != nullptr) {
      if (unknownca0.test(FLAG_UNKNOWN_4)) {
        gf::GfComTransform *transform = obj->getComponent<gf::GfComTransform>();
        m_pos = transform->getPosition();
        mm::Quat rotation = transform->getRotation();
        mm::quatToEuler(rotation, m_rot);
      }
      if ((unknownca4 & ~1) == STATE_UNKNOWN_4) {
        fw::Transform bone;
        if (gf::GfObjAcc(unknownd40).getBoneTransform(bone, 0)) {
          mm::Mat44 matrix;
          bone.unknown001(matrix);
          m_pos = matrix.unknown004();
          mm::unknown002(matrix, m_rot);
          m_rot.x = -m_rot.x;
          m_rot.y = -m_rot.y;
          m_rot.z = -m_rot.z;
        }
      }
      int head = gf::GfObjAcc(unknownd40).getBoneIdx("JU_head");
      if (head >= 0) {
        fw::Transform bone;
        if (gf::GfObjAcc(unknownd40).getBoneTransform(bone, head)) {
          mm::Mat44 boneMatrix;
          bone.unknown001(boneMatrix);
          mm::Vec3 headPos = boneMatrix.unknown004();
          mm::Mat44 inverse = unknown2ff0;
          inverse.unknown012();
          // Only the y of the transformed point is kept (0x71000c0a00): the point goes through Mat44::unknown023, and its
          // x and z are dead. Written as pos.x * inverse.rows[0][1] + ... the copies of the head position are scheduled differently.
          m_eyeOffset = inverse.unknown023(mm::Vec3(headPos.x, headPos.y, headPos.z)).y;
        }
      }
    }
    // The not ready path of the game (tbz at 0x71000c0460) leaves the function: the eye position, the frame info and the queues are in this block.
    mm::Vec3 eye = m_pos + mm::Vec3(0.0f, m_eyeOffset, 0.0f);
    m_charaSetTar.unknown50 = eye;
    m_charaPlayWink.unknown50 = eye;
    m_frameInfo = info;
    if (!isCharaObjPause(info)) {
      unknown1738.update();
      unknown2088.update();
      if (unknownca0.test(FLAG_UNKNOWN_6)) {
        unknown3044 -= m_frameInfo.unknown04;
        if (unknown3044 < 0.0f) {
          exitModelStream();
          unknownca0.set(FLAG_UNKNOWN_6, false);
        }
      }
    }
  }
}

const mm::Vec3 &CharaObj::getPos() const { return m_pos; }

// The routine at 0x71000c19cc reads GfObjSetup::unknown0c (the layer copied from
// GfInitParam::unknown40); values 10 through 12 skip pause.
bool CharaObj::isCharaObjPause(const FrameInfo &info) const {
  gf::GfObjSetup *setup = gf::GfObjUtil::getObjSetup(unknownd40);
  if (setup != nullptr) {
    u32 unknown0c = setup->unknown0c;
    if (unknown0c - 10 < 3)
      return false;
  }
  if (info.unknown0c <= 0.0f) {
    if (info.unknown04 <= 0.0f)
      return true;
  }
  return false;
}

void CharaObj::renderAction() {
  m_charaPlayAction.render(m_pos, m_eyeOffset);
  m_charaPlayActionAuto.render(m_pos, m_eyeOffset);
}

f32 CharaObj::getEyeOffset() const { return m_eyeOffset; }

void CharaObj::renderHead() { m_charaPlayHead.render(m_pos, m_eyeOffset); }

void CharaObj::renderMotion() {
  m_charaPlayMotion.render(m_pos, m_eyeOffset);
  m_charaPlayMotionABC.render(m_pos, m_eyeOffset);
}

void CharaObj::renderFacial() { m_charaPlayFacial.render(m_pos, m_eyeOffset); }

void CharaObj::renderTalk() { m_charaPlayTalk.render(m_pos, m_eyeOffset); }

void CharaObj::renderWink() { m_charaPlayWink.render(m_pos, m_eyeOffset); }

void CharaObj::renderLens() { m_charaLensPlayer.render(m_pos, m_eyeOffset); }

void CharaObj::renderWeight() { m_charaWeightPlayer.render(m_pos, m_eyeOffset); }

void CharaObj::renderIK() { m_charaIKUpdater.render(m_pos, m_eyeOffset); }

// 0x71000c0b44, 927 instructions. Every state which set up its actor sets the flag and returns itself; the duplicates are
// merged after scheduling.
void CharaObj::initModel() {
  switch (unknownca4) {
  case STATE_UNKNOWN_1: {
    if (unknownd40 == gf::unknown020) {
      Manager::get()->failureSkip();
      break;
    }
    gf::GfObj *obj = gf::GfObjUtil::getObj(unknownd40);
    m_iAttachActor = new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) AttachActorGf(m_name.c_str(), unknownd40);
    unknownca0.set(FLAG_UNKNOWN_0, true);
    m_charaIKUpdater.create(unknownd40);
    m_charaWeightPlayer.create(unknownd40, this);
    m_charaTarPlayer.create(unknownd40, &m_charaIKUpdater);
    m_charaTarPlayerMot.create(unknownd40, &m_charaWeightPlayer);
    m_charaLensPlayer.create(&m_charaIKUpdater);
    m_charaDysUpdater.create(unknownd40);
    m_charaEffectPlayer.create(unknownd40);
    m_charaSetPos.unknown08 = unknownd40;
    m_charaSetRot.unknown08 = unknownd40;
    if (obj->unknown28 == gf::OBJECT_TYPE_NPC || gf::GfGameParty::isLeaderDriver(unknownd40)) {
      m_charaSetTar.unknown019(unknownd40, &m_charaTarPlayer, &m_charaTarPlayerMot, &m_charaLensPlayer, &m_charaDysUpdater, m_iAttachActor);
    }
    m_charaLinerPos.m_charaIKUpdater = &m_charaIKUpdater;
    m_charaLinerPos.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaLinerPos.unknown18 = unknownd3c;
    m_charaLinerRot.m_charaDysUpdater = &m_charaDysUpdater;
    if (mm::mtl::Singleton<CharaManager>::getPtr()->isAutoTalkMode() && (obj->unknown28 == gf::OBJECT_TYPE_NPC || gf::GfGameParty::isLeaderDriver(unknownd40))) {
      m_charaPlayActionAuto.unknown10 = unknownd40;
      m_charaPlayActionAuto.m_charaDysUpdater = &m_charaDysUpdater;
      m_charaPlayActionAuto.unknown08 |= CharaPlayActionAuto::FLAG_UNKNOWN_0;
    }
    if (mm::mtl::Singleton<CharaManager>::getPtr()->isAutoTalkMode() && (obj->unknown28 == gf::OBJECT_TYPE_NPC || gf::GfGameParty::isLeaderDriver(unknownd40))) {
      m_charaPlayTalkAuto.setup(unknownd40, &m_charaPlayAction);
    }
    m_charaPlayAction.unknown10 = unknownd40;
    m_charaPlayAction.unknown18 = unknownd48;
    m_charaPlayAction.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaPlayAction.m_charaSetIdle = &m_charaSetIdle;
    m_charaPlayAction.unknown08 |= CharaPlayAction::FLAG_UNKNOWN_0;
    m_charaFade.unknown08 = unknownd40;
    unknownca0.set(FLAG_UNKNOWN_3, true);
    return;
  }
  case STATE_UNKNOWN_2: {
    if (m_modelObj->isBusy()) {
      return;
    }
    unknownd40 = m_modelObj->unknown120;
    if (unknownd40 == gf::unknown020) {
      Manager::get()->failureSkip();
      break;
    }
    gf::GfObj *obj = gf::GfObjUtil::getObj(unknownd40);
    unknownd48 = m_modelObj->unknown128;
    m_iAttachActor = new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) AttachActorGf(m_name.c_str(), unknownd40);
    unknownca0.set(FLAG_UNKNOWN_0, true);
    m_charaIKUpdater.create(unknownd40);
    m_charaWeightPlayer.create(unknownd40, this);
    m_charaTarPlayer.create(unknownd40, &m_charaIKUpdater);
    m_charaTarPlayerMot.create(unknownd40, &m_charaWeightPlayer);
    m_charaLensPlayer.create(&m_charaIKUpdater);
    m_charaDysUpdater.create(unknownd40);
    m_charaEffectPlayer.create(unknownd40);
    m_charaPartUpdater.create(unknownd40, unknownd48);
    m_charaWinkPlayer.create(&m_charaWeightPlayer);
    m_charaSetPos.unknown08 = unknownd40;
    m_charaSetRot.unknown08 = unknownd40;
    m_charaWalkPos.unknown08 = unknownd40;
    m_charaWalkPos.m_charaIKUpdater = &m_charaIKUpdater;
    m_charaWalkPos.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaWalkPos.unknown20 = unknownd3c;
    m_charaLinerPos.m_charaIKUpdater = &m_charaIKUpdater;
    m_charaLinerPos.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaLinerPos.unknown18 = unknownd3c;
    m_charaLinerRot.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaTurnRot.unknown10 = unknownd40;
    m_charaTurnRot.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaSetTar.unknown019(unknownd40, &m_charaTarPlayer, &m_charaTarPlayerMot, &m_charaLensPlayer, &m_charaDysUpdater, m_iAttachActor);
    if (mm::mtl::Singleton<CharaManager>::getPtr()->isAutoTalkMode() && (obj->unknown28 == gf::OBJECT_TYPE_NPC || gf::GfGameParty::isLeaderDriver(unknownd40))) {
      m_charaPlayActionAuto.unknown10 = unknownd40;
      m_charaPlayActionAuto.m_charaDysUpdater = &m_charaDysUpdater;
      m_charaPlayActionAuto.unknown08 &= ~CharaPlayActionAuto::FLAG_UNKNOWN_0;
    }
    m_charaPlayAction.unknown10 = unknownd40;
    m_charaPlayAction.unknown18 = unknownd48;
    m_charaPlayAction.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaPlayAction.m_charaSetIdle = &m_charaSetIdle;
    m_charaPlayAction.unknown08 &= ~CharaPlayAction::FLAG_UNKNOWN_0;
    m_charaStopAction.unknown08 = unknownd40;
    m_charaPlayMotion.unknown10 = unknownd40;
    m_charaPlayMotion.m_charaIKUpdater = &m_charaIKUpdater;
    m_charaPlayMotion.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaPlayMotion.unknown08 = 1;
    m_charaPlayMotionABC.unknown10 = unknownd40;
    m_charaPlayMotionABC.m_charaIKUpdater = &m_charaIKUpdater;
    m_charaPlayMotionABC.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaPlayEva.unknown10 = unknownd48;
    m_charaPlayEva.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaPlayEva.unknown08 = 0;
    m_charaPlayEvaEff.unknown10 = unknownd48;
    m_charaPlayEvaEff.m_charaEffectPlayer = &m_charaEffectPlayer;
    m_charaPlayEvaEff.unknown08 = 0;
    m_charaPlayHead.unknown10 = unknownd40;
    m_charaPlayHead.m_charaWeightPlayer = &m_charaWeightPlayer;
    m_charaStopHead.unknown08 = unknownd40;
    m_charaStopHead.m_charaWeightPlayer = &m_charaWeightPlayer;
    m_charaPlayFacial.unknown10 = unknownd40;
    m_charaPlayFacial.m_charaWeightPlayer = &m_charaWeightPlayer;
    m_charaPlayTalk.unknown10 = unknownd40;
    m_charaPlayTalk.m_charaPlayFacial = &m_charaPlayFacial;
    m_charaPlayTalk.m_charaWeightPlayer = &m_charaWeightPlayer;
    m_charaPlayWink.setup(unknownd40, &m_charaPlayFacial, &m_charaWinkPlayer, &m_charaLensPlayer, m_iAttachActor);
    m_charaFade.unknown08 = unknownd40;
    m_charaSetIdle.unknown10 = unknownd40;
    m_charaSetIdle.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaMount.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaMount.unknown08 = unknownd48;
    ModelUtil::setupRenderState(unknownd40);
    if (unknownd3c != 0) {
      CharaUtil::setGravity(unknownd40, false);
    }
    mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(unknownd40, ALPHA_ATTR_UNKNOWN_1, 0.0f, 1.0f);
    unknownca0.set(FLAG_UNKNOWN_3, true);
    return;
  }
  case STATE_UNKNOWN_3: {
    if (m_modelObj->isBusy()) {
      return;
    }
    unknownd40 = m_modelObj->unknown120;
    if (unknownd40 == gf::unknown020) {
      Manager::get()->failureSkip();
      break;
    }
    unknownd48 = m_modelObj->unknown128;
    m_iAttachActor = new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) AttachActorGf(m_name.c_str(), unknownd40);
    unknownca0.set(FLAG_UNKNOWN_0, true);
    m_charaEffectPlayer.create(unknownd40);
    m_charaPartUpdater.create(unknownd40, unknownd48);
    m_charaDysUpdater.create(unknownd40);
    m_charaSetPos.unknown08 = unknownd40;
    m_charaSetRot.unknown08 = unknownd40;
    m_charaLinerPos.m_charaIKUpdater = &m_charaIKUpdater;
    m_charaLinerPos.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaLinerPos.unknown18 = unknownd3c;
    m_charaLinerRot.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaPlayMotion.unknown10 = unknownd40;
    m_charaPlayMotion.m_charaIKUpdater = &m_charaIKUpdater;
    m_charaPlayMotion.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaPlayMotion.unknown08 = 1;
    m_charaPlayMotionABC.unknown10 = unknownd40;
    m_charaPlayMotionABC.m_charaIKUpdater = &m_charaIKUpdater;
    m_charaPlayMotionABC.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaPlayEva.unknown10 = unknownd48;
    m_charaPlayEva.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaPlayEva.unknown08 = 0;
    m_charaPlayEvaEff.unknown10 = unknownd48;
    m_charaPlayEvaEff.m_charaEffectPlayer = &m_charaEffectPlayer;
    m_charaPlayEvaEff.unknown08 = 0;
    m_charaFade.unknown08 = unknownd40;
    m_charaSetIdle.unknown10 = unknownd40;
    m_charaSetIdle.m_charaDysUpdater = &m_charaDysUpdater;
    m_charaMount.unknown08 = unknownd48;
    m_charaMount.m_charaDysUpdater = &m_charaDysUpdater;
    ModelUtil::setupRenderState(unknownd40);
    if (unknownd3c != 0) {
      CharaUtil::setGravity(unknownd40, false);
    }
    mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(unknownd40, ALPHA_ATTR_UNKNOWN_1, 0.0f, 1.0f);
    unknownca0.set(FLAG_UNKNOWN_3, true);
    return;
  }
  case STATE_UNKNOWN_4:
    m_iAttachActor = new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) AttachActorCS(m_name.c_str());
    unknownca0.set(FLAG_UNKNOWN_1, true);
    unknownca0.set(FLAG_UNKNOWN_3, true);
    return;
  case STATE_UNKNOWN_5:
    m_iAttachActor = new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) AttachActorCS(m_name.c_str());
    unknownca0.set(FLAG_UNKNOWN_1, true);
    unknownca0.set(FLAG_UNKNOWN_3, true);
    return;
  case STATE_UNKNOWN_6:
    break;
  default:
    return;
  }
  unknownca0.set(FLAG_UNKNOWN_3, true);
}

// 0x71000c1a28, 224 instructions. The resets give the commands the values of the constructor (handles -1, pointers null) in the only statement order
// measured to schedule like the game (the order of the members: 13 rows, the same with the members of the commands in their own order: 8 rows; the
// (0, 1, 0) of CharaSetTar as a Vec3 temporary leaves the x outside the 44 byte memset: 6 rows).
void CharaObj::exitModelStream() {
  if (m_modelObj != nullptr) {
    if (unknownca4 == STATE_UNKNOWN_4) {
      mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(unknownd40, ALPHA_ATTR_UNKNOWN_1, 0.0f, 1.0f);
    }
    return;
  }
  if (unknownca0.test(FLAG_UNKNOWN_1)) {
    static_cast<AttachActorCS *>(m_iAttachActor)->setActor(gf::unknown020);
  }
  m_charaSetPos.unknown08 = gf::unknown020;
  m_charaSetRot.unknown08 = gf::unknown020;
  m_charaSetTar.unknown10 = gf::unknown020;
  m_charaSetTar.m_charaTarPlayer = nullptr;
  m_charaSetTar.m_charaTarPlayerMot = nullptr;
  m_charaSetTar.m_charaLensPlayer = nullptr;
  m_charaSetTar.m_charaDysUpdater = nullptr;
  m_charaSetTar.m_iAttachActor = nullptr;
  m_charaSetTar.unknown40.x = 0.0f;
  m_charaSetTar.unknown40.y = 1.0f;
  m_charaSetTar.unknown40.z = 0.0f;
  m_charaLinerRot.m_charaDysUpdater = nullptr;
  m_charaLinerPos.m_charaIKUpdater = nullptr;
  m_charaLinerPos.m_charaDysUpdater = nullptr;
  m_charaLinerPos.unknown18 = 0;
  m_charaPlayMotion.unknown10 = gf::unknown020;
  m_charaPlayMotion.m_charaDysUpdater = nullptr;
  m_charaPlayMotion.m_charaIKUpdater = nullptr;
  m_charaPlayMotion.unknown08 = 1;
  m_charaPlayEva.unknown08 = 0;
  m_charaPlayEva.unknown10 = nullptr;
  m_charaPlayEva.m_charaDysUpdater = nullptr;
  m_charaPlayEvaEff.unknown08 = 0;
  m_charaPlayEvaEff.unknown10 = nullptr;
  m_charaPlayEvaEff.m_charaEffectPlayer = nullptr;
  m_charaHideWpn.unknown08.clear();
  m_charaFade.unknown08 = gf::unknown020;
  m_charaSetIdle.unknown10 = gf::unknown020;
  m_charaSetIdle.m_charaDysUpdater = nullptr;
  m_charaMount.unknown08 = nullptr;
  m_charaMount.m_charaDysUpdater = nullptr;
  if (m_modelObj != nullptr) {
    mm::mtl::Singleton<MdlstmManager>::getPtr()->dispose(m_modelObj);
    m_modelObj = nullptr;
    unknownd48 = nullptr;
    unknownd40 = gf::unknown020;
  }
}

// The original flag names are unknown. The routine at 0x71000c1da8 tests
// bits 0 and 1 at +0xca0, then calls AttachActorBase::render for each set bit.
void CharaObj::renderBone() {
  if (m_iAttachActor != nullptr) {
    if (unknownca0.test(FLAG_UNKNOWN_0)) {
      static_cast<AttachActorBase *>(m_iAttachActor)->render();
    }
    if (unknownca0.test(FLAG_UNKNOWN_1)) {
      static_cast<AttachActorBase *>(m_iAttachActor)->render();
    }
  }
}

void CharaObj::tail(const FrameInfo &info) {
  if (!unknownca0.test(FLAG_UNKNOWN_3)) {
    return;
  }
  unknown29d8.update();
  m_charaPartUpdater.updateRequest();
  m_charaEffectPlayer.update(info.unknown0c);
  m_charaTarPlayer.update(info.unknown0c);
  m_charaTarPlayerMot.update(info.unknown0c);
  m_charaLensPlayer.update(info.unknown0c);
  m_charaIKUpdater.update(info.unknown0c);
  m_charaWinkPlayer.update(info.unknown0c);
  m_charaWeightPlayer.update(info.unknown0c);
  m_charaDysUpdater.update(info.unknown0c);
}

void CharaObj::setPos(const mm::Vec3 &pos) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  this->m_pos = pos;
  unknown29d8.erase(&m_charaSetPos);
  CmdParam param;
  param.val(0).setF32(pos.x);
  param.val(1).setF32(pos.y);
  param.val(2).setF32(pos.z);
  unknown29d8.push_back(&m_charaSetPos, param);
}

// The game (0x71000c41a8, 180 instructions) also calls atan2f in the cv == 0 arm (bl at 0x71000c42ec) and
// drops the result: the angle is assigned in both arms and tested after them, which clang threads (the
// call stays, atan2f may set errno). It loads pos.z before pos.x there (0x71000c42d4, ldr s1,[x23,#8]!);
// the local places that load (ruling 2, P2). Without it both arms start with the same loads and
// SimplifyCFG hoists them above the cv test (177 instructions). The distance test is `!(d > 0.1f)`
// (b.le at 0x71000c4294 also leaves for NaN) and the differences are written again after sqrtf as in
// the game, which reloads the members there.
void CharaObj::walkPos(const mm::Vec3 &pos, EVT_poscvtype cv, bool isRun) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  f32 angle;
  if (cv == 0) {
    f32 z = pos.z;
    angle = atan2f(pos.x - m_pos.x, z - m_pos.z);
    m_pos = pos;
  } else {
    if (!(sqrtf((pos.x - m_pos.x) * (pos.x - m_pos.x) + (pos.z - m_pos.z) * (pos.z - m_pos.z)) > 0.1f)) {
      return;
    }
    angle = atan2f(pos.x - m_pos.x, pos.z - m_pos.z);
  }
  if (cv >= 1 && cv <= 8) {
    m_rot.x = 0.0f;
    m_rot.y = angle;
    m_rot.z = 0.0f;
  }
  unknown2fc0 = pos;
  CmdParam param;
  param.val(0).setUserdata(this);
  param.unknown001(1, pos);
  param.val(4).setS32(cv);
  param.val(5).setBool(isRun);
  CmdQueue<QUEUE_UNKNOWN_8, 0> *target = &unknown1738;
  if (cv == 0) {
    if (unknown1738.isExist(&m_charaWalkPos)) {
      unknown1738.erase(&m_charaWalkPos);
    }
    target = &unknown2088;
  }
  target->push_back(&m_charaWalkPos, param);
  m_charaPlayEva.setPos(pos);
}

void CharaObj::linerPos(const mm::Vec3 &pos, bool isWalk, f32 frame, CV_TYPE cv) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  mm::Vec3 to = pos;
  if (isWalk) {
    CharaUtil::adjestPosY(to, nullptr);
  }
  if (frame == 0.0f) {
    this->m_pos = to;
    unknown2fc0 = to;
    unknown2088.erase(&m_charaLinerPos);
  } else {
    unknown2fc0 = to;
  }
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setF32(to.x);
  param.val(2).setF32(to.y);
  param.val(3).setF32(to.z);
  param.val(4).setF32(frame);
  param.val(5).setS32(cv);
  unknown2088.push_back(&m_charaLinerPos, param);
  m_charaPlayEva.setPos(pos);
}

const mm::Vec3 &CharaObj::getPosTo() const {
  if (unknown1738.isExist(&m_charaWalkPos) || unknown2088.isExist(&m_charaWalkPos) || unknown2088.isExist(&m_charaLinerPos)) {
    return unknown2fc0;
  }
  return m_pos;
}

void CharaObj::setRot(const mm::Vec3 &rot) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  this->m_rot = rot;
  unknown29d8.erase(&m_charaSetRot);
  CmdParam param;
  param.val(0).setF32(rot.x);
  param.val(1).setF32(rot.y);
  param.val(2).setF32(rot.z);
  unknown29d8.push_back(&m_charaSetRot, param);
}

void CharaObj::turnRot(const mm::Vec3 &rot, EVT_rotcvtype cv, f32 frame) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  this->m_rot = rot;
  unknown2fe0 = rot;
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setF32(rot.x);
  param.val(2).setF32(rot.y);
  param.val(3).setF32(rot.z);
  param.val(4).setS32(cv);
  param.val(5).setF32(frame);
  CmdQueue<QUEUE_UNKNOWN_8, 0> *target = &unknown1738;
  if (cv == 0) {
    if (unknown1738.isExist(&m_charaTurnRot)) {
      unknown1738.erase(&m_charaTurnRot);
    }
    target = &unknown2088;
  }
  target->push_back(&m_charaTurnRot, param);
}

void CharaObj::linerRot(const mm::Vec3 &rot, f32 frame, CV_TYPE cv) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  if (frame == 0.0f) {
    this->m_rot = rot;
    unknown2fe0 = rot;
    unknown2088.erase(&m_charaLinerRot);
  } else {
    unknown2fe0 = rot;
  }
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setF32(rot.x);
  param.val(2).setF32(rot.y);
  param.val(3).setF32(rot.z);
  param.val(4).setF32(frame);
  param.val(5).setS32(cv);
  unknown2088.push_back(&m_charaLinerRot, param);
}

const mm::Vec3 &CharaObj::getRot() const { return m_rot; }

const mm::Vec3 &CharaObj::getRotTo() const {
  if (unknown1738.isExist(&m_charaTurnRot) || unknown2088.isExist(&m_charaTurnRot) || unknown2088.isExist(&m_charaLinerRot)) {
    return unknown2fe0;
  }
  return m_rot;
}

bool CharaObj::isTurnable() const { return !unknown29d8.isExist(&m_charaSetRot); }

void CharaObj::setTar(const TarAxis &axis, f32 frame, EVT_tarcvtype cv, EVT_aimtype aim, f32 weight, f32 speed) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  if (mm::mtl::Singleton<CharaManager>::getPtr()->isSystemTicket960() && CharaFacialUtil::checkBdatID(unknownd40, 2) && unknown1738.isExist(&m_charaPlayAction) &&
      (m_charaPlayAction.getType() == 6 || m_charaPlayAction.getType() == 11)) {
    return;
  }
  unknown29d8.erase(&m_charaSetTar);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setS32(axis.getAxis());
  param.val(2).setF32(axis.getTar().x);
  param.val(3).setF32(axis.getTar().y);
  param.val(4).setF32(axis.getTar().z);
  param.val(5).setF32(frame);
  param.val(6).setS32(cv);
  param.val(7).setS32(aim);
  param.val(8).setF32(weight);
  param.val(9).setF32(speed);
  unknown29d8.push_back(&m_charaSetTar, param);
}

void CharaObj::resetTar() { unknown29d8.erase(&m_charaSetTar); }

const mm::Vec3 &CharaObj::getTar() const { return m_charaSetTar.getTar(); }

bool CharaObj::isTar() const { return unknown29d8.isExist(&m_charaSetTar); }

void CharaObj::setLensTarget(const mm::Vec2 &target) { m_charaLensPlayer.setManualTarget(true, target, true); }

const mm::Vec2 &CharaObj::getLensTarget() const { return m_charaLensPlayer.getTarget(); }

void CharaObj::setIdle(int type) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  unknown1738.erase(&m_charaSetIdle);
  unknown1738.erase(&m_charaPlayActionAuto);
  unknown1738.erase(&m_charaPlayAction);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setS32(type);
  unknown1738.push_back(&m_charaSetIdle, param);
}

int CharaObj::getIdle() const {
  if (unknown1738.isExist(&m_charaSetIdle)) {
    return m_charaSetIdle.getType();
  }
  return 0;
}

void CharaObj::playAutoAction(f32 frame) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  if (!mm::mtl::Singleton<CharaManager>::getPtr()->isAutoTalkMode()) {
    return;
  }
  unknown1738.erase(&m_charaSetIdle);
  unknown1738.erase(&m_charaPlayActionAuto);
  unknown1738.erase(&m_charaPlayAction);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setF32(frame);
  unknown1738.push_back(&m_charaPlayActionAuto, param);
}

void CharaObj::playAction(int type, f32 frame, bool isLoop, bool isBlend) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  if (mm::mtl::Singleton<CharaManager>::getPtr()->isSeamlessAction() && unknown1738.isExist(&m_charaPlayAction) && m_charaPlayAction.getType() == type) {
    m_charaPlayAction.keep();
    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("action seamless");
  }
  if (mm::mtl::Singleton<CharaManager>::getPtr()->isSystemTicket960() && CharaFacialUtil::checkBdatID(unknownd40, 2) && (type == 11 || type == 6)) {
    resetTar();
  }
  unknown1738.erase(&m_charaSetIdle);
  unknown1738.erase(&m_charaPlayActionAuto);
  unknown1738.erase(&m_charaPlayAction);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setS32(type);
  param.val(2).setF32(frame);
  param.val(3).setBool(isLoop);
  param.val(4).setBool(isBlend);
  unknown1738.push_back(&m_charaPlayAction, param);
}

void CharaObj::stopAction() {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  if (unknown1738.isExist(&m_charaPlayAction)) {
    unknown1738.erase(&m_charaPlayAction);
    unknown1738.push_back(&m_charaStopAction, CmdParam());
  }
}

int CharaObj::getAction() const {
  if (unknown1738.isExist(&m_charaPlayAction)) {
    return m_charaPlayAction.getType();
  }
  return 0;
}

f32 CharaObj::getActionLastFrame() const {
  if (unknown1738.isExist(&m_charaPlayAction)) {
    return m_charaPlayAction.getLastFrame();
  }
  return 0.0f;
}

// Inferred helper: the first four variables of the motion, eva and eva effect commands; original name unknown. Three users in playMotion
// (0x71000c5d50, 228 instructions): with the helper the function matches (228 instructions, no differing line).
static void unknown001(CmdParam &param, CharaObj *chara, const char *name, f32 frame, f32 blend) {
  param.val(0).setUserdata(chara);
  param.val(1).setStr(name);
  param.val(2).setF32(frame);
  param.val(3).setF32(blend);
}

void CharaObj::playMotion(const char *name, f32 frame, f32 blend, f32 speed) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  if (mm::mtl::Singleton<DebugManager>::getPtr()->isFailureSkip()) {
    return;
  }
  if ((unknownca4 & ~1) == 4) {
    initModelStream();
    unknownca0.set(FLAG_UNKNOWN_6);
    unknown3044 = frame;
  }
  unknown2088.erase(&m_charaPlayMotion);
  unknown2088.erase(&m_charaPlayMotionABC);
  CmdParam param;
  unknown001(param, this, name, frame, blend);
  param.val(4).setF32(speed);
  unknown2088.push_back(&m_charaPlayMotion, param);
  if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode()) {
    unknown2088.erase(&m_charaPlayEva);
    unknown2088.erase(&m_charaPlayEvaEff);
    unknown2088.erase(&m_charaHideWpn);
    unknown001(param, this, name, frame, blend);
    unknown2088.push_back(&m_charaPlayEva, param);
    unknown001(param, this, name, frame, blend);
    unknown2088.push_back(&m_charaPlayEvaEff, param);
    param.val(0).setUserdata(this);
    param.val(1).setF32(frame);
    unknown2088.push_back(&m_charaHideWpn, param);
  }
}

// Inferred role: plays the idle motion of the driver or blade on both weapons; original name unknown.
template <class T> static void unknown900(T *model, gf::GF_OBJ_HANDLE *const &handle) {
  if (model == nullptr) {
    return;
  }
  gf::GF_OBJ_HANDLE *weapon = model->getWeaponHandleRight();
  if (weapon != gf::unknown020) {
    const char *motion = gf::GfObjUtil::getAssetMotionName(weapon);
    const char *base = gf::GfObjUtil::getModelBaseName(handle);
    if (motion != nullptr && base != nullptr && *motion != '\0' && *base != '\0') {
      mm::mtl::FixStr<64> name;
      name.format("%s_%s_idle", motion, base);
      model->playAnimWeaponRightCS(name.c_str());
    }
  }
  weapon = model->getWeaponHandleLeft();
  if (weapon != gf::unknown020) {
    const char *motion = gf::GfObjUtil::getAssetMotionName(weapon);
    const char *base = gf::GfObjUtil::getModelBaseName(handle);
    if (motion != nullptr && base != nullptr && *motion != '\0' && *base != '\0') {
      mm::mtl::FixStr<64> name;
      name.format("%s_%s_idle", motion, base);
      model->playAnimWeaponLeftCS(name.c_str());
    }
  }
  model->setWeaponFieldMount();
}

// Inferred role: the type of the model, -1 without a model; original name unknown.
static int unknown901(const gf::GfEvtModel *model) { return model != nullptr ? model->unknown18 : -1; }

// Inferred role: shows or hides one weapon of the model; original name unknown.
template <class T> static void unknown902(T *model, bool isLeft, bool isDisp) {
  if (model != nullptr) {
    model->setDispWeapon(isLeft, isDisp);
  }
}

// 0x71000c60e0, 1152 instructions. isDisp is a variable: the game reads the name again after the value.
void CharaObj::initModelStream() {
  if (m_modelObj != nullptr) {
    if (unknownca4 == STATE_UNKNOWN_4) {
      mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(unknownd40, ALPHA_ATTR_UNKNOWN_1, 1.0f, 1.0f);
    }
    if (unknownca4 == STATE_UNKNOWN_5) {
      mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(unknownd40, ALPHA_ATTR_UNKNOWN_1, 1.0f, 1.0f);
    }
    return;
  }
  exitModelStream();
  bool isStream = false;
  bool isWeapon = false;
  u32 weaponId = 0;
  bool isLeft = false;
  m_modelObj = nullptr;
  if (unknownca4 == STATE_UNKNOWN_5) {
    isStream = true;
    switch (unknowncec) {
    case CHARA_TYPE_UNKNOWN_1:
      m_modelObj = mm::mtl::Singleton<MdlstmManager>::getPtr()->build(MODEL_TYPE_UNKNOWN_1, unknowncf0, unknownd3c);
      break;
    case CHARA_TYPE_UNKNOWN_2:
      m_modelObj = mm::mtl::Singleton<MdlstmManager>::getPtr()->build(MODEL_TYPE_UNKNOWN_2, unknowncf0, unknownd3c);
      break;
    case CHARA_TYPE_UNKNOWN_3:
      m_modelObj = mm::mtl::Singleton<MdlstmManager>::getPtr()->build(MODEL_TYPE_UNKNOWN_3, unknowncf0, unknownd3c);
      break;
    case CHARA_TYPE_UNKNOWN_5:
      m_modelObj = mm::mtl::Singleton<MdlstmManager>::getPtr()->build(MODEL_TYPE_UNKNOWN_4, unknowncf0, unknownd3c);
      break;
    default:
      break;
    }
  }
  if (m_modelObj == nullptr && unknownca4 == STATE_UNKNOWN_4) {
    m_modelObj = mm::mtl::Singleton<MdlstmManager>::getPtr()->build(unknowncf4.c_str(), unknownd3c);
    if (m_modelObj->unknown10 == MODEL_TYPE_UNKNOWN_5) {
      weaponId = m_modelObj->unknown14;
      isLeft = m_modelObj->m_OPTION.unknown04 != 0;
      isWeapon = true;
    }
  }
  unknownd40 = m_modelObj->unknown120;
  unknownd48 = m_modelObj->unknown128;
  m_charaIKUpdater.create(unknownd40);
  m_charaWeightPlayer.create(unknownd40, this);
  m_charaTarPlayer.create(unknownd40, &m_charaIKUpdater);
  m_charaTarPlayerMot.create(unknownd40, &m_charaWeightPlayer);
  m_charaLensPlayer.create(&m_charaIKUpdater);
  m_charaDysUpdater.create(unknownd40);
  m_charaEffectPlayer.create(unknownd40);
  m_charaPartUpdater.create(unknownd40, unknownd48);
  m_charaWinkPlayer.create(&m_charaWeightPlayer);
  m_charaSetPos.unknown08 = unknownd40;
  m_charaSetRot.unknown08 = unknownd40;
  m_charaSetTar.unknown019(unknownd40, &m_charaTarPlayer, &m_charaTarPlayerMot, &m_charaLensPlayer, &m_charaDysUpdater, m_iAttachActor);
  m_charaLinerPos.m_charaIKUpdater = &m_charaIKUpdater;
  m_charaLinerPos.m_charaDysUpdater = &m_charaDysUpdater;
  m_charaLinerPos.unknown18 = unknownd3c;
  m_charaLinerRot.m_charaDysUpdater = &m_charaDysUpdater;
  m_charaPlayMotion.unknown10 = unknownd40;
  m_charaPlayMotion.m_charaIKUpdater = &m_charaIKUpdater;
  m_charaPlayMotion.m_charaDysUpdater = &m_charaDysUpdater;
  m_charaPlayMotion.unknown08 = !(isStream || isWeapon);
  m_charaPlayEva.unknown10 = unknownd48;
  m_charaPlayEva.m_charaDysUpdater = &m_charaDysUpdater;
  m_charaPlayEva.unknown08 = isStream ? CharaPlayEva::FLAG_UNKNOWN_0 : 0;
  if (isWeapon) {
    m_charaPlayEva.unknown08 |= CharaPlayEva::FLAG_UNKNOWN_1;
  }
  m_charaPlayEvaEff.unknown10 = unknownd48;
  m_charaPlayEvaEff.m_charaEffectPlayer = &m_charaEffectPlayer;
  m_charaPlayEvaEff.unknown08 = 0;
  m_charaHideWpn.unknown08.clear();
  if (isWeapon) {
    m_charaHideWpn.unknown08.set(CharaHideWpn::FLAG_UNKNOWN_0, true);
    m_charaHideWpn.unknown08.set(CharaHideWpn::FLAG_UNKNOWN_1, isLeft);
    m_charaHideWpn.unknown0c = weaponId;
  } else {
    m_charaHideWpn.unknown08.set(CharaHideWpn::FLAG_UNKNOWN_0, false);
  }
  m_charaMount.unknown08 = unknownd48;
  m_charaFade.unknown08 = unknownd40;
  m_charaSetIdle.unknown10 = unknownd40;
  m_charaSetIdle.m_charaDysUpdater = &m_charaDysUpdater;
  m_charaMount.m_charaDysUpdater = &m_charaDysUpdater;
  if (unknownca0.test(FLAG_UNKNOWN_1)) {
    static_cast<AttachActorCS *>(m_iAttachActor)->setActor(unknownd40);
  }
  ModelUtil::setupRenderState(unknownd40);
  CharaUtil::setGravity(unknownd40, false);
  m_charaIKUpdater.setFootIK(false, CharaIKUpdater::FOOT_TYPE_UNKNOWN_0);
  if (unknownd38 != 0) {
    const char *names[] = {"ExtraParts1", "ExtraParts2", "ExtraParts3", "ExtraParts4", "ExtraParts5", "ExtraParts6", nullptr};
    u8 *bdat = Bdat::getFP("RSC_NpcList");
    Bdat::getIdTop(bdat);
    Bdat::getIdCount(bdat);
    for (const char **name = names; *name != nullptr; name++) {
      bool isDisp = Bdat::getVal(bdat, *name, unknownd38).valueU8;
      m_charaPartUpdater.setExtDisp(*name, isDisp);
    }
  }
  if (unknown901(unknownd48) == gf::GF_EVT_MODEL_UNKNOWN_0) {
    unknown900(static_cast<gf::GfEvtModelDriver *>(unknownd48), unknownd40);
  }
  if (unknown901(unknownd48) == gf::GF_EVT_MODEL_UNKNOWN_1) {
    unknown900(static_cast<gf::GfEvtModelBlade *>(unknownd48), unknownd40);
  }
  updateScaleWeapon();
  updateHideWeapon(false);
  updateHideWeapon(true);
  updateDispJiji();
}

void CharaObj::playMotionABC(const char *nameA, const char *nameB, const char *nameC, f32 frameA, f32 frameB, f32 frameC, f32 blendA, f32 blendB, f32 blendC) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  unknown2088.erase(&m_charaPlayMotion);
  unknown2088.erase(&m_charaPlayMotionABC);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setStr(nameA);
  param.val(2).setStr(nameB);
  param.val(3).setStr(nameC);
  param.val(4).setF32(frameA);
  param.val(5).setF32(frameB);
  param.val(6).setF32(frameC);
  param.val(7).setF32(blendA);
  param.val(8).setF32(blendB);
  param.val(9).setF32(blendC);
  unknown2088.push_back(&m_charaPlayMotionABC, param);
}

void CharaObj::playHead(int type, f32 life, bool isBlendIn, bool isBlendOut) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  unknown2088.erase(&m_charaPlayHead);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setS32(type);
  param.val(2).setF32(life);
  param.val(3).setBool(isBlendIn);
  param.val(4).setBool(isBlendOut);
  unknown2088.push_back(&m_charaPlayHead, param);
}

void CharaObj::stopHead() {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  if (unknown2088.isExist(&m_charaPlayHead)) {
    unknown2088.erase(&m_charaPlayHead);
    unknown2088.push_back(&m_charaStopHead, CmdParam());
  }
}

int CharaObj::getHead() const {
  if (unknown2088.isExist(&m_charaPlayHead)) {
    return m_charaPlayHead.getType();
  }
  return 0;
}

void CharaObj::playFacial(int type, f32 life, int browType, f32 browWeight, int eyeType, f32 eyeWeight, int lipType, f32 lipWeight, f32 blendIn, f32 blendOut) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  unknown2088.erase(&m_charaPlayFacial);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setS32(type);
  param.val(2).setF32(life);
  param.val(3).setS32(browType);
  param.val(4).setF32(browWeight);
  param.val(5).setS32(eyeType);
  param.val(6).setF32(eyeWeight);
  param.val(7).setS32(lipType);
  param.val(8).setF32(lipWeight);
  param.val(9).setF32(blendIn);
  param.val(10).setF32(blendOut);
  unknown2088.push_back(&m_charaPlayFacial, param);
}

int CharaObj::getFacial() const {
  if (unknown2088.isExist(&m_charaPlayFacial)) {
    return m_charaPlayFacial.getType();
  }
  return 0;
}

void CharaObj::playAutoTalk(f32 frame) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  if (!mm::mtl::Singleton<CharaManager>::getPtr()->isAutoTalkMode()) {
    return;
  }
  unknown2088.erase(&m_charaPlayTalkAuto);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setF32(frame);
  unknown2088.push_back(&m_charaPlayTalkAuto, param);
}

void CharaObj::playTalk(bool isManual, f32 frame, bool isBlend, bool isAuto, f32 openMin, f32 openMax, f32 closeMin, f32 closeMax) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  if (!isManual && unknown2088.isExist(&m_charaPlayTalk) && m_charaPlayTalk.isManual()) {
    return;
  }
  unknown2088.erase(&m_charaPlayTalk);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setBool(isManual);
  param.val(2).setF32(frame);
  param.val(3).setBool(isBlend);
  param.val(4).setBool(isAuto);
  param.val(5).setF32(openMin);
  param.val(6).setF32(openMax);
  param.val(7).setF32(closeMin);
  param.val(8).setF32(closeMax);
  unknown2088.push_back(&m_charaPlayTalk, param);
}

void CharaObj::mount(CharaObj *target, const char *bone, const mm::Vec3 &pos, const mm::Vec3 &rot) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  unknown2088.erase(&m_charaMount);
  if (target == nullptr) {
    CmdParam param;
    param.val(0).setUserdata(nullptr);
    param.val(1).setStr("");
    param.unknown001(2, mm::Vec3(0.0f, 0.0f, 0.0f));
    param.unknown001(5, mm::Vec3(0.0f, 0.0f, 0.0f));
    unknown2088.push_back(&m_charaMount, param);
    unknownca0.unknown004(FLAG_UNKNOWN_4);
  } else {
    CmdParam param;
    param.val(0).setUserdata(target->unknownd48);
    param.val(1).setStr(bone);
    param.unknown001(2, pos);
    param.unknown001(5, rot);
    unknown2088.push_back(&m_charaMount, param);
    unknownca0.set(FLAG_UNKNOWN_4);
  }
}

void CharaObj::resetDynamics(int frame) { m_charaDysUpdater.resetDynamics(frame); }

void CharaObj::playFade(bool isOut, f32 frame) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  unknown2088.erase(&m_charaFade);
  CmdParam param;
  param.val(0).setUserdata(this);
  param.val(1).setBool(isOut);
  param.val(2).setF32(frame);
  unknown2088.push_back(&m_charaFade, param);
  unknownca0.set(FLAG_UNKNOWN_5, isOut);
}

bool CharaObj::isFadeOut() const { return unknownca0.test(FLAG_UNKNOWN_5); }

void CharaObj::playVolumeFade(CharaEffectPlayer::VF_TYPE type, int id, const mm::Vec3 &position, const mm::Vec3 &scale, f32 frame, f32 rate, int mode, f32 speed) {
  m_charaEffectPlayer.playVolumeFade(type, id, position, scale, frame, rate, mode, speed);
}

void CharaObj::playVolumeFadeAnim(CharaEffectPlayer::VF_TYPE type, f32 rate, f32 frame) { m_charaEffectPlayer.playVolumeFadeAnim(type, rate, frame); }

void CharaObj::stopVolumeFade(CharaEffectPlayer::VF_TYPE type) { m_charaEffectPlayer.stopVolumeFade(type); }

void CharaObj::playRimBloom(int id) { m_charaEffectPlayer.playRimBloom(id); }

void CharaObj::stopRimBloom() { m_charaEffectPlayer.stopRimBloom(); }

void CharaObj::setExtDisp(const char *name, bool isDisp) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  m_charaPartUpdater.setExtDisp(name, isDisp);
}

void CharaObj::setExtDispWeapon(const char *name, bool isDisp) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  m_charaPartUpdater.setExtDispWeapon(name, isDisp);
}

void CharaObj::setExtParam(const char *name, f32 value) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  m_charaPartUpdater.setExtParam(name, value);
}

void CharaObj::setScaleWeapon(f32 scale) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  unknown3048 = scale;
  updateScaleWeapon();
}

void CharaObj::updateScaleWeapon() {
  if (unknownd48 != nullptr && unknownd48->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_2) {
    static_cast<gf::GfEvtModelWeapon *>(unknownd48)->setScale(unknown3048);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling
// build gives a symbol. Shows or hides one weapon of the model for setHideWeapon (0x71000c8694): only as an inlined function, optimised once on its own and
// again in the caller, is the type of the model reused from one test to the next. About 100 forms of the three tests written in setHideWeapon give 88 to 92
// instructions with 2 or more wrong branch targets; updateHideWeapon (0x71000c8804) has the same tests and does not match through this helper.
inline void CharaObj::setDispWeaponModel(bool isLeft, bool isDisp) {
  if (unknownd48 != nullptr) {
    if (unknown901(unknownd48) == gf::GF_EVT_MODEL_UNKNOWN_0) {
      unknown902(static_cast<gf::GfEvtModelDriver *>(unknownd48), isLeft, isDisp);
    }
    if (unknown901(unknownd48) == gf::GF_EVT_MODEL_UNKNOWN_1) {
      unknown902(static_cast<gf::GfEvtModelBlade *>(unknownd48), isLeft, isDisp);
    }
    if (unknown901(unknownd48) == gf::GF_EVT_MODEL_UNKNOWN_5) {
      unknown902(static_cast<gf::GfEvtModelEnemy *>(unknownd48), isLeft, isDisp);
    }
  }
}

void CharaObj::setHideWeapon(WPNHIDEID id, bool isHide, bool isLeft) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  bool isDisp;
  u32 &flags = unknown304c[isLeft];
  if (isHide) {
    flags |= 1 << id;
    isDisp = false;
  } else {
    flags &= ~(1 << id);
    isDisp = flags == 0;
  }
  setDispWeaponModel(isLeft, isDisp);
}

// 0x71000c8804, 50 instructions. isDisp is computed before the guard: inside it the mask of isLeft is shared with the first call's argument (49 instructions).
void CharaObj::updateHideWeapon(bool isLeft) {
  bool isDisp = unknown304c[isLeft] == 0;
  if (unknownd48 != nullptr) {
    if (unknown901(unknownd48) == gf::GF_EVT_MODEL_UNKNOWN_0) {
      unknown902(static_cast<gf::GfEvtModelDriver *>(unknownd48), isLeft, isDisp);
    }
    if (unknown901(unknownd48) == gf::GF_EVT_MODEL_UNKNOWN_1) {
      unknown902(static_cast<gf::GfEvtModelBlade *>(unknownd48), isLeft, isDisp);
    }
    if (unknown901(unknownd48) == gf::GF_EVT_MODEL_UNKNOWN_5) {
      unknown902(static_cast<gf::GfEvtModelEnemy *>(unknownd48), isLeft, isDisp);
    }
  }
}

void CharaObj::setDispJiji(bool isDisp) {
  if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
    return;
  }
  unknownca0.set(FLAG_UNKNOWN_7, isDisp);
  updateDispJiji();
}

void CharaObj::updateDispJiji() {
  if (unknownd48 != nullptr && unknownd48->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_0) {
    bool isDisp = unknownca0.test(FLAG_UNKNOWN_7);
    if (gf::GfObjAcc(unknownd48->m_GF_OBJ_HANDLE).getBdatId() == 1 && unknownd48 != nullptr) {
      static_cast<gf::GfEvtModelDriver *>(unknownd48)->setDispJiji(isDisp);
    }
  }
}

template void CmdQueue<CharaObj::SUB_QUEUE_UNKNOWN_5, 0>::update();
template CmdQueue<CharaObj::SUB_QUEUE_UNKNOWN_5, 0>::~CmdQueue();

} // namespace event
