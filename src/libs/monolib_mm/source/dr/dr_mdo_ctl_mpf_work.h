#pragma once
#include <stddef.h>

#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace grlib {
class CGLibVtxInstans;
} // namespace grlib

namespace ml {
class DrCalcViewWork;
class DrMdoCtlMpfWork;
class DrMdoMpfMan;
class DrResMdoPntAlphaMan;
struct _MPFWorkAutoInf;
struct _wkMpfObjBuff;

// Inferred layout from DrResMdoSeamWrkMpf::calcMpfMatSetup (0x18 byte stride); member names unknown.
struct MdsMpfObjData {
  u8 unknown00; // Inferred role: flags; setupRenderListWork tests bit 1 at 0x71007f8d30. Original member name unknown.
  u8 _01[0x02 - 0x01];
  u16 unknown02; // Inferred role: scale in percent; original member name unknown.
  u8 _04[0x06 - 0x04];
  u16 unknown06; // Inferred role: object type; original member name unknown.
  f32 unknown08; // Inferred role: clip radius of an object; original member name unknown.
  f32 unknown0c; // Inferred role: range added to the radius of a tree node; original member name unknown. Read by DrMdoCtlMpfInst::calcInstMpf (0x71007f9fc4).
  u32 unknown10; // Inferred role: index of the first position of the object; original member name unknown.
  u8 _14[0x18 - 0x14];
};

static_assert(offsetof(MdsMpfObjData, unknown02) == 0x02, "");
static_assert(offsetof(MdsMpfObjData, unknown06) == 0x06, "");
static_assert(offsetof(MdsMpfObjData, unknown0c) == 0x0c, "");
static_assert(sizeof(MdsMpfObjData) == 0x18, "");

// Inferred layout: four colour bytes, the last one is the object type of the position data and the alpha of an instance; original type and member names unknown.
struct unknown737 {
  u8 unknown00;
  u8 unknown01;
  u8 unknown02;
  u8 unknown03;
};

static_assert(sizeof(unknown737) == 0x04, "");

// Inferred layout: position and colour; original member names unknown.
struct alignas(16) MdsMpfPosData {
  f32 unknown00;
  f32 unknown04;
  f32 unknown08;
  unknown737 unknown0c; // Inferred role: colour, byte 3 is the object type; original member name unknown.
};

static_assert(offsetof(MdsMpfPosData, unknown0c) == 0x0c, "");
static_assert(sizeof(MdsMpfPosData) == 0x10, "");

// Inferred role: store function of an object buffer, for position data or for auto work data; original type name unknown.
union unknown730 {
  void (DrMdoCtlMpfWork::*unknown00)(_wkMpfObjBuff *buff, const MdsMpfPosData *pos, int index);
  void (DrMdoCtlMpfWork::*unknown00_1)(_wkMpfObjBuff *buff, const _MPFWorkAutoInf *work, int index);
};

// Inferred role: list of position or auto work pointers of an object, continued by chunks of the temporary memory.
struct _wkMpfObjBuff {
  s32 unknown00;                 // Inferred role: entry count; original member name unknown.
  const void **unknown08;        // Inferred role: entries; original member name unknown.
  _wkMpfObjBuff *m_wkMpfObjBuff; // Inferred role: next chunk; original member name unknown.
  unknown730 unknown18;          // Inferred role: store function; original member name unknown.
};

static_assert(offsetof(_wkMpfObjBuff, unknown18) == 0x18, "");
static_assert(sizeof(_wkMpfObjBuff) == 0x28, "");

// Inferred role: chunk of the temporary memory continuing an object buffer; original type name unknown.
struct unknown732 {
  _wkMpfObjBuff m_wkMpfObjBuff; // Inferred role: buffer header; original member name unknown.
  const void *unknown28[64];    // Inferred role: entries; original member name unknown.
};

static_assert(offsetof(unknown732, unknown28) == 0x28, "");
static_assert(sizeof(unknown732) == 0x228, "");

struct _wkMpfAlphaObjBuff;

// Inferred role: store function of an alpha object buffer, for position data or for auto work data; original type name unknown.
union unknown731 {
  void (DrMdoCtlMpfWork::*unknown00)(_wkMpfAlphaObjBuff *buff, const MdsMpfPosData *pos, int index, f32 alpha);
  void (DrMdoCtlMpfWork::*unknown00_1)(_wkMpfAlphaObjBuff *buff, const _MPFWorkAutoInf *work, int index);
};

// Inferred role: list of position or auto work pointers of an object with an alpha value each, continued by chunks of the temporary memory.
struct _wkMpfAlphaObjBuff {
  s32 unknown00;                           // Inferred role: entry count; original member name unknown.
  const void **unknown08;                  // Inferred role: entries; original member name unknown.
  u8 *unknown10;                           // Inferred role: alpha values; original member name unknown.
  _wkMpfAlphaObjBuff *m_wkMpfAlphaObjBuff; // Inferred role: next chunk; original member name unknown.
  unknown731 unknown20;                    // Inferred role: store function; original member name unknown.
};

static_assert(offsetof(_wkMpfAlphaObjBuff, unknown20) == 0x20, "");
static_assert(sizeof(_wkMpfAlphaObjBuff) == 0x30, "");

// Inferred role: chunk of the temporary memory continuing an alpha object buffer without alpha values; original type name unknown.
struct unknown733 {
  _wkMpfAlphaObjBuff m_wkMpfAlphaObjBuff; // Inferred role: buffer header; original member name unknown.
  const void *unknown30[16];              // Inferred role: entries; original member name unknown.
};

static_assert(offsetof(unknown733, unknown30) == 0x30, "");
static_assert(sizeof(unknown733) == 0xb0, "");

// Inferred role: chunk of the temporary memory continuing an alpha object buffer; original type name unknown.
struct unknown734 {
  unknown733 unknown00; // Inferred role: buffer header and entries; original member name unknown.
  u8 unknownb0[16];     // Inferred role: alpha values; original member name unknown.
};

static_assert(offsetof(unknown734, unknownb0) == 0xb0, "");
static_assert(sizeof(unknown734) == 0xc0, "");

// Inferred role: entries and alpha values of the first chunk of an alpha object buffer; original type name unknown.
struct unknown735 {
  const void *unknown00[16]; // Inferred role: entries; original member name unknown.
  u8 unknown80[16];          // Inferred role: alpha values; original member name unknown.
};

static_assert(offsetof(unknown735, unknown80) == 0x80, "");
static_assert(sizeof(unknown735) == 0x90, "");

// Name from the game symbol of SetMpfBuffPosData; layout inferred: a 3x4 matrix (the scaled rotation in the first three columns, the position in the last), a colour and padding; original member
// names unknown.
struct _wkMpfInsMdlVertex {
  f32 unknown00[3][4]; // Inferred role: rows of the matrix; original member name unknown.
  // Inferred role: colour; createAutoMdlRenderList composes the whole word, the store functions write its alpha byte.
  union {
    unknown737 unknown30; // Inferred role: colour bytes; original member name unknown.
    u32 unknown30_1;      // Inferred role: colour word; original member name unknown.
  };
  u8 _34[0x38 - 0x34];
};

static_assert(offsetof(_wkMpfInsMdlVertex, unknown30) == 0x30, "");
static_assert(sizeof(_wkMpfInsMdlVertex) == 0x38, "");

void SetMpfBuffPosData(_wkMpfInsMdlVertex *vertex, f32, f32, f32 scale, f32 posX, f32 posY, f32 posZ, f32 dirX, f32 dirY, f32 dirZ, f32 angle);

// Inferred layout: the instance buffer of grouped models, a list of types followed by the instances; original type and member names unknown.
struct unknown738 {
  u32 unknown00[32]; // Inferred role: twice the type of each used group; original member name unknown.
  u8 unknown80[];    // Inferred role: instances of the groups; original member name unknown.
};

static_assert(offsetof(unknown738, unknown80) == 0x80, "");

// Inferred role: select buffer of an object, with the counts per type and the buffers of its positions.
struct _wkMpfObjSelect {
  u16 *unknown00;                // Inferred role: position counts per type; original member name unknown.
  u32 *unknown08;                // Inferred role: instance buffer offsets per used type; original member name unknown.
  u16 *unknown10;                // Inferred role: alpha position counts per type; original member name unknown.
  u32 *unknown18;                // Inferred role: alpha instance buffer offsets per used type; original member name unknown.
  u16 m_objChk;                  // Inferred role: object check; named after the game accessor ml::DrMdoCtlMpfWork::getObjChk.
  u16 unknown22;                 // Inferred role: flags, bit 0 selects the model lists, bit 2 groups the instances by type, bit 3 is set when alpha positions exist; original member name unknown.
  u16 unknown24;                 // Inferred role: index of the object data of the selection; original member name unknown.
  u16 unknown26;                 // Inferred role: number of used types; original member name unknown.
  u32 unknown28;                 // Inferred role: offset of the instance buffer; original member name unknown.
  u16 unknown2c;                 // Inferred role: size of the type list; original member name unknown.
  u16 unknown2e;                 // Inferred role: flags of the type list; original member name unknown.
  _wkMpfObjBuff *m_wkMpfObjBuff; // Inferred role: position buffer; original member name unknown.
  _wkMpfAlphaObjBuff *m_wkMpfAlphaObjBuff; // Inferred role: alpha position buffer; original member name unknown.
};

static_assert(offsetof(_wkMpfObjSelect, unknown08) == 0x08, "");
static_assert(offsetof(_wkMpfObjSelect, unknown10) == 0x10, "");
static_assert(offsetof(_wkMpfObjSelect, unknown18) == 0x18, "");
static_assert(offsetof(_wkMpfObjSelect, unknown26) == 0x26, "");
static_assert(offsetof(_wkMpfObjSelect, unknown28) == 0x28, "");
static_assert(offsetof(_wkMpfObjSelect, unknown2c) == 0x2c, "");
static_assert(offsetof(_wkMpfObjSelect, unknown2e) == 0x2e, "");
static_assert(offsetof(_wkMpfObjSelect, m_objChk) == 0x20, "");
static_assert(offsetof(_wkMpfObjSelect, unknown22) == 0x22, "");
static_assert(offsetof(_wkMpfObjSelect, m_wkMpfObjBuff) == 0x30, "");
static_assert(offsetof(_wkMpfObjSelect, m_wkMpfAlphaObjBuff) == 0x38, "");
static_assert(sizeof(_wkMpfObjSelect) == 0x40, "");

class DrMdoCtlMpfWork {
public:
  DrMdoCtlMpfWork();
  static int calcRenderListWork(int count, const MdsMpfObjData *data);
  void changeMemWork(const MdsMpfObjData *data);
  u32 getObjChk(int index);
  void createAutoList(int index, DrCalcViewWork *view, grlib::CGLibVtxInstans *instans);
  void createPosList(int index, grlib::CGLibVtxInstans *instans);
  void mpf_countSet(_wkMpfObjBuff *buff, const MdsMpfPosData *pos, int index);
  void auto_countSet(_wkMpfObjBuff *buff, const _MPFWorkAutoInf *work, int index);
  void mpf_alpha_countSet(_wkMpfAlphaObjBuff *buff, const MdsMpfPosData *pos, int index, f32 alpha);
  void auto_alpha_countSet(_wkMpfAlphaObjBuff *buff, const _MPFWorkAutoInf *work, int index);
  void mpf_changeSet(_wkMpfObjBuff *buff, const MdsMpfPosData *pos, int index);
  void auto_changeSet(_wkMpfObjBuff *buff, const _MPFWorkAutoInf *work, int index);
  void mpf_alpha_changeSet(_wkMpfAlphaObjBuff *buff, const MdsMpfPosData *pos, int index, f32 alpha);
  void auto_alpha_changeSet(_wkMpfAlphaObjBuff *buff, const _MPFWorkAutoInf *work, int index);
  void mpf_fastSet(_wkMpfObjBuff *buff, const MdsMpfPosData *pos, int index);
  void auto_fastSet(_wkMpfObjBuff *buff, const _MPFWorkAutoInf *work, int index);
  void mpf_alpha_fastSet(_wkMpfAlphaObjBuff *buff, const MdsMpfPosData *pos, int index, f32 alpha);
  void auto_alpha_fastSet(_wkMpfAlphaObjBuff *buff, const _MPFWorkAutoInf *work, int index);
  void stockObj(int index, const MdsMpfPosData *pos);
  void stockObj(int index, const MdsMpfPosData *pos, f32 alpha);
  void stockPos(int index, const _MPFWorkAutoInf *work);
  void stockAlphaPos(int index, const _MPFWorkAutoInf *work);
  int setupRenderListWork(u8 *work, int count, const MdsMpfObjData *data, DrMdoMpfMan *man);
  void beginList();
  void createPosMdlRenderList(_wkMpfObjSelect *select, grlib::CGLibVtxInstans *instans, f32 scale, _wkMpfObjBuff *buff, _wkMpfAlphaObjBuff *alphaBuff);
  void createPosBillRenderList(_wkMpfObjSelect *select, grlib::CGLibVtxInstans *instans, f32 scale, _wkMpfObjBuff *buff, _wkMpfAlphaObjBuff *alphaBuff);
  void createAutoMdlRenderList(_wkMpfObjSelect *select, DrCalcViewWork *view, grlib::CGLibVtxInstans *instans, f32 scale, _wkMpfObjBuff *buff, _wkMpfAlphaObjBuff *alphaBuff);
  void createAutoBillRenderList(_wkMpfObjSelect *select, DrCalcViewWork *view, grlib::CGLibVtxInstans *instans, f32 scale, _wkMpfObjBuff *buff, _wkMpfAlphaObjBuff *alphaBuff);

