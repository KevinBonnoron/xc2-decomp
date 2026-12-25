#include "event/rand_player.h"

#include "bdat.h"
#include "event/chara_obj.h"
#include "event/chara_util.h"
#include "event/cmd_param.h"
#include "event/cmd_variable.h"
#include "event/manager.h"
#include "event/object.h"
#include "event/object_chara.h"
#include "event/rand_util.h"
#include "event/tar_axis.h"
#include "event/text_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/singleton.h"

enum EVT_aimtype : int;
enum EVT_tarcvtype : int;

namespace event {

const char *RandPlayer::MSBDAT = "fld_randomtalk";

ICmd::RESULT RandPlayer::Warp::update(const Param &param) {
  if (param.getFrame() == 0) {
    gf::GfGameParty::judgeRandomTalkWarp();
  }
  return RESULT_UNKNOWN_1;
}

ICmd::RESULT RandPlayer::Wait::update(const Param &param) {
  Object *object = RandUtil::searchByID(param.val(0).getS32());
  if (param.getFrame() < 60 && object->getType() == OBJTYPE_UNKNOWN_2 && !gf::GfObjUtil::isStanbyTalkingPlayer(static_cast<ObjectChara *>(object)->getCharaObj()->getHandle())) {
    return RESULT_UNKNOWN_0;
  }
  return RESULT_UNKNOWN_1;
}

ICmd::RESULT RandPlayer::Reply::update(const Param &param) {
  Object *object = RandUtil::searchByID(param.val(0).getS32());
  if (param.getFrame() == 0) {
    int textId = param.val(1).getS32();
    bool isTar = param.val(2).getBool();
    f32 x = param.val(3).getF32();
    f32 y = param.val(4).getF32();
    f32 z = param.val(5).getF32();
    if (object->getType() == OBJTYPE_UNKNOWN_2) {
      ObjectChara *chara = static_cast<ObjectChara *>(object);
      if (isTar && CharaUtil::isCanTarget(chara->getPos(), chara->getRot(), mm::Vec3(x, y, z))) {
        chara->getCharaObj()->setTar(TarAxis(TarAxis::AXIS_UNKNOWN_1, x, y, z), -1.0f, static_cast<EVT_tarcvtype>(1), static_cast<EVT_aimtype>(0), -1.0f, -1.0f);
      }
      gf::GfObjUtil::setTalking(chara->getCharaObj()->getHandle(), true);
      mm::mtl::Singleton<TextManager>::getPtr()->reply(MSBDAT, textId, chara->getCharaObj());
    }
  }
  if (mm::mtl::Singleton<TextManager>::getPtr()->isReplying()) {
    return RESULT_UNKNOWN_0;
  }
  if (object->getType() == OBJTYPE_UNKNOWN_2) {
    ObjectChara *chara = static_cast<ObjectChara *>(object);
    mm::mtl::Singleton<TextManager>::getPtr()->replyEnd(chara->getCharaObj());
    gf::GfObjUtil::setTalking(chara->getCharaObj()->getHandle(), false);
  }
  return RESULT_UNKNOWN_1;
}

ICmd::RESULT RandPlayer::Reset::update(const Param &param) {
  if (param.getFrame() == 0) {
    int id = param.val(0).getS32();
    bool isReset = param.val(1).getBool();
    f32 x = param.val(2).getF32();
    f32 y = param.val(3).getF32();
    f32 z = param.val(4).getF32();
    bool isTar = param.val(5).getBool();
    Object *object = RandUtil::searchByID(id);
    if (isReset && object->getType() == OBJTYPE_UNKNOWN_2) {
      CharaObj *chara = static_cast<ObjectChara *>(object)->getCharaObj();
      if (isTar) {
        chara->setTar(TarAxis(TarAxis::AXIS_UNKNOWN_1, x, y, z), -1.0f, static_cast<EVT_tarcvtype>(1), static_cast<EVT_aimtype>(0), -1.0f, -1.0f);
      } else {
        chara->resetTar();
      }
    }
  }
  return RESULT_UNKNOWN_1;
}

RandPlayer::RandPlayer() : unknown978(0) {}

void RandPlayer::clear() {
  unknown28.clear();
  unknown978 = 0;
}

void RandPlayer::play(int id, bool isWarp) {
  unsigned char *bdat = Bdat::getFP("FLD_randomTalk");
  unknown28.clear();
  Bdat::uVal talk0 = Bdat::getVal(bdat, "talk0", id);
  int text0 = 0;
  int target[2];
  target[0] = 0;
  if (talk0.valueS16 > 0) {
    text0 = Bdat::getVal(bdat, "text0", id).valueS16;
    target[0] = Bdat::getVal(bdat, "target0", id).valueS8;
  }
  Bdat::uVal talk1 = Bdat::getVal(bdat, "talk1", id);
  int text1 = 0;
  target[1] = 0;
  if (talk1.valueS16 > 0) {
    text1 = Bdat::getVal(bdat, "text1", id).valueS16;
    target[1] = Bdat::getVal(bdat, "target1", id).valueS8;
  }

  bool exist[3];
  mm::Vec3 pos[3];
  // The game repeats the two talker positions in both arms; written once after the if, play has 614 instructions against 665.
  if (isWarp) {
    exist[0] = true;
    pos[0] = RandUtil::getEyePos(mm::mtl::PtrSingleton<Manager>::get()->getObjHandle());
    exist[1] = true;
    pos[1] = RandUtil::getEyePos(talk0.valueS16);
    exist[2] = true;
    pos[2] = RandUtil::getEyePos(talk1.valueS16);
  } else {
    exist[0] = false;
    pos[0] = mm::Vec3::zero;
    exist[1] = true;
    pos[1] = RandUtil::getEyePos(talk0.valueS16);
    exist[2] = true;
    pos[2] = RandUtil::getEyePos(talk1.valueS16);
  }

  mm::Vec3 talkPos[2];
  for (int i = 0; i < 2; i++) {
    talkPos[i] = pos[target[i]];
  }
  bool isExist0 = exist[target[0]];
  bool isExist1 = exist[target[1]];
  mm::Vec3 tarPos[2];
  bool isTar[2];
  tarPos[0] = RandUtil::getCurentTarPos(talk0.valueS16, isTar[0]);
  tarPos[1] = RandUtil::getCurentTarPos(talk1.valueS16, isTar[1]);
  {
    CmdParam param;
    unknown28.push_back(&m_warp, param);
  }
  if (talk0.valueS16 > 0 && text0 > 0) {
    {
      CmdParam param;
      param.val(0).setS32(talk0.valueS16);
      unknown28.push_back(&m_wait, param);
    }
    {
      CmdParam param;
      param.val(0).setS32(talk0.valueS16);
      param.val(1).setS32(text0);
      param.val(2).setBool(isExist0);
      param.unknown001(3, talkPos[0]);
      unknown28.push_back(&m_reply, param);
    }
  }
  if (talk1.valueS16 > 0 && text1 > 0) {
    {
      CmdParam param;
      param.val(0).setS32(talk1.valueS16);
      unknown28.push_back(&m_wait, param);
    }
    {
      CmdParam param;
      param.val(0).setS32(talk1.valueS16);
      param.val(1).setS32(text1);
      param.val(2).setBool(isExist1);
      param.unknown001(3, talkPos[1]);
      unknown28.push_back(&m_reply, param);
    }
  }
  if (talk0.valueS16 > 0 && text0 > 0) {
    CmdParam param;
    param.val(0).setS32(talk0.valueS16);
    param.val(1).setBool(isExist0);
    param.unknown001(2, tarPos[0]);
    param.val(5).setBool(isTar[0]);
    unknown28.push_back(&m_reset, param);
  }
  if (talk1.valueS16 > 0 && text1 > 0) {
    CmdParam param;
    param.val(0).setS32(talk1.valueS16);
    param.val(1).setBool(isExist1);
    param.unknown001(2, tarPos[1]);
    param.val(5).setBool(isTar[1]);
    unknown28.push_back(&m_reset, param);
  }
  unknown978 |= FLAG_UNKNOWN_0;
}

void RandPlayer::update() {
  if ((unknown978 & FLAG_UNKNOWN_0) != 0) {
    unknown28.update();
    if (unknown28.isEmpty()) {
      unknown978 &= ~FLAG_UNKNOWN_0;
    }
  }
}

bool RandPlayer::isPlaying() const { return (unknown978 & FLAG_UNKNOWN_0) != 0; }

} // namespace event
