#include "gf/object/component/animation/gf_com_asm.h"

#include <string.h>

#include "anm/anm_additive_info.h" // IWYU pragma: keep
#include "anm/anm_asm_control.h"
#include "anm/anm_factory.h"
#include "anm/anm_qs_transform.h"
#include "anm/anm_res_asm.h"
#include "anm/anm_res_state_data.h"
#include "anm/anm_state_machine.h"
#include "anm/anm_string_ptr.h"
#include "anm/anm_util.h"
#include "framework/anim/anim_manager.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/gf_component.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/gf_obj.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/map.h"

namespace anm {
class Binding;
class ExtraTruckBuffer;
class Pose;
} // namespace anm

namespace gf {

bool GfComAsm::recieveMessage(fw::MessageObject *sender, fw::Message &message) {
  if (message.unknown00 == MSG_OBJECT_UNKNOWN_16777287) {
    procMsgObjectSetAsmPlaybackSpeed(sender, static_cast<MsgObjectSetAsmPlaybackSpeed &>(message));
    return true;
  }

  if (message.unknown00 == MSG_UNKNOWN_16777219) {
    procMsgActivateComponentDebugWindow(sender, static_cast<MsgDebugActivateComponentWindow &>(message));
    return true;
  }

  return false;
}

void GfComAsm::procMsgObjectSetAsmPlaybackSpeed(fw::MessageObject *sender, MsgObjectSetAsmPlaybackSpeed &message) { setSpeed(message.unknown08, message.unknown0c); }

void GfComAsm::procMsgActivateComponentDebugWindow(fw::MessageObject *sender, MsgDebugActivateComponentWindow &message) {}

GfComAsm::GfComAsm() : unknown10(nullptr), unknown148(getAllocator(ALLOCATOR_UNKNOWN_0)), unknown180(nullptr) {
  m_asmLisener.m_comAsm = this;
  m_viewerListener.m_comAsm = this;
}

GfComAsm::~GfComAsm() {}

void GfComAsm::setup(const SetupInfo &info) {
  if (info.resAsm == nullptr) {
    return;
  }

  GfComModel *model = static_cast<GfObj *>(unknown08)->getComponent<GfComModel>();
  if (model == nullptr || model->unknown30 == nullptr) {
    return;
  }

  anm::Pose *pose = model->unknown30;
  anm::ExtraTruckBuffer *extraTruckBuffer = model->unknown38;
  unknown10 = anm::Factory::createASMControl(*info.resAsm, *getAllocator(ALLOCATOR_UNKNOWN_7));
  if (unknown10 != nullptr) {
    unknown10->setListener(&m_asmLisener);
    if (info.state != nullptr) {
      unknown10->unknown70[ANIM_LAYER_UNKNOWN_0].setState(info.state, static_cast<anm::StartFrameType>(info.startFrame));
    }
    fw::AnimationManager *manager = fw::AnimationManager::get();
    if (manager != nullptr) {
      m_animAsmUpdater.bind(unknown10);
      if (m_animAsmUpdater.unknown18 != nullptr) {
        manager->addControlUpdater(getLayer(), m_animAsmUpdater);
      }
      m_animAsmPoseSampler.setLocalSpace(info.isLocalSpace);
      m_animAsmPoseSampler.bind(unknown10, pose, extraTruckBuffer);
      if (m_animAsmPoseSampler.unknown18 != nullptr && m_animAsmPoseSampler.unknown20 != nullptr) {
        manager->addPoseSampler(getLayer(), m_animAsmPoseSampler);
      }
    }
  }
  unknown148.reserve(32);
}

void GfComAsm::cleanup() {
  unknown148.clear();
  if (unknown10 == nullptr) {
    return;
  }

  fw::AnimationManager *manager = fw::AnimationManager::get();
  if (manager != nullptr) {
    if (m_animAsmPoseSampler.unknown18 != nullptr && m_animAsmPoseSampler.unknown20 != nullptr) {
      manager->removePoseSampler(getLayer(), m_animAsmPoseSampler);
      m_animAsmPoseSampler.unbind();
    }
    if (m_animAsmUpdater.unknown18 != nullptr) {
      manager->removeControlUpdater(getLayer(), m_animAsmUpdater);
      m_animAsmUpdater.unbind();
    }
  }

  if (unknown10 != nullptr) {
    unknown10->release();
    unknown10 = nullptr;
  }
}

void GfComAsm::clearCallback() { unknown148.clear(); }

const anm::ResASM *GfComAsm::getResource() const {
  if (unknown10 != nullptr) {
    return unknown10->unknown18;
  }

  return nullptr;
}

bool GfComAsm::getPlaybackTime(const char *state, f32 *time) const {
  if (unknown10 != nullptr && unknown10->unknown18 != nullptr) {
    return anm::Util::getAsmPlaybackTime(*unknown10->unknown18, state, 0, time);
  }

  return false;
}

bool GfComAsm::getLocomotionReference(const char *state, f32 time, anm::QsTransform *transform) const {
  if (unknown10 != nullptr && unknown10->unknown18 != nullptr) {
    return anm::Util::getAsmLocomotionReference(*unknown10->unknown18, state, time, 0, transform);
  }

  return false;
}

bool GfComAsm::getLocomotionDeltaReference(const char *state, f32 startTime, f32 endTime, anm::QsTransform *transform) const {
  if (unknown10 != nullptr && unknown10->unknown18 != nullptr) {
    return anm::Util::getAsmLocomotionDeltaReference(*unknown10->unknown18, state, startTime, endTime, 0, transform);
  }

  return false;
}

bool GfComAsm::getClipInvFps(const char *state, u32 index, f32 *invFps) const {
  if (unknown10 == nullptr) {
    return false;
  }

  const anm::ResASM *resAsm = unknown10->unknown18;
  if (resAsm == nullptr) {
    return false;
  }

  const anm::Binding *binding = anm::Util::getAsmBinding(*resAsm, state, index);
  if (binding == nullptr) {
    return false;
  }

  *invFps = anm::Util::getInvFps(*binding);
  return true;
}

bool GfComAsm::getClipFps(const char *state, u32 index, f32 *fps) const {
  if (unknown10 == nullptr) {
    return false;
  }

  const anm::ResASM *resAsm = unknown10->unknown18;
  if (resAsm == nullptr) {
    return false;
  }

  const anm::Binding *binding = anm::Util::getAsmBinding(*resAsm, state, index);
  if (binding == nullptr) {
    return false;
  }

  *fps = anm::Util::getFps(*binding);
  return true;
}

bool GfComAsm::existEndTrans(const char *state) {
  if (unknown10 == nullptr) {
    return false;
  }

  const anm::ResASM *resAsm = unknown10->unknown18;
  if (resAsm == nullptr) {
    return false;
  }

  const anm::ResStateData *stateData = resAsm->findResStateData(state);
  if (stateData == nullptr) {
    return false;
  }

  return stateData->unknown00->loopCount != nullptr;
}

const void *GfComAsm::getAppendix(const char *name) const {
  if (unknown10 == nullptr) {
    return nullptr;
  }

  const anm::ResASM *resAsm = unknown10->unknown18;
  if (resAsm == nullptr) {
    return nullptr;
  }

  const anm::ResAppendix *appendix = anm::Util::findAppendix(*resAsm, name);
  if (appendix == nullptr) {
    return nullptr;
  }

  return appendix->data;
}

bool GfComAsm::existState(const char *state) {
  if (unknown10 != nullptr && unknown10->unknown18 != nullptr && unknown10->unknown18->findResStateData(state) != nullptr) {
    return true;
  }

  return false;
}

void GfComAsm::executeCallback() {
  for (u32 i = 0; i < unknown148.size(); i++) {
    const anm::AsmAnnotetion *annotation = unknown148[i].unknown08;
    u32 index;
    for (index = 1; index < CALLBACK_UNKNOWN_5; index++) {
      if (unknown70[index].unknown08.isValid() && strcmp(unknown70[index].unknown00, annotation->unknown00) == 0) {
        break;
      }
    }

    if (index < CALLBACK_UNKNOWN_5) {
      unknown70[index].unknown08(this, unknown148[i]);
    } else if (unknown70[0].unknown08.isValid()) {
      unknown70[0].unknown08(this, unknown148[i]);
    }
  }

  unknown148.clear();
}

bool GfComAsm::execCmd(const char *command, AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->executeCmd(command);
  }