  u8 _00[0x08 - 0x00];
  u8 *unknown08;                            // Inferred role: object work cleared by beginList; original member name unknown.
  _wkMpfObjBuff **m_wkMpfObjBuff;           // Inferred role: object buffers per object; original member name unknown.
  _wkMpfAlphaObjBuff **m_wkMpfAlphaObjBuff; // Inferred role: alpha object buffers per object; original member name unknown.
  _wkMpfObjSelect *m_wkMpfObjSelect;        // Inferred role: object select buffers; original member name unknown.
  DrResMdoPntAlphaMan *unknown28;           // Inferred role: point alpha manager; original member name unknown.
  DrMdoMpfMan *m_drMdoMpfMan;               // Inferred role: mpf manager; original member name unknown.
  const MdsMpfObjData *m_mdsMpfObjData;     // Inferred role: object data; original member name unknown.
  s32 unknown40;                            // Inferred role: object count; original member name unknown.
};

static_assert(offsetof(DrMdoCtlMpfWork, unknown08) == 0x08, "");
static_assert(offsetof(DrMdoCtlMpfWork, unknown28) == 0x28, "");
static_assert(offsetof(DrMdoCtlMpfWork, unknown40) == 0x40, "");

static_assert(offsetof(DrMdoCtlMpfWork, m_wkMpfObjBuff) == 0x10, "");
static_assert(offsetof(DrMdoCtlMpfWork, m_wkMpfAlphaObjBuff) == 0x18, "");
static_assert(offsetof(DrMdoCtlMpfWork, m_wkMpfObjSelect) == 0x20, "");
static_assert(offsetof(DrMdoCtlMpfWork, m_drMdoMpfMan) == 0x30, "");
static_assert(offsetof(DrMdoCtlMpfWork, m_mdsMpfObjData) == 0x38, "");

// Name from the symbols (DrMdoCtlMpfWindCalc::init, calcUpdate); layout from init and DrMdoMpfMan's ctor (0xf0 byte stride).
class DrMdoCtlMpfWindCalc {
public:
  void init();
  void calcUpdate(f32 unknown1, f32 unknown2, f32 unknown3);

  mm::Vec3 unknown00[3]; // Inferred role: joint positions; original member name unknown.
  mm::Vec3 unknown30[3]; // Inferred role: joint velocities; original member name unknown.
  mm::Vec3 unknown60;    // Inferred role: wind direction; original member name unknown.
  mm::Mat44 unknown70;   // Inferred role: matrix; original member name unknown.
  mm::Mat44 unknownb0;   // Inferred role: matrix; original member name unknown.
};

static_assert(offsetof(DrMdoCtlMpfWindCalc, unknown60) == 0x60, "");
static_assert(offsetof(DrMdoCtlMpfWindCalc, unknown70) == 0x70, "");
static_assert(offsetof(DrMdoCtlMpfWindCalc, unknownb0) == 0xb0, "");
static_assert(sizeof(DrMdoCtlMpfWindCalc) == 0xf0, "");

} // namespace ml
