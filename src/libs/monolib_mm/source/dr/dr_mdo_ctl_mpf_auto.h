#pragma once
#include <stddef.h>

#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "types.h"

namespace ml {
class DrCalcViewWork;
class DrMdoCtlMpfWork;
class DrMdoMpfMan;
struct MdsMpfAutoPosData;
struct MdsMpfAutoPosTree;
struct _MPFWorkAutoInf;
struct _MPFWorkAutoPos;

// Inferred role: pair of floats of the float table of the auto mpf resource, read per axis (x and z) from a tree node; original type name unknown.
// Evidence: DrMdoCtlMpfAuto::gridColiRangeChk (1.0.0: 0x71007fd238) indexes the table in steps of 8 bytes and reads both halves of the entries named by +0x04 and +0x06 of a tree node.
struct unknown515 {
  f32 unknown00; // Inferred role: x; original member name unknown.
  f32 unknown04; // Inferred role: z; original member name unknown.
};

static_assert(sizeof(unknown515) == 0x08, "");

// Inferred role: color of a polygon vertex, four bytes; original type name unknown.
// Evidence: DrMdoCtlMpfAuto::calcColiChk (1.0.0: 0x71007fb64c) reads four bytes per vertex from tables walked in steps of 4.
struct alignas(4) unknown516 {
  u8 unknown00; // Inferred role: red; original member name unknown.
  u8 unknown01; // Inferred role: green; original member name unknown.
  u8 unknown02; // Inferred role: blue; original member name unknown.
  u8 unknown03; // Inferred role: alpha; original member name unknown.
};

static_assert(sizeof(unknown516) == 0x04, "");

// Name from the game symbol ml::DrMdoCtlMpfAuto::calcColiChk(ml::MdsMpfAutoPoli const*); layout inferred, the original member names are unknown.
// Inferred role: polygon of the auto mpf resource.
struct MdsMpfAutoPoli {
  u32 unknown00; // Inferred role: index of vertex 0; original member name unknown.
  u32 unknown04; // Inferred role: index of vertex 1; original member name unknown.
  u32 unknown08; // Inferred role: index of vertex 2; original member name unknown.
  u32 unknown0c; // Inferred role: color index of vertex 0; original member name unknown.
  u32 unknown10; // Inferred role: color index of vertex 1; original member name unknown.
  u32 unknown14; // Inferred role: color index of vertex 2; original member name unknown.
  u32 unknown18; // Inferred role: plane index; original member name unknown.
  u32 unknown1c; // Inferred role: normal index; original member name unknown.
  u32 unknown20; // Inferred role: layer mask; original member name unknown.
};

static_assert(sizeof(MdsMpfAutoPoli) == 0x24, "");

// Name from the game symbol ml::DrMdoCtlMpfAuto::calcHlvColiChk(ml::MdsMpfAutoHlvPoli const*); layout inferred, the original member names are unknown.
// Inferred role: polygon of the hlv part of the auto mpf resource.
struct MdsMpfAutoHlvPoli {
  u32 unknown00; // Inferred role: index of vertex 0; original member name unknown.
  u32 unknown04; // Inferred role: index of vertex 1; original member name unknown.
  u32 unknown08; // Inferred role: index of vertex 2; original member name unknown.
  u32 unknown0c; // Inferred role: color index of vertex 0; original member name unknown.
  u32 unknown10; // Inferred role: color index of vertex 1; original member name unknown.
  u32 unknown14; // Inferred role: color index of vertex 2; original member name unknown.
  u32 unknown18; // Inferred role: normal index of the face; original member name unknown.
  u32 unknown1c; // Inferred role: normal index of edge 0; original member name unknown.
  u32 unknown20; // Inferred role: normal index of edge 1; original member name unknown.
  u32 unknown24; // Inferred role: normal index of edge 2; original member name unknown.
  f32 unknown28; // Inferred role: plane distance of the face; original member name unknown.
  u32 unknown2c; // Inferred role: layer mask; original member name unknown.
};

static_assert(sizeof(MdsMpfAutoHlvPoli) == 0x30, "");

// Inferred role: object data of the auto mpf resource, 0xc bytes per object; original type name unknown.
// Layout evidence: DrMdoCtlMpfAuto::autoMpfCalc (1.0.0: 0x71007fa060) reads the bytes at +0x00, +0x01, +0x04 and +0x05 and the float at +0x08 of each object, StockPoint (0x71007fc800) the byte at
// +0x02.
struct unknown510 {
  u8 unknown00; // Inferred role: unknown, added to the frame offset of the view; original member name unknown.
  u8 unknown01; // Inferred role: kind, 3 selects ChagPoliCalcLayer; original member name unknown.
  u8 unknown02; // Inferred role: color randomness; original member name unknown.
  u8 _03;
  u8 unknown04; // Inferred role: bit shift of the layer mask; original member name unknown.
  u8 unknown05; // Inferred role: layer argument; original member name unknown.
  u8 _06[0x08 - 0x06];
  f32 unknown08; // Inferred role: range value; original member name unknown.
};

static_assert(sizeof(unknown510) == 0x0c, "");

// Inferred role: node of the grid tree of the auto mpf resource; original type name unknown.
// Layout evidence: DrMdoCtlMpfAuto::gridColiRangeChk (1.0.0: 0x71007fd238): the offset of the grid cells at +0x00, the indexes of the two float table entries at +0x04 and +0x06 (halfwords), the
// word at +0x08 (layer mask in the low 16 bits, grid width in bits 16 to 23, grid depth in bits 24 to 31), read with halfword loads by gridTreeColiCalc (0x71007fc640, 0x71007fc6a4); the children are
// 0xc bytes apart (0x71007fd400).
struct MdsMpfAutoTree {
  u32 unknown00; // Inferred role: offset of the grid cells in the grid table; original member name unknown.
  u16 unknown04; // Inferred role: float table entry of the inverse cell size; original member name unknown.
  u16 unknown06; // Inferred role: float table entry of the origin; original member name unknown.
  u16 unknown08; // Inferred role: layer mask; original member name unknown.
  u8 unknown0a;  // Inferred role: grid width; original member name unknown.
  u8 unknown0b;  // Inferred role: grid depth; original member name unknown.
};

static_assert(offsetof(MdsMpfAutoTree, unknown04) == 0x04, "");
static_assert(offsetof(MdsMpfAutoTree, unknown08) == 0x08, "");
static_assert(sizeof(MdsMpfAutoTree) == 0x0c, "");

// Name from the game symbols; layout inferred, the original member names are unknown.
struct _wkMpfAutoBuff {
  f32 unknown00;                                // Inferred role: maximum x; original member name unknown.
  f32 unknown04;                                // Inferred role: maximum z; original member name unknown.
  f32 unknown08;                                // Inferred role: minimum x; original member name unknown.
  f32 unknown0c;                                // Inferred role: minimum z; original member name unknown.
  const MdsMpfAutoPoli *unknown10;              // Inferred role: poli data; original member name unknown.
  const unknown515 *unknown18;                  // Inferred role: vertices, x and z; original member name unknown.
  const mm::Vec3NA *unknown20;                  // Inferred role: planes, x and z gradients and height; original member name unknown.
  const mm::Vec3NA *unknown28;                  // Inferred role: normals; original member name unknown.
  const unknown516 *unknown30;                  // Inferred role: vertex colors; original member name unknown.
  const MdsMpfAutoTree *m_mdsMpfAutoTree;       // Inferred role: trees; original member name unknown.
  const u32 *unknown40;                         // Inferred role: poli index table; original member name unknown.
  const u32 *unknown48;                         // Inferred role: grid table; original member name unknown.
  const unknown515 *unknown50;                  // Inferred role: float table; original member name unknown.
  const MdsMpfAutoPosData *m_mdsMpfAutoPosData; // Inferred role: position data; original member name unknown.
  const MdsMpfAutoPosTree *m_mdsMpfAutoPosTree; // Inferred role: position trees; original member name unknown.
  const u32 *unknown68;                         // Inferred role: position index table; original member name unknown.
};

static_assert(offsetof(_wkMpfAutoBuff, unknown0c) == 0x0c, "");
static_assert(offsetof(_wkMpfAutoBuff, unknown10) == 0x10, "");
static_assert(offsetof(_wkMpfAutoBuff, m_mdsMpfAutoTree) == 0x38, "");
static_assert(offsetof(_wkMpfAutoBuff, m_mdsMpfAutoPosTree) == 0x60, "");
static_assert(offsetof(_wkMpfAutoBuff, unknown68) == 0x68, "");
static_assert(sizeof(_wkMpfAutoBuff) == 0x70, "");

// Inferred role: node of the position tree of the auto mpf resource; original type name unknown.
// Layout evidence: DrMdoCtlMpfAuto::gridColiInstPosRangeChk (1.0.0: 0x71007fd448): the bounds at +0x00..+0x0c (compared with the range of the controller), the two index offsets at +0x10 and +0x14,
// the two 16 bit counts read with one word load at +0x18 (0x71007fd4c0) and the layer mask at +0x1c; the children are 0x20 bytes apart (0x71007fd4e4).
struct MdsMpfAutoPosTree {
  f32 unknown00; // Inferred role: maximum x; original member name unknown.
  f32 unknown04; // Inferred role: maximum z; original member name unknown.
  f32 unknown08; // Inferred role: minimum x; original member name unknown.
  f32 unknown0c; // Inferred role: minimum z; original member name unknown.
  u32 unknown10; // Inferred role: offset of the child nodes in the position index table; original member name unknown.
  u32 unknown14; // Inferred role: offset of the position data in the position index table; original member name unknown.
  u16 unknown18; // Inferred role: child node count; original member name unknown.
  u16 unknown1a; // Inferred role: position data count; original member name unknown.
  u32 unknown1c; // Inferred role: layer mask; original member name unknown.
};

static_assert(offsetof(MdsMpfAutoPosTree, unknown10) == 0x10, "");
static_assert(offsetof(MdsMpfAutoPosTree, unknown1c) == 0x1c, "");
static_assert(sizeof(MdsMpfAutoPosTree) == 0x20, "");

// Inferred role: position data of the auto mpf resource; original type name unknown.
// Layout evidence: DrMdoCtlMpfAuto::gridColiInstPosRangeChk (1.0.0: 0x71007fd448): the elements are 0xc0 bytes apart (0x71007fd520), the bounds at +0xa0..+0xac and the layer mask at +0xb4 are read.
struct MdsMpfAutoPosData {
  mm::Mat44 unknown00; // Inferred role: matrix applied to the hit point and normal; original member name unknown.
  mm::Mat44 unknown40; // Inferred role: matrix of the position data, applied to the current point; original member name unknown.
  f32 unknown80[3];    // Inferred role: reciprocal of the ray direction; original member name unknown.
  u8 _8c[0x90 - 0x8c];
  mm::Vec3 unknown90; // Inferred role: direction of the collision ray in the space of the position data; original member name unknown.
  f32 unknowna0;      // Inferred role: maximum x; original member name unknown.
  f32 unknowna4;      // Inferred role: maximum z; original member name unknown.
  f32 unknowna8;      // Inferred role: minimum x; original member name unknown.
  f32 unknownac;      // Inferred role: minimum z; original member name unknown.
  u8 _b0[0xb4 - 0xb0];
  u32 unknownb4; // Inferred role: layer mask; original member name unknown.
  u32 unknownb8; // Inferred role: index of the hlv poli tree of the position data; original member name unknown.
  u8 _bc[0xc0 - 0xbc];
};

static_assert(offsetof(MdsMpfAutoPosData, unknowna0) == 0xa0, "");
static_assert(offsetof(MdsMpfAutoPosData, unknownb4) == 0xb4, "");
static_assert(sizeof(MdsMpfAutoPosData) == 0xc0, "");

// Inferred role: node of the hlv poli tree of the auto mpf resource; original type name unknown.
struct MdsMpfAutoHlvPoliTree {
  f32 unknown00[3]; // Inferred role: box maximum; original member name unknown.
  f32 unknown0c[3]; // Inferred role: box minimum; original member name unknown.
  u32 unknown18;    // Inferred role: first child index or polygon index; original member name unknown.
  u16 unknown1c;    // Inferred role: child count; original member name unknown.
  u16 unknown1e;    // Inferred role: polygon count; original member name unknown.
  u32 unknown20;    // Inferred role: layer mask; original member name unknown.
};

static_assert(sizeof(MdsMpfAutoHlvPoliTree) == 0x24, "");

// Inferred role: height and color of a stocked point; original type name unknown.
struct unknown512 {
  f32 unknown00; // Inferred role: height; original member name unknown.
  // The game uses both views of the color, as in unknown513: StockTempPoint (0x71007fcd1c) copies the whole word, StockPoint (0x71007fc800) reads its bytes.
  union {
    u32 unknown04;        // Inferred role: color word; original member name unknown.
    unknown516 unknown05; // Inferred role: color bytes; original member name unknown.
  };
};

static_assert(sizeof(unknown512) == 0x08, "");

// Inferred role: point of a work list, copied by value from the current point (0xd0) of the controller; original type name unknown.
// Evidence: StockWorkPoint (0x71007fd6ac) copies 0x20 bytes from 0xd0 to the elements of the tables at 0x108, and setHeMemWork (0x71007fb4b4)
// copies count << 5 bytes of them into the work block.
struct unknown513 {
  // Layout evidence: DrMdoCtlMpfAuto::caclTreePoliColi (1.0.0: 0x71007fcdd0) reads the three components through the conversion of the 12 byte vector.
  mm::Vec3NA unknown00; // Inferred role: position; original member name unknown.
  // The game uses both views of the color: StockTempPoint (0x71007fcd1c) copies the whole word, calcColiChk (0x71007fb64c) writes its bytes.
  union {
    u32 unknown0c;        // Inferred role: color word; original member name unknown.
    unknown516 unknown0d; // Inferred role: color bytes; original member name unknown.
  };
  f32 unknown10; // Inferred role: normal x; original member name unknown.
  f32 unknown14; // Inferred role: normal y; original member name unknown.
  f32 unknown18; // Inferred role: normal z; original member name unknown.
  f32 unknown1c; // Inferred role: fade alpha, updated by createAutoBillRenderList; original member name unknown.
};

static_assert(sizeof(unknown513) == 0x20, "");

// Name from the game symbol ml::DrResMdoSeamWrkMpf::seachMpfPoliPos(ml::MdsMpfAutoHead const*, ...); layout inferred, the original member names are unknown.
// Inferred role: auto mpf resource header.
struct MdsMpfAutoHead {
  s32 unknown00; // Inferred role: object count; original member name unknown.
  u32 unknown04; // Inferred role: object data offset; original member name unknown.
  u32 unknown08; // Inferred role: poli data offset; original member name unknown.
  u32 unknown0c; // Inferred role: hlv poli data offset; original member name unknown.
  u32 unknown10; // Inferred role: unknown data offset; original member name unknown.
  u32 unknown14; // Inferred role: unknown data offset; original member name unknown.
  u32 unknown18; // Inferred role: unknown data offset; original member name unknown.
  u32 unknown1c; // Inferred role: tree data offset; original member name unknown.
  u32 unknown20; // Inferred role: poli index table offset; original member name unknown.
  u32 unknown24; // Inferred role: grid table offset; original member name unknown.
  u32 unknown28; // Inferred role: float table offset; original member name unknown.
  f32 unknown2c; // Inferred role: maximum x of the buffer; original member name unknown.
  f32 unknown30; // Inferred role: maximum z of the buffer; original member name unknown.
  f32 unknown34; // Inferred role: minimum x of the buffer; original member name unknown.
  f32 unknown38; // Inferred role: minimum z of the buffer; original member name unknown.
  s32 unknown3c; // Inferred role: position data check, -13 when valid; original member name unknown.
  u32 unknown40; // Inferred role: position data offset; original member name unknown.
  u32 unknown44; // Inferred role: position tree offset; original member name unknown.
  u32 unknown48; // Inferred role: position index table offset; original member name unknown.
  u32 unknown4c; // Inferred role: hlv poli tree offset; original member name unknown.
  u32 unknown50; // Inferred role: hlv poli offset; original member name unknown.
  u32 unknown54; // Inferred role: unknown data offset; original member name unknown.
  u32 unknown58; // Inferred role: unknown data offset; original member name unknown.
  u32 unknown5c; // Inferred role: polygon table offset; original member name unknown.
};

class DrMdoCtlMpfAuto {
public:
  DrMdoCtlMpfAuto();
  ~DrMdoCtlMpfAuto();
  void setupAutoMpf(const u8 *data, const u8 *autoData, u8 *work);
  static int calcWorkSize(const u8 *autoData);
  void autoMpfRelease();
  void changeMemAutoMpf(const u8 *data, const u8 *autoData);
  void resetPrePos();
  void setBuffTbl(_wkMpfAutoBuff **table, int count);
  void SeqListCount();
  void memChgMinWork(_MPFWorkAutoInf *&work);
  void DebugUpdateMem(_MPFWorkAutoInf *work, int index);
  void gridColiCalc();
  bool gridInstColiCalc();
  bool gridChkColiRange(f32 maxX, f32 minX, f32 maxZ, f32 minZ);
  bool gridColiInstPosRangeChk(const MdsMpfAutoPosTree *tree);
  void StockTempPoint();
  void gridTreeColiCalc(const MdsMpfAutoTree *tree);
  bool gridColiRangeChk(const MdsMpfAutoTree *tree);
  void seachInstTree(const MdsMpfAutoPosTree *tree);
  bool StockPoint();
  void autoMpfCalc(bool isFlag, bool isEnable, DrCalcViewWork *view, DrMdoCtlMpfWork *work, DrMdoMpfMan *man);
  bool ChagPoliCalc(mm::Vec3 *prePos, int index, int level, f32 range, const mm::Vec3 &viewPos);
  bool ChagPoliCalcRange(mm::Vec3 *prePos, int index, int level, f32 range, const mm::Vec3 &viewPos);
  bool ChagPoliCalcLayer(mm::Vec3 *prePos, int index, int level, f32 range, const mm::Vec3 &viewPos, int layer);
  void CreateDisplayList(DrCalcViewWork *view, DrMdoCtlMpfWork *work);
  void getMemWork(_MPFWorkAutoInf *work);
  bool setHeMemWork(int index);
  bool StockWorkPoint();
  void calcFreeMemWork(u32 mask);
  _MPFWorkAutoInf *unknown1047(int index, _MPFWorkAutoInf *work); // Inferred helper: unlinks a block of a work list; original name unknown.
  void caclTreePoliColi(const MdsMpfAutoHlvPoliTree *tree);
  bool calcColiChk(const MdsMpfAutoPoli *poli);
  bool calcHlvColiChk(const MdsMpfAutoHlvPoli *poli);
  bool unknown521(const unknown516 &color, const mm::Vec3 &colorA, f32 alphaA, f32 distanceA, const mm::Vec3 &colorB, f32 alphaB, f32 distanceB);
  bool unknown524(const unknown516 &color, const mm::Vec3 &colorA, f32 alphaA, f32 distanceA, const mm::Vec3 &colorB, f32 alphaB,
                  f32 distanceB);                                                                                    // Inferred helper: unknown521 for the hlv data; original name unknown.
  bool unknown518(const unknown516 &color);                                                                          // Inferred helper: takes the color of a vertex; original name unknown.
  bool unknown519(const mm::Vec3 &colorA, f32 alphaA, f32 weightA, const mm::Vec3 &colorB, f32 alphaB, f32 weightB); // Inferred helper: mixes two colors; original name unknown.
  void gridTreeInstColiCalc(const MdsMpfAutoHlvPoliTree *tree, const MdsMpfAutoPosData *data);

