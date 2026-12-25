#include "navi/nvmsh_ac_man.h"

#include <new>

#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "navi/nvmsh_ac_obj_base.h"
#include "navi/nvmsh_res_man.h"

namespace navi {

// Inferred helper: appends an object to the tail of a list; original name unknown.
static inline void unknown022(TNaviListMan<NvmshAcObjBase> &list, NvmshAcObjBase *object) {
  if (list.unknown08 != nullptr) {
    list.unknown08->unknown20 = object;
    object->unknown18 = list.unknown08;
    list.unknown08 = object;
  } else {
    list.unknown00 = object;
    list.unknown08 = object;
    object->unknown18 = nullptr;
  }
  object->unknown20 = nullptr;
}

NvmshAcMan::NvmshAcMan(NvmshManager *manager, NvmshResMan *resMan, mtl::ALLOC_HANDLE handle) : unknown00(manager), unknown838(nullptr), unknown840(0), unknown842(1), unknown848(nullptr) {
  for (int i = 0; i < 2; i++) {
    unknown818[i].unknown00 = nullptr;
    unknown818[i].unknown08 = nullptr;
  }
  unknown848 = new (handle) NvmshAcObjBaseGbl;
  unknown838 = static_cast<u8 *>(mtl::MemManager::allocate(handle, sizeof(NvmshAcObjBaseDef) * 256, 0x10, false, "no name", 0));
  int count = resMan->unknown16e4;
  int size = count * sizeof(int);
  int offset = 0;
  for (int i = 0; i < 256; i++) {
    NvmshAcObjBaseDef *object = new (unknown838 + offset) NvmshAcObjBaseDef;
    object->setRootListBuff(resMan->unknown16d8 + size * i, size);
    unknown08[i] = object;
    offset += sizeof(NvmshAcObjBaseDef);
  }
  unknown848->setRootListBuff(resMan->unknown16d8 + size * 256, size);
}

NvmshAcMan::~NvmshAcMan() {
  for (int i = 0; i < 256; i++) {
    unknown08[i]->~NvmshAcObjBase();
  }

  if (unknown848 != nullptr) {
    delete unknown848;
    unknown848 = nullptr;
  }

  if (unknown838 != nullptr) {
    mtl::MemManager::deallocate(unknown838, 0, false);
    unknown838 = nullptr;
  }
}

NvmshAcObjBase *NvmshAcMan::createObj(mtl::ALLOC_HANDLE handle, NvmshResMan *resMan) {
  for (int i = 0; i < 256; i++) {
    NvmshAcObjBase *object = unknown08[i];
    if ((object->unknown10 & 1) == 0) {
      object->workReset();
      object->unknown10 = 0x19;
      unknown022(unknown818[unknown842], object);
      return unknown08[i];
    }
  }

  return nullptr;
}

void NvmshAcMan::tail() { unknown842 = unknown842 == 0; }

void NvmshAcMan::beginUpdate() { unknown840 = unknown842 == 0; }

void NvmshAcMan::releaseObj(NvmshAcObjBase *object) { object->unknown65 |= 1; }

void NvmshAcMan::releaseList(TNaviListMan<NvmshAcObjBase> &list) {
  for (NvmshAcObjBase *object = list.unknown00; object != nullptr; object = object->unknown20) {
    object->workReset();
  }

  list.unknown00 = nullptr;
  list.unknown08 = nullptr;
}

void NvmshAcMan::releaseAll() {
  releaseList(unknown808);
  releaseList(unknown818[0]);
  releaseList(unknown818[1]);
}

void NvmshAcMan::addUpdate() {
  NvmshAcObjBase *object = unknown818[unknown840].unknown00;
  while (object != nullptr) {
    NvmshAcObjBase *next = object->unknown20;
    unknown022(unknown808, object);
    object = next;
  }

  unknown818[unknown840].unknown00 = nullptr;
  unknown818[unknown840].unknown08 = nullptr;
}

void NvmshAcMan::objectUpdate(NvmshResMan *resMan) {
  NvmshAcObjBase *object = unknown808.unknown00;
  if ((resMan->unknown16a4 & 4) != 0) {
    if (object == nullptr) {
      return;
    }

    do {
      object->resetCache();
      object = object->unknown20;
    } while (object != nullptr);
    object = unknown808.unknown00;
  }

  if (object != nullptr) {
    bool flag = true;
    int count = 0;
    do {
      bool changed = false;
      NvmshAcObjBase *next;
      if (!object->update(changed, resMan, flag)) {
        bool below = count < 23;
        if (changed) {
          count++;
          flag = flag & below;
        }
        next = object->unknown20;
      } else {
        NvmshAcObjBase *previous = object->unknown18;
        next = object->unknown20;
        if (previous == nullptr) {
          if (next == nullptr) {
            unknown808.unknown00 = nullptr;
            unknown808.unknown08 = nullptr;
          } else {
            unknown808.unknown00 = next;
            next->unknown18 = nullptr;
          }
        } else if (next == nullptr) {
          unknown808.unknown08 = previous;
          previous->unknown20 = nullptr;
        } else {
          previous->unknown20 = next;
          object->unknown20->unknown18 = object->unknown18;
        }
        object->unknown18 = nullptr;
        object->unknown20 = nullptr;
        object->workReset();
      }
      object = next;
    } while (object != nullptr);
  }
}

void NvmshAcMan::update(NvmshResMan *resMan) {
  beginUpdate();
  addUpdate();
  objectUpdate(resMan);
}

} // namespace navi

// The game builds this file in the same unit, after this one (0x71008e9054 to 0x71008ee654): its setRootListBuff (0x71008e8b70) and workReset (0x71008e8d30) sit in the NvmshAcMan block
// (0x71008e8b80 to 0x71008e9054).
#include "nvmsh_ac_obj_base.cpp"
