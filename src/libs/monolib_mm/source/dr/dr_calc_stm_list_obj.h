#pragma once
#include <stddef.h>

#include "dr/dr_calc_stm_work.h"
#include "dr/dr_res_chank_list.h"
#include "ml/work_event.h"
#include "mm_mtl/fixstr.h"
#include "types.h"

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib

namespace ml {

class DrCalcTexStmObj;
class FileHandleTh;

// Original type name from the symbol _ZN2ml16DrCalcStmListObj10callUpdateERNS_17DrStmListAfterArgE.
// Layout evidence: DrCalcTexStreamMan::afterUpdate 0x71008b2ac4, DrCalcStmListObj::callUpdate 0x71008b3f38.
struct DrStmListAfterArg {
  bool unknown00; // Role and original member name unknown.
  bool unknown01; // Inferred role: memory budget check on; original member name unknown.
  s32 unknown04;  // Inferred role: remaining memory budget; original member name unknown.

  // Inferred role: subtracts a size from the remaining budget, clamped at zero; original function name unknown.
  // Evidence: the same block repeats in DrCalcStmListObj::callUpdate, afterUpdate and memChkUpdate.
  void unknown036(s32 size) {
    s32 rest = unknown04 - size;
    if (rest < 0) {
      rest = 0;
    }
    unknown04 = rest;
  }
};

static_assert(offsetof(DrStmListAfterArg, unknown01) == 0x01, "");
static_assert(offsetof(DrStmListAfterArg, unknown04) == 0x04, "");
static_assert(sizeof(DrStmListAfterArg) == 0x08, "");

// Inferred role: calc stm res; original type name unknown.
struct unknown035 {
  const u8 *unknown00; // Inferred role: data; original member name unknown.
  u32 unknown08;       // Inferred role: end offset; original member name unknown.
  u32 unknown0c;       // Inferred role: start offset; original member name unknown.
  u32 unknown10;       // Inferred role: flags; original member name unknown.
  u8 _14[0x18 - 0x14];
};

static_assert(offsetof(unknown035, unknown08) == 0x08, "");
static_assert(offsetof(unknown035, unknown0c) == 0x0c, "");
static_assert(offsetof(unknown035, unknown10) == 0x10, "");
static_assert(sizeof(unknown035) == 0x18, "");

// Inferred role: file range entry (offset and size) of the table setupInfo carves from the work area (0x71008b5790 stores the table at 0x68,
// 0x71008b55cc and 0x71008b55d4 store the size and offset of the first entry); original type name unknown.
struct unknown770 {
  u32 unknown00; // Inferred role: offset; original member name unknown.
  u32 unknown04; // Inferred role: size; original member name unknown.
};

static_assert(sizeof(unknown770) == 0x08, "");

// Inferred role: entry of the table of cumulative end offsets of the objects a read splits (read by texstm_defReadWait 0x71008b6f3c, texstm_defMidTexWait
// 0x71008b7364, texstm_fastReadWait 0x71008b7bd4, texstm_defMidTexUpdate 0x71008b75e4: 12 byte stride, the offset is the first word, the halfword at 8
// is the 1-based index of the file range of the object); original type name unknown.
struct unknown771 {
  u32 unknown00; // Inferred role: end offset; original member name unknown.
  u32 unknown04; // Inferred role: copied from the second word of the header entry (setupInfo 0x71008b5838); original member name unknown.
  u16 unknown08; // Inferred role: file range number plus one, 0 for none; original member name unknown.
  u8 unknown0a;  // Inferred role: copied from byte 10 of the header entry (setupInfo 0x71008b585c); original member name unknown.
  u8 _0b[1];
};

static_assert(sizeof(unknown771) == 0x0c, "");

// The previous and next links (unknown08, unknown10) are the members of the non-polymorphic base unknown199, as in DrCalcTexStmObj: the
// constructors (0x71008b5290, 0x71008b5948, 0x71008b5a60) store the link at 0x10 before the vptr and pair the link at 0x08 with it.
class DrCalcStmListObj : public IWorkEvent, public unknown199<DrCalcStmListObj> {
public:
  enum DrTexUseMode {
    DR_TEX_USE_MODE_UNKNOWN_0, // Inferred role: none; original name unknown.
    DR_TEX_USE_MODE_UNKNOWN_1, // Inferred role: low; original name unknown.
    DR_TEX_USE_MODE_UNKNOWN_2, // Inferred role: middle; original name unknown.
  };

