#include "event/chara_eva_player.h"

#include <math.h>
#include <string.h>

#include "event/chara_dys_updater.h"
#include "event/chara_obj.h"
#include "event/chara_play_action.h"
#include "event/chara_util.h"
#include "event/memory_manager.h"
#include "event/tar_axis.h"
#include "gf/event/gf_evt_model.h"
#include "gf/object/component/effect/gf_com_effect_caster.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/singleton.h"
#include "mtl/alloc_handle.h"
#include "rcha/rcha_ex.h"

enum EVT_aimtype : int;
enum EVT_tarcvtype : int;

namespace event {

CharaEvaPlayer::CharaEvaPlayer()
    : unknown08(0), m_charaObj(nullptr), unknown18(nullptr), m_charaDysUpdater(nullptr), unknown28(nullptr), m_cRchaEx(nullptr), unknown38(0.0f), unknown40(0.0f, 0.0f, 0.0f), unknown50(false),
      unknown60(0.0f, 0.0f, 0.0f), unknown70(0), unknown74(0), unknown78(0), unknown7c(1), unknown80(1), unknown84(1) {}

CharaEvaPlayer::~CharaEvaPlayer() { stop(); }

void CharaEvaPlayer::stop() {
  if (m_cRchaEx != nullptr) {
    if ((unknown08 & (FLAG_UNKNOWN_1 | FLAG_UNKNOWN_2)) == (FLAG_UNKNOWN_1 | FLAG_UNKNOWN_2)) {
      setSpMotWeapon(false, nullptr);
      unknown08 &= ~FLAG_UNKNOWN_2;
    }
    delete m_cRchaEx;
    m_cRchaEx = nullptr;
  }
  unknown88.update(1.0f);
  unknowne0.update(1.0f);
  m_charaDysUpdater = nullptr;
  unknown28 = nullptr;
  m_charaObj = nullptr;
  unknown18 = nullptr;
}

// Inferred helper: a Vec3 track of the rcha animation at a fractional frame, linearly interpolated between the two frames around it;
// original name unknown. Evidence: the interpolation is inlined in CharaEvaPlayer::update (0x71000c98c4) for the weapon and object
// positions and the target.
static inline mm::Vec3 unknown030(const CRchaEx *rcha, void (CRchaEx::*get)(mm::Vec3 &, f32) const, f32 frame) {
  mm::Vec3 a;
  mm::Vec3 b;
  mm::Vec3 value;
  f32 base = static_cast<f32>(static_cast<int>(frame));
  f32 next = base + 1.0f;
  if (base == frame) {
    (rcha->*get)(value, base);
  } else {
    (rcha->*get)(a, base);
    (rcha->*get)(b, next);
    value = a + (b - a) * (frame - base);
  }
  return value;
}

// Inferred helper: like unknown030 for a rotation: the second frame is first wrapped to within pi of the first on each axis;
// original name unknown. Evidence: inlined in CharaEvaPlayer::update for the weapon and object rotations.
static inline mm::Vec3 unknown031(const CRchaEx *rcha, void (CRchaEx::*get)(mm::Vec3 &, f32) const, f32 frame) {
  mm::Vec3 a;
  mm::Vec3 b;
  mm::Vec3 value;
  f32 base = static_cast<f32>(static_cast<int>(frame));
  f32 next = base + 1.0f;
  if (base == frame) {
    (rcha->*get)(value, base);
  } else {
    (rcha->*get)(a, base);
    (rcha->*get)(b, next);
    while (b.x < a.x - 3.1415927f) {
      b.x += 6.2831855f;
    }
    while (a.x + 3.1415927f < b.x) {
      b.x -= 6.2831855f;
    }
    while (b.y < a.y - 3.1415927f) {
      b.y += 6.2831855f;
    }
    while (a.y + 3.1415927f < b.y) {
      b.y -= 6.2831855f;
    }
    while (b.z < a.z - 3.1415927f) {
      b.z += 6.2831855f;
    }
    while (a.z + 3.1415927f < b.z) {
      b.z -= 6.2831855f;
    }
    value = a + (b - a) * (frame - base);
  }
  return value;
}

// Inferred helper: a scalar track of the rcha animation at a fractional frame, linearly interpolated between the two frames
// around it; original name unknown. Evidence: inlined in CharaEvaPlayer::update for the object and weapon scales and the
// dynamics blend.
template <typename R> static inline f32 unknown032(const CRchaEx *rcha, R (CRchaEx::*get)(f32 &, f32) const, f32 frame) {
  f32 a;
  f32 base = static_cast<f32>(static_cast<int>(frame));
  f32 next = base + 1.0f;
  if (base == frame) {
    (rcha->*get)(a, base);
    return a;
  }
  f32 b;
  (rcha->*get)(a, base);
  (rcha->*get)(b, next);
  return (b - a) * (frame - base) + a;
}

void CharaEvaPlayer::update(f32 delta) {
  if (unknown18 == nullptr) {
    return;
  }
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown18->m_GF_OBJ_HANDLE);
  if (obj == nullptr) {
    return;
  }
  if (m_cRchaEx == nullptr) {
    return;
  }
  f32 frame = unknown38;
  f32 lastFrame = static_cast<f32>(m_cRchaEx->getFrameCount()) - 1.0f;
  frame = mm::min(frame, lastFrame);
  u32 flags = unknown08;
  if ((flags & FLAG_UNKNOWN_1) != 0) {
    if (!m_cRchaEx->getWeaponSpMotion(frame)) {
      unknown08 &= ~FLAG_UNKNOWN_2;
    } else {
      unknown08 |= FLAG_UNKNOWN_2;
      if ((flags & FLAG_UNKNOWN_2) == 0 && unknown28 != nullptr) {
        setSpMotWeapon(true, unknown28);
        obj->getComponent<gf::GfComTransform>();
        m_charaObj->setPos(unknown40);
        m_charaObj->setRot(mm::Vec3::zero);
      }
    }
  }
  if ((unknown08 & (FLAG_UNKNOWN_1 | FLAG_UNKNOWN_2)) == FLAG_UNKNOWN_1) {
    mm::Vec3 pos;
    mm::Vec3 rot;
    if ((unknown08 & FLAG_UNKNOWN_3) == 0) {
      pos = unknown030(m_cRchaEx, &CRchaEx::getWeaponPos, frame);
      rot = unknown031(m_cRchaEx, &CRchaEx::getWeaponRot, frame);
    } else {
      pos = unknown030(m_cRchaEx, &CRchaEx::getObjPos, frame);
      rot = unknown031(m_cRchaEx, &CRchaEx::getObjRot, frame);
    }
    f32 objScale = unknown032(m_cRchaEx, &CRchaEx::getObjScl, frame);
    f32 weaponScale = unknown032(m_cRchaEx, &CRchaEx::getWeaponScl, frame);
    obj->getComponent<gf::GfComTransform>();
    m_charaObj->setPos(pos);
    mm::Vec3 euler;
    mm::quatToEuler(mm::unknown005(rot), euler);
    m_charaObj->setRot(euler);
    if (unknown18->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_2) {
      m_charaObj->setScaleWeapon(weaponScale != 1.0f ? weaponScale : objScale);
    }
  }

