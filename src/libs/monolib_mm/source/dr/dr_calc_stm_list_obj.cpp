#include "dr/dr_calc_stm_list_obj.h"

#include <sched.h>
#include <string.h>

#include "dr/dr_calc_tex_stream_man.h"
#include "dr/dr_man.h"
#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "ml/critical_section.h"
#include "ml/dev_file_th.h"
#include "mm_mtl/hash.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "mtl/mem_release.h"
#include "nn/os.h"

namespace ml {

// 0x71008b5290. The name is copied by a FixStr<256> at 0xd4 (cleared at 0x71008b52d8, its null assertion at 0x71008b52f8, its length stored at 0x1d4),
// the hash is stored at 0x1d8 (0x71008b5334) and setupInfo(header, false) is the tail call at 0x71008b5394.
DrCalcStmListObj::DrCalcStmListObj(const char *name, const u8 *header, u32 hash) : unknown199<DrCalcStmListObj>() {
  unknownd4 = name;
  unknown1d8 = hash;
  initInfo();
  setupInfo(header, false);
}

// Inferred role: header of a tex stream file; the meaning of the words depends on the version (word 0 is 0x1001 for the new one); original type name
// unknown.
struct unknown772 {
  u32 unknown00;
  u32 unknown04;
  u32 unknown08;
  u32 unknown0c;
  s32 unknown10;
  u32 unknown14;
  u32 unknown18;
  u32 unknown1c;
  u32 unknown20;
  u32 unknown24;
  u32 unknown28;
  u32 unknown2c;
  u32 unknown30;
};

// Inferred role: object entry of a new version header; original type name unknown.
struct unknown773 {
  u32 unknown00;
  u32 unknown04;
  u16 unknown08;
  u8 unknown0a;
  u8 _0b[0x14 - 0x0b];
};

// Inferred role: range entry of a new version header; original type name unknown.
struct unknown774 {
  u32 _00;
  u32 unknown04;
  u32 unknown08;
};

// Inferred role: table of an old version header; original type name unknown.
struct unknown775 {
  u32 unknown00; // Inferred role: entry count.
  u32 unknown04; // Inferred role: entry table offset.
};

// Inferred role: object entry of an old version header; original type name unknown.
struct unknown776 {
  u8 _00[8];
  u32 unknown08;
  u8 _0c[4];
};

// Inferred role: releases the memory block of the tables; original name unknown.
static inline void unknown779(DrCalcStmListObj *list) { MTL_SAFE_FREE(list->unknown20); }

// Inferred role: allocates the memory block of the tables; original name unknown. A `size_t` argument cast to `u32` here: the game keeps the 64 bit
// size computation of the new version header and masks it for the call (0x71008b5720).
static inline void unknown778(DrCalcStmListObj *list, size_t size) { list->unknown20 = mtl::MemManager::allocate(DrMan::getIns()->unknown18, static_cast<u32>(size), 0x10, false, "no name", 0); }

// Inferred role: clears state flags of the tex stream objects of all entries; original name unknown.
static inline void unknown777(DrCalcStmListObj *list, u32 flags) {
  for (int i = 0; i < list->unknowna0; i++) {
    if (list->unknown28[i] != nullptr) {
      list->unknown28[i]->unknown24 &= ~flags;
    }
  }
}

// Inferred role: sets bit 1 and clears bit 6 of the flags of the object of an entry; original name unknown.
static inline void unknown780(DrCalcStmListObj *list, u32 i) {
  if (list->unknown28[i] != nullptr) {
    list->unknown28[i]->unknown24 |= 2;
    list->unknown28[i]->unknown24 &= ~0x40;
  }
}

// Inferred role: clears bit 1 and sets bit 6 of the flags of the object of an entry; original name unknown.
static inline void unknown781(DrCalcStmListObj *list, u32 i) {
  if (list->unknown28[i] != nullptr) {
    list->unknown28[i]->unknown24 &= ~2;
    list->unknown28[i]->unknown24 |= 0x40;
  }
}

// 1.0.0: 0x71008b53dc. Parses a tex stream file header (null: the list starts over by reading it) and carves the tables of the list out of one memory block.
void DrCalcStmListObj::setupInfo(const u8 *header, bool isSetup) {
  unknown8c = 0x707;
  unknown8e = 0xe0f;
  unknowna0 = 0;
  unknowna2 = 0;
  unknowna4 = 0;
  unknown84 = 0;
  unknowna8 = 0;
  unknown90 = 0x383;
  unknown94 = 0;
  unknown98 = 0;
  unknown30[0] = nullptr;
  unknown30[1] = nullptr;

  if (header == nullptr) {
    unknown80 |= 0x2000;
    unknown1e0 = &DrCalcStmListObj::texstm_stmchk_topheader;
    unknown1f0 = &DrCalcStmListObj::texstm_stmchk_topheader;
    return;
  }

  const unknown772 *info = reinterpret_cast<const unknown772 *>(header);
  if (info->unknown00 == 0x1001) {
    unknown80 |= 0x80;
    unknowna2 = 0;
    if (info->unknown04 & 1) {
      unknown80 |= 0x100;
      unknowna2 = 1;
    }
    if (info->unknown04 & 2) {
      unknown80 |= 0x200;
      unknowna2++;
    }
    if (info->unknown04 & 4) {
      unknown80 |= 0x400;
      unknowna2++;
    }
    if (info->unknown04 & 8) {
      unknown80 |= 0x800;
    }
    unknowna0 = info->unknown08;
    unknowna4 = info->unknown30;
    unknown70 = info->unknown24;
    unknown72 = info->unknown28;
    unknown74 = info->unknown18;
    unknown76 = info->unknown1c;
    unknown78 = info->unknown20;
    unknown7a = info->unknown2c;
    unknown7c = info->unknown2c + info->unknown30;

    size_t size = info->unknown10 * sizeof(unknown770) + unknowna0 * (sizeof(DrCalcTexStmObj *) + 2 * sizeof(unknown035) + sizeof(unknown771) + sizeof(grlib::CGLibTextureBuffer));
    unknown779(this);
    unknown778(this, size);
    size_t offset = unknowna0 * sizeof(DrCalcTexStmObj *);
    unknown28 = static_cast<DrCalcTexStmObj **>(unknown20);
    memset(unknown28, 0, offset);
    unknown30[0] = reinterpret_cast<unknown035 *>(static_cast<u8 *>(unknown20) + static_cast<u32>(offset));
    offset += unknowna0 * sizeof(unknown035);
    unknown30[1] = reinterpret_cast<unknown035 *>(static_cast<u8 *>(unknown20) + static_cast<u32>(offset));
    offset += unknowna0 * sizeof(unknown035);
    unknown68 = reinterpret_cast<unknown770 *>(static_cast<u8 *>(unknown20) + static_cast<u32>(offset));
    u32 tail = offset + info->unknown10 * sizeof(unknown770);
    unknown60 = reinterpret_cast<unknown771 *>(static_cast<u8 *>(unknown20) + tail);
    tail += unknowna0 * sizeof(unknown771);
    m_drCalcStmWork.createWork(static_cast<u8 *>(unknown20) + tail, info->unknown30);

    if (unknowna0 > 0) {
      const unknown773 *entries = reinterpret_cast<const unknown773 *>(header + info->unknown0c);
      for (s32 i = 0; i < unknowna0; i++) {
        unknown60[i].unknown00 = entries->unknown00;
        unknown60[i].unknown04 = entries->unknown04;
        unknown60[i].unknown08 = entries->unknown08;
        unknown60[i].unknown0a = entries->unknown0a;
        entries++;
      }
    }
    if (info->unknown10 > 0) {
      const unknown774 *ranges = reinterpret_cast<const unknown774 *>(header + info->unknown14);
      for (s32 i = 0; i < info->unknown10; i++) {
        unknown68[i].unknown00 = ranges[i].unknown08;
        unknown68[i].unknown04 = ranges[i].unknown04;
      }
    }
    if (unknowna2 != 0) {
      if (isSetup) {
        unknown1f0 = &DrCalcStmListObj::texstm_defRead;
      } else {
        unknown1e0 = &DrCalcStmListObj::texstm_defRead;
        unknown80 |= 0x8000;
      }
    } else {
      if (isSetup) {
        unknown1f0 = &DrCalcStmListObj::texstm_deTexCheck;
      } else {
        unknown1e0 = &DrCalcStmListObj::texstm_deTexCheck;
        unknown80 |= 0x8000;
      }
    }
  } else {
    unknown80 |= 0x800;
    const u8 *tableData = header + info->unknown08;
    unknown775 table = *reinterpret_cast<const unknown775 *>(tableData);
    unknowna2 = 0;
    unknowna0 = table.unknown00;
    unknowna4 = unknowna0;
    unknown70 = 0;
    unknown72 = 0;
    unknown74 = 0;
    unknown76 = 0;
    unknown78 = 0;
    unknown7a = 0;
    unknown7c = table.unknown00;
    unknown779(this);
    unknown778(this,
               DrCalcStmWork::getWorkSize(unknowna0) + static_cast<u32>(sizeof(unknown770)) + unknowna0 * static_cast<u32>(sizeof(DrCalcTexStmObj *) + 2 * sizeof(unknown035) + sizeof(unknown771)));
    size_t offset = unknowna0 * sizeof(DrCalcTexStmObj *);
    unknown28 = static_cast<DrCalcTexStmObj **>(unknown20);
    memset(unknown28, 0, offset);
    unknown30[0] = reinterpret_cast<unknown035 *>(static_cast<u8 *>(unknown20) + static_cast<u32>(offset));
    offset += unknowna0 * sizeof(unknown035);
    unknown30[1] = reinterpret_cast<unknown035 *>(static_cast<u8 *>(unknown20) + static_cast<u32>(offset));
    offset += unknowna0 * sizeof(unknown035);
    unknown68 = reinterpret_cast<unknown770 *>(static_cast<u8 *>(unknown20) + static_cast<u32>(offset));
    u32 tail = offset + sizeof(unknown770);
    unknown60 = reinterpret_cast<unknown771 *>(static_cast<u8 *>(unknown20) + tail);
    tail += unknowna0 * sizeof(unknown771);
    m_drCalcStmWork.createWork(static_cast<u8 *>(unknown20) + tail, unknowna0);

    unknown68->unknown04 = info->unknown20;
    unknown68->unknown00 = 0;
    unknown60[0].unknown00 = 0;
    unknown60[0].unknown04 = 0;
    const unknown776 *entries = reinterpret_cast<const unknown776 *>(tableData + table.unknown04);
    for (s32 i = 1; i < unknowna0; i++) {
      u32 start = entries[i - 1].unknown08;
      unknown60[i].unknown00 = entries[i].unknown08 - start;
      unknown60[i].unknown04 = 0;
    }
    if (isSetup) {
      unknown1f0 = &DrCalcStmListObj::texstm_checkTexStm;
    } else {
      unknown1e0 = &DrCalcStmListObj::texstm_checkTexStm;
      unknown80 |= 0x8000;
    }
  }
}

// 0x71008b5948. The name is copied by the FixStr<256> and the hash stored as in the constructor above, the
// state is set up by initInfo and the object starts in texstm_stmchk_topheader. unknowna8 is written before initInfo: written after it the zero stores of
// 0x94..0xab do not merge into the game's three 8 byte stores (0x71008b5a28, 0x71008b5a24, 0x71008b5a34).
DrCalcStmListObj::DrCalcStmListObj(const char *name, u32 hash) : unknown199<DrCalcStmListObj>() {
  unknownd4 = name;
  unknown1d8 = hash;
  unknowna8 = 0;
  initInfo();
  unknown80 = 0x2000;
  unknown84 = 0;
  unknown8c = 0x707;
  unknown8e = 0xe0f;
  unknown90 = 0x383;
  unknown94 = 0;
  unknown98 = 0;
  unknown30[0] = nullptr;
  unknown30[1] = nullptr;
  unknown1e0 = &DrCalcStmListObj::texstm_stmchk_topheader;
  unknown1f0 = &DrCalcStmListObj::texstm_stmchk_topheader;
}

// 0x71008b5a60. List of the size mode objects of createBufferListObj: the name "size" is copied inline (word store, length 4 at 0x1d4), its hash
// is computed at run time (hashStrCrc call at 0x71008b5ab0), unknown80 holds 0x10000 and unknown9c the size.
DrCalcStmListObj::DrCalcStmListObj(u32 size) : unknown199<DrCalcStmListObj>() {
  unknownd4 = "size";
  unknown1d8 = mm::mtl::hashStrCrc(unknownd4.c_str());
  initInfo();
  unknown80 = 0x10000;
  unknown9c = size;
  unknown1e0 = &DrCalcStmListObj::texstm_size_alloc;
  unknown1f0 = &DrCalcStmListObj::texstm_size_alloc;
}

DrCalcStmListObj::~DrCalcStmListObj() {
  if (m_fileHandleTh != nullptr) {
    DevFileTh::cancel(m_fileHandleTh, false);
  }
  m_fileHandleTh = nullptr;
  chacheTexClear();
  m_drCalcStmWork.workRelease();
  chacheDefClear();
  DrCalcTexStreamMan::get()->releaseFreeObj(unknown48);
  DrCalcTexStreamMan::get()->releaseFreeObj(unknown50);
  unknowna0 = 0;
  MTL_SAFE_FREE(unknown20);
}

void DrCalcStmListObj::initInfo() {
  unknown80 = 0;
  unknowncc[1] = 0;
  unknownc8 = 0;
  unknowncc[0] = 0;
  unknownaa = 0;
  unknown58 = 0;
  m_fileHandleTh = nullptr;
  unknown70 = 0;
  unknown72 = 0;
  unknown74 = 0;
  unknown76 = 0;
  unknown78 = 0;
  unknown7a = 0;
  unknown7c = 0;
  unknown9c = 0;
  unknowna0 = 0;
  unknowna2 = 0;
  unknowna4 = 0;
  unknowna6 = 0;
  unknown200 = nullptr;
  unknown18 = nullptr;
  unknown20 = nullptr;
  unknown48 = nullptr;
  unknown50 = nullptr;
  unknown1f0 = nullptr;
  unknown1e0 = nullptr;
}

// Inferred helper: copies the address and the size of an object of `unknown28` into the entries of both res tables (`unknown30[0]` and `unknown30[1]`) and
// clears their flags; original name unknown. P2: `entry0` before `entry1` are the table addresses the game forms before the stores (the ldp of unknown28 and
// unknown30[0], then unknown30[1]), assigned `entry0->x = entry1->x = value` for the game's store order (entry1 first); written with `unknown30[0][i]` at each
// store the arrays are reloaded after every store (1.0.0: 0x71008b7d34). A template over the index type: the counters are `s32` in texstm_defReadWait
// (0x71008b6f3c) and texstm_fastReadWait (0x71008b7bd4: sxtw) and `u32` in texstm_defMidTexWait (0x71008b7364: umaddl); a plain `s32` or `u32` parameter
// loses one of the three (measured: `s32` breaks texstm_defMidTexWait, `u32` breaks texstm_defReadWait).
template <typename T> static void unknown002(DrCalcStmListObj *list, T i) {
  unknown035 *entry0 = &list->unknown30[0][i];
  unknown035 *entry1 = &list->unknown30[1][i];
  entry0->unknown00 = entry1->unknown00 = list->unknown28[i]->unknown18;
  entry0->unknown08 = entry1->unknown08 = list->unknown28[i]->unknown20;
  entry0->unknown10 = entry1->unknown10 = 0;
  entry0->unknown0c = entry1->unknown0c = 0;
}

bool DrCalcStmListObj::texstm_size_alloc() {
  unknown88 = 0xe;
  unknown48 = DrCalcTexStreamMan::get()->createSizeModeFreeObj(unknown9c);
  if (unknown48 == nullptr) {
    DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
    man->m_cacherClearMode |= 0x20;
    man->unknown248c = 0xa0;
    man->unknown248e = 0xa;
    man->unknown2488 += unknown9c;
  } else {
    unknown1e0 = &DrCalcStmListObj::texstm_size_Wait;
    unknown48->unknown24 |= 0x428;
  }
  return 0;
}

void DrCalcStmListObj::chacheTexClear() {
  for (u32 i = unknown7a; i < unknown7c; i++) {
    DrCalcTexStmObj **objects = unknown28;
    DrCalcTexStmObj *object = objects[i];
    if (object != nullptr) {
      DrCalcTexStreamMan::get()->clearMemObj(object);
      objects[i] = nullptr;
    }
  }
  m_drCalcStmWork.texRelease();
  unknown80 &= ~0x70u;
  unknown98 = 0;
}

void DrCalcStmListObj::release() {
  CS lock(DrCalcTexStreamMan::getCriticalSection());
  unknowna6--;
  if (unknowna6 < 0) {
    unknowna6 = 0;
  }
}

// The use mode is read before the bit tests (P2, block shape): the two single-bit tests of the game (tbz bit 11, tbnz bit 4, 0x71008b660c) are
// only kept apart when the load sits between them and the head test. Without it SimplifyCFG merges them and InstCombine folds them into
// `and 0x810; cmp 0x800` (18 instructions against 17); the machine sinking moves the load back below the tests.
bool DrCalcStmListObj::isResSafe() const {
  if (unknowna2 != 0 && !(unknown80 & 8)) {
    return false;
  }
  s32 mode = unknownc8;
  if ((unknown80 & 0x800) && !(unknown80 & 0x10) && mode != 0) {
    return false;
  }
  return true;
}

void DrCalcStmListObj::updateHeaderInfo() {
  if (!(unknown80 & (0x10000000 << DrMan::s_nDblStockIdx)) || unknowna6 != 0) {
    if ((unknown80 & 0x10006002) != 0x6000) {
      return;
    }
    setupInfo(unknown50->unknown18, true);
    unknown80 &= ~0x6000u;
  } else {
    unknown80 |= 0x10000000;
  }
}

void DrCalcStmListObj::setHeaderInfo(const u8 *header) {
  if (unknown80 & 0x2000) {
    setupInfo(header, true);
    unknown80 &= ~0x6000;
  }
}

unknown035 *DrCalcStmListObj::getResObj(u32 index) { return unknown30[DrMan::s_nDblStockIdx] + index; }

unknown035 *DrCalcStmListObj::getResVertexObj() { return &unknown30[DrMan::s_nDblStockIdx][unknown74]; }

unknown035 *DrCalcStmListObj::getResShaderObj() { return &unknown30[DrMan::s_nDblStockIdx][unknown76]; }

bool DrCalcStmListObj::isResChange() const { return (unknown80 & (0x400000 << DrMan::s_nDblStockIdx)) != 0; }

bool DrCalcStmListObj::isResSub() const { return (unknown80 & (0x40000 << DrMan::s_nDblStockIdx)) != 0; }

bool DrCalcStmListObj::isResTex() const { return (unknown80 & (0x100000 << DrMan::s_nDblStockIdx)) != 0; }

void DrCalcStmListObj::setUseMode(DrTexUseMode mode) {
  s32 index = DrMan::s_nDblStockIdx;
  if (unknowncc[index] <= mode) {
    unknown80 |= 0x1000000 << index;
    unknowncc[index] = mode;
  }
}

grlib::CGLibTextureBuffer *DrCalcStmListObj::getTexObj(u32 index) { return m_drCalcStmWork.getTexObj(index); }

void *DrCalcStmListObj::getAdder() {
  if ((unknown80 & 0x10000) == 0) {
    return nullptr;
  }
  if (unknown48 != nullptr) {
    return unknown48->unknown18;
  }
  return nullptr;
}

unknown035 *DrCalcStmListObj::getResLowTexObj() { return &unknown30[DrMan::s_nDblStockIdx][unknown78]; }

bool DrCalcStmListObj::texstm_requestWait() {
  unknown88 = 0x13;
  unknownaa--;
  if (unknownaa < 1) {
    unknown1e0 = unknown200;
  }
  return 0;
}

bool DrCalcStmListObj::texstm_size_Wait() {
  unknown88 = 0xf;
  return 0;
}

// 1.0.0: 0x71008b6b88 (141 instructions). Reads the header of the first object (a tex stream file: magic 0x4d535244 or version 0x2711, header size, file
// range of the rest; a resource blob read at word offsets, decision 54) and reads the remaining header when it is larger than 4 KB; the
// size the failed read adds to the optimization count is rounded up to MEM_4K_ALIGNMENT.
bool DrCalcStmListObj::texstm_stmchk_topWait() {
  unknown88 = 1;
  unknown8c = 0;
  unknown8e = 0;
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  man->unknown002(0);
  u32 flags = unknown80;
  if (flags & 0x4000000) {
    DrMan::get()->setAllMiddelTexStmChk(true);
  } else if (!(flags & 0x2000)) {
    if (unknown50 != nullptr) {
      man->clearMemObj(unknown50);
      flags = unknown80;
      unknown50 = nullptr;
    }
    unknown1e0 = unknown1f0;
    unknown80 = flags | 0x8000;
  } else if (flags & 0x8000000) {
    unknown80 = flags & ~0x8000000;
    man->releaseFreeObj(unknown50);
    unknown1e0 = &DrCalcStmListObj::texstm_notfileWait;
  } else if (!(man->m_cacherClearMode & 0x20)) {
    DrCalcTexStmObj *object = unknown50;
    const u32 *header = reinterpret_cast<const u32 *>(object->unknown18);
    if (header[0] == 0x4d535244 || header[1] == 0x2711) {
      u32 size = header[2];
      if (size > 0x1000) {
        u32 alignment = DrCalcTexStreamMan::MEM_4K_ALIGNMENT;
        object = man->createReadFreeObj(0x1000);
        man = DrCalcTexStreamMan::get();
        if (object == nullptr) {
          u32 rest = alignment - size % alignment;
          man->unknown2488 += rest % alignment + size;
          return 0;
        }
        if (unknown50 != nullptr) {
          man->clearMemObj(unknown50);
          unknown50 = nullptr;
        }
        unknown50 = object;
      }
      DevFileParamTh param;
      param.unknown4c = header[3];
      param.unknown50 = header[2];
      param.unknown40 = object->unknown18;
      param.unknown48 = 0x1000;
      param.unknown00 = unknownd4.c_str();
      param.unknown60 = this;
      m_fileHandleTh = DevFileTh::readFile(param);
      unknown50->unknown24 |= 0x24;
      unknown1e0 = &DrCalcStmListObj::texstm_stmchk_topLast;
      unknown80 |= 0x4000000;
      DrMan::get()->setAllMiddelTexStmChk(true);
    } else {
      unknown1e0 = &DrCalcStmListObj::texstm_oldVerWait;
      if (object != nullptr) {
        man->clearMemObj(object);
        unknown50 = nullptr;
      }
    }
  }
  return 0;
}

bool DrCalcStmListObj::texstm_stmchk_topLast() {
  unknown88 = 2;
  unknown8c = 0;
  unknown8e = 0;
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  man->unknown002(0);
  // P2: the game loads the flags once (0x71008b6dbc) and stores them once at the end of the two branches that update them; with
  // `unknown80 |= ...` in each branch the stores are not merged (49 instructions against 48). The reload after clearMemObj is the game's (0x71008b6e04).
  u32 flags = unknown80;
  if (flags & 0x4000000) {
    DrMan::get()->setAllMiddelTexStmChk(true);
  } else {
    if (flags & 0x2000) {
      if (flags & 0x8000000) {
        unknown80 = flags & ~0x8000000;
        if (unknown50 != nullptr) {
          man->clearMemObj(unknown50);
          unknown50 = nullptr;
        }
        unknown1e0 = &DrCalcStmListObj::texstm_notfileWait;
        return false;
      }
      flags |= 0x4000;
      unknown1e0 = &DrCalcStmListObj::texstm_stmchk_setWait;
    } else {
      if (unknown50 != nullptr) {
        man->clearMemObj(unknown50);
        flags = unknown80;
        unknown50 = nullptr;
      }
      flags |= 0x8000;
      unknown1e0 = unknown1f0;
    }
    unknown80 = flags;
  }
  return false;
}

void DrCalcStmListObj::setupReadCheck() {
  if (unknown50 != nullptr) {
    DrCalcTexStreamMan::get()->clearMemObj(unknown50);
    unknown50 = nullptr;
  }
  unknown1e0 = unknown1f0;
  unknown80 |= 0x8000;
}

bool DrCalcStmListObj::texstm_stmchk_topheader() {
  unknown88 = 0;
  unknown8c = 0;
  unknown8e = 0;
  if (!(unknown80 & 0x2000)) {
    setupReadCheck();
  } else {
    DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
    man->unknown002(0);
    if (!(man->m_cacherClearMode & 0x20)) {
      unknown50 = man->createReadFreeObj(0x1000);
      if (unknown50 == nullptr) {
        DrCalcTexStreamMan::get()->unknown2488 += 0x1000;
      } else {
        DevFileParamTh param;
        // P3 (decision 2026-11-14): the game stores offset and size as one 64-bit constant (`orr x8, xzr, #0x4000000000` at 0x71008b5fcc, then
        // `stur x8, [sp, #76]` at 0x71008b5fec); without this assignment of the offset the constructor's zero and the size stay two 32-bit stores.
        param.unknown4c = 0;
        param.unknown50 = 0x40;
        param.unknown40 = unknown50->unknown18;
        param.unknown48 = 0x1000;
        param.unknown00 = unknownd4.c_str();
        param.unknown60 = this;
        m_fileHandleTh = DevFileTh::readFile(param);
        if (m_fileHandleTh == nullptr) {
          if (unknown50 != nullptr) {
            DrCalcTexStreamMan::get()->clearMemObj(unknown50);
            unknown50 = nullptr;
          }
          unknown1e0 = &DrCalcStmListObj::texstm_notfileWait;
          unknown1f0 = &DrCalcStmListObj::texstm_notfileWait;
        } else {
          unknown50->unknown24 |= 0x24;
          unknown1e0 = &DrCalcStmListObj::texstm_stmchk_topWait;
          unknown80 |= 0x4000000;
          DrMan::get()->setAllMiddelTexStmChk(true);
        }
      }
    }
  }
  return 0;
}

bool DrCalcStmListObj::texstm_notfileWait() {
  unknown88 = 0x13;
  unknown80 |= 0x1000;
  if (!(unknown80 & 0x2000)) {
    setupReadCheck();
  }
  return 0;
}

bool DrCalcStmListObj::texstm_oldVerWait() {
  unknown88 = 4;
  if (!(unknown80 & 0x2000)) {
    setupReadCheck();
  }
  return 0;
}

bool DrCalcStmListObj::texstm_stmchk_setWait() {
  unknown88 = 3;
  if (!(unknown80 & 0x2000)) {
    setupReadCheck();
  }
  return 0;
}

// 1.0.0: 0x71008b6f3c (230 instructions); createChildObj is inlined twice (the offsets of the first and the second mid size texture), the counter is an
// `s32` (the game extends it with sxtw) and the copy loop runs up to the local count (unknown002 with an `s32` index).
bool DrCalcStmListObj::texstm_defReadWait() {
  unknown88 = 6;
  unknown8c = 0;
  unknown8e = 0;
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  man->unknown002(0);
  if (unknown80 & 0x4000000) {
    DrMan::get()->setAllMiddelTexStmChk(true);
    return 0;
  }
  if (!(unknown80 & 0x8000000)) {
    unknown94 = unknown48->unknown20;
    unknown48->unknown24 &= ~0x24;
    s32 count = 0;
    if (unknown80 & 0x100) {
      unknown28[0] = unknown48;
      count = 1;
    }
    s32 offset = 0;
    if (unknown80 & 0x200) {
      if (count == 0) {
        unknown28[0] = unknown48;
      } else {
        DrCalcTexStmObj *parent = unknown28[count - 1];
        unknown28[count] = DrCalcTexStreamMan::get()->createChildObj(parent, unknown60[unknown76].unknown00);
        offset = unknown60[unknown76].unknown00;
      }
      count++;
    }
    if (unknown80 & 0x400) {
      if (count == 0) {
        unknown28[0] = unknown48;
      } else {
        DrCalcTexStmObj *parent = unknown28[count - 1];
        unknown28[count] = DrCalcTexStreamMan::get()->createChildObj(parent, unknown60[unknown78].unknown00 - offset);
      }
      count++;
    }
    unknown48 = nullptr;
    unknowna2 = count;
    for (s32 i = 0; i < count; i++) {
      unknown002(this, i);
      unknown28[i]->unknown24 |= 8;
    }
    unknown80 |= 8;
    unknown1e0 = &DrCalcStmListObj::texstm_deTexCheck;
    return 0;
  }
  unknown80 &= ~0x8000000;
  man->releaseFreeObj(unknown48);
  unknown200 = &DrCalcStmListObj::texstm_defRead;
  unknownaa = 0x5a;
  unknown1e0 = &DrCalcStmListObj::texstm_requestWait;
  return 0;
}

bool DrCalcStmListObj::texstm_defErrWait() {
  unknown88 = 7;
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  man->unknown2488 += unknown84;
  unknowna8++;
  if (unknowna8 > 0x3b) {
    unknowna8 = 0;
    unknown1e0 = &DrCalcStmListObj::texstm_defRead;
    return 1;
  }
  return 0;
}

void DrCalcStmListObj::chacheDefClear() {
  for (s32 i = 0; i < unknowna2; i++) {
    DrCalcTexStmObj **objects = unknown28;
    DrCalcTexStmObj *object = objects[i];
    if (object != nullptr) {
      DrCalcTexStreamMan::get()->clearMemObj(object);
      objects[i] = nullptr;
    }
  }
  unknown80 &= ~8u;
  unknown94 = 0;
}

void DrCalcStmListObj::update() {
  if (unknown80 & (0x1000000 << DrMan::s_nDblIdx)) {
    s32 index = DrMan::s_nDblIdx;
    s32 mode = unknowncc[index];
    unknownc8 = mode;
    unknown80 &= ~(0x1000000 << index);
    unknowncc[index] = 0;
  }
  if (unknowna6 == 0) {
    unknownc8 = 0;
  }
  while ((this->*unknown1e0)()) {
  }
}

void DrCalcStmListObj::callUpdate(DrStmListAfterArg &arg) {
  if (!(unknown80 & 2) && (unknowna6 == 0 || unknownc8 == 0) && arg.unknown01) {
    if (unknown8c < 0x708) {
      unknown8c = 0x707;
    }
    if (unknown8e < 0xe10) {
      unknown8e = 0xe0f;
    }
    arg.unknown036(unknown98);
    arg.unknown036(unknown94);
  }
}

// 1.0.0: 0x71008b7364 (137 instructions); createChildObj is inlined (defined earlier in the unit, DrCalcTexStreamMan::get() each time as the game reloads
// the instance). The loop is a `for` over the index (the do-while form gives another induction variable, 97 rows); the copy into the res tables is
// unknown002 with a `u32` index.
bool DrCalcStmListObj::texstm_defMidTexWait() {
  unknown88 = 9;
  unknown8c = 0;
  unknown8e = 0;
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  man->unknown002(1);
  if (unknown80 & 0x4000000) {
    DrMan::get()->setAllMiddelTexStmChk(true);
    return 0;
  }
  unknown98 = unknown48->unknown20;
  unknown48->unknown24 &= ~0x24;
  unknown28[unknown7a] = unknown48;
  s32 offset = 0;
  for (u32 index = unknown7a + 1; index < unknown7c; index++) {
    DrCalcTexStmObj *parent = unknown28[index - 1];
    u32 size = unknown60[index].unknown00 - offset;
    unknown28[index] = DrCalcTexStreamMan::get()->createChildObj(parent, size);
    offset = unknown60[index].unknown00;
  }
  unknown48 = nullptr;
  for (u32 i = unknown7a; i < unknown7c; i++) {
    unknown002(this, i);
  }
  unknown90 = 0;
  unknown1e0 = &DrCalcStmListObj::texstm_defMidTexUpdate;
  unknown80 |= 0x10;
  return 0;
}

bool DrCalcStmListObj::texstm_defMidtexErrWait() {
  unknown88 = 10;
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  man->unknown2488 += unknown84;
  unknowna8++;
  if (unknowna8 > 0x3b) {
    unknowna8 = 0;
    unknown1e0 = &DrCalcStmListObj::texstm_deTexCheck;
    return 1;
  }
  return 0;
}

// 1.0.0: 0x71008b75e4 (221 instructions). P2 locals: `size` places the load of the range size before `createReadFreeObj` (the game reads it once, the
// argument and both stores use it); `source` places the load of `unknown48` before the load of the range size (0x71008b7854, 0x71008b7858); `head` (read after the
// `FlushDataCache` call, before the chain) is the object whose flags are combined (`orr w9, w10, w9`): without it 9 rows differ, without `source` 3 and without
// `size` 5 (measured 2026-12-05).
// `param.unknown00` is stored before `param.unknown60`.
bool DrCalcStmListObj::texstm_defMidTexUpdate() {
  unknown88 = 0xb;
  if (unknownc8 != 0) {
    unknown8c = 0;
    unknown8e = 0;
  }
  if (!(unknown80 & 0x10)) {
    unknown1e0 = &DrCalcStmListObj::texstm_deTexCheck;
    return 0;
  }
  if (!(unknown80 & 0x40)) {
    unknown90 = 0;
    return 0;
  }
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  if (man->m_cacherClearMode & 2) {
    unknown90 = 0x385;
  } else {
    if (unknownc8 == 2) {
      unknown90 = 0;
      unknowna8--;
      if (unknowna8 > 0) {
        return 0;
      }
      unknowna8 = 0;
      if (man->unknown2490 < 2) {
        return 0;
      }
      man->unknown2490 = 2;
      if (man->unknown2494 < 2) {
        return 0;
      }
      if (man->m_cacherClearMode & 0x20) {
        return 0;
      }
      if (DrMan::get()->isSeamMapStmOk()) {
        return 0;
      }
      for (u32 i = unknown7a; i < unknown7c; i++) {
        if (unknown60[i].unknown08 == 0 || (unknown28[i]->unknown24 & 0x100)) {
          continue;
        }
        const unknown770 *range = &unknown68[unknown60[i].unknown08 - 1];
        u32 size = range->unknown04;
        unknown48 = DrCalcTexStreamMan::get()->createReadFreeObj(unknown28[i]->unknown20 + size);
        if (unknown48 != nullptr) {
          DevFileParamTh param;
          param.unknown4c = range->unknown00;
          param.unknown50 = range->unknown04;
          param.unknown40 = unknown48->unknown18;
          param.unknown48 = range->unknown04;
          param.unknown00 = unknownd4.c_str();
          param.unknown60 = this;
          m_fileHandleTh = DevFileTh::readFile(param);
          DrCalcTexStmObj *source = unknown48;
          source->unknown28 = range->unknown04;
          memcpy(unknown48->unknown18 + range->unknown04, unknown28[i]->unknown18, unknown28[i]->unknown20);
          nn::os::FlushDataCache(unknown48->unknown18 + range->unknown04, unknown28[i]->unknown20);
          unknown1e0 = &DrCalcStmListObj::texstm_defHeightWait;
          unknown80 |= 0x4000000;
          unknown58 = 0;
          unknown5a = i;
          DrCalcTexStmObj *head = unknown48;
          head->unknown24 = (unknown28[i]->unknown24 | head->unknown24) | 0xb4;
          unknown28[i]->unknown24 |= 0x20;
          DrCalcTexStmObj *object = unknown28[i];
          unknown28[i] = unknown48;
          unknown48 = object;
        } else {
          unknowna8 = 0x10;
          DrCalcTexStreamMan::get()->unknown248c = 0xa0;
        }
        return 0;
      }
      return 0;
    }
    unknown90++;
    if (unknown90 < 900 && !(man->m_cacherClearMode & 0x10)) {
      return 0;
    }
  }
  unknown90 = 900;
  if (!(man->m_cacherClearMode & 0x1e)) {
    return 0;
  }
  bool isFound = false;
  for (u32 i = unknown7a; i < unknown7c; i++) {
    if (unknown28[i]->unknown24 & 0x100) {
      unknown28[i]->unknown24 |= 0xb0;
      unknown28[i]->unknown24 &= ~0x100;
      isFound = true;
    }
  }
  if (!isFound) {
    return 0;
  }
  unknowna8 = 0;
  unknown1e0 = &DrCalcStmListObj::texstm_defHeightRelease;
  return 0;
}

// Ruling 8 for texstm_checkTexStm, texstm_defRead and texstm_deTexCheck: each starts the read of a file range with the same `DevFileParamTh` block, written
// out three times. A static helper taking the range (`DevFileParamTh param; ...; readFile(param); unknown48->unknown24 |= 0x24;`) was measured on all three
// and does not match (83, 82 and 96 instructions against the game's 85, 86 and 100). The failure exit is the `else` of the success branch in all three (the
// `u32 size` locals that an earlier form of these functions needed are gone with that order).
bool DrCalcStmListObj::texstm_checkTexStm() {
  unknown88 = 0x10;
  if (unknownc8 != 0) {
    DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
    if (man->unknown2490 > 0) {
      man->unknown2490 = 1;
      if (man->unknown2494 > 0 && !(man->m_cacherClearMode & 0x20)) {
        unknown8c = 0;
        unknown8e = 0;
        unknown48 = man->createReadFreeObj(unknown68->unknown04);
        if (unknown48 != nullptr) {
          DevFileParamTh param;
          param.unknown4c = unknown68->unknown00;
          param.unknown50 = unknown68->unknown04;
          param.unknown40 = unknown48->unknown18;
          param.unknown48 = unknown68->unknown04;
          param.unknown60 = this;
          param.unknown00 = unknownd4.c_str();
          m_fileHandleTh = DevFileTh::readFile(param);
          unknown48->unknown24 |= 0x24;
          unknown1e0 = &DrCalcStmListObj::texstm_fastReadWait;
          unknown80 |= 0x4000000;
        } else {
          unknown1e0 = &DrCalcStmListObj::texstm_fastErrWait;
          unknowna8 = 0;
          unknown84 = unknown68->unknown04;
          return 1;
        }
      }
    }
  }
  return 0;
}

// 1.0.0: 0x71008b6204 (86 instructions). The success path is the `if` arm and the failure the `else`: the game has `orr w0, wzr, #1` before the
// `str` of `unknown84` on the failure exit (0x71008b6344), which `if (unknown48 == nullptr) { ...; return 1; }` written first does not give (86
// instructions, 2 rows); no size local is needed with this order.
bool DrCalcStmListObj::texstm_defRead() {
  unknown88 = 5;
  unknown8c = 0;
  unknown8e = 0;
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  man->unknown002(0);
  if (!(man->m_cacherClearMode & 0x20)) {
    unknown48 = man->createReadFreeObj(unknown68[unknown70].unknown04);
    if (unknown48 != nullptr) {
      DevFileParamTh param;
      param.unknown4c = unknown68[unknown70].unknown00;
      param.unknown50 = unknown68[unknown70].unknown04;
      param.unknown40 = unknown48->unknown18;
      param.unknown48 = unknown68[unknown70].unknown04;
      param.unknown60 = this;
      param.unknown00 = unknownd4.c_str();
      m_fileHandleTh = DevFileTh::readFile(param);
      unknown48->unknown24 |= 0x24;
      unknown1e0 = &DrCalcStmListObj::texstm_defReadWait;
      unknown80 |= 0x4000000;
      DrMan::get()->setAllMiddelTexStmChk(true);
    } else {
      unknown1e0 = &DrCalcStmListObj::texstm_defErrWait;
      unknowna8 = 0;
      unknown84 = unknown68[unknown70].unknown04;
      return 1;
    }
  }
  return 0;
}

bool DrCalcStmListObj::texstm_deTexCheck() {
  unknown88 = 8;
  if ((unknown80 & 0x800) && unknownc8 != 0) {
    unknown8c = 0;
    unknown8e = 0;
    DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
    if (man->unknown2490 > 0) {
      man->unknown2490 = 1;
      if (man->unknown2494 > 0 && !(man->m_cacherClearMode & 0x20)) {
        unknown48 = man->createReadFreeObj(unknown68[unknown72].unknown04);
        if (unknown48 != nullptr) {
          DevFileParamTh param;
          param.unknown4c = unknown68[unknown72].unknown00;
          param.unknown50 = unknown68[unknown72].unknown04;
          param.unknown40 = unknown48->unknown18;
          param.unknown48 = unknown68[unknown72].unknown04;
          param.unknown60 = this;
          param.unknown00 = unknownd4.c_str();
          m_fileHandleTh = DevFileTh::readFile(param);
          unknown48->unknown24 |= 0x24;
          unknown1e0 = &DrCalcStmListObj::texstm_defMidTexWait;
          unknown80 |= 0x4000000;
          DrMan::get()->setAllMiddelTexStmChk(true);
        } else {
          unknown1e0 = &DrCalcStmListObj::texstm_defMidtexErrWait;
          unknowna8 = 0;
          unknown84 = unknown68[unknown72].unknown04;
          return 1;
        }
      }
    }
  }
  return 0;
}

bool DrCalcStmListObj::texstm_fastErrWait() {
  unknown88 = 0x11;
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  man->unknown2488 += unknown84;
  unknowna8++;
  if (unknowna8 > 0x3b) {
    unknowna8 = 0;
    unknown1e0 = &DrCalcStmListObj::texstm_checkTexStm;
    return 1;
  }
  return 0;
}

bool DrCalcStmListObj::texstm_defupdate() {
  unknown88 = 0x13;
  if (unknownc8 != 0) {
    unknown8c = 0;
    unknown8e = 0;
  }
  if (!(unknown80 & 0x10)) {
    unknown1e0 = &DrCalcStmListObj::texstm_checkTexStm;
  }
  return 0;
}

bool DrCalcStmListObj::OnFileEvent(EventFileTh *event) {
  if (event->type != EventFileTh::TYPE_UNKNOWN_2) {
    m_fileHandleTh = nullptr;
    unknown80 = (unknown80 & ~0x0c000000u) | 0x08000000;
    return 0;
  }
  if (m_fileHandleTh != event->unknown08) {
    return 0;
  }
  unknown80 &= ~0x04000000u;
  m_fileHandleTh = nullptr;
  return 1;
}

bool DrCalcStmListObj::texstm_defHeightWait() {
  unknown88 = 0xc;
  unknown8c = 0;
  unknown8e = 0;
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  man->unknown002(2);
  unknown58++;
  if (unknown58 > 1) {
    unknown58 = 3;
    man->releaseFreeObj(unknown48);
  }
  if (!(unknown80 & 0x4000000) && unknown58 > 1) {
    unknown58 = 0;
    unknown28[unknown5a]->unknown24 &= ~0xa4u;
    unknown28[unknown5a]->unknown24 |= 0x310;
    unknown1e0 = &DrCalcStmListObj::texstm_defMidTexUpdate;
    unknown90 = 0;
    return 1;
  }
  return 0;
}

// 1.0.0: 0x71008b7a40 (97 instructions). The split of the object takes the head of the free list without a null or size test (the game has none),
// unlike createChildObj. P2: `isEnd` is the flag the game returns (w20, also the constant 1 stored into the child). The flags are combined with the
// first read of `unknown28[i]` on the left (`|` of the old object's flags first; the other order gives 8 differing rows from 0x71008b7b60).
bool DrCalcStmListObj::texstm_defHeightRelease() {
  unknown88 = 0xd;
  unknown8c = 0;
  unknown8e = 0;
  unknowna8++;
  bool isEnd = false;
  if (unknowna8 > 1) {
    unknowna8 = 0;
    unknown1e0 = &DrCalcStmListObj::texstm_defMidTexUpdate;
    unknown90 = 0;
    isEnd = true;
    for (u32 i = unknown7a; i < unknown7c; i++) {
      DrCalcTexStmObj *object = unknown28[i];
      if (object->unknown24 & 0x80) {
        DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
        u32 size = object->unknown28;
        DrCalcTexStmObj *child = man->unknown18.unknown00;
        man->unknown18.unknown001(child);
        int objectSize = object->unknown20;
        object->unknown20 = size;
        child->unknown20 = objectSize - size;
        child->unknown18 = object->unknown18 + size;
        child->unknown24 = 1;
        man->unknown08.unknown003(object, child);
        child->unknown24 = (unknown28[i]->unknown24 | child->unknown24) & ~0x1a0;
        DrCalcTexStmObj *old = unknown28[i];
        unknown28[i] = child;
        if (old != nullptr) {
          DrCalcTexStreamMan::get()->clearMemObj(old);
        }
      }
    }
  }
  return isEnd;
}

// 1.0.0: 0x71008b7bd4 (149 instructions); createChildObj is inlined (it is defined earlier in the unit). The copy of the objects into the res tables is
// unknown002 (an `s32` index here, a `u32` one matches too).
bool DrCalcStmListObj::texstm_fastReadWait() {
  unknown88 = 0x12;
  unknown8c = 0;
  unknown8e = 0;
  DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
  man->unknown002(1);
  if (unknown80 & 0x4000000) {
    return 0;
  }
  if (!(unknown80 & 0x8000000)) {
    unknown98 = unknown48->unknown20;
    unknown48->unknown24 &= ~0x24;
    unknown28[0] = unknown48;
    for (s32 i = 1; i < unknowna0; i++) {
      DrCalcTexStmObj *parent = unknown28[i - 1];
      unknown28[i] = DrCalcTexStreamMan::get()->createChildObj(parent, unknown60[i].unknown00);
    }
    unknown48 = nullptr;
    for (s32 i = 0; i < unknowna0; i++) {
      unknown002(this, i);
    }
    unknown1e0 = &DrCalcStmListObj::texstm_defupdate;
    unknown80 |= 0x10;
    return 1;
  }
  unknown80 &= ~0x8000000;
  man->releaseFreeObj(unknown48);
  unknown200 = &DrCalcStmListObj::texstm_checkTexStm;
  unknownaa = 0x5a;
  unknown1e0 = &DrCalcStmListObj::texstm_requestWait;
  return 0;
}

void DrCalcStmListObj::afterUpdate(DrStmListAfterArg &arg) {
  s32 index = DrMan::s_nDblIdx;
  unknown80 &= ~(0x10140000 << index);
  if (unknown80 & 0x10000) {
    if (unknown80 & 2) {
      return;
    }
    unknown8c = 0;
    if (unknowna6 != 0) {
      unknown8e = 0;
    } else {
      unknown8e++;
    }
    if (unknowna6 == 0 && unknown8e >= 2) {
      if (unknown8e > 3) {
        if (unknown80 & 0x10000000) {
          unknown80 |= 2;
        } else {
          unknown8e = 0xe0f;
        }
      }
      unknown80 |= 0x10000000 << index;
    }
    return;
  }
  memChkUpdate(arg);
  if (!(unknown80 & 0x8000)) {
    return;
  }
  if (unknown80 & 2) {
    unknown777(this, 0x212);
    if (arg.unknown01) {
      arg.unknown036(unknown98);
      arg.unknown036(unknown94);
    }
    return;
  }
  if (!(unknown80 & 0x18)) {
    unknown777(this, 0x210);
    return;
  }
  if (unknowna6 == 0) {
    for (int i = 0; i < unknowna0; i++) {
      unknown781(this, i);
    }
  } else {
    for (int i = 0; i < unknowna2; i++) {
      unknown780(this, i);
    }
    if (unknownc8 == 0) {
      for (u32 i = unknown7a; i < unknown7c; i++) {
        unknown781(this, i);
      }
    } else {
      for (u32 i = unknown7a; i < unknown7c; i++) {
        unknown780(this, i);
      }
    }
  }
  bool isChange = false;
  for (int i = 0; i < unknowna0; i++) {
    unknown035 &res = unknown30[DrMan::s_nDblIdx][i];
    res.unknown10 = 0;
    if (unknown28[i] == nullptr) {
      res.unknown00 = nullptr;
      res.unknown08 = 0;
      res.unknown0c = 0;
    } else {
      res.unknown00 = unknown28[i]->unknown18;
      res.unknown08 = unknown28[i]->unknown20;
      res.unknown0c = unknown28[i]->unknown28;
      if (unknown28[i]->unknown24 & 0x10) {
        res.unknown10 = 1;
        u32 state;
        if (unknown28[i]->unknown24 & 0x100) {
          res.unknown10 = 5;
          state = 0xd;
        } else {
          state = 9;
          if (unknown28[i]->unknown24 & 0x80) {
            res.unknown10 = 3;
            state = 0xb;
          }
        }
        if (unknown28[i]->unknown24 & 0x200) {
          res.unknown10 = state;
        }
        unknown28[i]->unknown24 &= ~0x210;
        isChange = true;
      } else if (unknown28[i]->unknown24 & 0x100) {
        res.unknown10 = 4;
      }
    }
  }
  if (isChange) {
    unknown80 |= 0x400000 << DrMan::s_nDblIdx;
  }
  if ((unknown80 & 0x30) == 0x10) {
    unknown80 |= 0x100000 << DrMan::s_nDblIdx;
  }
  if (unknown80 & 8) {
    unknown80 |= 0x40000 << DrMan::s_nDblIdx;
  }
}

void DrCalcStmListObj::apiUpdate() {
  if (unknown80 & 0x10000) {
    return;
  }
  if (!isResTex()) {
    if (!(unknown80 & 0x40)) {
      return;
    }
    unknown80 &= ~0x40u;
    m_drCalcStmWork.texRelease();
    return;
  }
  if (unknown80 & 0x40) {
    if (!isResChange()) {
      return;
    }
    for (u32 index = unknown7a, i = 0; index < unknown7c; index++, i++) {
      const unknown035 &res = unknown30[DrMan::s_nDblStockIdx][index];
      if (res.unknown10 & 1) {
        if (!(res.unknown10 & 2)) {
          if (res.unknown10 & 4) {
            if (!(res.unknown10 & 8)) {
              grlib::CGLibTexture::changeMixTextureImagePtrs(m_drCalcStmWork.m_texObj[i], res.unknown00, res.unknown0c, res.unknown08 - res.unknown0c);
            } else {
              m_drCalcStmWork.m_texObj[i].delayRelease();
              grlib::CGLibTexture::createMixTextureImagePtrs(m_drCalcStmWork.m_texObj[i], res.unknown00, res.unknown0c, res.unknown08 - res.unknown0c, false, nullptr, false);
            }
            continue;
          }
          grlib::CGLibTexture::changeTextureImagePtrs(m_drCalcStmWork.m_texObj[i], res.unknown00, res.unknown08);
        } else {
          grlib::CGLibTexture::changeTextureImagePtrs(m_drCalcStmWork.m_texObj[i], res.unknown00 + res.unknown0c, res.unknown08 - res.unknown0c);
        }
      }
    }
    return;
  }
  for (u32 index = unknown7a, i = 0; index < unknown7c; index++, i++) {
    const unknown035 &res = unknown30[DrMan::s_nDblStockIdx][index];
    if (!(res.unknown10 & 2)) {
      if (res.unknown10 & 4) {
        grlib::CGLibTexture::createMixTextureImagePtrs(m_drCalcStmWork.m_texObj[i], res.unknown00, res.unknown0c, res.unknown08 - res.unknown0c, false, nullptr, false);
        continue;
      }
      grlib::CGLibTexture::createTextureImagePtrs(m_drCalcStmWork.m_texObj[i], res.unknown00, res.unknown08, false, nullptr, false);
    } else {
      grlib::CGLibTexture::createTextureImagePtrs(m_drCalcStmWork.m_texObj[i], res.unknown00 + res.unknown0c, res.unknown08 - res.unknown0c, false, nullptr, false);
    }
  }
  unknown80 |= 0x40;
}

void DrCalcStmListObj::memChkUpdate(DrStmListAfterArg &arg) {
  if (unknown80 & 2) {
    return;
  }

  // In memChkUpdate (0x71008b67c4), direct increments change one branch target and passing the size by value gives 217 instructions instead of 215.
  auto advance = [](s16 &frames) { frames++; };
  auto expire = [](s16 &frames, s32 limit) {
    if (frames < limit) {
      frames = limit - 1;
    }
  };
  auto charge = [&](s16 &frames, s32 threshold, s32 limit, const auto &size) {
    if (frames >= threshold) {
      expire(frames, limit);
      arg.unknown036(size);
    }
  };

  if (unknowna6 != 0) {
    if (unknownc8 != 0) {
      unknown8c = 0;
      unknown80 &= ~0x20u;
    } else {
      advance(unknown8c);
    }
    unknown8e = 0;
  } else {
    advance(unknown8c);
    advance(unknown8e);
    DrCalcTexStreamMan *man = DrCalcTexStreamMan::get();
    if (man->m_cacherClearMode & DrCalcTexStreamMan::FLAG_UNKNOWN_4) {
      expire(unknown8c, 1800);
      expire(unknown8e, 3600);
    } else {
      if (!(unknown80 & 0x10)) {
        expire(unknown8c, 1800);
      }
      if (!(unknown80 & 8)) {
        expire(unknown8e, 3600);
      }
    }
    if (man->m_cacherClearMode & 8) {
      charge(unknown8c, 360, 1800, unknown98);
      charge(unknown8e, 1440, 3600, unknown94);
    } else if (arg.unknown01) {
      charge(unknown8c, 1080, 1800, unknown98);
    }
  }

  s16 &unusedFrames = unknown8e;
  if (!(DrCalcTexStreamMan::get()->m_cacherClearMode & 0x1e) && !(unknown80 & 0x10000002)) {
    if ((unknown80 & 0x10) && unknown8c >= 1800) {
      unknown8c = 1799;
    }
    if ((unknown80 & 8) && unusedFrames >= 3600) {
      unusedFrames = 3599;
    }
  }

  bool mark = false;
  if (unknown8c >= 1800) {
    if (unknowna6 != 0) {
      if (unknown8c >= 1802) {
        unknown8c = 1802;
        chacheTexClear();
        unknown8c = 1799;
      } else {
        unknown80 |= 0x20;
      }
    } else {
      mark = true;
    }
  }
  if (unusedFrames >= 3600) {
    mark = true;
  }
  if (mark) {
    if (unknown8c >= 1802 && unusedFrames >= 3602) {
      if (unknown80 & 0x10000000) {
        unknown80 |= 2;
      } else {
        unknown8c = 1799;
        unusedFrames = 3599;
      }
    }
    unknown80 |= 0x10000000u << DrMan::s_nDblIdx;
    if (unknown8c >= 1802) {
      unknown8c = 1803;
    }
  }
  if (unusedFrames >= 3602) {
    unusedFrames = 3603;
  }
}

} // namespace ml
