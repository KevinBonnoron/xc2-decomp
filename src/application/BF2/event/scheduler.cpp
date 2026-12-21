#include "event/scheduler.h"

#include <math.h>

#include "event/chara_obj.h"
#include "event/chara_util.h"
#include "event/manager.h"
#include "event/object_chara.h"
#include "event/object_manager.h"
#include "event/tar_axis.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_pause.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/singleton.h"

enum EVT_tarcvtype : int;

namespace event {

Scheduler::Scheduler(gf::GF_OBJ_HANDLE *handle, u32 type)
    : unknown08(0), unknown0c(0), unknown10(handle), unknown18(gf::GfObjAcc(handle).getBdatId()), unknown1c(type), unknown20(0), m_scheduleItem(handle) {
  unknown50[ORDER_UNKNOWN_0] = &Scheduler::func_stanby;
  unknown50[ORDER_UNKNOWN_1] = &Scheduler::func_stanby;
  unknown50[ORDER_UNKNOWN_2] = &Scheduler::func_stanby;
  setup();
}

void Scheduler::func_stanby(gf::GfObj *obj) {}

void Scheduler::setup() {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj == nullptr) {
    return;
  }
  if (obj->unknown28 == gf::OBJECT_TYPE_PC) {
    unknown0c |= USE_UNKNOWN_4 | USE_UNKNOWN_5;
  } else if (obj->unknown28 == gf::OBJECT_TYPE_NPC) {
    switch (unknown1c) {
    case 0:
      unknown0c |= USE_UNKNOWN_2 | USE_UNKNOWN_3 | USE_UNKNOWN_4 | USE_UNKNOWN_5;
      if (m_scheduleItem.hasItem()) {
        unknown0c |= USE_UNKNOWN_6 | USE_UNKNOWN_7;
      }
      break;
    case 1:
      unknown0c |= USE_UNKNOWN_4 | USE_UNKNOWN_5;
      unknown20 = 1;
      break;
    case 2:
      unknown0c |= USE_UNKNOWN_2 | USE_UNKNOWN_3 | USE_UNKNOWN_4 | USE_UNKNOWN_5;
      break;
    }
  }
}

void Scheduler::exec() {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj == nullptr) {
    unknown50[ORDER_UNKNOWN_2] = nullptr;
    unknown50[ORDER_UNKNOWN_1] = nullptr;
    unknown50[ORDER_UNKNOWN_0] = nullptr;
    return;
  }
  for (int i = 0; i < ORDER_COUNT; i++) {
    Func prev = nullptr;
    while (prev != unknown50[i]) {
      prev = unknown50[i];
      if (!prev) {
        break;
      }
      (this->*prev)(obj);
    }
  }
  m_scheduleItem.update();
}

Scheduler::Scheduler(const Scheduler *scheduler, u32 type)
    : unknown08(0), unknown0c(scheduler->unknown0c), unknown10(scheduler->unknown10), unknown18(scheduler->unknown18), unknown1c(type), unknown20(0), m_scheduleItem(scheduler->unknown10) {
  unknown50[ORDER_UNKNOWN_0] = &Scheduler::func_stanby;
  unknown50[ORDER_UNKNOWN_1] = &Scheduler::func_stanby;
  unknown50[ORDER_UNKNOWN_2] = &Scheduler::func_stanby;
  setup();
}

Scheduler::~Scheduler() { m_scheduleItem.clear(); }

void Scheduler::play(ORDER order) {
  if (gf::GfObjUtil::getObj(unknown10) == nullptr) {
    return;
  }
  switch (order) {
  case ORDER_UNKNOWN_0:
    if (unknown50[ORDER_UNKNOWN_2] != &Scheduler::func_stanby) {
      break;
    }
    unknown50[ORDER_UNKNOWN_0] = &Scheduler::func_fld2evt;
    break;
  case ORDER_UNKNOWN_1:
    if (unknown50[ORDER_UNKNOWN_2] != &Scheduler::func_stanby) {
      break;
    }
    unknown50[ORDER_UNKNOWN_1] = &Scheduler::func_evt2idle;
    break;
  case ORDER_UNKNOWN_2:
    unknown50[ORDER_UNKNOWN_1] = nullptr;
    unknown50[ORDER_UNKNOWN_0] = nullptr;
    unknown50[ORDER_UNKNOWN_2] = &Scheduler::func_evt2fld;
    break;
  default:
    break;
  }
}