  if ((unknown08 & (FLAG_UNKNOWN_0 | FLAG_UNKNOWN_2)) == FLAG_UNKNOWN_0) {
    int prevAction = unknown70;
    mm::Vec3 pos;
    mm::Vec3 rot;
    pos = unknown030(m_cRchaEx, &CRchaEx::getObjPos, frame);
    rot = unknown031(m_cRchaEx, &CRchaEx::getObjRot, frame);
    bool isTarget = m_cRchaEx->isTargetEnable(frame);
    mm::Vec3 tar;
    if (isTarget) {
      tar = unknown030(m_cRchaEx, &CRchaEx::getTarget, frame);
    } else {
      tar = mm::Vec3::zero;
    }
    int actionType = m_cRchaEx->getActionType(frame);
    m_cRchaEx->getFacePrisetType(frame);
    m_cRchaEx->getEyeType(frame);
    obj->getComponent<gf::GfComTransform>();
    m_charaObj->setPos(pos);
    mm::Vec3 euler;
    mm::quatToEuler(mm::unknown005(rot), euler);
    m_charaObj->setRot(euler);
    if (unknown50 != isTarget || !(fabsf(tar.x - unknown60.x) <= 0.000001f && fabsf(tar.y - unknown60.y) <= 0.000001f && fabsf(tar.z - unknown60.z) <= 0.000001f)) {
      playTar(isTarget, tar);
    }
    if (prevAction != actionType) {
      playAction(actionType);
    }
  }

