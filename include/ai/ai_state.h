#pragma once
#include "mm/mm_std_base.h"
#include "types.h"

namespace ai {

static const u32 INVALID_STATE_ID = 0xffffffff;

class State {
public:
  State() : m_state(INVALID_STATE_ID), m_reqState(INVALID_STATE_ID), unknown10(nullptr) {}
  virtual ~State() {}
  virtual const char *getName() const = 0;
  virtual void onEnter(void *owner, State *previous) = 0;
  virtual void onLeave(void *owner, State *next) = 0;
  virtual void onStep(void *owner, const void *param) = 0;
  virtual bool onEvent(void *owner, void *event);

  // __LINE__ must be 51 as in the original header: it is the line argument of the assert.
#line 50
  void reqState(u32 state) {
    MM_ASSERT(m_reqState == INVALID_STATE_ID);
    m_reqState = state;
  }

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Single user: Hfsm::setStateImpl (0x7100945670), which loads this object before the child it passes; the plain assignment loads the child first (2 rows).
  void setChild(State *child) { unknown10 = child; }

  u32 m_state; // Inferred role: state id; named after the game accessor gf::GfGameState::getState.
  u32 m_reqState;
  State *unknown10; // Inferred role: child state; original member name unknown.
};

} // namespace ai
