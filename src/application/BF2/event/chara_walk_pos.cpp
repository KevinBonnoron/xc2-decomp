#include "event/chara_walk_pos.h"

#include <math.h>

#include "event/chara_dys_updater.h"
#include "event/chara_ik_updater.h"
#include "event/chara_obj.h"
#include "event/chara_util.h"
#include "event/cmd_variable.h"
#include "event/frame_manager.h"
#include "event/skip_manager.h"
#include "gf/game/gf_game_util.h"
#include "gf/object/component/animation/gf_com_evt_anim.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/property/gf_com_property_event.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace event {

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a
// sibling build gives a symbol. The angle brought within half a turn of the base, user CharaWalkPos::update (0x71000cd2bc). The first loop written
// in place compares `angle, base - pi` or `base - pi, angle` both at its head and at its latch, the game swaps only the head.
static f32 wrapAngle(f32 angle, f32 base) {
  while (angle < base - 3.1415927f) {
    angle += 6.2831855f;
  }
  while (base + 3.1415927f < angle) {
    angle -= 6.2831855f;
  }
  return angle;
}

inline void CharaWalkPos::unknown001(bool secondFoot) {
  if (unknown20 == 0) {
    CharaUtil::setGravity(unknown08, true);
  }
  m_charaIKUpdater->setFootIK(true, CharaIKUpdater::FOOT_TYPE_UNKNOWN_0);
  m_charaIKUpdater->setFootIK(secondFoot, CharaIKUpdater::FOOT_TYPE_UNKNOWN_1);
}