  if ((unknown08 & FLAG_UNKNOWN_2) == 0) {
    int curDisp = unknown7c;
    int curMount = unknown80;
    int battle = unknown84;
    int disp = 0;
    int mount = 0;
    int battleType = 0;
    int footL = 0;
    int footR = 0;
    f32 blend = unknown032(m_cRchaEx, &CRchaEx::getDynamicsBlend, frame);
    m_cRchaEx->getWeaponDisp(disp, frame);
    m_cRchaEx->getWeaponMount(mount, frame);
    m_cRchaEx->getWeaponBattle(battleType, frame);
    m_cRchaEx->getFootEffectL(footL, frame);
    m_cRchaEx->getFootEffectR(footR, frame);
    m_charaDysUpdater->setDynamicsBlendWeight(blend);
    if (disp > 0 && curDisp != disp) {
      setDispWeapon(disp);
    }
    if (mount > 0 && curMount != mount) {
      setMountWeapon(mount);
    }
    if (battleType > 0 && battle != battleType) {
      setBattleWeapon(battleType);
    }
    if (footL > 0) {
      playFoot(false);
    }
    if (footR > 0) {
      playFoot(true);
    }
  }

  gf::GfObjAcc acc(unknown18->m_GF_OBJ_HANDLE);
  int extMeshMax = acc.getExtMeshMax();
  for (int i = 0; i < extMeshMax; i++) {
    const char *name = acc.getExtMeshName(i);
    if (*name != '\0') {
      int visible = 0;
      m_cRchaEx->getVisible(visible, name, frame);
      if (visible == 1) {
        m_charaObj->setExtDisp(name, true);
      } else if (visible == 2) {
        m_charaObj->setExtDisp(name, false);
      }
    }
  }

  unknown88.update(delta);
  unknowne0.update(delta);
  unknown38 = unknown38 + delta;
  f32 maxFrame = static_cast<f32>(m_cRchaEx->getFrameCount()) - 1.0f;
  if (maxFrame < unknown38) {
    unknown38 = maxFrame;
  }
}

void CharaEvaPlayer::setSpMotWeapon(bool isSpMotion, void *data) {
  if (unknown18->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_2) {
    if (isSpMotion) {
      unknown88.execCmd(unknown18, CharaWpnAsm::CMD_UNKNOWN_19, false, data);
      unknown84 = 20;
    } else {
      unknown88.execCmd(unknown18, CharaWpnAsm::CMD_UNKNOWN_0, false, nullptr);
      unknown84 = 1;
    }
  }
}

void CharaEvaPlayer::setScaleWeapon(f32 scale) {
  if (unknown18->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_2) {
    m_charaObj->setScaleWeapon(scale);
  }
}

void CharaEvaPlayer::playTar(bool isPlay, const mm::Vec3 &tar) {
  if ((unknown08 & FLAG_UNKNOWN_0) == 0) {
    return;
  }
  if (isPlay) {
    m_charaObj->setTar(TarAxis(TarAxis::AXIS_UNKNOWN_1, tar), -1.0f, static_cast<EVT_tarcvtype>(0), static_cast<EVT_aimtype>(0), -1.0f, -1.0f);
  } else {
    m_charaObj->setTar(TarAxis(TarAxis::AXIS_UNKNOWN_1, tar), 0.0f, static_cast<EVT_tarcvtype>(0), static_cast<EVT_aimtype>(0), -1.0f, -1.0f);
  }
  unknown50 = isPlay;
  this->unknown60 = tar;
}

void CharaEvaPlayer::playAction(int type) {
  if (unknown18 == nullptr) {
    return;
  }
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown18->m_GF_OBJ_HANDLE);
  if (obj == nullptr || (unknown08 & FLAG_UNKNOWN_0) == 0) {
    return;
  }
  stopAction();
  if (type <= 0) {
    CharaUtil::setStat(obj, "S_idle");
  } else if (type == 1) {
    CharaUtil::setStat(obj, CharaPlayAction::type2stat(type, 1));
  } else if (type <= 16) {
    CharaUtil::setStat(obj, CharaPlayAction::type2stat(type, 1));
  } else if (type <= 22) {
    CharaUtil::setStat(obj, CharaPlayAction::type2stat(type, 1));
    CharaUtil::combat(unknown18, true, true);
  }
  unknown70 = type;
}

void CharaEvaPlayer::setDispWeapon(int type) {
  if (unknown18->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_0) {
    m_charaObj->setHideWeapon(WPNHIDEID_UNKNOWN_1, type > 1, false);
    m_charaObj->setHideWeapon(WPNHIDEID_UNKNOWN_1, type > 1, true);
  } else if (unknown18->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_1) {
    m_charaObj->setHideWeapon(WPNHIDEID_UNKNOWN_1, type > 1, false);
    m_charaObj->setHideWeapon(WPNHIDEID_UNKNOWN_1, type > 1, true);
  }
  unknown7c = type;
}

