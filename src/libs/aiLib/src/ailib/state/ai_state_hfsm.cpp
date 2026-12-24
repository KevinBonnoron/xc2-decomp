// Original file name from the game string C:/Monolithsoft/BF2/prog/libs/aiLib/src/ailib/state/ai_state_hfsm.cpp.
#include "ai/ai_state_hfsm.h"

#include "mm_mtl/allocator.h"
#include "mm_mtl/fixed_queue.h"

template void mm::mtl::Vector<ai::Hfsm::StateInfo>::extend(size_t, size_t);
template void mm::mtl::Vector<ai::Hfsm::StateInfo>::resize(size_t);
template void mm::mtl::Queue<void *>::expand(size_t, size_t);
template void mm::mtl::Queue<void *>::push_back(void *const &);

namespace ai {

Hfsm::Hfsm(mm::mtl::IAllocator *allocator)
    : unknown00(nullptr), m_pState(nullptr), m_stateInfos(allocator), m_stateBufferQueue(allocator), unknown68(allocator), unknown70(nullptr), unknown78(0), m_setup(false), m_inside(false) {}

void Hfsm::endSetup() {
  m_setup = false;
  u32 capacity = m_stateBufferQueue.capacity();
  u8 *buffer = static_cast<u8 *>(unknown68->allocate(unknown78 * capacity, 16));
  unknown70 = buffer;
  for (u32 i = 0; i < capacity; i++) {
    m_stateBufferQueue.unknown001(buffer);
    buffer += unknown78;
  }
}

void Hfsm::beginSetup(void *owner, u32 stateCount, u32 maxDepth) {
#line 39
  MM_ASSERT(m_pState == nullptr);
#line 40
  MM_ASSERT(maxDepth <= MAX_DEPTH);
  unknown00 = owner;
  m_stateInfos.resize(stateCount);
  m_stateBufferQueue.reserve(maxDepth * 2);
  m_setup = true;
}

void Hfsm::setState(u32 state) {
#line 87
  MM_ASSERT(!m_inside);
  setStateImpl(state);
}

void Hfsm::setStateImpl(u32 stateID) {
  State *state = m_pState;
  if (state != nullptr && state->m_state == stateID) {
#line 104
    MM_ASSERT(m_stateInfos[stateID].createFunc);
    MM_ASSERT(!m_stateBufferQueue.empty());
    void *buffer = m_stateBufferQueue.unknown003();
    m_pState = m_stateInfos[stateID].createFunc(buffer);
    m_pState->m_state = stateID;
    m_pState->setChild(state->unknown10);
    state->onLeave(unknown00, m_pState);
    m_pState->onEnter(unknown00, state);
    state->~State();
    m_stateBufferQueue.push_back(state);
    return;
  }

  mm::mtl::FixedQueue<State *, MAX_DEPTH> current;
  for (State *it = state; it != nullptr; it = it->unknown10) {
    current.push_front(it);
  }
  mm::mtl::FixedQueue<u32, MAX_DEPTH> target;
  const StateInfo *info = &m_stateInfos[stateID];
  target.push_front(stateID);
  while (info->unknown08 != 0xffffffff) {
    target.push_front(info->unknown08);
    info = &m_stateInfos[info->unknown08];
  }

  State *parent = nullptr;
  while (!current.empty() && !target.empty()) {
    State *front = current.front();
    if (front->m_state != target.front()) {
      break;
    }
    current.pop_front();
    target.pop_front();
    parent = front;
  }

  mm::mtl::FixedQueue<State *, MAX_DEPTH> created;
  State *newest = parent;
  for (mm::mtl::FixedQueue<u32, MAX_DEPTH>::iterator it = target.begin(), end = target.end(); it != end; ++it) {
    u32 createStateID = *it;
#line 170
    MM_ASSERT(m_stateInfos[createStateID].createFunc);
    MM_ASSERT(!m_stateBufferQueue.empty());
    void *buffer = m_stateBufferQueue.unknown003();
    State *newState = m_stateInfos[createStateID].createFunc(buffer);
    newState->m_state = createStateID;
    newState->unknown10 = newest;
    created.push(newState);
    newest = newState;
  }

  // The two loops convert the size differently (decision 61): int in both gives 502 instructions, u32 in both 494, no cast 499.
  for (int i = static_cast<int>(current.size()) - 1; i >= 0; i--) {
    current[i]->onLeave(unknown00, newest);
  }
  for (mm::mtl::FixedQueue<State *, MAX_DEPTH>::iterator it = created.begin(), end = created.end(); it != end; ++it) {
    (*it)->onEnter(unknown00, state);
  }
  for (int i = static_cast<u32>(current.size()) - 1; i >= 0; i--) {
    State *old = current[i];
    old->~State();
    m_stateBufferQueue.push_back(old);
  }
  m_pState = newest;
}

void Hfsm::cleanup() {
  clearState();
  m_stateBufferQueue.clear();
  unknown68->deallocate(unknown70);
}

void Hfsm::clearState() {
  for (State *state = m_pState; state != nullptr; state = state->unknown10) {
    state->onLeave(unknown00, nullptr);
  }
  State *state = m_pState;
  while (state != nullptr) {
    State *next = state->unknown10;
    state->~State();
    m_stateBufferQueue.push_back(state);
    state = next;
  }
  m_pState = nullptr;
}

void Hfsm::update(const void *info) {
  m_inside = true;
  mm::mtl::FixedQueue<State *, MAX_DEPTH> states;
  for (State *state = m_pState; state != nullptr; state = state->unknown10) {
    states.push_front(state);
  }
  for (mm::mtl::FixedQueue<State *, MAX_DEPTH>::iterator it = states.begin(); it != states.end(); ++it) {
    State *state = *it;
    state->onStep(unknown00, info);
    if (state->m_reqState != INVALID_STATE_ID) {
      break;
    }
  }
  for (mm::mtl::FixedQueue<State *, MAX_DEPTH>::iterator it = states.begin(); it != states.end(); ++it) {
    State *state = *it;
    if (state->m_reqState != INVALID_STATE_ID) {
      u32 request = state->m_reqState;
      state->m_reqState = INVALID_STATE_ID;
      setStateImpl(request);
      break;
    }
  }
  m_inside = false;
}

bool Hfsm::execEvent(void *event) {
  m_inside = true;
  for (State *state = m_pState; state != nullptr; state = state->unknown10) {
    if (state->onEvent(unknown00, event)) {
      if (state->m_reqState != INVALID_STATE_ID) {
        setStateImpl(state->m_reqState);
      }
      m_inside = false;
      return true;
    }
  }
  m_inside = false;
  return false;
}

} // namespace ai