void Scheduler::func_fld2evt(gf::GfObj *obj) {
  if ((unknown0c & USE_UNKNOWN_6) != 0) {
    m_scheduleItem.fadeout();
  }
  unknown50[ORDER_UNKNOWN_0] = obj->unknown28 == gf::OBJECT_TYPE_PC ? nullptr : &Scheduler::func_motionEnd;
}

void Scheduler::func_evt2idle(gf::GfObj *obj) {
  unknown08 |= FLAG_UNKNOWN_0;
  unknown50[ORDER_UNKNOWN_1] = &Scheduler::func_look;
}

void Scheduler::func_evt2fld(gf::GfObj *obj) {
  if ((unknown0c & USE_UNKNOWN_5) != 0) {
    lookTo(false, obj, nullptr, static_cast<EVT_aimtype>(0), true);
  }
  unknown50[ORDER_UNKNOWN_2] = &Scheduler::func_return;
}

void Scheduler::func_motionEnd(gf::GfObj *obj) { unknown50[ORDER_UNKNOWN_0] = &Scheduler::func_motionEnd_loop; }

void Scheduler::func_motionEnd_loop(gf::GfObj *obj) { unknown50[ORDER_UNKNOWN_0] = &Scheduler::func_turn; }

f32 Scheduler::getRotY(gf::GfObj *obj, gf::GfObj *target) {
  gf::GfComTransform *targetTransform = target->getComponent<gf::GfComTransform>();
  gf::GfComTransform *transform = obj->getComponent<gf::GfComTransform>();
  const mm::Vec3 &pos = transform->getPosition();
  const mm::Vec3 &targetPos = targetTransform->getPosition();
  return -atan2f(pos.x - targetPos.x, -(pos.z - targetPos.z));
}

void Scheduler::func_turn(gf::GfObj *obj) {
  if (gf::GfPause::isPause(1)) {
    return;
  }
  if ((unknown0c & USE_UNKNOWN_2) != 0) {
    gf::GfObj *leader = gf::GfGameParty::getLeaderTransformObj();
    gf::GfGameUtil::ExecTurnCmdInfo info;
    f32 rotY = getRotY(obj, leader);
    info.m_GF_OBJ_HANDLE = unknown10;
    info.unknown08 = rotY;
    info.unknown0c = 1.0f;
    info.unknown10 = 0.7853982f;
    info.unknown14 = 0;
    gf::GfGameUtil::execTurnCmd(info);
  }
  unknown50[ORDER_UNKNOWN_0] = &Scheduler::func_turn_loop;
}

void Scheduler::func_turn_loop(gf::GfObj *obj) {
  if ((unknown0c & USE_UNKNOWN_2) == 0 || gf::GfGameUtil::isTurnEnd(unknown10)) {
    unknown50[ORDER_UNKNOWN_0] = nullptr;
  }
}

void Scheduler::func_look(gf::GfObj *obj) {
  if ((unknown0c & USE_UNKNOWN_4) == 0) {
    unknown50[ORDER_UNKNOWN_1] = nullptr;
    return;
  }
  gf::GfObj *target = nullptr;
  if (obj->unknown28 == gf::OBJECT_TYPE_PC) {
    target = gf::GfObjUtil::getObj(Manager::get()->getObjHandle());
  } else if (obj->unknown28 == gf::OBJECT_TYPE_NPC) {
    target = gf::GfGameParty::getLeaderTransformObj();
  }
  if (target == nullptr) {
    return;
  }
  if ((unknown08 & FLAG_UNKNOWN_0) == 0) {
    lookTo(true, obj, target, static_cast<EVT_aimtype>(unknown20), false);
    return;
  }
  if (CharaUtil::isCanTarget(obj->unknownf8, target->unknownf8)) {
    lookTo(true, obj, target, static_cast<EVT_aimtype>(unknown20), true);
    unknown08 &= ~FLAG_UNKNOWN_0;
  }
}

