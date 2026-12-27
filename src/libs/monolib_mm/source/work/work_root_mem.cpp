#include <stdlib.h>

#include "ml/imem_manager_finalize.h"
#include "ml/ml_mem.h"
#include "ml/work_root.h"
#include "mm_mtl/fixed_vector.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "types.h"

namespace ml {

namespace _wrootm {

const char *s_szMemProduct = "MLSYSHANDLE";
const char *s_szMemDebug = "MLDEBHANDLE";
const char *s_szMemGraphic = "MLGRAHANDLE";
const char *s_szMemTemp = "TEMP";
const char *s_szWorkStateMem = "WorkStateSystem";
const char *s_szWorkStateMemD = "WorkStateDebug";

mtl::ALLOC_HANDLE s_hMemFG;
mtl::ALLOC_HANDLE s_hMemTEMP;
mtl::ALLOC_HANDLE s_hStateMem;
mtl::ALLOC_HANDLE s_hStateMemDebug;
mm::mtl::FixedVector<IMemManagerFinalize *, 32> g_FinalizeCallback;

} // namespace _wrootm

void WorkRootMem::finalize() {
  for (u32 i = 0; i < _wrootm::g_FinalizeCallback.size(); i++) {
    IMemManagerFinalize *callback = *_wrootm::g_FinalizeCallback.at(i);
    if (callback != nullptr) {
      callback->notifyFinalize();
    }
  }
  _wrootm::g_FinalizeCallback.clear();
  if (_wrootm::s_hStateMemDebug.isValid()) {
    mtl::MemManager::erase(_wrootm::s_hStateMemDebug);
    _wrootm::s_hStateMemDebug = mtl::ALLOC_HANDLE();
  }
  if (_wrootm::s_hStateMem.isValid()) {
    mtl::MemManager::erase(_wrootm::s_hStateMem);
    _wrootm::s_hStateMem = mtl::ALLOC_HANDLE();
  }
  if (_wrootm::s_hMemTEMP.isValid()) {
    mtl::MemManager::erase(_wrootm::s_hMemTEMP);
    _wrootm::s_hMemTEMP = mtl::ALLOC_HANDLE();
  }
  if (MlMem::getDebugMem().isValid()) {
    mtl::MemManager::erase(MlMem::getDebugMem());
    MlMem::getDebugMem() = mtl::ALLOC_HANDLE();
  }
  if (MlMem::getGraphicMem().isValid()) {
    mtl::MemManager::erase(MlMem::getGraphicMem());
    MlMem::getGraphicMem() = mtl::ALLOC_HANDLE();
  }
  if (MlMem::getProductMem().isValid()) {
    mtl::MemManager::erase(MlMem::getProductMem());
    MlMem::getProductMem() = mtl::ALLOC_HANDLE();
  }
  free(WorkRoot::getParam()->unknown08);
}

bool WorkRootMem::initialize(const WorkRootParam *param) {
  WorkRoot::getParam()->unknown08 = malloc(WorkRoot::getParam()->unknown10 + WorkRoot::getParam()->unknown20);
  if (WorkRoot::getParam()->unknown30 != 0) {
    WorkRoot::getParam()->unknown28 = malloc(WorkRoot::getParam()->unknown30);
  }
  if (WorkRoot::getParam()->unknown20 != 0) {
    // An integer sum: the game has the size first (`add x19, x8, x19` at 0x710078b7a8), and every pointer form puts the base first.
    WorkRoot::getParam()->unknown18 = reinterpret_cast<void *>(reinterpret_cast<size_t>(WorkRoot::getParam()->unknown08) + WorkRoot::getParam()->unknown10);
  }
  bool result = false;
  if (WorkRoot::getParam()->unknown08 != nullptr && (WorkRoot::getParam()->unknown20 == 0 || WorkRoot::getParam()->unknown18 != nullptr)) {
    MlMem::setProductMem(mtl::MemManager::create(WorkRoot::getParam()->unknown08, WorkRoot::getParam()->unknown10, _wrootm::s_szMemProduct, true));
    if (WorkRoot::getParam()->unknown30 != 0) {
      MlMem::setGraphicMem(mtl::MemManager::create(WorkRoot::getParam()->unknown28, WorkRoot::getParam()->unknown30, _wrootm::s_szMemGraphic, true));
    }
    if (WorkRoot::getParam()->unknown20 != 0) {
      MlMem::setDebugMem(mtl::MemManager::create(WorkRoot::getParam()->unknown18, WorkRoot::getParam()->unknown20, _wrootm::s_szMemDebug, true));
    }
    // The scope ends the handle's lifetime, so that its stack slot is used again.
    {
      mtl::ALLOC_HANDLE parent = WorkRoot::getParam()->unknown38 >= 0 ? MlMem::getProductMem() : MlMem::getDebugMem();
      result = true;
      _wrootm::s_hMemTEMP = mtl::MemManager::create(parent, abs(WorkRoot::getParam()->unknown38), _wrootm::s_szMemTemp, true, "no name", 0);
    }
    mtl::MemManager::setHaltAlloc(_wrootm::s_hMemTEMP, false);
    mtl::MemManager::setLogAlloc(_wrootm::s_hMemTEMP, false);
    mtl::MemManager::setWarnAlloc(_wrootm::s_hMemTEMP, false);
    _wrootm::s_hStateMem = mtl::MemManager::create(MlMem::getProductMem(), 0x11ffe0, _wrootm::s_szWorkStateMem, true, "no name", 0);
    _wrootm::s_hStateMemDebug = mtl::MemManager::create(MlMem::getDebugMem(), WorkRoot::isProductMem() ? 0x11ffe0 : 0x47ff80, _wrootm::s_szWorkStateMemD, true, "no name", 0);
    if (_wrootm::g_FinalizeCallback.size() != 0) {
      result = true;
      _wrootm::g_FinalizeCallback.clear();
    }
  }
  return result;
}

IMemManagerFinalize::IMemManagerFinalize() { _wrootm::g_FinalizeCallback.push_back(this); }

void IMemManagerFinalize::notifyFinalize() {}

mtl::ALLOC_HANDLE WorkRootMem::getMemFG() { return _wrootm::s_hMemFG; }

mtl::ALLOC_HANDLE WorkRootMem::getMemTMP() { return _wrootm::s_hMemTEMP; }

mtl::ALLOC_HANDLE WorkRootMem::getMemState() { return _wrootm::s_hStateMem; }

mtl::ALLOC_HANDLE WorkRootMem::getMemStateDebug() { return _wrootm::s_hStateMemDebug; }

} // namespace ml
