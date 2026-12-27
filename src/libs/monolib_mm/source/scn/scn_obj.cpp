#include "ml/scn_obj.h"

#include <string.h>

#include "ml/attr_transform.h"
#include "ml/scn_obj_clip.h"
#include "ml/scn_obj_env_coli.h"
#include "ml/scn_obj_ibl.h"
#include "ml/scn_obj_light.h"
#include "ml/scn_obj_model.h"
#include "ml/threadval.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "types.h"

namespace ml {
class Scn;

ScnObjLight::ScnObjLight(Scn *scn) : ScnObj(scn, TYPE_UNKNOWN_4), unknown310(0) {
  unknown60.m_back->m_trans.clear();
  memcpy(unknown60.m_front, unknown60.m_back, sizeof(RENDER_INFO));
  unknown60.m_flags.set(threadval<RENDER_INFO>::FLAG_UNKNOWN_0);
  unknown310 |= FLAG_UNKNOWN_0;
}

const AttrTransform *ScnObjLight::getTrans(bool isBack) const { return &(isBack ? unknown60.m_back : unknown60.m_front)->m_trans; }

AttrTransform *ScnObjLight::getTrans(bool isBack) { return &(isBack ? unknown60.m_back : unknown60.m_front)->m_trans; }

void ScnObjLight::setDisp(bool isDisp) {
  if (isDisp) {
    unknown310 |= FLAG_UNKNOWN_0;
  } else {
    unknown310 &= ~FLAG_UNKNOWN_0;
  }
}

bool ScnObjLight::isDisp() const { return unknown310 & FLAG_UNKNOWN_0; }

void ScnObjLight::setOfsMatrix(bool isOfsMatrix) {
  if (isOfsMatrix) {
    unknown310 |= FLAG_UNKNOWN_1;
  } else {
    unknown310 &= ~FLAG_UNKNOWN_1;
  }
}

bool ScnObjLight::isOfsMatrix() const { return unknown310 & FLAG_UNKNOWN_1; }

ScnObjClip::ScnObjClip(Scn *scn) : ScnObj(scn, TYPE_UNKNOWN_6), m_name("clipList") {}

ScnObjClip::~ScnObjClip() {}

ScnObjEnvColi::ScnObjEnvColi(Scn *scn) : ScnObj(scn, TYPE_UNKNOWN_6), m_name("envColi") {}

ScnObjEnvColi::~ScnObjEnvColi() {}

ScnObjModel::ScnObjModel(Scn *scn, const char *name) : ScnObj(scn, TYPE_UNKNOWN_1), m_frameSpd(1.0f), _348(1.0f), unknown34c(FLAG_UNKNOWN_16 | FLAG_UNKNOWN_1 | FLAG_UNKNOWN_0) {
  if (name != nullptr) {
    unknown350 = name;
    int dot = unknown350.unknown004('.');
    if (dot != -1) {
      unknown350.erase(dot, -1);
    }
    unknown350 += ".wismt";
  }
  unknown20.m_back->m_trans.clear();
  memcpy(unknown20.m_front, unknown20.m_back, sizeof(RENDER_INFO));
  unknown20.m_flags.set(threadval<RENDER_INFO>::FLAG_UNKNOWN_0);
  mm::Vec3 &offset = unknown2d0.m_back->unknown00;
  offset.x = 0.0f;
  offset.z = 0.0f;
  offset.y = 0.0f;
  // Measured (1.0.0: 0x7100753c80, 133 instructions): the two pointer locals read in this order give the game's x8 (back) and x9 (front) for the copy; passing
  // the members straight to memcpy swaps the two registers (6 differing rows).
  RENDER_OFFSET_INFO *back = unknown2d0.m_back;
  RENDER_OFFSET_INFO *front = unknown2d0.m_front;
  memcpy(front, back, sizeof(RENDER_OFFSET_INFO));
  unknown2d0.m_flags.set(threadval<RENDER_OFFSET_INFO>::FLAG_UNKNOWN_0);
  unknown34c |= FLAG_UNKNOWN_6;
}

void ScnObjModel::setDelete() { m_delete = true; }

void ScnObj::setDelete() { m_delete = true; }

void ScnObjModel::setFrameSpd(f32 speed) { m_frameSpd = speed; }

void ScnObjModel::setDisp(bool isDisp) {
  if (isDisp) {
    unknown34c |= FLAG_UNKNOWN_16;
  } else {
    unknown34c &= ~FLAG_UNKNOWN_16;
  }
}

void ScnObjModel::setClip(bool isClip) {
  if (isClip) {
    unknown34c |= FLAG_UNKNOWN_1;
  } else {
    unknown34c &= ~FLAG_UNKNOWN_1;
  }
}

AttrTransform *ScnObjModel::getTrans(bool isBack) { return &(isBack ? unknown20.m_back : unknown20.m_front)->m_trans; }

const AttrTransform *ScnObjModel::getTrans(bool isBack) const { return &(isBack ? unknown20.m_back : unknown20.m_front)->m_trans; }

ScnObjModel::RENDER_OFFSET_INFO *ScnObjModel::getOffsetInfo(bool isBack) { return isBack ? unknown2d0.m_back : unknown2d0.m_front; }

const ScnObjModel::RENDER_OFFSET_INFO *ScnObjModel::getOffsetInfo(bool isBack) const { return isBack ? unknown2d0.m_back : unknown2d0.m_front; }

bool ScnObjModel::isDisp() const { return unknown34c & FLAG_UNKNOWN_0; }

bool ScnObjModel::isClip() const { return unknown34c & FLAG_UNKNOWN_1; }

void ScnObjModel::renderDebug(DebDraw *debDraw) {}

void ScnObjModel::tail() {
  if (unknown34c & FLAG_UNKNOWN_4) {
    unknown34c &= ~FLAG_UNKNOWN_4;
  }
  if (isDispNext() != isDisp()) {
    if (isDispNext()) {
      unknown34c |= FLAG_UNKNOWN_0;
    } else {
      unknown34c &= ~FLAG_UNKNOWN_0;
    }
  }
}

ScnObjIBL::ScnObjIBL(Scn *scn) : ScnObj(scn, TYPE_UNKNOWN_5), unknown14(FLAG_UNKNOWN_0) {}

ScnObjIBL::~ScnObjIBL() {}

void ScnObjIBL::setDisp(bool isDisp) {
  if (isDisp) {
    unknown14 |= FLAG_UNKNOWN_0;
  } else {
    unknown14 &= ~FLAG_UNKNOWN_0;
  }
}

bool ScnObjIBL::isDisp() const { return unknown14 & FLAG_UNKNOWN_0; }

void ScnObjModel::addScl(const mm::Vec3 &scale) { unknown095(unknown20.m_back->m_trans.unknown20, scale); }

} // namespace ml
