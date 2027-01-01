#include "anm/anm_state_machine.h"
#include "anm/anm_array.h" // for ArrayIterartor
#include "mm_mtl/vector.h" // for Vector

#include <algorithm>
#include <new>
#include <string.h>

#include "anm/anm_additive_info.h"
#include "anm/anm_array-inl.h"
#include "anm/anm_asm_add_blend.h"
#include "anm/anm_asm_blender.h"
#include "anm/anm_asm_frozen.h"
#include "anm/anm_asm_lerp_add_blend.h"
#include "anm/anm_asm_lerp_blend.h"
#include "anm/anm_asm_simplex.h"
#include "anm/anm_asm_speed_lerp_blend.h"
#include "anm/anm_asm_state.h"
#include "anm/anm_asm_variable.h"
#include "anm/anm_res_asm.h"
#include "anm/anm_res_clip_data.h"
#include "anm/anm_res_state_data.h"
#include "anm/anm_string_ptr.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/allocator.h"

namespace anm {

struct CompCmd {
  bool operator()(const ResCmd *cmd, const char *name) const { return strcmp(cmd->unknown00, name) < 0; }
};

struct CompSelectCmdValue {
  bool operator()(const SelectNode &node, s32 value) const { return node.unknown00 < value; }
};

StateMachine::StateMachine() : unknown28(nullptr), unknown30(0.0f), unknown50(nullptr), unknown58(nullptr), unknown60(nullptr), unknown68(nullptr) {}

StateMachine::~StateMachine() {}

void StateMachine::setup(const ResASM &resAsm, u32 layer, mm::mtl::IAllocator &allocator) {
  unknown68 = &allocator;
  unknown38.setAllocator(&allocator);
  unknown10.setAllocator(unknown68);
  for (u32 i = 0; i < resAsm.unknown28.size(); i++) {
    const ResStateData &resStateData = resAsm.unknown28[i];
    const ResState *resState = resStateData.unknown00;
    if (resState->unknown18 == layer) {
      AsmState *state = createState(resStateData);
      mm::mtl::MapPair<StringPtr, mm::mtl::IntrusivePtr<AsmState>> pair = {resState->name, state};
      unknown38.insert(pair);
    }
  }
}

AsmState *StateMachine::createState(const ResStateData &resStateData) {
  AsmState *state;
  const ResState *resState = resStateData.unknown00;
  switch (resState->type) {
  case unknown103_0:
    state = new (unknown68->allocate(sizeof(SimplexState), 8)) SimplexState(&resStateData, *unknown68);
    break;
  case unknown103_1:
    state = new (unknown68->allocate(sizeof(FrozenState), 8)) FrozenState(&resStateData, *unknown68);
    break;
  case unknown103_2: {
    const unknown00c *resTree = static_cast<const unknown106 *>(resState)->m_pTree;
    switch (resTree->unknown00) {
    case 0:
      state = new (unknown68->allocate(sizeof(LerpBlendTree), 8)) LerpBlendTree(&resStateData, reinterpret_cast<const ResLerpTree *>(resTree), *unknown60, *unknown68);
      break;
    case 2:
      state = new (unknown68->allocate(sizeof(SpeedLerpBlendTree), 8)) SpeedLerpBlendTree(&resStateData, reinterpret_cast<const ResSpeedLerpTree *>(resTree), *unknown60, *unknown68);
      break;
    case 3:
      state = new (unknown68->allocate(sizeof(AddBlendTree), 8)) AddBlendTree(&resStateData, reinterpret_cast<const ResAddTree *>(resTree), *unknown60, *unknown68);
      break;
    case 4:
      state = new (unknown68->allocate(sizeof(LerpAddBlendTree), 8)) LerpAddBlendTree(&resStateData, reinterpret_cast<const ResLerpAddTree *>(resTree), *unknown60, *unknown68);
      break;
    default:
#line 754
      MM_ASSERT(0);
      state = nullptr;
    }
    break;
  }
  default:
#line 760
    MM_ASSERT(0);
    state = nullptr;
  }
  return state;
}

void StateMachine::cleanup() {
  if (unknown00.get() != nullptr) {
    unknown00.get()->dettach(unknown58);
    unknown00 = nullptr;
  }
  if (unknown08.get() != nullptr) {
    unknown08.get()->dettach(unknown58);
    unknown08 = nullptr;
  }
  for (mm::mtl::Map<StringPtr, AdditiveInfo>::iterator it = unknown10.begin(); it != unknown10.end(); ++it) {
    it->second.unknown00->dettach(unknown58);
  }
  unknown10.clear();
  unknown38.clear();
}

void StateMachine::update(f32 deltaTime) {
  if (unknown00.get() != nullptr && unknown28 != nullptr) {
    unknown30 += deltaTime;
    f32 rate = unknown30 / unknown28->unknown00;
    if (rate >= 1.0f) {
      unknown08->dettach(unknown58);
      unknown08 = nullptr;
      AsmState *current = unknown00.operator->();
      current->unknown24 = 1.0f;
      current->onSetWeight();
      resetInterpolate();
    } else {
      if (unknown28->unknown04 == INTERPOLATE_TYPE_UNKNOWN_1) {
        rate = 3.0f * (1.0f - rate) * rate * rate + rate * rate * rate;
      }
      AsmState *current = unknown00.get();
      current->unknown24 = rate;
      current->onSetWeight();
      AsmState *next = unknown08.operator->();
      next->unknown24 = 1.0f - rate;
      next->onSetWeight();
    }
  }
  if (unknown10.size() != 0) {
    StringPtr removed[16];
    u32 removedNum = 0;
    for (mm::mtl::Map<StringPtr, AdditiveInfo>::iterator it = unknown10.begin(); it != unknown10.end(); ++it) {
      it->second.update(deltaTime, unknown58, unknown50);
      if (it->second.unknown00.get() == nullptr) {
        removed[removedNum++] = it->first;
      }
    }
    for (u32 i = 0; i < removedNum; i++) {
      unknown10.erase(removed[i]);
    }
  }
}

void StateMachine::updateFrame(f32 deltaTime) {
  f32 overTime = 0.0f;
  if (unknown00.get() != nullptr) {
    f32 previousTime = unknown00->getLocalTime();
    f32 advance = unknown00->unknown20 * deltaTime;
    unknown00->update(deltaTime, unknown50);
    f32 currentTime = unknown00->getLocalTime();
    overTime = advance - (currentTime - previousTime);
  }
  if (unknown08.get() != nullptr && unknown28->unknown08 == INTERPOLATE_CURVE_UNKNOWN_1) {
    unknown08->update(deltaTime, unknown50);
  }
  if (unknown00.get() != nullptr && unknown00->unknown28 != 0 && unknown00->unknown2c >= unknown00->unknown28) {
    const ResState *resState = unknown00->unknown18->unknown00;
    if (resState->loopCount != nullptr) {
      doTrans(resState->loopCount->unknown00, resState->loopCount->unknown10, resState->loopCount->unknown1c, 0.0f, overTime);
    }
  }
  if (unknown10.size() != 0) {
    for (mm::mtl::Map<StringPtr, AdditiveInfo>::iterator it = unknown10.begin(); it != unknown10.end(); ++it) {
      it->second.updateFrame(deltaTime, unknown50);
    }
  }
}

bool StateMachine::doTrans(const char *state, const TransInfo &transInfo, const InterpolateInfo &interpolateInfo, f32 currentTime, f32 overTime) {
  mm::mtl::Map<StringPtr, mm::mtl::IntrusivePtr<AsmState>>::iterator it = unknown38.find(state);
  if (it == unknown38.end()) {
    return false;
  }
  if (unknown08.get() == nullptr) {
    unknown00->onLeave(unknown50);
    unknown08 = unknown00;
  } else if (unknown08.get()->unknown24 > 0.5f) {
    unknown00->onLeave(unknown50);
    unknown00->dettach(unknown58);
  } else {
    unknown08.get()->dettach(unknown58);
    unknown00->onLeave(unknown50);
    unknown08 = unknown00;
  }
  AsmState *pState = it->second.get();
  if (pState->getRefCount() > 1) {
    pState = createState(*pState->unknown18);
  }
  unknown00 = pState;
  f32 time;
  switch (transInfo.unknown00) {
  case 0:
    time = transInfo.unknown04 + overTime;
    break;
  case 1:
    time = unknown08->getLocalTime();
    break;
  case 2:
    time = transInfo.unknown04 + transInfo.unknown08 * rand();
    break;
  case 3:
    time = unknown08->getLocalTime() - currentTime;
    break;
  default:
    time = 0.0f;
  }
  unknown00->setLocalTime(time);
  if (interpolateInfo.unknown00 <= 1.1920929e-07f) {
    unknown08->dettach(unknown58);
    unknown08 = nullptr;
    AsmState *current = unknown00.operator->();
    current->unknown24 = 1.0f;
    current->onSetWeight();
    unknown28 = nullptr;
  } else {
    AsmState *current = unknown00.operator->();
    current->unknown24 = 0.0f;
    current->onSetWeight();
    AsmState *next = unknown08.operator->();
    next->unknown24 = 1.0f;
    next->onSetWeight();
    unknown28 = &interpolateInfo;
  }
  unknown30 = 0.0f;
  unknown00->attach(unknown58);
  unknown00->onEnter(unknown50);
  return true;
}

bool StateMachine::executeCmd(const char *command) {
  if (unknown00.get() == nullptr) {
    return false;
  }
  const ResState *resState = unknown00.get()->unknown18->unknown00;
  if (resState->unknown20.size() == 0) {
    return false;
  }
  ArrayIterartor<ResCmd *const> it = std::lower_bound(resState->unknown20.begin(), resState->unknown20.end(), command, CompCmd());
  if (it == resState->unknown20.end()) {
    return false;
  }
  const ResCmd *cmd = *it;
  if (strcmp(cmd->unknown00, command) != 0) {
    return false;
  }
  switch (cmd->unknown08) {
  case 0: {
    const unknown008 *cmd0 = static_cast<const unknown008 *>(cmd);
    f32 currentTime = unknown00->getLocalTime();
    if (cmd0->unknown18 <= currentTime || cmd0->unknown18 < 0.0f) {
      if (cmd0->unknown1c >= currentTime || cmd0->unknown1c < 0.0f) {
        return doTrans(cmd0->unknown10.unknown00, cmd0->unknown20, cmd0->unknown2c, cmd0->unknown18, 0.0f);
      }
    }
    return false;
  }
  case 1: {
    const unknown009 *cmd1 = static_cast<const unknown009 *>(cmd);
    const unknown005 *target = cmd1->unknown10.m_pElements;
    const unknown005 *targetEnd = target + cmd1->unknown10.size();
    for (; target != targetEnd; ++target) {
      f32 currentTime = unknown00->getLocalTime();
      if (target->unknown18 <= currentTime || target->unknown18 < 0.0f) {
        if (target->unknown1c >= currentTime || target->unknown1c < 0.0f) {
          return doTrans(target->unknown10.unknown00, target->unknown20, target->unknown2c, target->unknown18, 0.0f);
        }
      }
    }
    return false;
  }
  case 2: {
    const unknown00a *cmd2 = static_cast<const unknown00a *>(cmd);
    s32 value;
    if (!(*unknown60)[cmd2->unknown10].getValue(&value)) {
      return false;
    }
    ArrayIterartor<const SelectNode> it = std::lower_bound(cmd2->unknown18.begin(), cmd2->unknown18.end(), value, CompSelectCmdValue());
    if (it == cmd2->unknown18.end()) {
      return false;
    }
    if (it->unknown00 != value) {
      return false;
    }
    f32 currentTime = unknown00->getLocalTime();
    if (it->unknown10 <= currentTime || it->unknown10 < 0.0f) {
      if (it->unknown14 >= currentTime || it->unknown14 < 0.0f) {
        return doTrans(it->unknown08.unknown00, it->unknown18, it->unknown24, 0.0f, 0.0f);
      }
    }
    return false;
  }
  default:
    return false;
  }
}

void StateMachine::clearState() {
  if (unknown08.get() != nullptr) {
    unknown08.get()->onLeave(unknown50);
    unknown08->dettach(unknown58);
    unknown08 = nullptr;
  }
  if (unknown00.get() != nullptr) {
    unknown00.get()->onLeave(unknown50);
    unknown00->dettach(unknown58);
    unknown00 = nullptr;
  }
  resetInterpolate();
}

bool StateMachine::setState(const char *state, StartFrameType startFrame) {
  mm::mtl::Map<StringPtr, mm::mtl::IntrusivePtr<AsmState>>::iterator it = unknown38.find(state);
  if (it == unknown38.end()) {
    return false;
  }
  clearState();
  AsmState *pState = it->second.get();
  MM_ASSERT(pState->getRefCount() == 1);
  unknown00 = pState;
  const AsmClip *baseClip = unknown00->getBaseClip();
  f32 time = 0.0f;
  if (baseClip != nullptr) {
    const ResClipData *resClipData = baseClip->unknown18;
    if (startFrame == START_FRAME_TYPE_UNKNOWN_0) {
      time = resClipData->unknown10;
    } else if (startFrame == START_FRAME_TYPE_UNKNOWN_1) {
      time = resClipData->unknown10 + resClipData->unknown14 * rand();
    }
  }
  unknown00->setLocalTime(time);
  AsmState *current = unknown00.operator->();
  current->unknown24 = 1.0f;
  current->onSetWeight();
  unknown00->attach(unknown58);
  unknown00->onEnter(unknown50);
  return true;
}

bool StateMachine::doEaseInAdditive(const char *state, f32 time, f32 weight, InterpolateType type, InterpolateCurve curve) {
  mm::mtl::Map<StringPtr, mm::mtl::IntrusivePtr<AsmState>>::iterator it = unknown38.find(state);
  if (it == unknown38.end()) {
    return false;
  }
  AsmState *pState = it->second.get();
  if (pState->getRefCount() != 1) {
    pState = createState(*pState->unknown18);
  }
  AdditiveInfo info;
  unknown10.insert(mm::mtl::MapPair<StringPtr, AdditiveInfo>{it->first, info});
  mm::mtl::Map<StringPtr, AdditiveInfo>::iterator additive = unknown10.find(it->first);
  if (additive != unknown10.end()) {
    additive->second.easeIn(unknown58, unknown50, pState, time, weight, type, curve);
  }
  return true;
}

bool StateMachine::doEaseOutAdditive(const char *state, f32 time, InterpolateType type, InterpolateCurve curve) {
  mm::mtl::Map<StringPtr, AdditiveInfo>::iterator it = unknown10.find(state);
  if (it == unknown10.end()) {
    return false;
  }
  it->second.easeOut(unknown58, unknown50, time, type, curve);
  return true;
}

void StateMachine::clearAdditiveState() {
  for (mm::mtl::Map<StringPtr, AdditiveInfo>::iterator it = unknown10.begin(); it != unknown10.end(); ++it) {
    it->second.easeOut(unknown58, unknown50, 0.0f, INTERPOLATE_TYPE_UNKNOWN_0, INTERPOLATE_CURVE_UNKNOWN_0);
  }
  unknown10.clear();
}

bool StateMachine::resetState(const char *state, StartFrameType startFrame) {
  mm::mtl::Map<StringPtr, mm::mtl::IntrusivePtr<AsmState>>::iterator it = unknown38.find(state);
  if (it == unknown38.end()) {
    return false;
  }
  if (unknown08.get() != nullptr) {
    unknown08->dettach(unknown58);
    unknown08 = nullptr;
  }
  if (unknown00.get() != nullptr) {
    unknown00->dettach(unknown58);
    unknown00 = nullptr;
  }
  resetInterpolate();
  AsmState *pState = it->second.get();
  MM_ASSERT(pState->getRefCount() == 1);
  unknown00 = pState;
  const AsmClip *baseClip = unknown00->getBaseClip();
  f32 time = 0.0f;
  if (baseClip != nullptr) {
    const ResClipData *resClipData = baseClip->unknown18;
    if (startFrame == START_FRAME_TYPE_UNKNOWN_0) {
      time = resClipData->unknown10;
    } else if (startFrame == START_FRAME_TYPE_UNKNOWN_1) {
      time = resClipData->unknown10 + resClipData->unknown14 * rand();
    }
  }
  unknown00->setLocalTime(time);
  AsmState *current = unknown00.operator->();
  current->unknown24 = 1.0f;
  current->onSetWeight();
  unknown00->attach(unknown58);
  unknown00->onEnter(unknown50);
  return true;
}

bool StateMachine::setAdditiveStateSpeed(const char *state, f32 speed) {
  mm::mtl::Map<StringPtr, AdditiveInfo>::iterator it = unknown10.find(state);
  if (it == unknown10.end()) {
    return false;
  }
  AsmState *pState = it->second.unknown00.get();
  if (pState != nullptr) {
    pState->setSpeed(speed);
  }
  return true;
}

bool StateMachine::setAdditiveStateWeight(const char *state, f32 weight) {
  mm::mtl::Map<StringPtr, AdditiveInfo>::iterator it = unknown10.find(state);
  if (it == unknown10.end()) {
    return false;
  }
  it->second.unknown20 = weight;
  AsmState *pState = it->second.unknown00.get();
  if (pState != nullptr) {
    // The game reads unknown1c before the phase test: without the preload the first difference is the load at
    // 0x71009679fc. The reassignment below is a -g debug-value effect, as in decisions 44 and 57: without -g the
    // reassigned and the direct form compile identically, and with -g the named variable leaves a DBG_VALUE between
    // the second fmul and the store, which gives the game's fmul s3 at 0x7100967a88 (the direct form gives fmul s0).
    f32 targetWeight = it->second.unknown14.unknown08;
    f32 rate = 1.0f;
    if (it->second.unknown14.unknown00.unknown04 != 0) {
      if (it->second.unknown14.unknown00.unknown04 == 1) {
        rate = it->second.unknown14.unknown00.unknown00 / it->second.unknown08;
      } else if (it->second.unknown14.unknown00.unknown04 == 2) {
        rate = 1.0f - it->second.unknown14.unknown00.unknown00 / it->second.unknown08;
      }
      rate = mm::clamp(rate, 0.0f, 1.0f);
      if (it->second.unknown0c == INTERPOLATE_CURVE_UNKNOWN_1) {
        rate = 3.0f * (1.0f - rate) * rate * rate + rate * rate * rate;
      }
    }
    targetWeight = targetWeight * weight * rate;
    pState->unknown24 = targetWeight;
    pState->onSetWeight();
  }
  return true;
}

void StateMachine::resetInterpolate() {
  unknown28 = nullptr;
  unknown30 = 0.0f;
}

const char *StateMachine::getStateName() const {
  if (unknown00.get() == nullptr) {
    return nullptr;
  }
  return unknown00.get()->unknown18->unknown00->name;
}

u64 StateMachine::getAttribute(u32 index) const {
  if (unknown00.get() == nullptr) {
    return 0;
  }
  const ResStateData *resStateData = unknown00.get()->unknown18;
  if (index == 0) {
    return resStateData->unknown00->attribute;
  }
  return resStateData->unknown30[index - 1];
}

bool StateMachine::isEnd() const {
  if (unknown00.get() == nullptr) {
    return false;
  }
  bool isOver = unknown00.get()->unknown2c >= unknown00.get()->unknown28;
  bool isFinite = unknown00.get()->unknown28 != 0;
  return isFinite & isOver;
}

bool StateMachine::isLoop() const {
  if (unknown00.get() == nullptr) {
    return false;
  }
  return unknown00.get()->unknown28 == 0;
}

void StateMachine::setLocalTime(f32 time) {
  if (unknown00.get() != nullptr) {
    unknown00.get()->setLocalTime(time);
  }
}

f32 StateMachine::getLocalTime() const {
  if (unknown00.get() == nullptr) {
    return 0.0f;
  }
  return unknown00.get()->getLocalTime();
}

void StateMachine::setSpeed(f32 speed) {
  if (unknown00.get() != nullptr) {
    unknown00.get()->setSpeed(speed);
  }
  if (unknown08.get() != nullptr) {
    unknown08.get()->setSpeed(speed);
  }
}

f32 StateMachine::getSpeed() const {
  if (unknown00.get() == nullptr) {
    return 0.0f;
  }
  return unknown00.get()->unknown20;
}

} // namespace anm

typedef mm::mtl::RedBlackTreeBase<mm::mtl::Map<anm::StringPtr, anm::AdditiveInfo>::MapTraits<anm::StringPtr, anm::AdditiveInfo>> unknown101;

template unknown101::node *unknown101::insert(const mm::mtl::MapPair<anm::StringPtr, anm::AdditiveInfo> &);
template void unknown101::rebalance(unknown101::node *);
template void unknown101::rebalance_after_erase(unknown101::node *);