  DrCalcStmListObj(const char *name, const u8 *header, u32 hash);
  DrCalcStmListObj(const char *name, u32 hash);
  DrCalcStmListObj(u32 size);
  ~DrCalcStmListObj() override;
  void initInfo();
  void release();
  void setupInfo(const u8 *header, bool isSetup);
  void setHeaderInfo(const u8 *header);
  void updateHeaderInfo();
  bool isResSafe() const;
  unknown035 *getResObj(u32 index);
  unknown035 *getResVertexObj();
  unknown035 *getResShaderObj();
  bool isResChange() const;
  bool isResSub() const;
  bool isResTex() const;
  void setUseMode(DrTexUseMode mode);
  grlib::CGLibTextureBuffer *getTexObj(u32 index);
  void *getAdder();
  unknown035 *getResLowTexObj();
  bool texstm_size_alloc();
  bool texstm_requestWait();
  bool texstm_size_Wait();
  void setupReadCheck();
  bool texstm_notfileWait();
  bool texstm_oldVerWait();
  bool texstm_stmchk_setWait();
  bool texstm_defReadWait();
  bool texstm_fastReadWait();
  bool texstm_defMidTexWait();
  bool texstm_stmchk_topWait();
  bool texstm_stmchk_topheader();
  bool texstm_stmchk_topLast();
  bool texstm_defErrWait();
  bool texstm_defMidtexErrWait();
  bool texstm_defMidTexUpdate();
  bool texstm_defHeightWait();
  bool texstm_defHeightRelease();
  bool texstm_fastErrWait();
  bool texstm_deTexCheck();
  bool texstm_checkTexStm();
  bool texstm_defupdate();
  bool OnFileEvent(EventFileTh *event) override;
  bool texstm_defRead();
  void chacheTexClear();
  void chacheDefClear();
  void update();
  void callUpdate(DrStmListAfterArg &arg);
  void afterUpdate(DrStmListAfterArg &arg);
  void memChkUpdate(DrStmListAfterArg &arg);
  void apiUpdate();

