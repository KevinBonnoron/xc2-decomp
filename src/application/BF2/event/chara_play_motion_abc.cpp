#include "event/chara_play_motion_abc.h"

#include <string.h>

#include "event/chara_dys_updater.h"
#include "event/chara_ik_updater.h"
#include "event/chara_obj.h"
#include "event/cmd_variable.h"
#include "event/extend.h"
#include "event/frame_manager.h"
#include "event/manager.h"
#include "event/res_manager.h"
#include "framework/debug/debug_draw.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/animation/gf_com_evt_anim.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_util.h"
#include "ml/scn.h"
#include "ml/scn_cam_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_rect.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/singleton.h"

namespace event {

CharaPlayMotionABC::CharaPlayMotionABC() {
  unknown08 = 0;
  unknown10 = reinterpret_cast<gf::GF_OBJ_HANDLE *>(-1);
  m_charaIKUpdater = 0;
  m_charaDysUpdater = 0;
  unknown28 = 0;
  unknown58 = 0.0f;
  unknown5c = 0.0f;
  unknown60 = 0;
  unknown64 = 0.0f;
  unknown68[0] = 0.0f;
  unknown68[1] = 0.0f;
  unknown68[2] = 0.0f;
  unknown74[0] = 0.0f;
  unknown74[1] = 0.0f;
  unknown74[2] = 0.0f;
}

ICmd::RESULT CharaPlayMotionABC::update(const Param &param) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
  if (obj == nullptr) {
    return RESULT_UNKNOWN_1;
  }
  CharaObj *chara = static_cast<CharaObj *>(param.val(0).getUserdata());
  f32 delta = chara->getFrameInfo().unknown04;
  if (param.getFrame() <= 0) {
    void *data[3] = {nullptr, nullptr, nullptr};
    size_t size[3] = {0, 0, 0};
    for (size_t i = 0; i < 3; i++) {
      unknown40[i] = param.val(i + 1).getStr();
      unknown34[i] = -1;
    }
    int count = 0;
    for (size_t i = 0; i < 3; i++) {
      if (*unknown40[i] == '\0') {
        continue;
      }
      data[count] = mm::mtl::Singleton<ResManager>::getPtr()->adr(mm::mtl::Singleton<Extend>::getPtr()->anm(unknown40[i]), &size[i]);
      if (data[count] == nullptr) {
        return RESULT_UNKNOWN_1;
      }
      unknown34[i] = count;
      count++;
    }
    unknown58 = param.val(6).getF32();
    unknown5c = 0.0f;
    gf::GfComEvtAnim *anim = obj->getComponent<gf::GfComEvtAnim>();
    if (anim != nullptr) {
      anim->initMulti(data, size, count);
    }
    m_charaDysUpdater->resetDynamics(0);
    unknown60 = 0;
    unknown64 = 0.0f;
    memset(&unknown68, 0, sizeof(unknown68));
    memset(&unknown74, 0, sizeof(unknown74));
    if (unknown34[0] >= 0) {
      unknown002(obj, 0, param.val(9).getF32());
    } else if (unknown34[1] >= 0) {
      unknown002(obj, 1, 0.0f);
    } else {
      return RESULT_UNKNOWN_1;
    }
    m_charaIKUpdater->setFootIK(false, CharaIKUpdater::FOOT_TYPE_UNKNOWN_2);
    unknown2c = param.val(4).getF32();
    unknown30 = param.val(5).getF32();
    unknown08 |= 1;
  }
  gf::GfComEvtAnim *anim = obj->getComponent<gf::GfComEvtAnim>();
  if (anim != nullptr) {
    anim->setSpeed(unknown5c, gf::ANIM_LAYER_UNKNOWN_0);
  }
  unknown5c = unknown58 * chara->getFrameInfo().unknown0c;
  switch (unknown28) {
  case 1:
    if (obj->getComponent<gf::GfComEvtAnim>()->isEndMulti() && unknown34[1] >= 0) {
      unknown002(obj, 1, 0.0f);
    }
    unknown003(obj, delta);
    break;
  case 2:
    unknown003(obj, delta);
    break;
  case 3:
    unknown30 -= delta;
    if (unknown30 <= 0.0f || unknown58 <= 0.0f) {
      unknown28 = 4;
    }
    break;
  }
  updateBlend(obj, param.val(6).getF32(), param.val(7).getF32(), param.val(8).getF32());
  if (unknown28 != 4) {
    return RESULT_UNKNOWN_2;
  }
  stopMotion(obj);
  m_charaIKUpdater->setFootIK(true, CharaIKUpdater::FOOT_TYPE_UNKNOWN_2);
  unknown28 = 0;
  return RESULT_UNKNOWN_1;
}

// Inferred role: counts the life of the motion down and starts the last one when it ends; original name unknown.
void CharaPlayMotionABC::unknown003(gf::GfObj *obj, f32 delta) {
  unknown2c -= delta;
  if (unknown2c < 0.0f) {
    if (unknown34[2] >= 0) {
      unknown002(obj, 2, 0.0f);
    } else {
      unknown28 = 4;
    }
  }
}

