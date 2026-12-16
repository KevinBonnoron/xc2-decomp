#include "ml/scn.h"

#include "ml/cache_draw.h"
#include "ml/critical_section.h"
#include "ml/dev_graph.h"
#include "ml/file_res_th.h"
#include "ml/ml_mem.h"
#include "ml/path_util.h"
#include "ml/proc_desktop.h"
#include "ml/reslist.h"
#include "ml/scn_obj_model.h"
#include "ml/scn_pool_obj.h"
#include "ml/win_view.h"
#include "ml/win_view_root.h"
#include "ml/work_control.h"
#include "ml/work_cpu.h"
#include "ml/work_root.h"
#include "ml/work_util.h"
#include "mm_mtl/algorithm.h"
#include "mtl/mem_manager.h"
#include "scn/scn_debug.h"
#include "scn/scn_render_dr_sys.h"

#include <string.h>

namespace ml {

Scn::Scn(const ScnSetup *setup)
    : m_scnPoolObj(nullptr), m_scnCamMan(nullptr), m_scnDebug(nullptr), unknown38(nullptr), unknown40(false), unknown60(0), unknownb0(false), unknownb4(-1), unknown4b8(0), unknowndf8(false),
      unknowndf9(false) {
  m_ALLOC_HANDLE = mtl::ALLOC_HANDLE();
  mtl::ALLOC_HANDLE parent = setup->unknown0c;
  if (!parent.isValid()) {
    parent = MlMem::getProductMem();
  }
  mm::mtl::FixStr<64> name;
  name.format("Scn(%s)", setup->unknown10.c_str());
  if (name.length() >= 32) {
    name = "Scn";
  }
  m_ALLOC_HANDLE = mtl::MemManager::create(parent, setup->unknown08, name.c_str(), true);
  unknownce0 = new (m_ALLOC_HANDLE) CriticalSection();
  unknownce8 = new (m_ALLOC_HANDLE) CriticalSection();
  m_scnSetup = *setup;
  for (int i = 0; i < 10; i++) {
    unknowndfc[i].unknown00 = i;
    unknowndfc[i].m_debDraw = static_cast<SCNPRIO_CB>(-1);
  }
  unknownb4 = WorkCpu::createGroupHandle(1);
  WorkCpu::entryJobThread(unknownb4, thUpAfter, 0xf, this, nullptr, CPUID_UNKNOWN_1, true, false);
  WorkCpu::entryAutoExecGrp(unknownb4, CPUID_UNKNOWN_1, 0xf);
  init();
}

Scn::~Scn() { term(); }

Scn *Scn::create(const ScnSetup *setup) {
  ScnSetup defaultSetup;
  if (setup == nullptr) {
    setup = &defaultSetup;
  }
  Scn *scn = new (WorkUtil::getWorkMem()) Scn(setup);
  if (scn != nullptr) {
    scn->addRef();
  }
  return scn;
}

void Scn::setPause(bool isPause) {
  if (unknowndf8 != isPause) {
    unknowndf8 = isPause;
  }
}

void Scn::term() {
  if (unknownb4 != -1) {
    WorkCpu::removeAutoExecGrp(unknownb4);
    WorkCpu::releaseGroupHandle(unknownb4);
    unknownb4 = -1;
  }
  if (m_scnPoolObj != nullptr) {
    delete m_scnPoolObj;
    m_scnPoolObj = nullptr;
  }
  WorkCpu::runThread(WorkCpu::getRenderCPUID(), thRenderKillTerminate, this, nullptr, nullptr, true, WKCPU_SYNC_UNKNOWN_0);
  if (m_scnCamMan != nullptr) {
    delete m_scnCamMan;
    m_scnCamMan = nullptr;
  }
  if (m_scnDebug != nullptr) {
    delete m_scnDebug;
    m_scnDebug = nullptr;
  }
  for (FileResTh **it = unknowncf0.begin(); it != unknowncf0.end(); it++) {
    if (*it != nullptr) {
      (*it)->Release();
      *it = nullptr;
    }
  }
  unknowncf0.clear();
  if (unknownce0 != nullptr) {
    delete unknownce0;
    unknownce0 = nullptr;
  }
  if (unknownce8 != nullptr) {
    delete unknownce8;
    unknownce8 = nullptr;
  }
  if (m_ALLOC_HANDLE.isValid()) {
    mtl::MemManager::erase(m_ALLOC_HANDLE);
    m_ALLOC_HANDLE = mtl::ALLOC_HANDLE();
  }
}

void Scn::callbackToListener(SCNCB type) {
  for (int i = 0; i < unknown4b8; i++) {
    if (unknownb8[i].unknown0e) {
      continue;
    }
    switch (type) {
    case SCNCB_UNKNOWN_0:
      unknownb8[i].m_iScnRender->cbPreUpdate(this, unknownb8[i].unknown08);
      break;
    case SCNCB_UNKNOWN_1:
      DevGraph::cmdOpenDisplayList(0);
      if (!unknownb8[i].unknown0d) {
        unknownb8[i].m_iScnRender->cbRenderAfter(this, unknownb8[i].unknown08);
      }
      if (unknowndfc[0].m_debDraw == unknownb8[i].unknown08) {
        DebDraw::flushPrio(-2, getCam(-1)->unknown70.m_front->unknown1a0, getCam(-1)->unknown70.m_front->unknown00.unknown70);
      }
      DevGraph::cmdCloseDisplayList();
      break;
    case SCNCB_UNKNOWN_2:
      unknownb8[i].m_iScnRender->cbManipuPickOn(this, unknownb8[i].unknown08);
      break;
    case SCNCB_UNKNOWN_3:
      unknownb8[i].m_iScnRender->cbManipuPickOff(this, unknownb8[i].unknown08);
      break;
    case SCNCB_UNKNOWN_4:
      unknownb8[i].m_iScnRender->cbManipuPickMove(this, unknownb8[i].unknown08);
      break;
    }
  }
}

void Scn::move() {
  callbackToListener(SCNCB_UNKNOWN_0);
  m_scnCamMan->update();
  m_scnPoolObj->update();
  if (!unknownb0) {
    unknownb0 = true;
    if (unknown38 != nullptr) {
      unknown38->update();
    }
  }
}

void Scn::draw() {
  if (unknowndf9) {
    return;
  }
  bool isCurrent;
  DevGraph::cmdOpenDisplayList(0);
  {
    CS lock(*unknownce0);
    isCurrent = m_scnCamMan->setCurrentCam() && m_scnCamMan->getView(-1) == WinView::getView(true);
  }
  DevGraph::cmdCloseDisplayList();
  if (!isCurrent) {
    return;
  }
  DevGraph::cmdOpenDisplayList(0);
  {
    CS lock(*unknownce0);
    m_scnPoolObj->apply();
  }
  DevGraph::cmdCloseDisplayList();
  {
    CS lock(*unknownce0);
    if (unknown38 != nullptr) {
      DebDraw::getOnly(0xffffffff)->setForceRenderQueue(true);
      unknown38->applyBegin();
      int count = unknown38->applyLoopCnt();
      for (int i = 0; i < count; i++) {
        DevGraph::cmdOpenDisplayList(0);
        unknown38->applyUpdate(i);
        DevGraph::cmdCloseDisplayList();
        DevGraph::cmdOpenDisplayList(0);
        unknown38->applyRender(i);
        DevGraph::cmdCloseDisplayList();
      }
      unknown38->applyEnd();
      DebDraw::getOnly(0xffffffff)->setForceRenderQueue(false);
    }
  }
  callbackToListener(SCNCB_UNKNOWN_1);
  DevGraph::cmdOpenDisplayList(0);
  {
    CS lock(*unknownce0);
    DebDraw *debDraw = DebDraw::get(0xffffffff);
    m_scnPoolObj->renderDebug(debDraw);
    if (m_scnDebug != nullptr) {
      m_scnDebug->render(debDraw);
    }
  }
  DevGraph::cmdCloseDisplayList();
}

void Scn::init() {
  mtl::ALLOC_HANDLE mem = m_ALLOC_HANDLE;
  m_scnDebug = new (mem) ScnDebug(this, mem);
  m_scnPoolObj = new (mem) ScnPoolObj(this);
  m_scnCamMan = new (mem) ScnCamMan(this);
}

u32 Scn::thUpAfter(void *argument, void *userData) {
  Scn *scn = static_cast<Scn *>(argument);
  for (int i = 0; i < scn->unknown4b8; i++) {
    if (scn->unknownb8[i].unknown0d) {
      DebDraw::setCurrentPrio(scn->unknownb8[i].unknown08);
      scn->unknownb8[i].m_iScnRender->cbRenderAfter(scn, scn->unknownb8[i].unknown08);
      DebDraw::setCurrentPrio(-1);
    }
  }
  return 0;
}

void Scn::setDebDraw(SCNCAM cam, SCNPRIO_CB priority) { unknowndfc[cam].m_debDraw = priority; }

ScnObjModel *Scn::createMdl(const void *data, const char *name, int screenID) {
  ScnObjModel *model = unknown38->createMdl(this, data, name, screenID);
  if (model != nullptr) {
    model->setAlwaysTexStm(!m_scnSetup.unknown44);
  }
  return model;
}

ScnObj *Scn::createLgt(const void *data, int screenID) { return unknown38->createLgt(this, data, screenID); }

ScnObj *Scn::createClip(const void *data, int screenID) { return unknown38->createClip(this, data, screenID); }

ScnObj *Scn::createIBL(const void *data, int screenID) { return unknown38->createIBL(this, data, screenID); }

ScnObj *Scn::createEnvColi(const void *data, int screenID) { return unknown38->createEnvColi(this, data, screenID); }

void Scn::releaseItem(ScnObj *obj) {
  if (obj != nullptr) {
    m_scnPoolObj->release(obj);
  }
}

void Scn::setDeleteRender() {
  if (unknown38 != nullptr) {
    WorkCpu::runThread(WorkCpu::getRenderCPUID(), thRenderKillTerminate, this, nullptr, nullptr, true, WKCPU_SYNC_UNKNOWN_1);
  }
}

u32 Scn::thRenderKillTerminate(void *argument, void *userData) {
  Scn *scn = static_cast<Scn *>(argument);
  if (scn->unknown38 != nullptr) {
    delete scn->unknown38;
    scn->unknown38 = nullptr;
  }
  return 0;
}

void Scn::renderStop() { unknowndf9 = true; }

void Scn::setFrameSpd(f32 speed) { ProcDesktop::setUpdateRatio(speed); }

f32 Scn::getFrameSpd() const { return ProcDesktop::getUpdateRatio(); }

void Scn::enableScnDebug(bool isEnable) {
  if (m_scnDebug != nullptr) {
    m_scnDebug->_30 = isEnable;
  }
}

void Scn::addRenderCB(IScnRender *render, SCNPRIO_CB priority, bool flag1, bool flag2) {
  unknown001 entry;
  entry.m_iScnRender = render;
  entry.unknown08 = priority;
  entry.unknown0c = flag2;
  entry.unknown0d = flag1;
  entry.unknown0e = false;
  unknown4c0.push(entry);
}

void Scn::removeRenderCB(IScnRender *render) {
  Scn *scn = get();
  if (scn != nullptr) {
    unknown001 entry;
    entry.m_iScnRender = render;
    scn->unknown8d0.push(entry);
    for (int i = 0; i < scn->unknown4b8; i++) {
      if (scn->unknownb8[i].m_iScnRender == render) {
        scn->unknownb8[i].unknown0e = true;
        break;
      }
    }
  }
}

void Scn::tail() {
  while (!unknown4c0.empty()) {
    unknownb8[unknown4b8] = unknown4c0.pop_front();
    int i = unknown4b8++;
    for (int j = i - 1; j >= 0; j--) {
      if (unknownb8[j].unknown08 > unknownb8[j + 1].unknown08) {
        unknown001 temp = unknownb8[j];
        unknownb8[j] = unknownb8[j + 1];
        unknownb8[j + 1] = temp;
      }
    }
  }
  while (!unknown8d0.empty()) {
    for (int i = 0; i < unknown4b8; i++) {
      if (unknownb8[i].m_iScnRender == unknown8d0.front().m_iScnRender) {
        for (int j = i; j < unknown4b8 - 1; j++) {
          unknownb8[j] = unknownb8[j + 1];
        }
        unknown4b8--;
        break;
      }
    }
    unknown8d0.pop_front();
  }
  m_scnPoolObj->tail();
  if (unknown38 != nullptr) {
    unknown38->tail();
  }
  unknownb0 = false;
  if (unknown38 != nullptr) {
    f32 speed = 0.0f;
    if (WorkControl::s_nPauseNum == 0 && WorkControl::s_nSysPauseNum == 0) {
      speed = unknowndf8 ? 0.0f : 1.0f;
    }
    unknown38->setGlbSpd(speed);
  }
}

void Scn::addEntryRes(FileResTh *res) {
  CS lock(*unknownce8);
  if (res != nullptr) {
    res->AddRef();
    unknowncf0.push_back(res);
  }
}

FileResTh *Scn::allocEntryRes(const char *path) {
  CS lock(*unknownce8);
  for (FileResTh **it = unknowncf0.begin(); it != unknowncf0.end(); it++) {
    mm::mtl::FixStr<128> name;
    FileResTh *res = *it;
    {
      CS nameLock(res->m_criticalSection);
      name = res->unknown0c;
    }
    if (strcmp(name.c_str(), PathUtil::getFilePtrFromPath(path)) == 0) {
      (*it)->AddRef();
      return *it;
    }
  }
  return nullptr;
}

void Scn::removeEntryRes(FileResTh *res) {
  CS lock(*unknownce8);
  if (res != nullptr) {
    unknowncf0.erase(mm::mtl::find(unknowncf0.begin(), unknowncf0.end(), res));
    res->Release();
  }
}

ScnCamMan::ScnCamMan(Scn *scn) : m_scn(scn), unknown40(0) {
  for (int i = 0; i < 10; i++) {
    unknown10.push_back(0xffffffff);
  }
  for (int i = 0; i < 10; i++) {
    ScnObjCam::create(m_scn, i);
  }
}

ScnCamMan::~ScnCamMan() {
  for (u32 i = 0; i < unknown10.size(); i++) {
    WinView *view = WinViewRoot::getView(*unknown10.at(i));
    if (view != nullptr) {
      view->detachWorkEvent(m_scn);
    }
  }
}

void ScnCamMan::setView(WinView *view, int screen) {
  if (unknown10[screen] != 0xffffffff) {
    if (unknown10[screen] != view->unknown50) {
      WinView *current = WinViewRoot::getView(unknown10[screen]);
      if (current != nullptr) {
        current->detachWorkEvent(m_scn);
      }
    }
  }
  view->attachWorkEvent(m_scn, false);
  unknown10[screen] = view->unknown50;
}

void ScnCamMan::clrView(WinView *view, int screen) {
  if (view != nullptr) {
    if (unknown10[screen] != 0xffffffff) {
      WinView *current = WinViewRoot::getView(unknown10[screen]);
      if (current != nullptr) {
        current->detachWorkEvent(m_scn);
      }
    }
    unknown10[screen] = 0xffffffff;
  }
}

void Scn::setView(WinView *view, int screen) { m_scnCamMan->setView(view, screen); }

void Scn::clrView(WinView *view, int screen) { m_scnCamMan->clrView(view, screen); }

WinView *ScnCamMan::getView(s16 screen) {
  if (screen < 0) {
    screen = unknown40;
  }
  if (unknown10[screen] == 0xffffffff) {
    return nullptr;
  }
  return static_cast<WinView *>(WorkRootState::getWork(unknown10[screen]));
}

const WinView *ScnCamMan::getView(s16 screen) const {
  if (screen < 0) {
    screen = unknown40;
  }
  if (unknown10[screen] == 0xffffffff) {
    return nullptr;
  }
  return static_cast<WinView *>(WorkRootState::getWork(unknown10[screen]));
}

WinView *Scn::getView(int index) { return m_scnCamMan->getView(index); }

const WinView *Scn::getView(int index) const { return m_scnCamMan->getView(index); }

void ScnCamMan::setCrossIdTarget(const WinView *view) {}

const ScnObjCam *ScnCamMan::getCam(const WinView *view) const { return m_scn->m_scnPoolObj->getCam(view); }

ScnObjCam *ScnCamMan::getCam(const WinView *view) { return m_scn->m_scnPoolObj->getCam(view); }

ScnObjCam *Scn::getCam(const WinView *view) { return m_scnCamMan->getCam(view); }

const ScnObjCam *Scn::getCam(const WinView *view) const { return m_scnCamMan->getCam(view); }

ScnObjCam *ScnCamMan::getCam(int screen) {
  if (screen < 0) {
    screen = unknown40;
  }
  return m_scn->m_scnPoolObj->getCam(screen);
}

const ScnObjCam *ScnCamMan::getCam(int screen) const {
  if (screen < 0) {
    screen = unknown40;
  }
  return m_scn->m_scnPoolObj->getCam(screen);
}

ScnObjCam *Scn::getCam(int index) {
  ScnObjCam *cam = nullptr;
  if (index == -1 && WorkCpu::getCurrentCPUID() == WorkCpu::getRenderCPUID()) {
    cam = m_scnCamMan->getCam(WinView::getView(true));
  }
  if (cam == nullptr) {
    cam = m_scnCamMan->getCam(index);
  }
  return cam;
}

const ScnObjCam *Scn::getCam(int index) const {
  const ScnObjCam *cam = nullptr;
  if (index == -1) {
    cam = m_scnCamMan->getCam(WinView::getView(true));
  }
  if (cam == nullptr) {
    cam = m_scnCamMan->getCam(index);
  }
  return cam;
}

void ScnCamMan::apply() { m_scn->m_scnPoolObj->getCam(unknown40)->apply(); }

void ScnCamMan::update() {
  WinView *view = getView(unknown40);
  if (view != nullptr) {
    m_scn->m_scnPoolObj->getCam(unknown40)->setSize(view->getClientSize(false));
  }
}

bool ScnCamMan::setCurrentCam() {
  ScnObjCam *cam = getCam(WinView::getView(true));
  if (cam != nullptr) {
    unknown40 = cam->m_info;
    return true;
  }
  return false;
}

template class reslist<ScnObj *>;

} // namespace ml