void CharaEvaPlayer::setBattleWeapon(int type) {
  CharaWpnAsm::CMD cmd = static_cast<CharaWpnAsm::CMD>(type - 1);
  if (unknown18->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_2) {
    unknown88.execCmd(unknown18, cmd, false, nullptr);
  } else if (unknown18->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_0) {
    unknown88.execCmd(unknown18, cmd, false, nullptr);
    unknowne0.execCmd(unknown18, cmd, true, nullptr);
  } else if (unknown18->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_1) {
    unknown88.execCmd(unknown18, cmd, false, nullptr);
    unknowne0.execCmd(unknown18, cmd, true, nullptr);
  }
  unknown84 = type;
}

// The two arms send the same message with the other foot: the game keeps a branch on isRight (tbz at 0x71000cb104) with the stores of the message in each arm and
// one shared send. A ternary of two messages gives a select and one 64-bit store of the id and mask (56 instructions), so each arm builds and sends its own.
void CharaEvaPlayer::playFoot(bool isRight) {
  if (unknown18 == nullptr) {
    return;
  }
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown18->m_GF_OBJ_HANDLE);
  if (obj == nullptr) {
    return;
  }
  gf::GfComProperty *property = obj->getComponent<gf::GfComProperty>();
  gf::GfComEffectCaster *caster = obj->getComponent<gf::GfComEffectCaster>();
  if (property != nullptr && caster != nullptr) {
    if (isRight) {
      gf::MsgFxFootPrintEv message(0);
      gf::GfObj *sender = static_cast<gf::GfObj *>(property->unknown08);
      caster->recieveMessage(sender, message);
    } else {
      gf::MsgFxFootPrintEv message(1);
      gf::GfObj *sender = static_cast<gf::GfObj *>(property->unknown08);
      caster->recieveMessage(sender, message);
    }
  }
}

void CharaEvaPlayer::setMountWeapon(int type) {
  if (unknown18->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_0) {
    unknown88.mount(unknown18, type > 1, false);
    unknowne0.mount(unknown18, type > 1, true);
  } else if (unknown18->unknown18 == gf::GF_EVT_MODEL_UNKNOWN_1) {
    unknown88.mount(unknown18, type > 1, false);
    unknowne0.mount(unknown18, type > 1, true);
  }
  unknown80 = type;
}

void CharaEvaPlayer::play(CharaObj *chara, gf::GfEvtModel *model, CharaDysUpdater *dysUpdater, void *data, void *weaponData, bool isChara, bool isWeapon, const char *name, const mm::Vec3 &offset) {
  stop();
  unknown08 = isChara;
  if (isWeapon) {
    unknown08 |= FLAG_UNKNOWN_1;
  }
  if ((unknown08 & FLAG_UNKNOWN_1) != 0) {
    if (strstr(name, "wp050101_l") != nullptr || strstr(name, "wp050101_r") != nullptr) {
      unknown08 |= FLAG_UNKNOWN_3;
    }
  }
  m_charaObj = chara;
  unknown18 = model;
  m_charaDysUpdater = dysUpdater;
  unknown28 = weaponData;
  unknown40 = offset;
  m_cRchaEx = new (mm::mtl::Singleton<MemoryManager>::getPtr()->getSysHandle(), nullptr, 0, 4, false) CRchaEx;
  m_cRchaEx->setup(mtl::ALLOC_HANDLE(), data);
  unknown38 = 0.0f;
}

void CharaEvaPlayer::stopTar() {
  if (unknown50) {
    unknown50 = false;
    unknown60 = mm::Vec3::zero;
  }
}

void CharaEvaPlayer::stopAction() {
  if (unknown18 == nullptr) {
    return;
  }
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown18->m_GF_OBJ_HANDLE);
  if (obj == nullptr || unknown70 <= 0) {
    return;
  }
  if (unknown70 == 1) {
    CharaUtil::setStat(obj, "S_idle");
  } else if (unknown70 <= 16) {
    CharaUtil::setStat(obj, "S_idle");
  } else if (unknown70 <= 22) {
    CharaUtil::setStat(obj, "S_idle");
    CharaUtil::combat(unknown18, false, true);
  }
  unknown70 = 0;
}

} // namespace event