  return false;
}

const char *GfComAsm::getStateName(AnimLayer layer) const {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->getStateName();
  }

  return nullptr;
}

bool GfComAsm::setState(const char *state, AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->setState(state);
  }

  return false;
}

void GfComAsm::clearState(AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    stateMachine->clearState();
  }
}

bool GfComAsm::resetState(const char *state, AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->resetState(state);
  }

  return false;
}

bool GfComAsm::easeIn(const char *state, f32 time, AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->doEaseInAdditive(state, time);
  }

  return false;
}

bool GfComAsm::easeOut(const char *state, f32 time, AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->doEaseOutAdditive(state, time);
  }

  return false;
}

void GfComAsm::clearAdditiveState(AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    stateMachine->clearAdditiveState();
  }
}

bool GfComAsm::isActiveAdditiveState(const char *state, AnimLayer layer) {
  // The game reads the asm control after the layer test here, which getStateMachine does not (it takes the control by value).
  if (layer < anm::ASMControl::LAYER_MAX && unknown10 != nullptr) {
    anm::StateMachine &stateMachine = unknown10->unknown70[layer];
    return stateMachine.unknown10.find(state) != stateMachine.unknown10.end();
  }

  return false;
}

bool GfComAsm::setWeightAdditiveState(const char *state, f32 weight, AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->setAdditiveStateWeight(state, weight);
  }

  return false;
}

