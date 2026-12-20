#include "rcha/rcha_ex.h"

#include "ml/ml_mem.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixstr.h"
#include "mtl/alloc_handle.h"

CRchaEx::CRchaEx() : unknown19a0(false) {
  for (int i = 0; i < NAME_COUNT; i++) {
    unknown19a4[i] = -1;
  }
}

bool CRchaEx::hasAnm(const void *data) {
  if (data == nullptr) {
    return false;
  }
  CRchaEx anm;
  anm.setup(ml::MlMem::getDebugMem(), data);
  return anm.unknown19a0;
}

// Inferred role: names of the tracks looked up by setup, in the order of the slot enumerators; original name unknown.
static const char *unknown002[CRchaEx::NAME_COUNT] = {"dmy",
                                                      "ptExAnm/DynamicsBlend",
                                                      "ptExAnm/WeaponDisp",
                                                      "ptExAnm/WeaponMount",
                                                      "ptExAnm/WeaponBattle",
                                                      "ptExAnm/WeaponSpMot",
                                                      "ptExAnm/WeaponTranslateX",
                                                      "ptExAnm/WeaponTranslateY",
                                                      "ptExAnm/WeaponTranslateZ",
                                                      "ptExAnm/WeaponRotateX",
                                                      "ptExAnm/WeaponRotateY",
                                                      "ptExAnm/WeaponRotateZ",
                                                      "ptExAnm/WeaponScale",
                                                      "ptExAnm/FootEffectL",
                                                      "ptExAnm/FootEffectR",
                                                      "ptExAnm/AO_actionid",
                                                      "ptExAnm/AO_facePrisetType",
                                                      "ptExAnm/AO_eyeType",
                                                      "ptExAnm/AO_translate_x",
                                                      "ptExAnm/AO_translate_y",
                                                      "ptExAnm/AO_translate_z",
                                                      "ptExAnm/AO_rotate_x",
                                                      "ptExAnm/AO_rotate_y",
                                                      "ptExAnm/AO_rotate_z",
                                                      "ptExAnm/AO_scale",
                                                      "ptExAnm/AOTGT_enable",
                                                      "ptExAnm/AOTGT_translate_x",
                                                      "ptExAnm/AOTGT_translate_y",
                                                      "ptExAnm/AOTGT_translate_z"};

bool CRchaEx::setup(mtl::ALLOC_HANDLE handle, const void *data) {
  RchaNode::setup(handle, data);
  unknown004(unknown002, NAME_COUNT, unknown19a4);
  unknown19a0 = true;
  return true;
}

void CRchaEx::clear() {
  RchaNode::clear();
  unknown19a0 = false;
}

f32 CRchaEx::getValue(int slot, f32 frame, f32 defaultValue) const {
  if (unknown19a4[slot] >= 0) {
    return m_rchaAnm[unknown19a4[slot]].getValue(frame);
  }
  return defaultValue;
}

int CRchaEx::getValueInt(int slot, f32 frame, int defaultValue) const {
  if (unknown19a4[slot] >= 0) {
    return m_rchaAnm[unknown19a4[slot]].getValueInt(frame);
  }
  return defaultValue;
}

bool CRchaEx::getVisible(int &visible, const char *name, f32 frame) const {
  visible = 0;
  mm::mtl::FixStr<64> key("ptVisAnm/");
  key += name;
  u32 hash = hashStr(key.c_str());
  for (int i = 0; i < unknown1990; i++) {
    if (m_rchaAnm[i].unknown84 == hash) {
      visible = m_rchaAnm[i].getValue(frame);
      return true;
    }
  }
  return false;
}

bool CRchaEx::getDynamicsBlend(f32 &blend, f32 frame) const {
  int index = unknown19a4[ANM_UNKNOWN_1];
  if (index >= 0) {
    blend = m_rchaAnm[index].getValue(frame);
    return true;
  }
  return false;
}