  const MdsMpfAutoHead *unknown00;                      // Inferred role: resource header; original member name unknown.
  const unknown510 *unknown08;                          // Inferred role: object data; original member name unknown.
  const MdsMpfAutoHlvPoli *unknown10;                   // Inferred role: hlv poli data; original member name unknown.
  const mm::Vec3 *unknown18;                            // Inferred role: hlv vertices; original member name unknown.
  const mm::Vec3 *unknown20;                            // Inferred role: hlv normals; original member name unknown.
  const MdsMpfAutoHlvPoliTree *m_mdsMpfAutoHlvPoliTree; // Inferred role: hlv poli trees; original member name unknown.
  const u32 *unknown30;                                 // Inferred role: tree index table; original member name unknown.
  const unknown516 *unknown38;                          // Inferred role: hlv vertex colors; original member name unknown.
  const MdsMpfAutoPosData *unknown40;                   // Inferred role: current position data; original member name unknown.
  const unknown510 *unknown48;                          // Inferred role: current object data; original member name unknown.
  _wkMpfAutoBuff *unknown50;                            // Inferred role: first buffer; original member name unknown.
  _wkMpfAutoBuff *unknown58;                            // Inferred role: current buffer; original member name unknown.
  _wkMpfAutoBuff **unknown60;                           // Inferred role: buffer table; original member name unknown.
  s32 unknown68;                                        // Inferred role: buffer table count; original member name unknown.
  s32 unknown6c;                                        // Inferred role: unknown value cleared by the constructor; original member name unknown.
  s32 unknown70;                                        // Inferred role: unknown value cleared by the constructor; original member name unknown.
  s32 unknown74;                                        // Inferred role: cleared by setupAutoMpf; original member name unknown.
  s32 unknown78;                                        // Inferred role: alpha of the stocked point color; original member name unknown.
  s32 unknown7c;                                        // Inferred role: current work list index; original member name unknown.
  s32 unknown80;                                        // Inferred role: sequence index; original member name unknown.
  s32 unknown84;                                        // Inferred role: unknown value cleared by the constructor; original member name unknown.
  f32 unknown88;                                        // Inferred role: range maximum x; original member name unknown.
  f32 unknown8c;                                        // Inferred role: range minimum x; original member name unknown.
  f32 unknown90;                                        // Inferred role: range maximum z; original member name unknown.
  f32 unknown94;                                        // Inferred role: range minimum z; original member name unknown.
  s32 unknown98;                                        // Inferred role: auto parameter copied to the work lists; original member name unknown.
  s32 unknown9c;                                        // Inferred role: auto parameter copied to the work lists; original member name unknown.
  f32 unknowna0;                                        // Inferred role: auto parameter copied to the work lists; original member name unknown.
  f32 unknowna4;                                        // Inferred role: auto parameter copied to the work lists; original member name unknown.
  s32 unknowna8;                                        // Inferred role: auto parameter copied to the work lists; original member name unknown.
  f32 unknownac;                                        // Inferred role: auto parameter copied to the work lists; original member name unknown.
  mm::Vec3 unknownb0;                                   // Inferred role: current point in the space of the position data; original member name unknown.
  mm::Vec3 *unknownc0;                                  // Inferred role: previous positions; original member name unknown.
  u8 _c8[0xd0 - 0xc8];
  unknown513 unknownd0;           // Inferred role: current point; original member name unknown.
  unknown512 *unknownf0;          // Inferred role: stocked points; original member name unknown.
  s32 unknownf8;                  // Inferred role: stocked point count; original member name unknown.
  f32 unknownfc;                  // Inferred role: height tolerance of the work lists; original member name unknown.
  s32 unknown100;                 // Inferred role: used work list count; original member name unknown.
  s32 unknown104;                 // Inferred role: next work list index; original member name unknown.
  _MPFWorkAutoPos *unknown108[5]; // Inferred role: points of the work lists; original member name unknown.
  f32 unknown130[5];              // Inferred role: mean height of the work lists; original member name unknown.
  s32 unknown144[5];              // Inferred role: point count of the work lists; original member name unknown.
  _MPFWorkAutoInf **unknown158;   // Inferred role: work lists; original member name unknown.
  _MPFWorkAutoInf **unknown160;   // Inferred role: work list tails; original member name unknown.
  DrMdoMpfMan *m_drMdoMpfMan;     // Inferred role: mpf manager; original member name unknown.
};

static_assert(offsetof(MdsMpfAutoHead, unknown04) == 0x04, "");
static_assert(offsetof(MdsMpfAutoHead, unknown3c) == 0x3c, "");
static_assert(offsetof(MdsMpfAutoHead, unknown48) == 0x48, "");
static_assert(offsetof(MdsMpfAutoHead, unknown5c) == 0x5c, "");
static_assert(sizeof(MdsMpfAutoHead) == 0x60, "");
static_assert(offsetof(DrMdoCtlMpfAuto, m_mdsMpfAutoHlvPoliTree) == 0x28, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown58) == 0x58, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown60) == 0x60, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown68) == 0x68, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown70) == 0x70, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown80) == 0x80, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown88) == 0x88, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknownc0) == 0xc0, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknownd0) == 0xd0, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknownf0) == 0xf0, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknownf8) == 0xf8, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknownfc) == 0xfc, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown100) == 0x100, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown108) == 0x108, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown130) == 0x130, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown144) == 0x144, "");
static_assert(offsetof(DrMdoCtlMpfAuto, unknown158) == 0x158, "");
static_assert(offsetof(DrMdoCtlMpfAuto, m_drMdoMpfMan) == 0x168, "");
static_assert(sizeof(DrMdoCtlMpfAuto) == 0x170, "");

} // namespace ml
