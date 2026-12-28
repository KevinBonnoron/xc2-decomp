#include "ml/err_viewer.h"
#include "mtl/mem_release.h"

#include <string.h>
#include <wchar.h>

#include "ml/critical_section.h"
#include "ml/dev_clock.h"
#include "ml/dev_graph.h"
#include "ml/ml_mem.h"
#include "ml/work_control.h"
#include "ml/work_cpu.h"
#include "ml/work_root.h"
#include "ml/work_util.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

u32 ErrViewer::s_nHandle;

const char *SYS_TAG_ERR() { return "SYS:ERR"; }

ErrViewer::ErrViewer() {
  unknown258 = 0;
  unknown270 = 0;
  unknown278 = nullptr;
  unknown260 = 0;
  unknown268 = false;
  unknown269 = false;
  unknown26a = false;
  unknown26b = false;
  unknown26c = false;
  m_criticalSection = new (WorkUtil::getWorkMem()) CriticalSection();
  s_nHandle = 0;
  WorkCpu::addBackgroundListener(this);
}

ErrViewer::~ErrViewer() {
  if (unknown26b) {
    WorkControl::pause(false, SYS_TAG_ERR());
  }
  WorkCpu::removeBackgroundListener(this);
  MTL_SAFE_DELETE(m_criticalSection);
}

// Inferred role: whether an error with this name or code is already listed; original name unknown. Inlined in both reqError overloads; the wide string one passes no code.
static inline bool unknown790(ErrViewer *viewer, u32 code, const char *name) {
  if (name != nullptr) {
    CS lock(*viewer->m_criticalSection);
    for (mm::mtl::FixedList<ErrViewer::ERRINFO *, 32>::iterator it = viewer->unknown18.begin(); it != viewer->unknown18.end(); ++it) {
      if (strcmp((*it)->unknownb8.c_str(), name) == 0) {
        return true;
      }
    }
  }
  if (code != 0) {
    CS lock(*viewer->m_criticalSection);
    for (mm::mtl::FixedList<ErrViewer::ERRINFO *, 32>::iterator it = viewer->unknown18.begin(); it != viewer->unknown18.end(); ++it) {
      if ((*it)->unknown00 == code) {
        return true;
      }
    }
  }
  return false;
}

CERR_STRUCT *ErrViewer::reqError(const wchar_t *text, ICBError *callback, ERR_CALL call, const char *name, const wchar_t *title, const wchar_t *message, u32 wait) {
  if (WorkCpu::isShutdown()) {
    return reinterpret_cast<CERR_STRUCT *>(-1);
  }
  ErrViewer *viewer = get();
  if (text == nullptr) {
    return reinterpret_cast<CERR_STRUCT *>(-1);
  }
  if (viewer == nullptr) {
    return reinterpret_cast<CERR_STRUCT *>(-1);
  }
  if (!viewer->unknown268) {
    return reinterpret_cast<CERR_STRUCT *>(-1);
  }
  if (unknown790(viewer, 0, name)) {
    return reinterpret_cast<CERR_STRUCT *>(-1);
  }
  ERRINFO *info = new (WorkUtil::getWorkMem()) ERRINFO();
  info->m_iCBError = callback;
  info->unknown00 = 0;
  info->unknown04 = call;
  info->m_CERR_STRUCT = reinterpret_cast<CERR_STRUCT *>(viewer->createHandle());
  info->unknown18 = static_cast<wchar_t *>(mtl::MemManager::allocate(WorkUtil::getWorkMem(), (wcslen(text) + 1) * 2, 4, false, "no name", 0));
  wcscpy(info->unknown18, text);
  if (title != nullptr) {
    info->unknown20.unknown002(title);
  }
  if (message != nullptr) {
    info->unknown64.unknown002(message);
  }
  info->unknownac = wait;
  info->unknownb0 = wait;
  info->unknownb4 = 0;
  if (name != nullptr) {
    info->unknownb8 = name;
  }
  {
    CS lock(*viewer->m_criticalSection);
    viewer->unknown18.push_back(info);
  }
  return info->m_CERR_STRUCT;
}