bool CRchaEx::getWeaponDisp(int &disp, f32 frame) const { return unknown001(disp, ANM_UNKNOWN_2, frame); }

bool CRchaEx::getWeaponMount(int &mount, f32 frame) const { return unknown001(mount, ANM_UNKNOWN_3, frame); }

bool CRchaEx::getWeaponBattle(int &battle, f32 frame) const { return unknown001(battle, ANM_UNKNOWN_4, frame); }

bool CRchaEx::getWeaponSpMotion(f32 frame) const {
  if (unknown19a4[ANM_UNKNOWN_5] >= 0) {
    return m_rchaAnm[unknown19a4[ANM_UNKNOWN_5]].getValueInt(frame) != 0;
  }
  return false;
}

void CRchaEx::getWeaponPos(mm::Vec3 &pos, f32 frame) const {
  pos.x = getValue(ANM_UNKNOWN_6, frame, 0.0f);
  pos.y = getValue(ANM_UNKNOWN_7, frame, 0.0f);
  pos.z = getValue(ANM_UNKNOWN_8, frame, 0.0f);
}

void CRchaEx::getWeaponRot(mm::Vec3 &rot, f32 frame) const {
  rot.x = getValue(ANM_UNKNOWN_9, frame, 0.0f) * mm::DEG_TO_RAD;
  rot.y = getValue(ANM_UNKNOWN_10, frame, 0.0f) * mm::DEG_TO_RAD;
  rot.z = getValue(ANM_UNKNOWN_11, frame, 0.0f) * mm::DEG_TO_RAD;
}

void CRchaEx::getWeaponScl(f32 &scale, f32 frame) const { scale = getValue(ANM_UNKNOWN_12, frame, 1.0f); }

bool CRchaEx::getFootEffectL(int &effect, f32 frame) const { return unknown001(effect, ANM_UNKNOWN_13, frame); }

bool CRchaEx::getFootEffectR(int &effect, f32 frame) const { return unknown001(effect, ANM_UNKNOWN_14, frame); }

int CRchaEx::getActionType(f32 frame) const { return getValueInt(ANM_UNKNOWN_15, frame, -1); }

int CRchaEx::getFacePrisetType(f32 frame) const { return getValueInt(ANM_UNKNOWN_16, frame, -1); }

int CRchaEx::getEyeType(f32 frame) const { return getValueInt(ANM_UNKNOWN_17, frame, -1); }

void CRchaEx::getObjPos(mm::Vec3 &pos, f32 frame) const {
  pos.x = getValue(ANM_UNKNOWN_18, frame, 0.0f);
  pos.y = getValue(ANM_UNKNOWN_19, frame, 0.0f);
  pos.z = getValue(ANM_UNKNOWN_20, frame, 0.0f);
}

void CRchaEx::getObjRot(mm::Vec3 &rot, f32 frame) const {
  rot.x = getValue(ANM_UNKNOWN_21, frame, 0.0f) * mm::DEG_TO_RAD;
  rot.y = getValue(ANM_UNKNOWN_22, frame, 0.0f) * mm::DEG_TO_RAD;
  rot.z = getValue(ANM_UNKNOWN_23, frame, 0.0f) * mm::DEG_TO_RAD;
}

void CRchaEx::getObjScl(f32 &scale, f32 frame) const { scale = getValue(ANM_UNKNOWN_24, frame, 1.0f); }

bool CRchaEx::isTargetEnable(f32 frame) const {
  if (unknown19a4[ANM_UNKNOWN_25] >= 0) {
    return m_rchaAnm[unknown19a4[ANM_UNKNOWN_25]].getValueInt(frame) == 1;
  }
  return false;
}

void CRchaEx::getTarget(mm::Vec3 &target, f32 frame) const {
  target.x = getValue(ANM_UNKNOWN_26, frame, 0.0f);
  target.y = getValue(ANM_UNKNOWN_27, frame, 0.0f);
  target.z = getValue(ANM_UNKNOWN_28, frame, 0.0f);
}