void Scheduler::lookTo(bool isLook, gf::GfObj *obj, gf::GfObj *target, EVT_aimtype aim, bool isApply) {
  if (!isLook) {
    ObjectChara *chara = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByHandle(obj->unknownf8);
    if (chara != nullptr) {
      chara->getCharaObj()->resetTar();
    }
    return;
  }
  const mm::Vec3 &pos = target->getComponent<gf::GfComTransform>()->getPosition();
  mm::Vec3 look(pos.x, pos.y + 1.5f, pos.z);
  gf::GfObjAcc acc(target->unknownf8);
  int head = acc.getBoneIdx("JU_head");
  if (head >= 0) {
    fw::Transform bone;
    if (acc.getBoneTransform(bone, head)) {
      look.y = bone.unknown00.y;
    }
  }
  if (isApply) {
    ObjectChara *chara = mm::mtl::Singleton<ObjectManager>::getPtr()->searchByHandle(obj->unknownf8);
    if (chara != nullptr) {
      chara->setTar(TarAxis(TarAxis::AXIS_UNKNOWN_1, look), -1.0f, static_cast<EVT_tarcvtype>(1), aim, -1.0f, -1.0f);
    }
  }
}

void Scheduler::func_return(gf::GfObj *obj) {
  if ((unknown0c & USE_UNKNOWN_3) != 0) {
    unknown80 = 360;
  }
  unknown50[ORDER_UNKNOWN_2] = &Scheduler::func_return_loop;
}

void Scheduler::func_return_loop(gf::GfObj *obj) { unknown50[ORDER_UNKNOWN_2] = &Scheduler::func_motion; }

void Scheduler::func_motion(gf::GfObj *obj) { unknown50[ORDER_UNKNOWN_2] = &Scheduler::func_motion_loop; }

void Scheduler::func_motion_loop(gf::GfObj *obj) {
  if ((unknown0c & USE_UNKNOWN_7) != 0) {
    gf::GfComAsm *anim = obj->getComponent<gf::GfComAsm>();
    if (unknown80-- > 0 && anim != nullptr) {
      bool isLoop = anim->isLoop(gf::ANIM_LAYER_UNKNOWN_0);
      const char *state = anim->getStateName(gf::ANIM_LAYER_UNKNOWN_0);
      if (!isLoop || __builtin_strcmp(state, "S_idle") == 0) {
        return;
      }
    }
  }
  unknown50[ORDER_UNKNOWN_2] = &Scheduler::func_item;
}

void Scheduler::func_item(gf::GfObj *obj) {
  if ((unknown0c & USE_UNKNOWN_7) != 0) {
    m_scheduleItem.fadein();
  }
  unknown50[ORDER_UNKNOWN_2] = &Scheduler::func_item_loop;
}

void Scheduler::func_item_loop(gf::GfObj *obj) {
  if ((unknown0c & USE_UNKNOWN_7) == 0 || !m_scheduleItem.isFading()) {
    unknown50[ORDER_UNKNOWN_2] = nullptr;
  }
}

void Scheduler::setUse(USE use, bool isUse) {
  if (isUse) {
    if ((unknown0c & use) != use) {
      unknown0c |= use;
    }
  } else {
    if ((unknown0c & use) != 0) {
      unknown0c &= ~use;
    }
  }
}

f32 Scheduler::getRotY(gf::GfObj *obj) { return mm::quatToEuler(obj->getComponent<gf::GfComTransform>()->getRotation()).y; }

} // namespace event