CERR_STRUCT *ErrViewer::reqError(u32 code, ICBError *callback, ERR_CALL call, const char *name, u32 wait) {
  if (WorkCpu::isShutdown()) {
    return reinterpret_cast<CERR_STRUCT *>(-1);
  }
  ErrViewer *viewer = get();
  if (code == 0) {
    return reinterpret_cast<CERR_STRUCT *>(-1);
  }
  if (viewer == nullptr) {
    return reinterpret_cast<CERR_STRUCT *>(-1);
  }
  if (!viewer->unknown268) {
    return reinterpret_cast<CERR_STRUCT *>(-1);
  }
  if (unknown790(viewer, code, name)) {
    return reinterpret_cast<CERR_STRUCT *>(-1);
  }
  ERRINFO *info = new (WorkUtil::getWorkMem()) ERRINFO();
  info->m_iCBError = callback;
  info->unknown00 = code;
  info->unknown04 = call;
  info->m_CERR_STRUCT = reinterpret_cast<CERR_STRUCT *>(viewer->createHandle());
  info->unknown18 = nullptr;
  info->unknownac = wait;
  info->unknownb0 = wait;
  info->unknownb4 = 0;
  if (name != nullptr) {
    info->unknownb8 = name;
  }
  {
    CS lock(*viewer->m_criticalSection);
    viewer->unknown18.push_back(info);
  }
  return info->m_CERR_STRUCT;
}

bool ErrViewer::isValid(CERR_STRUCT *error) {
  ErrViewer *viewer = get();
  if (viewer == nullptr) {
    return false;
  }
  CS lock(*viewer->m_criticalSection);
  for (mm::mtl::FixedList<ERRINFO *, 32>::iterator it = viewer->unknown18.begin(); it != viewer->unknown18.end(); ++it) {
    if ((*it)->m_CERR_STRUCT == error) {
      return true;
    }
  }
  return false;
}

void ErrViewer::reqCancel(CERR_STRUCT *error) {
  ErrViewer *viewer = get();
  if (viewer != nullptr) {
    CS lock(*viewer->m_criticalSection);
    for (mm::mtl::FixedList<ERRINFO *, 32>::iterator it = viewer->unknown18.begin(); it != viewer->unknown18.end(); ++it) {
      if ((*it)->m_CERR_STRUCT == error) {
        (*it)->m_iCBError = nullptr;
        break;
      }
    }
  }
}

void ErrViewer::standby() {
  ErrViewer *viewer = get();
  if (viewer == nullptr) {
    return;
  }
  if (viewer->unknown258 == 0) {
    viewer->setup();
    viewer->unknown268 = true;
    DevGraph::addOuterRender(fnRender);
    viewer->unknown258++;
  } else if (viewer->unknown258 == 2) {
    DevGraph::removeOuterRender(fnRender);
    viewer->unknown268 = false;
    viewer->term();
    viewer->unknown26a = true;
    viewer->unknown258++;
    viewer->callbackError(static_cast<ERR_CALL>(0));
    return;
  } else if (viewer->unknown258 != 1) {
    viewer->callbackError(static_cast<ERR_CALL>(0));
    return;
  }
  viewer->upErrViewer();
  if (viewer->unknown269) {
    CS lock(*viewer->m_criticalSection);
    for (mm::mtl::FixedList<ERRINFO *, 32>::iterator it = viewer->unknown18.begin(); it != viewer->unknown18.end(); ++it) {
      MTL_SAFE_FREE((*it)->unknown18);
      MTL_SAFE_DELETE(*it);
    }
    viewer->unknown18.clear();
    viewer->unknown258++;
  }
  viewer->callbackError(static_cast<ERR_CALL>(0));
}

