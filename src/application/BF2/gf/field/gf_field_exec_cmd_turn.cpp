#include "gf/field/gf_field_exec_cmd_turn.h"

#include <math.h>

#include "anm/anm_qs_transform.h"
#include "fw/fw_transform.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/animation/gf_com_evt_anim.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixstr.h"

namespace gf {

// Inferred role: rotation of an angle around an axis; original name unknown.
static inline void unknown001(mm::Quat &rotation, const mm::Vec3 &vector, f32 angle) {
  mm::Vec3 axis = vector;
  axis.unknown001();
  f32 half = angle * 0.5f;
  f32 sine = sinf(half);
  f32 cosine = cosf(half);
  rotation.x = axis.x * sine;
  rotation.y = axis.y * sine;
  rotation.z = axis.z * sine;
  rotation.w = cosine;
}

template <typename T> void TFieldExecCmdTurn<T>::create(const CreateInfo &info) {
  dispose();
  unknown00 = info;
  mm::mtl::FixStr<32> command;
  {
    GfObjAcc acc(unknown00.unknown00);
    mm::Vec3 front = acc.getWorldTransform().unknown10.rotate(mm::Vec3::unitZ);
    f32 angle = atan2f(front.x, front.z);
    unknown58 = mm::unknown003(unknown00.unknown08 - angle);
    if (fabsf(unknown58) < unknown00.unknown0c) {
      command.clear();
    } else if (fabsf(unknown58) < unknown00.unknown10) {
      command = unknown58 > 0.0f ? "C_turnLA" : "C_turnRA";
    } else {
      command = unknown58 > 0.0f ? "C_turnLB" : "C_turnRB";
    }
  }

  if (command.empty()) {
    unknown68 = 0.0f;
    if (unknown00.unknown18 > 0.0f) {
      unknown64 = unknown00.unknown18;
    } else {
      unknown6c = true;
    }
    return;
  }
  {
    GfObjAcc acc(unknown00.unknown00);
    GfObj *obj = acc.getObj();
    if (obj != nullptr) {
      T *comAsm = obj->getComponent<T>();
      if (comAsm != nullptr) {
        if (!comAsm->execCmd("C_walkend")) {
          comAsm->execCmd("C_idle");
        }
      } else {
        GfComTransform *transform = obj->getComponent<GfComTransform>();
        if (transform != nullptr) {
          mm::Quat rotation;
          f32 half = info.unknown08 * 0.5f;
          rotation.unknown001(half);
          transform->setRotation(rotation);
        }
        unknown6c = true;
        return;
      }
    }
  }
  typename TFieldExecCmd<T>::CreateInfo createInfo(unknown00.unknown00, command.c_str());
  unknown20.create(createInfo);
}

template <typename T> void TFieldExecCmdTurn<T>::applyDeltaRotY(GfComTransform &transform, f32 deltaTime) {
  f32 step = unknown00.unknown14 * (unknown58 / unknown64 * deltaTime);
  mm::Vec3 front = transform.getRotation().rotate(mm::Vec3::unitZ);
  f32 angle = atan2f(front.x, front.z);
  f32 diff = mm::unknown003(unknown00.unknown08 - angle);
  f32 turn = fabsf(diff) < fabsf(step) ? diff : step;
  mm::Quat rotation = transform.getRotation();
  rotation.unknown012(turn * 0.5f);
  transform.setRotation(rotation);
}

template <typename T> void TFieldExecCmdTurn<T>::update(f32 deltaTime) {
  if (unknown00.unknown00 == unknown020) {
    return;
  }
  if (!(unknown00.unknown0c >= 0.0f && unknown00.unknown0c <= 3.1415927f && unknown00.unknown10 >= 0.0f && unknown00.unknown10 <= 3.1415927f && unknown00.unknown14 > 0.0f)) {
    return;
  }
  if (unknown6c) {
    return;
  }

  if (!unknown20.isArmed()) {
    if (unknown00.unknown18 > 0.0f) {
      GfObjAcc acc(unknown00.unknown00);
      GfObj *obj = acc.getObj();
      if (obj != nullptr) {
        GfComTransform *transform = obj->getComponent<GfComTransform>();
        if (transform != nullptr) {
          applyDeltaRotY(*transform, deltaTime);
        }
      }
    }
  } else {
    unknown20.update(deltaTime);
    if (!unknown20.unknown34) {
      return;
    }
    if (unknown20.unknown35) {
      unknown60 = false;
      unknown64 = 1.0f;
      unknown68 = 0.0f;
      GfObjAcc acc(unknown00.unknown00);
      GfObj *obj = acc.getObj();
      if (obj != nullptr) {
        T *comAsm = obj->getComponent<T>();
        if (comAsm != nullptr) {
          comAsm->setLocalTime(0.0f, ANIM_LAYER_UNKNOWN_0);
          comAsm->setSpeed(unknown00.unknown14, ANIM_LAYER_UNKNOWN_0);
          const char *stateName = comAsm->getStateName();
          if (stateName != nullptr) {
            if (!comAsm->getPlaybackTime(stateName, &unknown64) || unknown64 < 0.000001f) {
              unknown64 = 1.0f;
            }
            anm::QsTransform locomotion;
            if (comAsm->getLocomotionReference(stateName, unknown64, &locomotion)) {
              unknown60 = true;
              mm::Vec3 axis;
              f32 angle;
              mm::unknown024(locomotion.unknown10, axis, angle);
              if (angle > 0.000001f) {
                unknown5c = fabsf(unknown58 / angle);
              } else {
                unknown5c = 1.0f;
              }
            }
          }
        }
      }
    }

    GfObjAcc acc(unknown00.unknown00);
    GfObj *obj = acc.getObj();
    if (obj != nullptr) {
      GfComTransform *transform = obj->getComponent<GfComTransform>();
      T *comAsm = obj->getComponent<T>();
      if (transform != nullptr && comAsm != nullptr) {
        if (unknown60) {
          const anm::QsTransform &locomotion = comAsm->getLocomotion();
          mm::Quat rotation = transform->getRotation();
          mm::Vec3 position = transform->getPosition();
          position += rotation.rotate(mm::Vec3(locomotion.unknown00.x, locomotion.unknown00.y, locomotion.unknown00.z));
          transform->setPosition(position);
          mm::Vec3 axis;
          f32 angle;
          mm::unknown024(locomotion.unknown10, axis, angle);
          if (!axis.unknown003()) {
            mm::Quat turn;
            unknown001(turn, axis, angle * (unknown5c * unknown00.unknown14));
            rotation = mm::Quat::mul(turn, rotation);
            transform->setRotation(rotation);
          }
        } else {
          applyDeltaRotY(*transform, deltaTime);
        }
      }
    }
  }

  if (unknown64 <= unknown68) {
    unknown6c = true;
    GfObjAcc acc(unknown00.unknown00);
    GfObj *obj = acc.getObj();
    if (obj != nullptr) {
      T *comAsm = obj->getComponent<T>();
      if (comAsm != nullptr) {
        comAsm->execCmd("C_idle");
      }
    }
  }
  unknown68 += unknown00.unknown14 * deltaTime;
}

template class TFieldExecCmdTurn<GfComAsm>;
template class TFieldExecCmdTurn<GfComEvtAnim>;

} // namespace gf
