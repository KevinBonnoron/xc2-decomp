#include "gf/game/gf_game_player_formation.h"

#include <math.h>

#include "framework/debug/debug_draw.h"
#include "framework/navi/navi_util.h"
#include "fw/fw_param_manager.h"
#include "gf/event/gf_event.h"
#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/intrusive_ptr.h"

namespace gf {

constexpr u32 FORMATION_UNKNOWN_4 = 4; // Inferred role: formation num; original name unknown.
constexpr u32 PARAM_UNKNOWN_2 = 2;     // Inferred role: param warp for random talk; original name unknown.

static void notifyChangePlayerID(GfGamePlayerFormation *formation, u32 playerId) {
  MsgPcFieldNotifyChangePlayerID message(playerId);
  GfObj *obj = GfObjUtil::getObj(formation->unknown1a0[playerId].m_playerHandle);
  if (obj != nullptr) {
    formation->sendMessage(obj, message);
  }
}

const FormationParam *getFormationParam(u32 formation) {
  const fw::ParamList *paramList = fw::ParamManager::get()->unknown408[6].operator->();
  const fw::ParamList::unknown005 *entry = formation < paramList->unknown0c ? &paramList->unknown10[formation] : nullptr;
  return entry != nullptr ? static_cast<const FormationParam *>(entry->param) : nullptr;
}

const WarpForRandomTalkParam *getWarpForRandomTalkParam() {
  const fw::ParamList *paramList = fw::ParamManager::get()->unknown408[6].operator->();
  return paramList->unknown0c > PARAM_UNKNOWN_2 ? static_cast<const WarpForRandomTalkParam *>(paramList->unknown10[PARAM_UNKNOWN_2].param) : nullptr;
}

void GfGamePlayerFormation::build(const GfSetupParam &param) {
  GfGamePlayerFormation *formation = new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfGamePlayerFormation();
  formation->setup(param);
}

void GfGamePlayerFormation::setup(const GfSetupParam &) {
  for (u32 playerId = 0; playerId < PLAYER_UNKNOWN_6; playerId++) {
    unknown20[playerId] = mm::Vec3::zero;
    unknown80[playerId] = mm::Vec3::zero;
    unknowne0[playerId].unknown00 = mm::Vec3::zero;
    unknowne0[playerId].unknown10 = mm::Quat::identity;
  }
}

void GfGamePlayerFormation::destroy() {
  GfGamePlayerFormation *formation = get();
  formation->cleanup();
  delete formation;
}

void GfGamePlayerFormation::cleanup() {}

void GfGamePlayerFormation::update(const fw::UpdateInfo &info) { get()->updateImpl(info); }

void GfGamePlayerFormation::updateImpl(const fw::UpdateInfo &) {
  unknown230 = GfGameParty::isBtlLeaderDirver();
  for (u32 playerId = 0; playerId < PLAYER_UNKNOWN_6; playerId++) {
    GfObj *obj = GfObjUtil::getObj(unknown1a0[playerId].m_playerHandle);
    if (obj != nullptr) {
      GfObjAcc acc(obj);
      unknowne0[playerId] = acc.getWorldTransform();
    }
  }

  f32 mirror = unknown234 ? -1.0f : 1.0f;
  for (u32 playerId = 0; playerId < PLAYER_UNKNOWN_6; playerId++) {
    if (unknown1a0[playerId].m_playerHandle == unknown020) {
      continue;
    }
    u32 followIndex = unknown1a0[playerId].unknown00;
    if (playerId == 0 || followIndex == PLAYER_ID_UNKNOWN_4294967295) {
      unknown20[playerId] = unknowne0[playerId].unknown00;
    } else {
      const FormationParam *param = static_cast<const FormationParam *>(fw::ParamManager::get()->unknown408[6]->unknown10[unknown230].param);
      const mm::Pnt<f32> &offset = param->offsets[playerId - 1];
      const fw::Transform &follow = unknowne0[followIndex];
      const mm::Vec3 rotated = follow.unknown10.rotate(mm::Vec3(mirror * offset.x, 0.0f, offset.y));
      const mm::Vec3 position = follow.unknown00 + rotated;
      unknown80[playerId] = position;
      mm::Vec3 result;
      if (fw::NaviUtil::testNaviStraightLine(result, follow.unknown00, position, 3.0f, 20.0f) != 2) {
        unknown20[playerId] = follow.unknown00;
        if (stopPlayer(playerId, unknown20[playerId], 1.5f)) {
          unknown20[playerId] = unknowne0[playerId].unknown00;
        }
      } else {
        unknown20[playerId] = position;
      }
    }
  }
}

GfGamePlayerFormation::GfGamePlayerFormation() : unknown230(0), unknown234(false) {}

GfGamePlayerFormation::~GfGamePlayerFormation() {}

void GfGamePlayerFormation::calcTargetTransform(const fw::Transform &transform, u32 playerId, mm::Vec3 *position) const {
  f32 mirror = unknown234 ? -1.0f : 1.0f;
  switch (playerId) {
  case 0:
    *position = transform.unknown00;
    break;
  case 1:
  case 2:
  case 4: {
    const FormationParam *param = static_cast<const FormationParam *>(fw::ParamManager::get()->unknown408[6]->unknown10[unknown230].param);
    const mm::Pnt<f32> &offset = param->offsets[playerId - 1];
    *position = transform.unknown00 + transform.unknown10.rotate(mm::Vec3(mirror * offset.x, 0.0f, offset.y));
    break;
  }
  case 3:
  case 5: {
    const FormationParam *param = static_cast<const FormationParam *>(fw::ParamManager::get()->unknown408[6]->unknown10[unknown230].param);
    const mm::Pnt<f32> &first = param->offsets[playerId - 1];
    const mm::Pnt<f32> &second = param->offsets[playerId - 2];
    *position = transform.unknown00 + transform.unknown10.rotate(mm::Vec3(mirror * (first.x + second.x), 0.0f, first.y + second.y));
    break;
  }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Written out in stopPlayer (1.0.0: 0x710032f264) the two loop pointers take each other's registers (9 rows); split conditions, element references and a block-wide continue give the same.
inline bool GfGamePlayerFormation::isStopIgnored(u32 index, u32 playerId) const {
  return index == playerId || unknown1a0[index].m_playerHandle == unknown020 || (!unknown1a0[index].unknown10 && unknown1a0[index].unknown00 == playerId);
}

bool GfGamePlayerFormation::stopPlayer(u32 playerId, const mm::Vec3 &position, f32 distance) {
  for (u32 i = 0; i < PLAYER_UNKNOWN_6; i++) {
    if (isStopIgnored(i, playerId)) {
      continue;
    }
    const mm::Vec3 &current = unknowne0[playerId].unknown00;
    const mm::Vec3 &other = unknowne0[i].unknown00;
    mm::Vec3 toOther(other.x - current.x, 0.0f, other.z - current.z);
    if (!(toOther.unknown005(toOther) <= distance * distance)) {
      continue;
    }
    mm::Vec3 toPosition(position.x - current.x, 0.0f, position.z - current.z);
    mm::Vec3 next(other.x - position.x, 0.0f, other.z - position.z);
    f32 dot = toOther.unknown005(toPosition);
    f32 cross = (-toPosition).unknown005(next);
    f32 back = next.unknown005(next);
    // int: a bool gives 41 rows.
    int isBehind = !(dot >= 0.0f && cross >= 0.0f);
    if (!(back <= distance * distance) && isBehind != 0) {
      continue;
    }
    return true;
  }
  return false;
}

const fw::Transform &GfGamePlayerFormation::getFollowTransform(u32 playerId) const {
  u32 followIndex = unknown1a0[playerId].unknown00;
  if (followIndex != PLAYER_ID_UNKNOWN_4294967295) {
    playerId = followIndex;
  }

  return unknowne0[playerId];
}

bool GfGamePlayerFormation::isFarRandomTalk(GF_OBJ_HANDLE *handle) {
  u32 playerId = findPlayer(handle);
  if (playerId == PLAYER_ID_UNKNOWN_4294967295) {
    return false;
  }
  const WarpForRandomTalkParam *param = getWarpForRandomTalkParam();
  mm::Vec3 delta = unknowne0[0].unknown00 - unknowne0[playerId].unknown00;
  if (fabsf(delta.y) >= param->distVert) {
    return true;
  }
  f32 distanceSq = param->distHorz * param->distHorz;
  return delta.x * delta.x + delta.z * delta.z >= distanceSq;
}

void GfGamePlayerFormation::swapFormation(GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *otherHandle) { swapFormation(findPlayer(handle), findPlayer(otherHandle)); }

u32 GfGamePlayerFormation::findPlayer(GF_OBJ_HANDLE *handle) {
  for (u32 playerId = 0; playerId < PLAYER_UNKNOWN_6; playerId++) {
    if (unknown1a0[playerId].m_playerHandle == handle) {
      return playerId;
    }
  }

  return PLAYER_ID_UNKNOWN_4294967295;
}

void GfGamePlayerFormation::swapFormation(u32 playerId, u32 otherPlayerId) {
  if (playerId == PLAYER_ID_UNKNOWN_4294967295 || otherPlayerId == PLAYER_ID_UNKNOWN_4294967295) {
    return;
  }

  GF_OBJ_HANDLE *handle = unknown1a0[playerId].m_playerHandle;
  unknown1a0[playerId].m_playerHandle = unknown1a0[otherPlayerId].m_playerHandle;
  unknown1a0[otherPlayerId].m_playerHandle = handle;

  notifyChangePlayerID(this, playerId);
  notifyChangePlayerID(this, otherPlayerId);

  GfEvent::callSwapFormation(playerId, otherPlayerId);
}

void GfGamePlayerFormation::drawDebug(u32 formation) {
  GfObj *obj = GfObjUtil::getObj(unknown1a0[0].m_playerHandle);
  if (obj == nullptr) {
    return;
  }

  GfObjAcc acc(obj);
  const fw::Transform &transform = acc.getWorldTransform();
  const fw::ParamList *paramList = fw::ParamManager::get()->unknown408[6].operator->();
  const FormationParam *param = static_cast<const FormationParam *>(paramList->unknown10[formation].param);
  mm::Mat44 matrix;
  f32 mirror = unknown234 ? -1.0f : 1.0f;
  matrix.unknown007(transform.unknown00 + transform.unknown10.rotate(mm::Vec3(param->offsets[0].x * mirror, 0.0f, param->offsets[0].y)));
  fw::debug::drawCylinderLine(matrix, 2.0f, 1.0f, mm::Col4::green, 8);
  matrix.unknown007(transform.unknown00 + transform.unknown10.rotate(mm::Vec3(mirror * param->offsets[1].x, 0.0f, param->offsets[1].y)));
  fw::debug::drawCylinderLine(matrix, 2.0f, 1.0f, mm::Col4::red, 8);
  matrix.unknown007(transform.unknown00 + transform.unknown10.rotate(mm::Vec3(mirror * (param->offsets[1].x + param->offsets[2].x), 0.0f, param->offsets[1].y + param->offsets[2].y)));
  fw::debug::drawCylinderLine(matrix, 2.0f, 1.0f, mm::Col4::magenta, 8);
  matrix.unknown007(transform.unknown00 + transform.unknown10.rotate(mm::Vec3(mirror * param->offsets[3].x, 0.0f, param->offsets[3].y)));
  fw::debug::drawCylinderLine(matrix, 2.0f, 1.0f, mm::Col4::blue, 8);
  matrix.unknown007(transform.unknown00 + transform.unknown10.rotate(mm::Vec3(mirror * (param->offsets[3].x + param->offsets[4].x), 0.0f, param->offsets[3].y + param->offsets[4].y)));
  fw::debug::drawCylinderLine(matrix, 2.0f, 1.0f, mm::Col4::cyan, 8);
}

void GfGamePlayerFormation::drawDebugRandomTalk() {
  const WarpForRandomTalkParam *param = getWarpForRandomTalkParam();
  mm::Mat44 matrix;
  matrix.unknown007(unknowne0[0].unknown00);
  fw::debug::drawCylinderLine(matrix, param->distVert * 2.0f, param->distHorz, mm::Col4::cyan, 8);
}

void GfGamePlayerFormation::changeFormation(u32 formation) {
  if (formation < FORMATION_UNKNOWN_4) {
    this->unknown230 = formation;
  }
}

} // namespace gf