bool ErrViewer::isExistError() const {
  if (WorkRoot::isRestart()) {
    return false;
  }
  CS lock(*m_criticalSection);
  return unknown18.begin() != unknown18.end();
}

ErrViewer::ERRINFO *ErrViewer::getError() const {
  CS lock(*m_criticalSection);
  if (!isExistError()) {
    return nullptr;
  }
  return *unknown18.begin();
}

void ErrViewer::deleteError() {
  if (!isExistError()) {
    return;
  }
  CS lock(*m_criticalSection);
  mm::mtl::FixedList<ERRINFO *, 32>::iterator it = unknown18.begin();
  if (it != unknown18.end()) {
    MTL_SAFE_FREE((*it)->unknown18);
    MTL_SAFE_DELETE(*it);
    unknown18.erase(it);
  }
}

void ErrViewer::callbackError(ERR_CALL call) {
  if (!isExistError()) {
    return;
  }
  CS lock(*m_criticalSection);
  ERRINFO *info = *unknown18.begin();
  if (info->unknown04 == call && info->m_iCBError != nullptr && !info->m_iCBError->unknown001(info->m_CERR_STRUCT) && info->unknownb0 > 0) {
    info->unknownac = info->unknownb0;
  }
}

bool ErrViewer::isInitialized() {
  ErrViewer *viewer = get();
  if (viewer != nullptr) {
    return viewer->unknown258 == 1;
  }
  return false;
}

bool ErrViewer::isErrorDisp() {
  ErrViewer *viewer = get();
  if (viewer != nullptr) {
    return viewer->unknown26b;
  }
  return false;
}

void ErrViewer::update() {
  ErrViewer *viewer = get();
  if (viewer != nullptr) {
    viewer->callbackError(static_cast<ERR_CALL>(1));
  }
}

ErrViewer *ErrViewer::create() {
  ErrViewer *viewer = get();
  if (viewer == nullptr) {
    viewer = new (MlMem::getProductMem()) ErrViewer();
  }
  return viewer;
}

void ErrViewer::tail() {
  ErrViewer *viewer = get();
  if (viewer != nullptr) {
    viewer->callbackError(static_cast<ERR_CALL>(2));
    if (viewer->unknown26c) {
      f32 elapsed;
      DevClock::getTimeNow(elapsed, viewer->unknown260);
      if (3.0f <= elapsed) {
        viewer->unknown26c = false;
      }
    }
  }
}

bool ErrViewer::destroy() {
  ErrViewer *viewer = get();
  if (viewer == nullptr) {
    return true;
  }
  if (!viewer->unknown269) {
    viewer->unknown269 = true;
  }
  if (viewer->unknown26a) {
    delete viewer;
    return true;
  }
  return false;
}

u32 ErrViewer::createHandle() const { return s_nHandle++; }

void ErrViewer::setup() {}

void ErrViewer::upErrViewer() {}

void ErrViewer::renderDRC() {}

void ErrViewer::term() { MTL_SAFE_FREE(unknown278); }

void ErrViewer::bkgHomeMenu(bool isEnter) {}

void ErrViewer::bkgHomeMenuDenied() {
  if (!WorkCpu::isHomeMenuEnable()) {
    DevClock::getClockNow(unknown260);
    unknown26c = true;
  }
}

void ErrViewer::fnRender() {
  ErrViewer *viewer = get();
  if (viewer != nullptr && ((viewer->unknown268 && !viewer->unknown269) || viewer->unknown26c)) {
    viewer->callbackError(static_cast<ERR_CALL>(3));
  }
}

} // namespace ml

template mm::mtl::PtrSingleton<ml::ErrViewer>::~PtrSingleton();
template mm::mtl::FixedList<ml::ErrViewer::ERRINFO *, 32>::iterator mm::mtl::FixedList<ml::ErrViewer::ERRINFO *, 32>::erase(mm::mtl::FixedList<ml::ErrViewer::ERRINFO *, 32>::iterator it);
