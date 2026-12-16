#include "event/chara_tar_player.h"

#include "event/chara_ik_updater.h"
#include "event/chara_tar_util.h"
#include "event/chara_weight_item.h"
#include "event/chara_weight_player.h"
#include "event/curve.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/gf_obj_handle.h"

namespace event {

CharaTarPlayer::CharaTarPlayer() : unknown08(gf::unknown020), m_charaIKUpdater(nullptr), unknown18(0) {}

void CharaTarPlayer::create(gf::GF_OBJ_HANDLE *handle, CharaIKUpdater *ik) {
  this->unknown08 = handle;
  this->m_charaIKUpdater = ik;
  unknown90 = mm::Vec3::zero;
  unknowna0 = mm::Vec3::zero;
  unknownb0 = mm::Vec3::zero;
  m_anmF32.clear();
}

void CharaTarPlayer::destroy() {
  update(1.0f);
  m_charaIKUpdater = nullptr;
}

void CharaTarPlayer::update(f32 delta) {
  if (m_charaIKUpdater == nullptr) {
    return;
  }
  unknown90 = unknownb0;
  while (!unknown20.empty()) {
    Request &request = unknown20[0];
    switch (request.unknown00) {
    case TYPE_UNKNOWN_1:
      if (request.unknown09) {
        m_charaIKUpdater->setTargetIK(true, request.unknown04, request.unknown08);
        unknown18 |= FLAG_UNKNOWN_0;
      }
      request.unknown09 = false;
      break;
    case TYPE_UNKNOWN_2:
      if (request.unknown09) {
        m_charaIKUpdater->setTargetIK(false, request.unknown04, false);
        unknown18 &= ~FLAG_UNKNOWN_0;
      }
      request.unknown09 = false;
      break;
    case TYPE_UNKNOWN_3: {
      mm::Vec3 eyePos = CharaTarUtil::getCharaEyePos(unknown08);
      f32 eyeRotY = CharaTarUtil::getCharaEyeRotY(unknown08);
      m_anmF32.update(delta);
      if (m_anmF32.isEnd()) {
        m_anmF32.clear();
      }
      if (m_anmF32.isPlay()) {
        unknown90 = CharaTarUtil::calcTarget(unknowna0, unknownb0, m_anmF32.getValue(), eyePos, eyeRotY);
      }
      if (m_anmF32.isEnd()) {
        m_anmF32.clear();
      }
      request.unknown09 = false;
      break;
    }
    default:
      break;
    }
    request.unknown0c -= delta;
    if (request.unknown0c < 0.0f) {
      unknown20.erase(unknown20.begin());
    } else {
      break;
    }
  }
  if ((unknown18 & FLAG_UNKNOWN_0) != 0) {
    m_charaIKUpdater->setTargetPos(unknown90);
  }
}

// 0x71000b9ba0, 154 instructions. The flag test comes first (`(unknown18 & FLAG_UNKNOWN_0) != 0 && frame > 0.0f`: the game loads the flag word with `ldr w9`
// and falls into the move arm; `frame > 0.0f` first gives `ldrb; tbnz` and the move arm last). The move arm builds its own Request: with the shared one the size is
// folded to a constant after the clear, where the game reloads it (0x71000b9c48). Each arm ends with its own `m_anmF32.clear()` (one clear after the arms gives
// another register assignment: 155 instructions).
void CharaTarPlayer::setEnable(bool isEnable, f32 frame, bool isNoSpine) {
  if (unknown20.size() >= REQUEST_UNKNOWN_6) {
    unknown20.erase(unknown20.begin());
  }
  Request request;
  if (isEnable) {
    if ((unknown18 & FLAG_UNKNOWN_0) != 0 && frame > 0.0f) {
      unknown20.clear();
      Request moveRequest;
      moveRequest.unknown00 = TYPE_UNKNOWN_3;
      moveRequest.unknown04 = frame;
      moveRequest.unknown08 = isNoSpine;
      moveRequest.unknown09 = true;
      moveRequest.unknown0c = frame;
      unknown20.push_back(moveRequest);
      m_anmF32.clear();
      m_anmF32.append(0.0f, 0.0f, CV_TYPE_UNKNOWN_1);
      m_anmF32.append(frame, 1.0f, CV_TYPE_UNKNOWN_1);
      unknowna0 = unknown90;
      return;
    }
    if (frame <= 0.0f) {
      unknown20.clear();
    }
    request.unknown00 = TYPE_UNKNOWN_1;
    request.unknown04 = frame;
    request.unknown08 = isNoSpine;
    request.unknown09 = true;
    request.unknown0c = frame;
    unknown20.push_back(request);
    m_anmF32.clear();
  } else {
    if (frame <= 0.0f) {
      unknown20.clear();
    }
    request.unknown00 = TYPE_UNKNOWN_2;
    request.unknown04 = frame;
    request.unknown08 = false;
    request.unknown09 = true;
    request.unknown0c = frame;
    unknown20.push_back(request);
    m_anmF32.clear();
  }
}

void CharaTarPlayer::setTargetPos(const mm::Vec3 &position) { unknownb0 = position; }

CharaTarPlayerMot::CharaTarPlayerMot() : unknown08(gf::unknown020), m_charaWeightPlayer(nullptr), unknown18(0), unknown1c(REQUEST_UNKNOWN_0), unknown20(0.0f), unknown24(false), unknown280() {}

void CharaTarPlayerMot::create(gf::GF_OBJ_HANDLE *handle, CharaWeightPlayer *weight) {
  this->unknown08 = handle;
  this->m_charaWeightPlayer = weight;
  unknown30 = mm::Vec3::zero;
  unknown40 = mm::Vec3::zero;
  unknown50 = mm::Vec3::zero;
  unknown60.clear();
  unknown60.append(0.0f, 1.0f, CV_TYPE_UNKNOWN_2);
  unknown170.clear();
  unknown170.append(0.0f, 1.0f, CV_TYPE_UNKNOWN_2);
  for (u32 i = 0; i < AIMMOT_UNKNOWN_6; i++) {
    unknown280[i] = 0.0f;
  }
}

void CharaTarPlayerMot::destroy() {
  update(1.0f);
  m_charaWeightPlayer = nullptr;
}

void CharaTarPlayerMot::update(f32 delta) {
  if (m_charaWeightPlayer == nullptr) {
    return;
  }
  if (unknown1c != REQUEST_UNKNOWN_0) {
    switch (unknown1c) {
    case REQUEST_UNKNOWN_1:
      unknown60.clear();
      if (unknown20 > 0.0f) {
        unknown60.append(0.0f, 0.0f, CV_TYPE_UNKNOWN_2);
      }
      unknown60.append(unknown20, 1.0f, CV_TYPE_UNKNOWN_2);
      unknown170.clear();
      unknown170.append(0.0f, 1.0f, CV_TYPE_UNKNOWN_2);
      unknown40 = unknown30;
      unknown18 |= FLAG_UNKNOWN_0;
      setFlag(FLAG_UNKNOWN_1, unknown24);
      break;
    case REQUEST_UNKNOWN_2:
      unknown170.clear();
      if (unknown20 > 0.0f) {
        unknown170.append(0.0f, 0.0f, CV_TYPE_UNKNOWN_2);
      }
      unknown170.append(unknown20, 1.0f, CV_TYPE_UNKNOWN_2);
      unknown40 = unknown30;
      setFlag(FLAG_UNKNOWN_1, unknown24);
      break;
    case REQUEST_UNKNOWN_3:
      for (u32 i = 0; i < AIMMOT_UNKNOWN_6; i++) {
        m_charaWeightPlayer->easeOut(gf::ANIM_LAYER_UNKNOWN_2, CharaTarUtil::aimmotType2stat(i), unknown20, CV_TYPE_UNKNOWN_2, WEIGHT_LAYER_UNKNOWN_0);
      }
      for (u32 i = 0; i < AIMMOT_UNKNOWN_6; i++) {
        unknown280[i] = 0.0f;
      }
      unknown18 &= ~FLAG_UNKNOWN_0;
      break;
    default:
      break;
    }
    unknown1c = REQUEST_UNKNOWN_0;
  }
  unknown60.update(delta);
  unknown170.update(delta);
  if ((unknown18 & FLAG_UNKNOWN_0) == 0) {
    return;
  }
  f32 prevWeights[AIMMOT_UNKNOWN_6];
  for (u32 i = 0; i < AIMMOT_UNKNOWN_6; i++) {
    prevWeights[i] = unknown280[i];
  }
  mm::Vec3 eyePos = CharaTarUtil::getCharaEyePos(unknown08);
  f32 eyeRotY = CharaTarUtil::getCharaEyeRotY(unknown08);
  unknown30 = unknown50;
  if (unknown170.isPlay()) {
    unknown30 = CharaTarUtil::calcTarget(unknown40, unknown50, unknown170.getValue(), eyePos, eyeRotY);
  }
  mm::Vec3 aim = CharaTarUtil::calcWeight(unknown30, eyePos, eyeRotY);
  aim *= unknown60.getValue();
  unknown280[0] = aim.y > 0.0f ? ((unknown18 & FLAG_UNKNOWN_1) != 0 ? 0.0f : aim.y) : 0.0f;
  unknown280[1] = aim.y < 0.0f ? ((unknown18 & FLAG_UNKNOWN_1) != 0 ? 0.0f : -aim.y) : 0.0f;
  unknown280[2] = aim.y > 0.0f ? ((unknown18 & FLAG_UNKNOWN_1) != 0 ? aim.y : 0.0f) : 0.0f;
  unknown280[3] = aim.y < 0.0f ? ((unknown18 & FLAG_UNKNOWN_1) != 0 ? -aim.y : 0.0f) : 0.0f;
  unknown280[4] = aim.x < 0.0f ? -aim.x : 0.0f;
  unknown280[5] = aim.x > 0.0f ? aim.x : 0.0f;
  for (u32 i = 0; i < AIMMOT_UNKNOWN_6; i++) {
    if (prevWeights[i] == unknown280[i]) {
      continue;
    }
    const char *stat = CharaTarUtil::aimmotType2stat(i);
    if (prevWeights[i] > 0.0f && unknown280[i] <= 0.0f) {
      m_charaWeightPlayer->easeOut(gf::ANIM_LAYER_UNKNOWN_2, stat, 0.0f, CV_TYPE_UNKNOWN_2, WEIGHT_LAYER_UNKNOWN_0);
    }
    if (prevWeights[i] <= 0.0f && unknown280[i] > 0.0f) {
      m_charaWeightPlayer->easeIn(gf::ANIM_LAYER_UNKNOWN_2, stat, 0.0f, 1.0f, 1.0f, CV_TYPE_UNKNOWN_2, WEIGHT_LAYER_UNKNOWN_0);
    }
    if (unknown280[i] > 0.0f) {
      m_charaWeightPlayer->setAddWeight(stat, unknown280[i], WEIGHT_LAYER_UNKNOWN_0);
    }
  }
}

void CharaTarPlayerMot::setEnable(bool isEnable, f32 frame, bool isNoSpine) {
  if (isEnable) {
    if ((unknown18 & FLAG_UNKNOWN_0) != 0) {
      unknown1c = REQUEST_UNKNOWN_2;
      unknown20 = frame;
      this->unknown24 = isNoSpine;
    } else {
      unknown1c = REQUEST_UNKNOWN_1;
      unknown20 = frame;
      this->unknown24 = isNoSpine;
    }
  } else {
    unknown1c = REQUEST_UNKNOWN_3;
    unknown20 = frame;
  }
}

void CharaTarPlayerMot::setTargetPos(const mm::Vec3 &position) { unknown50 = position; }

} // namespace event