// Inferred role: plays one of the three motions and keeps the current weights for the blend; original name unknown.
void CharaPlayMotionABC::unknown002(gf::GfObj *obj, int index, f32 frame) {
  gf::GfComEvtAnim *anim = obj->getComponent<gf::GfComEvtAnim>();
  if (anim != nullptr) {
    anim->playMulti(unknown34[index], frame / 30.0f);
  }
  f32 sum = 0.0f;
  for (int i = 0; i < 3; i++) {
    sum += unknown68[i];
  }
  unknown60 = index;
  unknown64 = 0.0f;
  if (sum > 0.0f) {
    for (int i = 0; i < 3; i++) {
      unknown74[i] = unknown68[i] / sum;
    }
  } else {
    for (int i = 0; i < 3; i++) {
      unknown74[i] = 0.0f;
    }
    unknown74[index] = 1.0f;
  }
  unknown28 = index + 1;
}

// Inferred role: stores the new blend rate and limits it to 1; original name unknown.
static void unknown001(f32 &stored, f32 &rate, f32 delta) {
  rate += delta;
  stored = rate;
  if (rate > 1.0f) {
    stored = 1.0f;
    rate = 1.0f;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling
// build gives a symbol. Adds the values scaled by the rate to the three weights, for updateBlend (0x71000d25bc). The loop written in updateBlend, on the
// members or through local pointers, in five spellings of the sum, loads the values in another order (3 differing blocks).
static void addWeights(f32 *weights, const f32 *values, f32 rate) {
  for (int i = 0; i < 3; i++) {
    weights[i] += rate * values[i];
  }
}

void CharaPlayMotionABC::updateBlend(gf::GfObj *obj, f32 weightA, f32 weightB, f32 weightC) {
  gf::GfComEvtAnim *anim = obj->getComponent<gf::GfComEvtAnim>();
  switch (unknown60) {
  case 0:
    unknown64 = 1.0f;
    break;
  case 1: {
    f32 delta = 1.0f;
    if (weightB >= 0.0f) {
      delta = 1.0f / mm::max(1.0f, weightB);
    }
    f32 rate = unknown64;
    unknown001(unknown64, rate, delta);
    break;
  }
  case 2: {
    f32 delta = 0.1f;
    if (weightC >= 0.0f) {
      delta = 1.0f / mm::max(1.0f, weightC);
    }
    f32 rate = unknown64;
    unknown001(unknown64, rate, delta);
    break;
  }
  }
  unknown68[0] = 0.0f;
  unknown68[1] = 0.0f;
  unknown68[2] = 0.0f;
  unknown68[unknown60] = unknown64;
  f32 rest = 1.0f - unknown64;
  if (rest > 0.0f) {
    addWeights(unknown68, unknown74, rest);
  }
  f32 weights[4];
  for (int i = 0; i < 3; i++) {
    if (unknown34[i] >= 0) {
      weights[unknown34[i]] = unknown68[i];
    }
  }
  anim->setWeightMulti(weights, 3);
}

bool CharaPlayMotionABC::has(unsigned int index) const { return unknown34[index] > -1; }

void CharaPlayMotionABC::stopMotion(gf::GfObj *obj) {
  gf::GfComEvtAnim *anim = obj->getComponent<gf::GfComEvtAnim>();
  if (anim != nullptr) {
    anim->stopMulti();
    anim->setSpeed(1.0f, gf::ANIM_LAYER_UNKNOWN_0);
  }
  m_charaDysUpdater->resetDynamics(0);
}

void CharaPlayMotionABC::render(const mm::Vec3 &position, f32 eyeOffset) {
  if (!(unknown08 & 1) || gf::GfObjUtil::getObj(unknown10) == nullptr) {
    return;
  }
  mm::Vec3 top;
  top.x = position.x;
  top.y = position.y + eyeOffset + 0.2f;
  top.z = position.z;
  mm::Vec3 screen;
  if (!ml::ScnCamUtil::getScreenPos(screen, Manager::get()->getScn()->getCam(-1), top)) {
    return;
  }
  s32 x = screen.x;
  s32 y = screen.y;
  fw::debug::drawSquare2D(mm::Rect<s32>(x - 80, y - 60, 220, 40), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
  fw::debug::drawLineSquare2D(mm::Rect<s32>(x - 80, y - 60, 220, 40), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
  s32 textX = x - 75;
  s32 textY = y - 55;
  fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
  fw::debug::drawFont(textX, textY, "[MOTION_ABC]");
  fw::debug::drawFont(x + 35, textY, "life(%.1f)", unknown2c);
  if (unknown28 - 1U < 3 && *unknown40[static_cast<int>(unknown28 - 1U)] != '\0') {
    fw::debug::drawFont(x - 70, y - 40, mm::mtl::Singleton<Extend>::getPtr()->filename(unknown40[unknown28 - 1]));
  }
}

void CharaPlayMotionABC::term() {
  if ((unknown08 & 1) != 0) {
    gf::GfObj *obj = gf::GfObjUtil::getObj(unknown10);
    if (obj != nullptr) {
      stopMotion(obj);
    }
    m_charaIKUpdater->setFootIK(true, CharaIKUpdater::FOOT_TYPE_UNKNOWN_2);
    unknown08 &= ~1;
  }
}

} // namespace event
