#include "gf/menu/gf_menu_field_skill.h"

#include <new>

#include "fw/fw_update_info.h"
#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/object/gf_menu_obj_field_skill.h"
#include "gf/menu/object/gf_menu_obj_util.h"
#include "mm_mtl/reference_object.h"

namespace gf {

GfMenuFieldSkill::GfMenuFieldSkill(const GfSetupParam &param)
    : m_fsm(getAllocator(ALLOCATOR_UNKNOWN_0)), unknown1f8(nullptr), unknown200(nullptr), unknown208(nullptr), unknown210(0), unknown214(0), unknown218(false) {
  // Without this store the zero stores of the constructor come out in another order: 2 rows.
  m_startParam.unknown100 = nullptr;
  unknown1f8 = GfMenuCallContext::create();
}

void GfMenuFieldSkill::build(const GfSetupParam &param) {
#line 70
  GfMenuFieldSkill *skill = new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfMenuFieldSkill(param);
  skill->m_fsm.beginSetup(skill, 9);
  skill->m_fsm.registerState<StateIdle>(0);
  skill->m_fsm.registerState<StateStart>(1);
  skill->m_fsm.registerState<StateDispInfo>(2);
  skill->m_fsm.registerState<StateDispTotal>(3);
  skill->m_fsm.registerState<StateDispResult>(6);
  skill->m_fsm.registerState<StateWait>(4);
  skill->m_fsm.registerState<StateTotalNext>(5);
  skill->m_fsm.registerState<StateSkip>(7);
  skill->m_fsm.registerState<StateQuit>(8);
  skill->m_fsm.endSetup();
  skill->m_fsm.setState(0);
}

GfMenuFieldSkill::~GfMenuFieldSkill() { mm::mtl::safeRelease(unknown1f8); }

void GfMenuFieldSkill::destroy() {
  GfMenuFieldSkill *skill = get();
  skill->m_fsm.cleanup();
  mm::mtl::safeRelease(skill->unknown200);
  mm::mtl::safeRelease(skill->unknown208);
  // The game never advances the iterator (0x71003ba0d4): the loop ends only when the vector is empty.
  for (unknown001 *it = skill->unknown1c0.begin(); it != skill->unknown1c0.end();) {
    mm::mtl::safeRelease(it->unknown08);
  }
  skill->unknown1c0.clear();
  delete skill;
}

bool GfMenuFieldSkill::isDisp() { return true; }

bool GfMenuFieldSkill::isInitialized() { return true; }

void GfMenuFieldSkill::postUpdate(const fw::UpdateInfo &info) {
  GfMenuFieldSkill *skill = get();
  if (skill != nullptr) {
    GfMenuCallContext::GfMenuResult result;
    if (skill->unknown1f8 != nullptr && skill->unknown1f8->isActive() && !skill->unknown1f8->unknown18.empty() && (skill->unknown1f8->popResult(result), result.unknown04 == 2)) {
      skill->unknown218 = true;
    }
    skill->m_fsm.update(&info);
  }
}

bool GfMenuFieldSkill::start(const StartParam &param) {
  GfMenuFieldSkill *skill = get();
  bool started = false;
  if (skill != nullptr) {
    if (!isRunning()) {
      if (param.unknown00 != 0 || !param.unknown08.empty()) {
        skill->m_startParam = param;
        skill->unknown218 = false;
        started = true;
        skill->m_fsm.setState(1);
        GfMenuReference::setReferenceBladeID(5, 0);
      }
    }
  }
  return started;
}

bool GfMenuFieldSkill::isRunning() {
  GfMenuFieldSkill *skill = get();
  return skill != nullptr && skill->m_fsm.getState()->m_state != 0;
}

int GfMenuFieldSkill::getTotalSkillIndex(GfMenuFieldSkill *skill, u16 id) {
  int index = 0;
  for (const StartParam::unknown001 *it = skill->m_startParam.unknown120.begin(); it != skill->m_startParam.unknown120.end(); it++) {
    if (it->unknown00 == id) {
      return index;
    }
    index++;
  }
  return -1;
}

ai::State *GfMenuFieldSkill::StateIdle::create(void *buffer) { return new (buffer) StateIdle; }

const char *GfMenuFieldSkill::StateIdle::getName() const { return "StateIdle"; }

void GfMenuFieldSkill::StateIdle::onEnter(void *owner, ai::State *previous) {}

void GfMenuFieldSkill::StateIdle::onLeave(void *owner, ai::State *next) {}

void GfMenuFieldSkill::StateIdle::onStep(void *owner, const void *param) {}

ai::State *GfMenuFieldSkill::StateStart::create(void *buffer) { return new (buffer) StateStart; }

const char *GfMenuFieldSkill::StateStart::getName() const { return "StateStart"; }

void GfMenuFieldSkill::StateStart::onEnter(void *owner, ai::State *previous) {
  GfMenuFieldSkill *skill = static_cast<GfMenuFieldSkill *>(owner);
  skill->unknown1f8->reset();
  GfMenuObjFieldSkill::attachSkip(skill->unknown1f8);
  skill->unknown1b8 = 0;
}

void GfMenuFieldSkill::StateStart::onLeave(void *owner, ai::State *next) {}

void GfMenuFieldSkill::StateStart::onStep(void *owner, const void *param) {
  switch (static_cast<GfMenuFieldSkill *>(owner)->m_startParam.unknown00) {
  case 0:
    reqState(2);
    break;
  case 1:
    reqState(3);
    break;
  }
}

ai::State *GfMenuFieldSkill::StateWait::create(void *buffer) { return new (buffer) StateWait; }

const char *GfMenuFieldSkill::StateWait::getName() const { return "StateWait"; }

void GfMenuFieldSkill::StateWait::onEnter(void *owner, ai::State *previous) {}

void GfMenuFieldSkill::StateWait::onLeave(void *owner, ai::State *next) { static_cast<GfMenuFieldSkill *>(owner)->unknown210 = 0; }

void GfMenuFieldSkill::StateWait::onStep(void *owner, const void *param) {
  GfMenuFieldSkill *skill = static_cast<GfMenuFieldSkill *>(owner);
  if (skill->unknown210 == 0 || --skill->unknown210 == 0 || skill->unknown218) {
    int state = skill->unknown214;
    if (!skill->unknown218 || state == 5) {
      reqState(state);
    } else {
      reqState(7);
    }
  }
}

ai::State *GfMenuFieldSkill::StateSkip::create(void *buffer) { return new (buffer) StateSkip; }

const char *GfMenuFieldSkill::StateSkip::getName() const { return "StateSkip"; }

void GfMenuFieldSkill::StateSkip::onEnter(void *owner, ai::State *previous) { unknown18 = 0; }

void GfMenuFieldSkill::StateSkip::onLeave(void *owner, ai::State *next) {}

void GfMenuFieldSkill::StateSkip::onStep(void *owner, const void *param) { update(static_cast<GfMenuFieldSkill *>(owner), *static_cast<const fw::UpdateInfo *>(param)); }

void GfMenuFieldSkill::StateSkip::update(GfMenuFieldSkill *skill, const fw::UpdateInfo &info) {
  if (unknown18 != 0) {
    if (--unknown18 == 0) {
      GfMenuObjFieldSkill::setCurrentTotalSkill(skill->unknown1b8 + 1);
      skill->unknown1b8++;
    }
  } else if (skill->unknown1b8 <= 1) {
    u32 level = 0;
    if (!skill->m_startParam.unknown08.empty()) {
      for (const BladeSkillInfo *it = skill->m_startParam.unknown08.begin(); it != skill->m_startParam.unknown08.end(); ++it) {
        if (skill->m_startParam.unknown00 == 1 && getTotalSkillIndex(skill, it->unknown04) == skill->unknown1b8) {
          level += it->unknown06;
        }
      }
    }
    if (level != 0) {
      GfMenuObjFieldSkill::addTotalSkillLevel(skill->unknown1b8, level);
      unknown18 = 15;
    } else {
      skill->unknown1b8++;
    }
  } else {
    reqState(6);
  }
}

ai::State *GfMenuFieldSkill::StateTotalNext::create(void *buffer) { return new (buffer) StateTotalNext; }

const char *GfMenuFieldSkill::StateTotalNext::getName() const { return "StateTotalNext"; }

void GfMenuFieldSkill::StateTotalNext::onEnter(void *owner, ai::State *previous) {}

void GfMenuFieldSkill::StateTotalNext::onLeave(void *owner, ai::State *next) {}

void GfMenuFieldSkill::StateTotalNext::onStep(void *owner, const void *param) {
  GfMenuFieldSkill *skill = static_cast<GfMenuFieldSkill *>(owner);
  if (skill->m_startParam.unknown08.empty() || skill->unknown1b8 > 1) {
    reqState(6);
  } else {
    skill->unknown210 = GfMenuObjUtil::getParamMenu()->unknown14 * 30.0f;
    skill->unknown214 = 2;
    reqState(4);
  }
}

ai::State *GfMenuFieldSkill::StateQuit::create(void *buffer) { return new (buffer) StateQuit; }

const char *GfMenuFieldSkill::StateQuit::getName() const { return "StateQuit"; }

void GfMenuFieldSkill::StateQuit::onEnter(void *owner, ai::State *previous) {
  GfMenuFieldSkill *skill = static_cast<GfMenuFieldSkill *>(owner);
  skill->unknown200 = GfMenuCallContext::create();
  GfMenuObjFieldSkill::close(skill->unknown200);
}

void GfMenuFieldSkill::StateQuit::onLeave(void *owner, ai::State *next) { mm::mtl::safeRelease(static_cast<GfMenuFieldSkill *>(owner)->unknown200); }

void GfMenuFieldSkill::StateQuit::onStep(void *owner, const void *param) {
  GfMenuFieldSkill *skill = static_cast<GfMenuFieldSkill *>(owner);
  if (skill->unknown200 == nullptr || skill->unknown200->isTerm()) {
    reqState(0);
  }
}

ai::State *GfMenuFieldSkill::StateDispTotal::create(void *buffer) { return new (buffer) StateDispTotal; }

const char *GfMenuFieldSkill::StateDispTotal::getName() const { return "StateDispTotal"; }

void GfMenuFieldSkill::StateDispTotal::onEnter(void *owner, ai::State *previous) { enter(static_cast<GfMenuFieldSkill *>(owner), previous); }

void GfMenuFieldSkill::StateDispTotal::onLeave(void *owner, ai::State *next) {}

void GfMenuFieldSkill::StateDispTotal::onStep(void *owner, const void *param) { update(static_cast<GfMenuFieldSkill *>(owner), *static_cast<const fw::UpdateInfo *>(param)); }

void GfMenuFieldSkill::StateDispTotal::enter(GfMenuFieldSkill *skill, ai::State *previous) {
  GfMenuCallContext *context = GfMenuCallContext::create();
  skill->unknown208 = context;
  GfMenuObjFieldSkill::OpenTotalParam param;
  if (skill->m_startParam.unknown100 != nullptr && skill->m_startParam.unknown108 != 0) {
    param.unknown00 = skill->m_startParam.unknown100;
    param.unknown08 = skill->m_startParam.unknown108;
  }
  param.unknown20 = skill->m_startParam.unknown08.empty();
  for (const StartParam::unknown001 *it = skill->m_startParam.unknown120.begin(); it != skill->m_startParam.unknown120.end(); it++) {
    GfMenuObjFieldSkill::OpenTotalParam::unknown001 skillInfo;
    skillInfo.unknown00 = it->unknown00;
    skillInfo.unknown02 = it->unknown02;
    param.unknown10.push_back(skillInfo);
  }
  GfMenuObjFieldSkill::openTotalInfo(skill->unknown208, param);
}

void GfMenuFieldSkill::StateDispTotal::update(GfMenuFieldSkill *skill, const fw::UpdateInfo &info) {
  GfMenuCallContext *context = skill->unknown208;
  if (context == nullptr) {
    reqState(2);
  } else if (!context->unknown18.empty()) {
    GfMenuCallContext::GfMenuResult result;
    context->popResult(result);
    if (result.unknown04 == 1) {
      if (skill->m_startParam.unknown08.empty()) {
        reqState(6);
      } else {
        GfMenuObjFieldSkill::setSkipInput(skill->unknown1f8, true);
        reqState(2);
      }
    }
  }
}

ai::State *GfMenuFieldSkill::StateDispResult::create(void *buffer) { return new (buffer) StateDispResult; }

const char *GfMenuFieldSkill::StateDispResult::getName() const { return "StateDispResult"; }

void GfMenuFieldSkill::StateDispResult::onEnter(void *owner, ai::State *previous) {
  GfMenuFieldSkill *skill = static_cast<GfMenuFieldSkill *>(owner);
  GfMenuCallContext *context = GfMenuCallContext::create();
  skill->unknown200 = context;
  // The game leaves the first fields of the parameter unset when unknown130 is neither 1 nor 0 (0x71003baf54).
  GfMenuObjFieldSkill::OpenResultParam param;
  if (skill->m_startParam.unknown130 == 0) {
    param.unknown00 = 0;
    param.unknown08 = skill->m_startParam.unknown100;
    param.unknown10 = skill->m_startParam.unknown108;
  } else if (skill->m_startParam.unknown130 == 1) {
    param.unknown00 = 1;
  }
  param.unknown14 = skill->m_startParam.unknown11c;
  GfMenuObjFieldSkill::openResult(context, param);
  unknown18 = false;
  unknown1c = 0.0f;
}

void GfMenuFieldSkill::StateDispResult::onLeave(void *owner, ai::State *next) {
  GfMenuFieldSkill *skill = static_cast<GfMenuFieldSkill *>(owner);
  mm::mtl::safeRelease(skill->unknown208);
  mm::mtl::safeRelease(skill->unknown200);
}

void GfMenuFieldSkill::StateDispResult::onStep(void *owner, const void *param) { update(static_cast<GfMenuFieldSkill *>(owner), *static_cast<const fw::UpdateInfo *>(param)); }

void GfMenuFieldSkill::StateDispResult::update(GfMenuFieldSkill *skill, const fw::UpdateInfo &info) {
  if (!unknown18) {
    unknown1c = info.unknown04 + unknown1c;
    if (unknown1c > 2.0f) {
      GfMenuObjFieldSkill::closeResult(skill->unknown200);
      if (skill->unknown208 != nullptr) {
        GfMenuObjFieldSkill::closeTotalInfo(skill->unknown208);
      }
      if (skill->m_startParam.unknown130 == 1) {
        GfMenuObjFieldSkill::undoTotalSkillLevel(1);
        GfMenuObjFieldSkill::undoTotalSkillLevel(2);
      }
      unknown18 = true;
    }
  } else if (skill->unknown200->isTerm()) {
    mm::mtl::safeRelease(skill->unknown200);
    reqState(8);
  }
}

ai::State *GfMenuFieldSkill::StateDispInfo::create(void *buffer) { return new (buffer) StateDispInfo; }

const char *GfMenuFieldSkill::StateDispInfo::getName() const { return "StateDispInfo"; }

void GfMenuFieldSkill::StateDispInfo::onEnter(void *owner, ai::State *previous) { enter(static_cast<GfMenuFieldSkill *>(owner), previous); }

void GfMenuFieldSkill::StateDispInfo::onLeave(void *owner, ai::State *next) {}

void GfMenuFieldSkill::StateDispInfo::onStep(void *owner, const void *param) { update(static_cast<GfMenuFieldSkill *>(owner), *static_cast<const fw::UpdateInfo *>(param)); }

void GfMenuFieldSkill::StateDispInfo::update(GfMenuFieldSkill *skill, const fw::UpdateInfo &info) {
  if (unknown18) {
    reqState(7);
    return;
  }
  for (unknown001 *it = skill->unknown1c0.begin(); it != skill->unknown1c0.end();) {
    if (skill->m_startParam.unknown00 == 1 && !it->unknown08->unknown18.empty() && it->unknown00 != -1) {
      GfMenuCallContext::GfMenuResult result;
      if (it->unknown08->popResult(result) && result.unknown04 == 1 && it->unknown00 != -1) {
        GfMenuObjFieldSkill::addTotalSkillLevel(it->unknown00, it->unknown01);
      }
    }
    if (it->unknown08->isTerm()) {
      if (skill->m_startParam.unknown08.empty() || (skill->m_startParam.unknown00 == 1 && skill->unknown1b8 != getTotalSkillIndex(skill, skill->m_startParam.unknown08.front().unknown04))) {
        mm::mtl::safeRelease(it->unknown08);
        it = skill->unknown1c0.erase(it);
        continue;
      }
      if (skill->unknown218) {
        reqState(7);
        return;
      }
      it->unknown08->reset();
      const BladeSkillInfo &skillInfo = skill->m_startParam.unknown08.front();
      it->unknown01 = skillInfo.unknown06;
      if (skill->m_startParam.unknown00 == 1) {
        it->unknown00 = getTotalSkillIndex(skill, skillInfo.unknown04);
      }
      GfMenuObjFieldSkill::OpenSkillInfoParam param;
      param.unknown00 = skillInfo.unknown04;
      param.unknown02 = skillInfo.unknown06;
      param.unknown0c = skillInfo.unknown00;
      GfMenuObjFieldSkill::openSkillInfo(it->unknown08, 0, param);
      skill->m_startParam.unknown08.erase(skill->m_startParam.unknown08.begin());
    }
    it++;
  }
  if (skill->unknown1c0.empty()) {
    switch (skill->m_startParam.unknown00) {
    case 0:
      reqState(8);
      break;
    case 1:
      skill->unknown1b8++;
      skill->unknown210 = GfMenuObjUtil::getParamMenu()->unknown04 * 30.0f;
      skill->unknown214 = 5;
      reqState(4);
      break;
    }
  }
}

void GfMenuFieldSkill::StateDispInfo::enter(GfMenuFieldSkill *skill, ai::State *previous) {
  if (!skill->unknown218) {
    GfMenuCallContext *context = GfMenuCallContext::create();
    const BladeSkillInfo &info = skill->m_startParam.unknown08.front();
    skill->unknown1c0.clear();
    GfMenuObjFieldSkill::OpenSkillInfoParam param;
    param.unknown00 = info.unknown04;
    param.unknown02 = info.unknown06;
    param.unknown0c = info.unknown00;
    GfMenuObjFieldSkill::openSkillInfo(context, 0, param);
    unknown001 entry;
    entry.unknown01 = info.unknown06;
    if (skill->m_startParam.unknown00 == 1) {
      entry.unknown00 = getTotalSkillIndex(skill, info.unknown04);
      skill->unknown1b8 = entry.unknown00;
    } else {
      entry.unknown00 = -1;
    }
    entry.unknown08 = context;
    skill->unknown1c0.push_back(entry);
    skill->m_startParam.unknown08.erase(&skill->m_startParam.unknown08.front());
  }
  unknown18 = skill->unknown218;
}

} // namespace gf

template mm::mtl::PtrSingleton<gf::GfMenuFieldSkill>::~PtrSingleton();
