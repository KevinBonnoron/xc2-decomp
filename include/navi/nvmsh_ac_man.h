#pragma once
#include <stddef.h>

#include "types.h"

namespace mtl {
class ALLOC_HANDLE;
} // namespace mtl

namespace navi {

class NvmshAcObjBase;
class NvmshAcObjBaseGbl;
class NvmshManager;
class NvmshResMan;

// Intrusive list of navigation mesh agent objects.
template <typename T> class TNaviListMan {
public:
  T *unknown00; // Inferred role: head; original member name unknown.
  T *unknown08; // Inferred role: tail; original member name unknown.

  TNaviListMan() : unknown00(nullptr), unknown08(nullptr) {}
};

static_assert(offsetof(TNaviListMan<NvmshAcObjBase>, unknown00) == 0x00, "");
static_assert(offsetof(TNaviListMan<NvmshAcObjBase>, unknown08) == 0x08, "");
static_assert(sizeof(TNaviListMan<NvmshAcObjBase>) == 0x10, "");

// Owns, updates and releases the navigation mesh agent objects.
class NvmshAcMan {
public:
  NvmshAcMan(NvmshManager *manager, NvmshResMan *resMan, mtl::ALLOC_HANDLE handle);
  ~NvmshAcMan();
  void tail();
  void beginUpdate();
  void addUpdate();
  void objectUpdate(NvmshResMan *resMan);
  void releaseObj(NvmshAcObjBase *object);
  void releaseList(TNaviListMan<NvmshAcObjBase> &list);
  void releaseAll();
  void update(NvmshResMan *resMan);
  NvmshAcObjBase *createObj(mtl::ALLOC_HANDLE handle, NvmshResMan *resMan);

  NvmshManager *unknown00;                    // Inferred role: owning manager; original member name unknown.
  NvmshAcObjBase *unknown08[256];             // Inferred role: the preallocated agent objects; original member name unknown.
  TNaviListMan<NvmshAcObjBase> unknown808;    // Inferred role: update list; original member name unknown.
  TNaviListMan<NvmshAcObjBase> unknown818[2]; // Inferred role: lists moved into unknown808 by addUpdate, indexed by unknown840; original member name unknown.
  u8 *unknown838;                             // Inferred role: allocation holding the agent objects of unknown08; original member name unknown.
  s16 unknown840;                             // Inferred role: index of unknown818, inverse of unknown842, set by beginUpdate; original member name unknown.
  s16 unknown842;                             // Inferred role: flipped by tail; original member name unknown.
  u8 _844[4];
  NvmshAcObjBaseGbl *unknown848; // Inferred role: global agent object; original member name unknown.
};

static_assert(offsetof(NvmshAcMan, unknown08) == 0x08, "");
static_assert(offsetof(NvmshAcMan, unknown808) == 0x808, "");
static_assert(offsetof(NvmshAcMan, unknown818) == 0x818, "");
static_assert(offsetof(NvmshAcMan, unknown838) == 0x838, "");
static_assert(offsetof(NvmshAcMan, unknown840) == 0x840, "");
static_assert(offsetof(NvmshAcMan, unknown842) == 0x842, "");
static_assert(offsetof(NvmshAcMan, unknown848) == 0x848, "");
static_assert(sizeof(NvmshAcMan) == 0x850, "");

} // namespace navi
