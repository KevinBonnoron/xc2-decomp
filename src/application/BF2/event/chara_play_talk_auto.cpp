#include "event/chara_play_talk_auto.h"

#include "event/chara_obj.h"
#include "event/chara_play_action.h"
#include "event/cmd_variable.h"
#include "event/frame_manager.h"
#include "event/sche_manager.h"
#include "event/scheduler.h"
#include "gf/game/gf_game_message.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_util.h"
#include "mm_mtl/singleton.h"

namespace event {

CharaPlayTalkAuto::~CharaPlayTalkAuto() {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj != nullptr && unknown08.test(FLAG_UNKNOWN_2) && unknown08.test(FLAG_UNKNOWN_0)) {
    gf::MsgGameLipAction message(1);
    obj->sendMessage(obj, message);
  }
}

void CharaPlayTalkAuto::stanby(f32 life) {
  this->unknown20 = life;
  unknown08.set(FLAG_UNKNOWN_1);
}

void CharaPlayTalkAuto::play(gf::GfObj *obj) {
  if (obj != nullptr && !unknown08.test(FLAG_UNKNOWN_2)) {
    bool isNone = m_charaPlayAction->unknown001();
    if (unknown08.test(FLAG_UNKNOWN_0) && !isNone) {
      gf::MsgGameLipAction message(0);
      obj->sendMessage(obj, message);
      gf::MsgGameSetLipWeight weight(0.5f);
      obj->sendMessage(obj, weight);
    }
  }
}

void CharaPlayTalkAuto::idle() {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj != nullptr && unknown08.test(FLAG_UNKNOWN_2)) {
    if (unknown08.test(FLAG_UNKNOWN_0)) {
      gf::MsgGameLipAction message(1);
      obj->sendMessage(obj, message);
    }
    unknown20 = -1.0f;
  }
  unknown08.set(FLAG_UNKNOWN_1, false);
  unknown08.set(FLAG_UNKNOWN_2, false);
}

void CharaPlayTalkAuto::init() {}

ICmd::RESULT CharaPlayTalkAuto::update(const Param &param) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj == nullptr) {
    return RESULT_UNKNOWN_1;
  }
  f32 delta = static_cast<CharaObj *>(param.val(0).getUserdata())->getFrameInfo().unknown08;
  if (param.getFrame() <= 0) {
    stanby(param.val(1).getF32());
  }
  if (!unknown08.test(FLAG_UNKNOWN_2) && !mm::mtl::Singleton<ScheManager>::getPtr()->isPlay(Scheduler::ORDER_UNKNOWN_0, unknown10)) {
    play(obj);
    unknown08.set(FLAG_UNKNOWN_2);
  }
  unknown20 -= delta;
  if (unknown20 < 0.0f) {
    idle();
    return RESULT_UNKNOWN_1;
  }
  return RESULT_UNKNOWN_0;
}

void CharaPlayTalkAuto::term() {}

} // namespace event