  void *unknown18;              // Inferred role: unused, only cleared; original member name unknown.
  void *unknown20;              // Inferred role: memory block of the tables; original member name unknown.
  DrCalcTexStmObj **unknown28;  // Inferred role: tex stream objects; original member name unknown.
  unknown035 *unknown30[2];     // Inferred role: res; original member name unknown.
  FileHandleTh *m_fileHandleTh; // Inferred role: file handle; original member name unknown.
  DrCalcTexStmObj *unknown48;   // Inferred role: tex stream object; original member name unknown.
  DrCalcTexStmObj *unknown50;   // Inferred role: read check tex stream object; original member name unknown.
  s8 unknown58;                 // Inferred role: height wait count; original member name unknown.
  u8 _59[0x5a - 0x59];
  s16 unknown5a; // Inferred role: tex stream object index kept during the height read; original member name unknown.
  u8 _5c[0x60 - 0x5c];
  unknown771 *unknown60; // Inferred role: cumulative end offsets of the objects read at once, read by texstm_defMidTexWait (0x71008b7364); original member name unknown.
  unknown770 *unknown68; // Inferred role: file ranges, read by texstm_checkTexStm (0x71008b60b0) and texstm_deTexCheck (0x71008b635c); original member name unknown.
  u16 unknown70;         // Inferred role: first read range index; original member name unknown.
  u16 unknown72;         // Inferred role: second read range index; original member name unknown.
  u16 unknown74;         // Inferred role: vertex res index; original member name unknown.
  u16 unknown76;         // Inferred role: shader res index; original member name unknown.
  u16 unknown78;         // Inferred role: low texture res index; original member name unknown.
  u16 unknown7a;         // Inferred role: first texture entry index; original member name unknown.
  u16 unknown7c;         // Inferred role: end texture entry index; original member name unknown.
  u8 _7e[0x80 - 0x7e];
  u32 unknown80; // Inferred role: state flags; original member name unknown.
  u32 unknown84; // Inferred role: error wait size; original member name unknown.
  u32 unknown88; // Inferred role: wait state; original member name unknown.
  s16 unknown8c; // Inferred role: wait frames; original member name unknown.
  s16 unknown8e; // Inferred role: unused frames; original member name unknown.
  s16 unknown90; // Inferred role: mid texture update wait frames; original member name unknown.
  u8 _92[0x94 - 0x92];
  u32 unknown94; // Inferred role: tex stream count; original member name unknown.
  s32 unknown98; // Inferred role: resident size; original member name unknown.
  u32 unknown9c; // Inferred role: size of a size mode object; original member name unknown.
  s16 unknowna0; // Inferred role: entry count; original member name unknown.
  s16 unknowna2; // Inferred role: tex stream object max; original member name unknown.
  s16 unknowna4; // Inferred role: tex stream count; original member name unknown.
  s16 unknowna6; // Inferred role: reference count; original member name unknown.
  s16 unknowna8; // Inferred role: error wait count; original member name unknown.
  s16 unknownaa; // Inferred role: request wait count; original member name unknown.
  u8 _ac[0xb0 - 0xac];
  DrCalcStmWork m_drCalcStmWork;  // Inferred role: textures and vertex object; original member name unknown.
  s32 unknownc8;                  // Inferred role: current use mode; original member name unknown.
  s32 unknowncc[2];               // Inferred role: use mode per buffer; original member name unknown.
  mm::mtl::FixStr<256> unknownd4; // Inferred role: list name; original member name unknown.
  u32 unknown1d8;                 // Inferred role: name hash; original member name unknown.
  u8 _1dc[0x1e0 - 0x1dc];
  bool (DrCalcStmListObj::*unknown1e0)(); // Inferred role: current state function; original member name unknown.
  bool (DrCalcStmListObj::*unknown1f0)(); // Inferred role: read check state function; original member name unknown.
  bool (DrCalcStmListObj::*unknown200)(); // Inferred role: request state function; original member name unknown.
};

static_assert(offsetof(DrCalcStmListObj, unknown08) == 0x08, "");
static_assert(offsetof(DrCalcStmListObj, unknown10) == 0x10, "");
static_assert(offsetof(DrCalcStmListObj, unknown18) == 0x18, "");
static_assert(offsetof(DrCalcStmListObj, unknown20) == 0x20, "");
static_assert(offsetof(DrCalcStmListObj, unknown28) == 0x28, "");
static_assert(offsetof(DrCalcStmListObj, unknown30) == 0x30, "");
static_assert(offsetof(DrCalcStmListObj, m_fileHandleTh) == 0x40, "");
static_assert(offsetof(DrCalcStmListObj, unknown48) == 0x48, "");
static_assert(offsetof(DrCalcStmListObj, unknown50) == 0x50, "");
static_assert(offsetof(DrCalcStmListObj, unknown58) == 0x58, "");
static_assert(offsetof(DrCalcStmListObj, unknown5a) == 0x5a, "");
static_assert(offsetof(DrCalcStmListObj, unknown60) == 0x60, "");
static_assert(offsetof(DrCalcStmListObj, unknown68) == 0x68, "");
static_assert(offsetof(DrCalcStmListObj, unknown70) == 0x70, "");
static_assert(offsetof(DrCalcStmListObj, unknown72) == 0x72, "");
static_assert(offsetof(DrCalcStmListObj, unknown74) == 0x74, "");
static_assert(offsetof(DrCalcStmListObj, unknown76) == 0x76, "");
static_assert(offsetof(DrCalcStmListObj, unknown78) == 0x78, "");
static_assert(offsetof(DrCalcStmListObj, unknown7a) == 0x7a, "");
static_assert(offsetof(DrCalcStmListObj, unknown7c) == 0x7c, "");
static_assert(offsetof(DrCalcStmListObj, unknown80) == 0x80, "");
static_assert(offsetof(DrCalcStmListObj, unknown84) == 0x84, "");
static_assert(offsetof(DrCalcStmListObj, unknown88) == 0x88, "");
static_assert(offsetof(DrCalcStmListObj, unknown8c) == 0x8c, "");
static_assert(offsetof(DrCalcStmListObj, unknown8e) == 0x8e, "");
static_assert(offsetof(DrCalcStmListObj, unknown90) == 0x90, "");
static_assert(offsetof(DrCalcStmListObj, unknown94) == 0x94, "");
static_assert(offsetof(DrCalcStmListObj, unknown98) == 0x98, "");
static_assert(offsetof(DrCalcStmListObj, unknown9c) == 0x9c, "");
static_assert(offsetof(DrCalcStmListObj, unknowna0) == 0xa0, "");
static_assert(offsetof(DrCalcStmListObj, unknowna2) == 0xa2, "");
static_assert(offsetof(DrCalcStmListObj, unknowna4) == 0xa4, "");
static_assert(offsetof(DrCalcStmListObj, unknowna6) == 0xa6, "");
static_assert(offsetof(DrCalcStmListObj, unknowna8) == 0xa8, "");
static_assert(offsetof(DrCalcStmListObj, unknownaa) == 0xaa, "");
static_assert(offsetof(DrCalcStmListObj, m_drCalcStmWork) == 0xb0, "");
static_assert(offsetof(DrCalcStmListObj, unknownc8) == 0xc8, "");
static_assert(offsetof(DrCalcStmListObj, unknowncc) == 0xcc, "");
static_assert(offsetof(DrCalcStmListObj, unknown1e0) == 0x1e0, "");
static_assert(offsetof(DrCalcStmListObj, unknownd4) == 0xd4, "");
static_assert(offsetof(DrCalcStmListObj, unknown1d8) == 0x1d8, "");
static_assert(offsetof(DrCalcStmListObj, unknown1f0) == 0x1f0, "");
static_assert(offsetof(DrCalcStmListObj, unknown200) == 0x200, "");

} // namespace ml