// The game builds these files in one unit with this one (0x710073fc4c to 0x7100755bfc), in this order. Scn::draw inlines ScnDebug::render and Scn::init the ScnDebug constructor; ScnCamUtil
// (0x7100742c24 to 0x7100743708) comes before the ScnDebug block (0x71007437a0 to 0x7100751eb0), which follows every function of this file and ends with ScnDebugUtil (0x7100751cc4); ScnObjCam
// (0x7100751eb0), ScnObj (0x7100753ad4), ScnPoolObj (0x7100753ff8 to 0x71007549e0, constructor, destructors and release; its other functions are first referenced from Scn and sit among its
// functions, and Scn::move inlines ScnPoolObj::update, which the single unit still allows from here), ScnRender (0x7100754c2c to 0x7100754c48, between ScnObj and ScnUtil, with Scn functions on both
// sides) and ScnUtil (0x7100754c4c) come after it. The longest increasing subsequence of the function labels of our assembly output against the game's addresses (240 named functions, aliases
// counted once; a measure of the order, not a proof) is 176 with ScnPoolObj here and 166 with its file included first, before this file's functions.
// clang-format off
#include "scn_cam_util.cpp"
#include "scn_debug.cpp"
#include "scn_debug_util.cpp"
#include "scn_obj_cam.cpp"
#include "scn_obj.cpp"
#include "scn_pool_obj.cpp"
#include "scn_render.cpp"
#include "scn_util.cpp"
// clang-format on

template mm::mtl::PtrSingleton<ml::Scn>::~PtrSingleton();