bool GfComAsm::setSpeedAdditiveState(const char *state, f32 speed, AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->setAdditiveStateSpeed(state, speed);
  }

  return false;
}

bool GfComAsm::isEnd(AnimLayer layer) const {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->isEnd();
  }

  return false;
}

bool GfComAsm::isLoop(AnimLayer layer) const {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->isLoop();
  }

  return false;
}

bool GfComAsm::isInterpolate(AnimLayer layer) const {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  return stateMachine != nullptr && stateMachine->unknown28 != nullptr;
}

void GfComAsm::setLocalTime(f32 time, AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    stateMachine->setLocalTime(time);
  }
}

f32 GfComAsm::getLocalTime(AnimLayer layer) const {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->getLocalTime();
  }

  return 0.0f;
}

void GfComAsm::setSpeed(f32 speed, AnimLayer layer) {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    stateMachine->setSpeed(speed);
  }
}

f32 GfComAsm::getSpeed(AnimLayer layer) const {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->getSpeed();
  }

  return 0.0f;
}

u64 GfComAsm::getAttribute(AsmCategory category, AnimLayer layer) const {
  anm::StateMachine *stateMachine = getStateMachine(unknown10, layer);
  if (stateMachine != nullptr) {
    return stateMachine->getAttribute(category);
  }

  return 0;
}

const anm::QsTransform &GfComAsm::getLocomotion() const {
  if (unknown10 != nullptr) {
    return unknown10->unknown380;
  }

  static const anm::QsTransform unknown019(mm::Vec3::zero, mm::Quat::identity, mm::Vec3::unit); // Inferred role: identity; original name unknown.
  return unknown019;
}

void GfComAsm::setVariable(const char *name, f32 value) {
  if (unknown10 != nullptr) {
    unknown10->setVariable(name, value);
  }
}

bool GfComAsm::getVariable(const char *name, f32 *value) const {
  if (unknown10 != nullptr) {
    return unknown10->getVariable(name, value);
  }

  return false;
}

void GfComAsm::setVariable(const char *name, int value) {
  if (unknown10 != nullptr) {
    unknown10->setVariable(name, value);
  }
}

bool GfComAsm::getVariable(const char *name, int *value) const {
  if (unknown10 != nullptr) {
    return unknown10->getVariable(name, value);
  }

  return false;
}

void GfComAsm::cacheCallback(anm::AsmListener::CallBackType type, const anm::AsmAnnotetion &annotation) { unknown148.push_back(CallBackCache(type, &annotation)); }

void GfComAsm::changeLayer(u32 oldLayer, u32 newLayer) {
  if (oldLayer == newLayer) {
    return;
  }

  fw::AnimationManager *manager = fw::AnimationManager::get();
  if (manager == nullptr) {
    return;
  }

  if (m_animAsmPoseSampler.unknown18 != nullptr && m_animAsmPoseSampler.unknown20 != nullptr) {
    manager->removePoseSampler(getLayer(), m_animAsmPoseSampler);
    manager->addPoseSampler(newLayer, m_animAsmPoseSampler);
  }
  if (m_animAsmUpdater.unknown18 != nullptr) {
    manager->removeControlUpdater(getLayer(), m_animAsmUpdater);
    manager->addControlUpdater(newLayer, m_animAsmUpdater);
  }
}

const mm::mtl::RTTI *GfComAsm::getRTTI() const { return &m_rtti; }

} // namespace gf
