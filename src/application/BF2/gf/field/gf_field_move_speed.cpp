#include "gf/field/gf_field_move_speed.h"

#include "anm/anm_util.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"

namespace anm {
class ResASM;
} // namespace anm

namespace gf {

const char *GfFieldMoveSpeed::s_S_move = "S_move";
const char *GfFieldMoveSpeed::s_V_speed = "V_speed";
const char *GfEnemyFieldMoveSpeed::s_S_move = "S_move";
const char *GfEnemyFieldMoveSpeed::s_V_speed = "V_speed";

GfFieldMoveSpeed::GfFieldMoveSpeed(const CreateInfo *info) {
  if (info != nullptr) {
    create(*info);
  }
}

// 0x7100341458, 66 instructions. The game inlines setSpeedKmph(unknown08, 0.0f) once on the path without an asm component and once after the speed range of the asm resource
// (one call after the `if` gives 63 instructions).
void GfFieldMoveSpeed::create(const CreateInfo &info) {
  m_GF_OBJ_HANDLE = unknown020;
  m_GF_OBJ_HANDLE = info.m_GF_OBJ_HANDLE;
  GfComAsm *comAsm = getComAsm();
  if (comAsm != nullptr) {
    const anm::ResASM *resource = comAsm->getResource();
    if (resource == nullptr) {
      m_GF_OBJ_HANDLE = unknown020;
      return;
    }
    anm::Util::getVariableMinMax(*resource, s_S_move, s_V_speed, &unknown08, &unknown0c);
    if (unknown08 < 0.000001f) {
      unknown08 = 0.000001f;
    }
    if (unknown0c < unknown08) {
      unknown0c = unknown08;
    }
    setSpeedKmph(unknown08, 0.0f);
  } else {
    setSpeedKmph(unknown08, 0.0f);
  }
}

// The members of the tween are read where they are used. Locals for the duration and the elapsed time, read once, also match as long as the ratio divides the member just stored (measured);
// a ratio from the updated local gives the `(speed - start) * ratio` product swapped operands (1 differing line).
void GfFieldMoveSpeed::update(f32 deltaTime) {
  if (m_GF_OBJ_HANDLE == unknown020) {
    return;
  }
  if (unknown18.unknown14 < unknown18.unknown10) {
    f32 next = unknown18.unknown14 + deltaTime;
    unknown18.unknown14 = unknown18.unknown10 < next ? unknown18.unknown10 : next;
  }
  f32 speed = unknown18.unknown0c;
  if (unknown18.unknown10 != 0.0f) {
    f32 ratio = unknown18.unknown14 / unknown18.unknown10;
    if (ratio > 1.0f) {
      ratio = 1.0f;
    }
    if (ratio < 0.0f) {
      ratio = 0.0f;
    }
    speed = unknown18.unknown08 + (speed - unknown18.unknown08) * ratio;
  }
  unknown10 = speed;
  GfComAsm *comAsm = getComAsm();
  if (comAsm != nullptr) {
    comAsm->setVariable(s_V_speed, unknown10);
    f32 minSpeed = unknown08;
    f32 rate;
    if (minSpeed < 0.000001f) {
      rate = 0.0f;
    } else {
      f32 ratio = unknown10 / minSpeed;
      if (ratio < 1.0f) {
        rate = ratio;
      } else {
        rate = 1.0f;
        if ((unknown0c / minSpeed) < ratio) {
          rate = ratio / (unknown0c / minSpeed);
        }
      }
    }
    comAsm->setSpeed(rate, ANIM_LAYER_UNKNOWN_0);
  }
}

void GfFieldMoveSpeed::dispose() { m_GF_OBJ_HANDLE = unknown020; }

GfComAsm *GfFieldMoveSpeed::getComAsm() const {
  GfObjAcc acc(m_GF_OBJ_HANDLE);
  GfObj *obj = acc.getObj();
  if (obj == nullptr) {
    return nullptr;
  }
  return obj->getComponent<GfComAsm>();
}

void GfFieldMoveSpeed::setSpeedKmph(f32 speed, f32 time) {
  unknown18.unknown08 = unknown10;
  unknown18.unknown0c = speed;
  unknown18.unknown10 = time;
  unknown18.unknown14 = 0.0f;
}

GfEnemyFieldMoveSpeed::GfEnemyFieldMoveSpeed(const CreateInfo *info) {
  if (info != nullptr) {
    create(*info);
  }
}

GfComAsm *GfEnemyFieldMoveSpeed::getComAsm() const {
  GfObjAcc acc(m_GF_OBJ_HANDLE);
  GfObj *obj = acc.getObj();
  if (obj == nullptr) {
    return nullptr;
  }
  return obj->getComponent<GfComAsm>();
}

void GfEnemyFieldMoveSpeed::create(const CreateInfo &info) {
  m_GF_OBJ_HANDLE = unknown020;
  m_GF_OBJ_HANDLE = info.m_GF_OBJ_HANDLE;
  GfComAsm *comAsm = getComAsm();
  if (comAsm != nullptr) {
    const anm::ResASM *resource = comAsm->getResource();
    if (resource == nullptr) {
      m_GF_OBJ_HANDLE = unknown020;
      return;
    }
    anm::Util::getVariableMinMax(*resource, s_S_move, s_V_speed, &unknown08, &unknown0c);
    if (unknown08 < 0.000001f) {
      unknown08 = 0.000001f;
    }
    if (unknown0c < unknown08) {
      unknown0c = unknown08;
    }
    setSpeedKmph(unknown08, 0.0f);
  } else {
    setSpeedKmph(unknown08, 0.0f);
  }
}

void GfEnemyFieldMoveSpeed::setSpeedKmph(f32 speed, f32 time) {
  f32 current = m_speedTween.unknown10;
  unknown10 = current;
  m_speedTween.unknown08 = current;
  m_speedTween.unknown0c = speed;
  m_speedTween.unknown10 = time == 0.0f ? speed : current;
  m_speedTween.unknown14 = time;
}

void GfEnemyFieldMoveSpeed::update(f32 deltaTime) {
  if (m_GF_OBJ_HANDLE == unknown020) {
    return;
  }
  f32 target = m_speedTween.unknown0c;
  if (m_speedTween.unknown08 < target) {
    m_speedTween.unknown10 += m_speedTween.unknown14 * deltaTime;
    if (target <= m_speedTween.unknown10) {
      m_speedTween.unknown10 = target;
    }
  } else {
    m_speedTween.unknown10 -= m_speedTween.unknown14 * deltaTime;
    if (m_speedTween.unknown10 <= target) {
      m_speedTween.unknown10 = target;
    }
  }
  unknown10 = m_speedTween.unknown10;
  GfObjAcc acc(m_GF_OBJ_HANDLE);
  GfObj *obj = acc.getObj();
  if (obj != nullptr) {
    GfComAsm *comAsm = obj->getComponent<GfComAsm>();
    if (comAsm != nullptr) {
      comAsm->setVariable(s_V_speed, unknown10);
    }
  }
}

} // namespace gf