ICmd::RESULT CharaWalkPos::update(const Param &param) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown08);
  if (obj == nullptr) {
    return RESULT_UNKNOWN_1;
  }
  CharaObj *chara = static_cast<CharaObj *>(param.val(0).getUserdata());
  mm::Vec3 pos(param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
  int type = param.val(4).getS32();
  f32 delta = chara->getFrameInfo().unknown0c;
  gf::GfComTransform *transform = obj->getComponent<gf::GfComTransform>();
  gf::GfComPropertyEvent *property = obj->getComponent<gf::GfComPropertyEvent>();
  f32 rotY = mm::quatToEuler(transform->getRotation()).y;
  f32 y = transform->getPosition().y;
  switch (type) {
  case 0:
    if (param.val(5).getBool()) {
      CharaUtil::adjestPosY(pos, nullptr);
    }
    chara->setPos(pos);
    m_charaDysUpdater->resetMovement(0);
    unknown001(true);
    break;
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8: {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
      unknown28 = 0;
      m_charaDysUpdater->resetMovement(0);
      unknown001(true);
      chara->setRot(mm::Vec3(0.0f, atan2f(pos.x - chara->getPos().x, pos.z - chara->getPos().z), 0.0f));
      if (param.val(5).getBool()) {
        CharaUtil::adjestPosY(pos, nullptr);
      }
      chara->setPos(pos);
      CharaUtil::setStat(obj, "S_idle");
      return RESULT_UNKNOWN_1;
    }
    if (param.getFrame() == 0) {
      unknown001(false);
      unknown28 = 1;
    }
    if (unknown28 == 1) {
      mm::Vec3 rot(0.0f, atan2f(pos.x - chara->getPos().x, pos.z - chara->getPos().z), 0.0f);
      switch (type) {
      case 1:
      case 2:
      case 3:
      case 4:
      case 7:
      case 8:
        rotY = wrapAngle(rotY, rot.y);
        if (fabsf(rot.y - rotY) > 0.43633232f) {
          if (chara->isTurnable()) {
            gf::GfGameUtil::ExecTurnCmdInfo info;
            info.unknown14 = 0.25f;
            info.m_GF_OBJ_HANDLE = unknown08;
            info.unknown08 = rot.y;
            info.unknown0c = delta;
            info.unknown10 = 0.0f;
            gf::GfGameUtil::execTurnCmd(info);
            unknown28 = 2;
          }
          break;
        }
      case 5:
      case 6:
        chara->setRot(rot);
      default:
        unknown28 = 3;
        break;
      }
    }
    if (unknown28 == 2 && gf::GfGameUtil::isTurnEnd(unknown08)) {
      unknown28 = 3;
    }
    if (unknown28 == 3) {
      static const CharaWalkCalculator::TYPE s_type[] = {CharaWalkCalculator::TYPE_UNKNOWN_0,
                                                         CharaWalkCalculator::TYPE_UNKNOWN_1,
                                                         CharaWalkCalculator::TYPE_UNKNOWN_4,
                                                         CharaWalkCalculator::TYPE_UNKNOWN_2,
                                                         CharaWalkCalculator::TYPE_UNKNOWN_5,
                                                         CharaWalkCalculator::TYPE_UNKNOWN_3,
                                                         CharaWalkCalculator::TYPE_UNKNOWN_6,
                                                         CharaWalkCalculator::TYPE_UNKNOWN_1,
                                                         CharaWalkCalculator::TYPE_UNKNOWN_4};
      m_charaWalkCalculator.setup(s_type[type], chara->getPos(), pos);
      switch (type) {
      case 1:
      case 2:
      case 3:
      case 4:
      case 7:
      case 8:
        CharaUtil::execCmd(obj, "C_move", "S_move", "S_move");
        CharaUtil::checkStat(obj, "S_move");
        unknown24 |= 1;
        break;
      case 5:
      case 6:
        CharaUtil::setStat(obj, "S_move");
        unknown24 |= 1;
        break;
      }
      unknownc0 = chara->getPos();
      unknown28 = 4;
    }
    if (unknown28 == 4) {
      m_charaWalkCalculator.update(delta);
      mm::Vec3 walkPos = m_charaWalkCalculator.unknown001();
      if (param.val(5).getBool()) {
        CharaUtil::adjestPosY(walkPos, &unknownc0);
        switch (type) {
        case 1:
        case 3:
        case 5:
        case 7:
          if (param.getFrame() > 0) {
            walkPos.y = y + (walkPos.y - y) * 0.25f;
          }
          break;
        }
      }
      chara->setPos(walkPos);
      f32 speed = m_charaWalkCalculator.unknown002() * 30.0f * 60.0f * 60.0f * 0.001f;
      CharaUtil::setVariable(obj, "V_speed", speed);
      if (property != nullptr) {
        property->setMoveSpeed(speed);
      }
      switch (type) {
      case 1:
      case 2:
      case 5:
      case 6:
      case 7:
      case 8:
        if ((unknown24 & 1) != 0 && m_charaWalkCalculator.unknown004() - 5.0f < m_charaWalkCalculator.unknown003()) {
          CharaUtil::execCmd(obj, "C_idle");
          CharaUtil::checkStat(obj, "S_idle");
          unknown24 &= ~1;
        }
        break;
      }
      if (m_charaWalkCalculator.unknown004() <= m_charaWalkCalculator.unknown003()) {
        chara->setPos(walkPos);
        m_charaWalkCalculator.clear();
        switch (type) {
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
          if ((unknown24 & 1) != 0) {
            CharaUtil::execCmd(obj, "C_idle");
            CharaUtil::checkStat(obj, "S_idle");
            unknown24 &= ~1;
          }
        case 3:
        case 4:
          CharaUtil::setStat(obj, "S_idle");
          break;
        }
        CharaUtil::setVariable(obj, "V_speed", 0.0f);
        if (property != nullptr) {
          property->setMoveSpeed(0.0f);
        }
        m_charaIKUpdater->setFootIK(true, CharaIKUpdater::FOOT_TYPE_UNKNOWN_1);
        unknown28 = 5;
      }
    }
    if (unknown28 == 5) {
      unknown28 = 0;
      return RESULT_UNKNOWN_1;
    }
    return RESULT_UNKNOWN_0;
  }
  default:
    break;
  }
  return RESULT_UNKNOWN_1;
}

void CharaWalkPos::term() {
  if (unknown28 == 4 || unknown28 == 2) {
    gf::GfObj *obj = gf::GfObjUtil::getObj(unknown08);
    if (obj != nullptr) {
      gf::GfComPropertyEvent *property = obj->getComponent<gf::GfComPropertyEvent>();
      gf::GfComEvtAnim *anim = obj->getComponent<gf::GfComEvtAnim>();
      if (anim != nullptr) {
        anim->setState("S_idle");
      }
      if (unknown28 == 2) {
        gf::GfGameUtil::disposeTurnEnd(unknown08);
      }
      m_charaDysUpdater->resetMovement(0);
      if (unknown20 == 0) {
        CharaUtil::setGravity(unknown08, true);
      }
      anim = obj->getComponent<gf::GfComEvtAnim>();
      if (anim != nullptr) {
        anim->setVariable("V_speed", 0.0f);
      }
      if (property != nullptr) {
        property->setMoveSpeed(0.0f);
      }
      m_charaIKUpdater->setFootIK(true, CharaIKUpdater::FOOT_TYPE_UNKNOWN_1);
    }
  }
  unknown28 = 0;
}

} // namespace event
