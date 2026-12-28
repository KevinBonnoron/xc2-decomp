#include "dr/dr_calc_tex_stream_man.h"

#include <new>
#include <string.h>

#include "dr/dr_calc_stm_list_obj.h"
#include "dr/dr_man.h"
#include "ml/critical_section.h"
#include "ml/dev_graph.h"
#include "ml/ml_mem.h"
#include "ml/work_cpu.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/hash.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "mtl/mem_release.h"
#include "nn/os.h"

namespace ml {

u32 DrCalcTexStreamMan::MEM_4K_ALIGNMENT = 0x1000;

// The game clears the four lists with one memset of 0x50 bytes (value-initialisation). The statement order is the one found to match
// (0x71008b2000): the order of the members merges the two read mode limits (0x2490, 0x2494) into one 64-bit store and the order [0], [1]
// of the counters moves the singleton store.
DrCalcTexStreamMan::DrCalcTexStreamMan() : unknown08(), unknown18(), unknown28(), unknown38() {
  unknown2488 = 0;
  unknown2058[1] = 0;
  unknown2058[0] = 0;
  unknown2064 = 0;
  m_cacherClearMode = 0;
  unknown206c = 0;
  unknown2070 = nullptr;
  unknown2078 = nullptr;
  unknown2490 = 3;
  unknown2494 = 3;
  unknown248c = 0;
}

CriticalSection &DrCalcTexStreamMan::getCriticalSection() {
  static CriticalSection sect;
  return sect;
}

int DrCalcTexStreamMan::getUseMax() const {
  const DrCalcTexStmObj *obj = unknown08.unknown00;
  if (obj != nullptr) {
    int count = 0;
    do {
      count += obj->unknown24 & 1;
      obj = obj->unknown10;
    } while (obj != nullptr);
    return count;
  }
  return 0;
}

int DrCalcTexStreamMan::getFreeMax() const {
  const DrCalcTexStmObj *obj = unknown08.unknown00;
  if (obj != nullptr) {
    int count = 0;
    do {
      count += ~obj->unknown24 & 1;
      obj = obj->unknown10;
    } while (obj != nullptr);
    return count;
  }
  return 0;
}

int DrCalcTexStreamMan::getAllFreeSize() const {
  const DrCalcTexStmObj *obj = unknown08.unknown00;
  if (obj != nullptr) {
    int size = 0;
    do {
      if ((obj->unknown24 & 1) == 0) {
        size += obj->unknown20;
      }
      obj = obj->unknown10;
    } while (obj != nullptr);
    return size;
  }
  return 0;
}

int DrCalcTexStreamMan::getAllUseSize() const {
  const DrCalcTexStmObj *obj = unknown08.unknown00;
  if (obj != nullptr) {
    int size = 0;
    do {
      if ((obj->unknown24 & 1) != 0) {
        size += obj->unknown20;
      }
      obj = obj->unknown10;
    } while (obj != nullptr);
    return size;
  }
  return 0;
}

DrCalcTexStmObj *DrCalcTexStreamMan::getTopAheadFreeObj() {
  DrCalcTexStmObj *obj = unknown08.unknown00;
  while (obj != nullptr && (obj->unknown24 & 1) != 0) {
    obj = obj->unknown10;
  }
  return obj;
}

void DrCalcTexStreamMan::setupMem(int count, u32 size, u32 limit) {
  unknown2078 = mtl::MemManager::allocate(MlMem::getProductMem(), size, 0x1000, false, "no name", 0);
  unknown206c = count;
  u32 objectsSize = count * sizeof(DrCalcTexStmObj);
  DrCalcTexStmObj *objects = static_cast<DrCalcTexStmObj *>(mtl::MemManager::allocate(DrMan::getIns()->unknown18, objectsSize, 0x10, false, "no name", 0));
  unknown2070 = objects;
  unknown2060 = size;
  unknown2064 = limit;
  for (int i = 0; i < count; i++) {
    new (&objects[i]) DrCalcTexStmObj();
  }
  objects[0].unknown18 = static_cast<u8 *>(unknown2078);
  objects[0].unknown20 = size;
  unknown08.unknown004(&objects[0]);
  int rest = count - 1;
  if (rest > 0) {
    DrCalcTexStmObj *object = &objects[1];
    for (int i = 0; i < rest; i++, object++) {
      unknown18.unknown004(object);
    }
  }
  memset(unknown2080, 0, sizeof(unknown2080));
  unknown2480 = 0;
  unknown2484 = 0;
  DevGraph::setMemPoolBuffer(unknown2078, size);
  unknown2498 = WorkCpu::createGroupHandle(1);
  WorkCpu::entryJobThread(unknown2498, jobUpdate, 0xf, this, nullptr, WorkCpu::getSubWorkCPUID(), true, false);
}

void DrCalcTexStreamMan::entryJob() { WorkCpu::wakeup(unknown2498); }

u32 DrCalcTexStreamMan::jobUpdate(void *argument, void *userData) {
  static_cast<DrCalcTexStreamMan *>(argument)->update();
  return 0;
}

void DrCalcTexStreamMan::calcPieceMem(int &pieceCount, u32 &freeSize, u32 &objectCount) {
  pieceCount = 0;
  freeSize = 0;
  objectCount = 0;
  int state = -1;
  for (DrCalcTexStmObj *obj = unknown08.unknown00; obj != nullptr; obj = obj->unknown10) {
    if ((obj->unknown24 & 1) == 0) {
      freeSize += obj->unknown20;
      if (state == 1) {
        pieceCount++;
      }
      state = 0;
    } else {
      if (state == 0) {
        pieceCount++;
      }
      state = 1;
    }
    objectCount++;
  }
}

void DrCalcTexStreamMan::cntMemUpdate() {
  if (m_cacherClearMode & 1) {
    if (unknown2480++ > 0) {
      unknown2480 = 0;
      m_cacherClearMode &= ~1;
      for (int i = 0; i < unknown2484; i++) {
        if (unknown2080[i] != nullptr) {
          clearMemObj(unknown2080[i]);
          unknown2080[i] = nullptr;
        }
      }
      unknown2484 = 0;
    } else {
      int count = 0;
      for (int i = 0; i < unknown2484; i++) {
        if (unknown2080[i] == nullptr) {
          count++;
        } else if ((unknown2080[i]->unknown24 & 2) == 0) {
          clearMemObj(unknown2080[i]);
          unknown2080[i] = nullptr;
          count++;
        }
      }
      if (count == unknown2484) {
        unknown2480 = 0;
        unknown2484 = 0;
        m_cacherClearMode &= ~1;
      }
    }
  }
}

bool DrCalcTexStreamMan::memSeachOptimization(u32 size) {
  bool isFree = false;
  bool isFound = false;
  for (DrCalcTexStmObj *obj = unknown08.unknown00; obj != nullptr; obj = obj->unknown10) {
    if ((obj->unknown24 & 1) == 0) {
      isFree = true;
    } else if (isFree && (obj->unknown24 & 0x30) == 0) {
      unknown2280[unknown2484++] = obj;
      isFound = true;
      if (unknown2484 >= 64) {
        return true;
      }
    }
  }
  return isFound;
}

// Inferred helper: splits the last `size` bytes off a free object (or takes it whole) and marks the result used; original name unknown.
static DrCalcTexStmObj *unknown001(DrCalcTexStreamMan *man, DrCalcTexStmObj *obj, u32 size) {
  // Unsigned: the game adds it to the address with a zero extension (1.0.0: 0x71008b4470, uxtw).
  u32 rest = obj->unknown20 - size;
  if (rest != 0) {
    DrCalcTexStmObj *child = man->unknown18.unknown00;
    if (child == nullptr) {
      return nullptr;
    }
    obj->unknown20 = rest;
    child->unknown20 = size;
    child->unknown18 = obj->unknown18 + rest;
    man->unknown18.unknown001(child);
    child->unknown24 = 0;
    man->unknown08.unknown003(obj, child);
    obj = child;
  } else {
    obj->unknown24 = 0;
  }
  obj->unknown24 |= 1;
  return obj;
}

DrCalcTexStmObj *DrCalcTexStreamMan::createBackwardFreeObj(u32 size) {
  for (DrCalcTexStmObj *obj = unknown08.unknown08; obj != nullptr; obj = obj->unknown08) {
    if ((obj->unknown24 & 1) == 0 && obj->unknown20 >= size) {
      return unknown001(this, obj, size);
    }
  }
  return nullptr;
}

DrCalcTexStmObj *DrCalcTexStreamMan::createAheadFreeObj(u32 size) {
  for (DrCalcTexStmObj *obj = unknown08.unknown00; obj != nullptr; obj = obj->unknown10) {
    if ((obj->unknown24 & 1) == 0 && static_cast<u32>(obj->unknown20) >= size) {
      if (!createSizeFreeObj(obj, size)) {
        return nullptr;
      }
      return obj;
    }
  }
  return nullptr;
}

// The split arm is written first: inlined into copyTempBuff (0x71008b4a34) the game computes the address of `unknown18` (`add x22, x19, #24`) in the
// `rest == 0` arm before the store of `unknown24` (0x71008b4adc); with the empty arm first the store comes before it (the standalone copy is the same).
bool DrCalcTexStreamMan::createSizeFreeObj(DrCalcTexStmObj *object, u32 size) {
  int rest = object->unknown20 - size;
  if (rest != 0) {
    DrCalcTexStmObj *child = unknown18.unknown00;
    if (child == nullptr) {
      return false;
    }
    object->unknown20 = size;
    child->unknown18 = object->unknown18 + size;
    child->unknown20 = rest;
    unknown18.unknown001(child);
    child->unknown24 = 0;
    unknown08.unknown003(object, child);
  } else {
    object->unknown24 = 0;
  }
  object->unknown24 |= 1;
  return true;
}

DrCalcTexStmObj *DrCalcTexStreamMan::createChildObj(DrCalcTexStmObj *parent, u32 size) {
  if (static_cast<u32>(parent->unknown20) < size) {
    return nullptr;
  }
  DrCalcTexStmObj *child = unknown18.unknown00;
  if (child == nullptr) {
    return nullptr;
  }
  unknown18.unknown001(child);
  int parentSize = parent->unknown20;
  parent->unknown20 = size;
  child->unknown20 = parentSize - size;
  child->unknown18 = parent->unknown18 + size;
  child->unknown24 = 1;
  unknown08.unknown003(parent, child);
  return child;
}

void DrCalcTexStreamMan::changeListAndCopyMemObj(DrCalcTexStmObj *first, DrCalcTexStmObj *second) {
  memcpy(first->unknown18, second->unknown18, second->unknown20);
  nn::os::FlushDataCache(first->unknown18, second->unknown20);
  u8 *address = first->unknown18;
  first->unknown18 = second->unknown18;
  second->unknown18 = address;
  u32 size = first->unknown20;
  first->unknown20 = second->unknown20;
  second->unknown20 = size;
  unknown08.changeList(first, second);
}

// 1.0.0: 0x71008b4bc4 (85 instructions); createBackwardFreeObj inlined.
DrCalcTexStmObj *DrCalcTexStreamMan::copyMemObj(DrCalcTexStmObj *object) {
  DrCalcTexStmObj *copy = createBackwardFreeObj(object->unknown20);
  if (copy == nullptr) {
    return nullptr;
  }
  changeListAndCopyMemObj(copy, object);
  return copy;
}

// 1.0.0: 0x71008b4a34 (100 instructions). The first free object (getTopAheadFreeObj, inlined) is used when it is big enough, split by createSizeFreeObj
// (a failure returns nullptr, there is no copyMemObj fallback) and swapped with the object by changeListAndCopyMemObj; otherwise copyMemObj. The flags of
// the old object are read once: `unknown24 | 0x10` is stored before the test of bit 1.
DrCalcTexStmObj *DrCalcTexStreamMan::copyTempBuff(DrCalcTexStmObj *object) {
  DrCalcTexStmObj *copy = getTopAheadFreeObj();
  if (copy != nullptr && static_cast<u32>(copy->unknown20) >= static_cast<u32>(object->unknown20)) {
    if (!createSizeFreeObj(copy, object->unknown20)) {
      return nullptr;
    }
    changeListAndCopyMemObj(copy, object);
  } else {
    copy = copyMemObj(object);
    if (copy == nullptr) {
      return nullptr;
    }
  }
  u32 flags = object->unknown24;
  object->unknown24 = flags | 0x10;
  if (flags & 2) {
    copy->unknown24 |= 2;
  }
  return copy;
}

// 1.0.0: 0x71008b4260 (113 instructions); both searches inlined.
DrCalcTexStmObj *DrCalcTexStreamMan::createReadFreeObj(u32 size) {
  if (m_cacherClearMode & 1) {
    return createBackwardFreeObj(size);
  }
  return createAheadFreeObj(size);
}

// 1.0.0: 0x71008b45e8 (59 instructions). Searches from the end: a used object without the 0x400 flag ends the search and so does a free one that is too small;
// the object is split from its tail end by unknown001, like createBackwardFreeObj does.
DrCalcTexStmObj *DrCalcTexStreamMan::createSizeModeFreeObj(u32 size) {
  for (DrCalcTexStmObj *obj = unknown08.unknown08; obj != nullptr; obj = obj->unknown08) {
    if ((obj->unknown24 & 1) == 0) {
      if (obj->unknown20 < size) {
        return nullptr;
      }
      return unknown001(this, obj, size);
    }
    if ((obj->unknown24 & 0x400) == 0) {
      return nullptr;
    }
  }
  return nullptr;
}

void DrCalcTexStreamMan::changeListAndMoveMemObj(DrCalcTexStmObj *object) {
  DrCalcTexStmObj *prev = object->unknown08;
  memmove(prev->unknown18, object->unknown18, object->unknown20);
  nn::os::FlushDataCache(prev->unknown18, object->unknown20);
  u8 *address = prev->unknown18;
  prev->unknown18 = address + object->unknown20;
  object->unknown18 = address;
  unknown08.changeList(prev, object);
  object->unknown24 |= 0x10;
}

// 1.0.0: 0x71008b47dc (79 instructions). Merges the object with a free neighbour before it (it becomes the object) and then with a free one after it. The
// sums load the neighbour first (`prev->unknown20 + object->unknown20`, `next->unknown20 + object->unknown20`: a product or sum of loads is ordered by the program order of its
// loads), and the unlink of DrResChankList (the link pair of the object) keeps the pre-indexed pair address out of the entry load of the previous object.
void DrCalcTexStreamMan::clearMemObj(DrCalcTexStmObj *object) {
  DrCalcTexStmObj *prev = object->unknown08;
  object->unknown24 = 0;
  if (prev != nullptr && (prev->unknown24 & 1) == 0) {
    prev->unknown20 = prev->unknown20 + object->unknown20;
    unknown08.unknown001(object);
    unknown18.unknown004(object);
    object = prev;
  }
  DrCalcTexStmObj *next = object->unknown10;
  if (next != nullptr && (next->unknown24 & 1) == 0) {
    object->unknown20 = next->unknown20 + object->unknown20;
    unknown08.unknown001(next);
    next->unknown24 = 0;
    unknown18.unknown004(next);
  }
}

void DrCalcTexStreamMan::releaseFreeObj(DrCalcTexStmObj *&object) {
  if (object != nullptr) {
    clearMemObj(object);
    object = nullptr;
  }
}

void DrCalcTexStreamMan::jobWait() { WorkCpu::sync(unknown2498, WKCPU_SYNC_UNKNOWN_0, CPUID_UNKNOWN_0); }

// 1.0.0: 0x71008b24a8 (47 instructions); stateUpdate is inlined.
void DrCalcTexStreamMan::update() {
  calcUpdateList();
  stateUpdate();
  calcMemOptimization();
  afterUpdate();
}

// 1.0.0: 0x71008b257c (145 instructions). Loop forms that matter (measured, docs/lessons.md "for_each form"): the loops are `while` loops over a pointer declared
// before them, a `for (T *obj = ...;;)` leaves the empty for.cond.cleanup block of the loop variable and the exit block ends up ahead of the loop, so early Tail
// Duplication copies the latch into the update arm (the game keeps one shared latch); the entry list is emptied by value-initialisation, as DrMan does, which
// is one memset of the entry: two member stores make GVN insert a PRE phi for the address of the last member (hoisted by the loop) and the stores stop merging.
void DrCalcTexStreamMan::calcUpdateList() {
  CS cs(getCriticalSection());
  DrCalcStmListObj *obj = unknown38[DrMan::s_nDblIdx].unknown00;
  while (obj != nullptr) {
    DrCalcStmListObj *next = obj->unknown10;
    unknown38[DrMan::s_nDblIdx].unknown001(obj);
    unknown28.unknown004(obj);
    obj = next;
  }
  unknown38[DrMan::s_nDblIdx] = DrResChankList<DrCalcStmListObj>();
  obj = unknown28.unknown00;
  while (obj != nullptr) {
    if (obj->unknown80 & 2) {
      DrCalcStmListObj *next = obj->unknown10;
      unknown28.unknown001(obj);
      delete obj;
      obj = next;
    } else {
      obj->updateHeaderInfo();
      obj = obj->unknown10;
    }
  }
}

// 1.0.0: 0x71008b27c0 (42 instructions); the store order is the one measured to match (0x2488 first: the other five orders give 10 to 23 differing lines). The call of
// DrCalcStmListObj::update is inlined; its statement order (mode, unknownc8, flag, table) gives the game's index/mask registers in this loop and in update() itself.
void DrCalcTexStreamMan::stateUpdate() {
  unknown2488 = 0;
  unknown2494 = unknown2490;
  unknown2490 = 3;
  for (DrCalcStmListObj *list = unknown28.unknown00; list != nullptr; list = list->unknown10) {
    list->update();
  }
}

void DrCalcTexStreamMan::callHlvTexOptimization() { unknown248c = 0xa0; }

void DrCalcTexStreamMan::callOptimization(u32 value) { unknown2488 += value; }

void DrCalcTexStreamMan::callReadStopMode() {
  m_cacherClearMode |= 0x20;
  unknown248c = 0xa0;
  unknown248e = 0x000a;
}

bool DrCalcTexStreamMan::callReadType(DrTxtmType type) {
  if (unknown2490 < type) {
    return false;
  }
  unknown2490 = type;
  return type <= unknown2494;
}

// 0x71008b2868. calcPieceMem, memSeachOptimization and memTempCopy are inlined (the loops at 0x71008b28a0, 0x71008b29dc and 0x71008b2a68). `poolSize` and `limit` are read before the ratio: the game
// loads 0x2060 (ldr w12 at 0x71008b2900) ahead of the `lsr` of the free size and 0x2064 (ldr w20 at 0x71008b2908) before the first `ucvtf`; without the locals clang schedules both loads behind
// the first `ucvtf` (measured, first difference at 0x71008b2900). The read mode is decremented in the member (`sub; sxth; csel` at 0x71008b28ec): a local `s16 readMode = unknown248c - 1`
// is lowered to `lsl; sub; lsr`. One result variable: the game's returns share one epilogue that follows the two return stubs (0x71008b29ac), and the search result is negated into it
// (`eor w22, w11, #1` at 0x71008b2a30); separate `return` statements put the epilogue behind the loops.
bool DrCalcTexStreamMan::calcMemOptimization() {
  cntMemUpdate();
  int pieceCount;
  u32 freeSize;
  u32 objectCount;
  calcPieceMem(pieceCount, freeSize, objectCount);
  unknown248c--;
  if (unknown248c < 1) {
    unknown248c = 0;
  }
  u32 poolSize = unknown2060;
  u32 limit = unknown2064;
  f32 ratio = 1.0f - static_cast<f32>(freeSize >> 12) / static_cast<f32>(poolSize >> 12);
  if (ratio >= 0.85f) {
    m_cacherClearMode |= 8;
  } else if (unknown248c > 0 || ratio >= 0.7f) {
    m_cacherClearMode |= 4;
  } else {
    m_cacherClearMode &= ~4;
  }
  if (unknown2488 != 0) {
    m_cacherClearMode |= 2;
  } else {
    m_cacherClearMode &= ~2;
  }
  bool result = false;
  if (!(m_cacherClearMode & 1)) {
    if (pieceCount < 2 && !(m_cacherClearMode & 2)) {
      result = true;
    } else {
      unknown2484 = 0;
      bool found = memSeachOptimization(limit);
      result = !found;
      if (found) {
        result = memTempCopy(limit);
      }
    }
  }
  return result;
}

// 0x71008b2ac4. The last loop (0x71008b2bd8) is `!(flags & 2) && count < 0x200` in this order: SimplifyCFG merges the two tests into one `and` whose operands Reassociate sorts count
// first, the flags load stays in that block and SelectionDAGBuilder splits the `and` into `cmp #511; b.hi`, then `ldr w12; tbnz` (0x71008b2be0), a full width load that SelectionDAG
// cannot narrow. Written `count < 0x200 && !(flags & 2)` the load is sunk into the second test and narrowed to `ldrb` (measured). `index` and `entries` are the game's ldrsw
// (0x71008b2bc8) and table base (0x71008b2bd4) before the loop; `unknown58[DrMan::s_nDblIdx][count++]` in the loop is 90 instructions. The budget test is the or of `unknown2488 == 0`
// and `unknown04 <= 0` (`cmp #1; b.lt`, 0x71008b2b28): with `unknown2488 != 0 && unknown04 > 0` the compare is `cmp #0; b.le`.
void DrCalcTexStreamMan::afterUpdate() {
  DrStmListAfterArg arg;
  arg.unknown00 = false;
  arg.unknown01 = false;
  arg.unknown04 = 0;
  if (m_cacherClearMode & 2) {
    arg.unknown01 = true;
    arg.unknown04 = unknown2488;
  }
  for (DrCalcStmListObj *list = unknown28.unknown00; list != nullptr; list = list->unknown10) {
    list->afterUpdate(arg);
  }
  if (unknown2488 == 0 || arg.unknown04 <= 0) {
  } else {
    arg.unknown04 = unknown2488;
    for (DrCalcStmListObj *list = unknown28.unknown00; list != nullptr; list = list->unknown10) {
      list->callUpdate(arg);
    }
  }
  u32 count = 0;
  s32 index = DrMan::s_nDblIdx;
  DrCalcStmListObj **entries = unknown58[index];
  for (DrCalcStmListObj *list = unknown28.unknown00; list != nullptr; list = list->unknown10) {
    if (!(list->unknown80 & 2) && count < 0x200) {
      entries[count++] = list;
    }
  }
  unknown2058[index] = count;
}

void DrCalcTexStreamMan::apiUpdate() {
  u32 count = unknown2058[DrMan::s_nDblStockIdx];
  DrCalcStmListObj **list = unknown58[DrMan::s_nDblStockIdx];
  for (u32 i = 0; i < count; i++) {
    list[i]->apiUpdate();
  }
  unknown2058[DrMan::s_nDblStockIdx] = 0;
}

DrCalcTexStreamMan::~DrCalcTexStreamMan() { release(); }

void DrCalcTexStreamMan::release() {
  if (unknown2078 != nullptr) {
    jobWait();
    WorkCpu::releaseGroupHandle(unknown2498);
    for (int i = 0; i < 2; i++) {
      unknown38[i].unknown005();
    }
    unknown28.unknown005();
    for (u32 i = 0; i < unknown206c; i++) {
      unknown2070[i].~DrCalcTexStmObj();
    }
    unknown206c = 0;
    MTL_SAFE_FREE(unknown2070);
    unknown18.unknown00 = nullptr;
    unknown18.unknown08 = nullptr;
    unknown08.unknown00 = nullptr;
    unknown08.unknown08 = nullptr;
    DevGraph::releaseMemPoolBuffer(unknown2078);
    MTL_SAFE_FREE(unknown2078);
  }
  m_cacherClearMode = 0;
}

bool DrCalcTexStreamMan::memTempCopy(u32 size) {
  s32 count = unknown2484;
  unknown2480 = 0;
  unknown2484 = 0;
  bool isEmpty = true;
  u32 copySize = 0;
  for (s32 i = 0; i < count; i++) {
    unknown2080[unknown2484] = copyTempBuff(unknown2280[i]);
    if (unknown2080[unknown2484] != nullptr) {
      isEmpty = false;
      copySize += unknown2080[unknown2484]->unknown20;
      m_cacherClearMode |= 1;
      unknown2484++;
      if (size < copySize) {
        return false;
      }
    }
  }
  return isEmpty;
}

DrCalcStmListObj *DrCalcTexStreamMan::checkTexStmListObj(const char *path, u32 hash) {
  DrCalcStmListObj *heads[3] = {unknown28.unknown00, unknown38[DrMan::s_nDblStockIdx].unknown00, unknown38[DrMan::s_nDblIdx].unknown00};
  DrCalcStmListObj *list;
  if (!(m_cacherClearMode & FLAG_UNKNOWN_4)) {
    for (int i = 0; i < 3; i++) {
      for (list = heads[i]; list != nullptr; list = list->unknown10) {
        if (!(list->unknown80 & 0x10000002) && list->unknown1d8 == hash && strcmp(list->unknownd4.c_str(), path) == 0) {
          list->unknowna6++;
          return list;
        }
      }
    }
  } else {
    for (int i = 0; i < 3; i++) {
      for (list = heads[i]; list != nullptr; list = list->unknown10) {
        if (!(list->unknown80 & 0x10010002)) {
          s16 count = list->unknowna6;
          if (count != 0 && list->unknown1d8 == hash && strcmp(list->unknownd4.c_str(), path) == 0) {
            list->unknowna6 = count + 1;
            return list;
          }
        }
      }
    }
  }
  return nullptr;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: whether a path starts at a root or with a drive letter. The only user is createTexStmListObj(const char *, const u8 *) (0x71008b2f14, 200 instructions). With the two tests written in the
// condition, joined by || or &&, swapped arms or a helper that takes the pointer, the absolute arm is placed before the relative one (three wrong branch targets); the game's order needs the two
// characters passed by value, so that both are read before the test.
static inline bool isRootedPath(char first, char second) { return first == '/' || second == ':'; }

DrCalcStmListObj *DrCalcTexStreamMan::createTexStmListObj(const char *path, const u8 *header) {
  CS cs(getCriticalSection());
  DrCalcStmListObj *list;
  if (path[0] != '\0' && !isRootedPath(path[0], path[1])) {
    mm::mtl::FixStr<256> name;
    name = "/";
    name += path;
    u32 hash = mm::mtl::hashStrCrc(name.c_str());
    list = checkTexStmListObj(name.c_str(), hash);
    if (list == nullptr) {
      list = new (DrMan::get()->unknown18) DrCalcStmListObj(name.c_str(), header, hash);
      list->unknowna6++;
      unknown38[DrMan::s_nDblStockIdx].unknown004(list);
    } else if (list->unknown80 & 0x2000) {
      list->setupInfo(header, true);
      list->unknown80 &= 0xffff9fff;
    }
  } else {
    u32 hash = mm::mtl::hashStrCrc(path);
    list = checkTexStmListObj(path, hash);
    if (list == nullptr) {
      list = new (DrMan::get()->unknown18) DrCalcStmListObj(path, header, hash);
      list->unknowna6++;
      unknown38[DrMan::s_nDblStockIdx].unknown004(list);
    } else if (list->unknown80 & 0x2000) {
      list->setupInfo(header, true);
      list->unknown80 &= 0xffff9fff;
    }
  }
  return list;
}

DrCalcStmListObj *DrCalcTexStreamMan::createBufferListObj(u32 size) {
  CS cs(getCriticalSection());
  DrCalcStmListObj *list = new (DrMan::get()->unknown18) DrCalcStmListObj(size);
  list->unknowna6++;
  unknown38[DrMan::s_nDblStockIdx].unknown004(list);
  return list;
}

DrCalcTexStmObj::DrCalcTexStmObj() : unknown199<DrCalcTexStmObj>(), unknown18(nullptr), unknown20(0), unknown24(0), unknown28(0) {}

} // namespace ml

// The game compiles DrCalcStmWork and DrCalcStmListObj in this unit (their functions are interleaved with the DrCalcTexStreamMan ones from 0x71008b2c8c on):
// release inlines DrCalcTexStreamMan::getCriticalSection and the destructor inlines releaseFreeObj and DrCalcStmWork::workRelease.
// In the order of their last functions: DrCalcStmWork ends at 0x71008b5280 (getTexObj), DrCalcStmListObj at 0x71008b7eb4 (OnFileEvent).
// clang-format off
#include "dr_calc_stm_work.cpp"
#include "dr_calc_stm_list_obj.cpp"
// The clip work base class (0x71008b7f18 to 0x71008b7f3c) comes after the last list object function, before the deferred destructor of DrCalcTexStmObj
// (0x71008b7f44).
#include "dr_calc_clip_work.cpp"
// clang-format on

template mm::mtl::PtrSingleton<ml::DrCalcTexStreamMan>::~PtrSingleton();
template void ml::DrResChankList<ml::DrCalcTexStmObj>::changeList(ml::DrCalcTexStmObj *first, ml::DrCalcTexStmObj *second);
