#pragma once
#include <stddef.h>

#include "grlib/cglib_vtl_mem_pool.h"
#include "grlib/cglib_vtx_index.h"
#include "grlib/cglib_vtx_vertex.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "types.h"

namespace cloud {

class CloudMdlParts;

// Inferred layout of the model part source record consumed by createMdlPolyUniform; original type
// name and member names unknown. Evidence: createMdlPolyUniform 0x71007c1088 reads the three
// 0x10-byte vectors at 0x00/0x10/0x20 (dot products at 0xb0..0xc8), a vector at 0x50, and four
// floats at 0x60..0x6c (scaled and reordered at 0xd0..0xec).
struct CMLObjData {
  mm::Vec4 unknown00;
  mm::Vec4 unknown10;
  mm::Vec4 unknown20;
  u8 _30[0x50 - 0x30];
  mm::Vec3 unknown50;
  f32 unknown60;
  f32 unknown64;
  f32 unknown68;
  f32 unknown6c;
};

static_assert(offsetof(CMLObjData, unknown10) == 0x10, "");
static_assert(offsetof(CMLObjData, unknown20) == 0x20, "");
static_assert(offsetof(CMLObjData, unknown50) == 0x50, "");
static_assert(offsetof(CMLObjData, unknown60) == 0x60, "");
static_assert(offsetof(CMLObjData, unknown6c) == 0x6c, "");
static_assert(sizeof(CMLObjData) == 0x70, "");

class CloudMdlDataObj {
public:
  // Inferred role: per-part table entry; original type name unknown.
  struct unknown001 : CMLObjData {
    f32 unknown70; // Inferred role: original member name unknown.
    f32 unknown74; // Inferred role: X uniform factor copied to CloudMdlParts::unknown80; original member name unknown.
    f32 unknown78; // Inferred role: original member name unknown.
    f32 unknown7c; // Inferred role: original member name unknown.
    f32 unknown80; // Inferred role: original member name unknown.
    f32 unknown84; // Inferred role: original member name unknown.
    f32 unknown88; // Inferred role: original member name unknown.
    f32 unknown8c; // Inferred role: original member name unknown.
    f32 unknown90; // Inferred role: original member name unknown.
    f32 unknown94; // Inferred role: original member name unknown.
    f32 unknown98; // Inferred role: original member name unknown.
    f32 unknown9c; // Inferred role: original member name unknown.
    f32 unknowna0; // Inferred role: x/z uniform factor copied to CloudMdlParts::unknowna8; original member name unknown.
    f32 unknowna4; // Inferred role: y uniform factor copied to CloudMdlParts::unknownac; original member name unknown.
    f32 unknowna8; // Inferred role: original member name unknown.
    u16 unknownac; // Inferred role: original member name unknown.
    u8 _ae[0xb0 - 0xae];
    u32 unknownb0; // Inferred role: name offset in unknown48; original member name unknown.
    u16 unknownb4; // Inferred role: vertex list index; original member name unknown.
    u8 unknownb6;  // Inferred role: original member name unknown.
    u8 unknownb7;  // Inferred role: original member name unknown.
    u8 _b8[0xd0 - 0xb8];
  };

  // Inferred role: vertex index table entry; original type name unknown.
  struct unknown002 {
    u16 unknown00; // Inferred role: vertex list index; original member name unknown.
    u16 unknown02; // Inferred role: index count; original member name unknown.
    u32 unknown04; // Inferred role: index offset; original member name unknown.
  };

  // Inferred role: vertex list entry; original type name unknown.
  struct unknown003 {
    grlib::CGLibVtxVertex unknown00; // Inferred role: vertex buffer; original member name unknown.
    grlib::CGLibVtxIndex unknown28;  // Inferred role: index buffer; original member name unknown.
  };

  CloudMdlDataObj();
  ~CloudMdlDataObj();
  void setCallDisp(bool isCallDisp);
  void release();
  bool update();
  void create(const void *data);
  void releaseData();
  void bindVertex(u32 index);
  void render(u32 index);

  CloudMdlDataObj *unknown00;       // Inferred role: previous model data; original member name unknown.
  CloudMdlDataObj *unknown08;       // Inferred role: next model data; original member name unknown.
  CloudMdlDataObj **unknown10;      // Inferred role: owning list head slot; original member name unknown.
  grlib::CGLibVtlMemPool unknown18; // Inferred role: mem pool; original member name unknown.
  const char *unknown48;            // Inferred role: name buffer; original member name unknown.
  unknown001 *unknown50;            // Inferred role: part table; original member name unknown.
  unknown002 *unknown58;            // Inferred role: vertex index table; original member name unknown.
  void *unknown60;                  // Inferred role: original member name unknown.
  unknown003 *unknown68;            // Inferred role: vertex lists; original member name unknown.
  CloudMdlParts **unknown70;        // Inferred role: parts; original member name unknown.
  s32 unknown78;                    // Inferred role: vertex list num; original member name unknown.
  s32 unknown7c;                    // Inferred role: part num; original member name unknown.
  u32 unknown80;                    // Inferred role: flags; original member name unknown.
};

static_assert(offsetof(CloudMdlDataObj, unknown18) == 0x18, "");
static_assert(offsetof(CloudMdlDataObj, unknown48) == 0x48, "");
static_assert(offsetof(CloudMdlDataObj, unknown50) == 0x50, "");
static_assert(offsetof(CloudMdlDataObj, unknown58) == 0x58, "");
static_assert(offsetof(CloudMdlDataObj, unknown68) == 0x68, "");
static_assert(offsetof(CloudMdlDataObj, unknown70) == 0x70, "");
static_assert(offsetof(CloudMdlDataObj, unknown78) == 0x78, "");
static_assert(offsetof(CloudMdlDataObj, unknown80) == 0x80, "");
static_assert(sizeof(CloudMdlDataObj) == 0x88, "");
static_assert(offsetof(CloudMdlDataObj::unknown001, unknown70) == 0x70, "");
static_assert(offsetof(CloudMdlDataObj::unknown001, unknown74) == 0x74, "");
static_assert(offsetof(CloudMdlDataObj::unknown001, unknown8c) == 0x8c, "");
static_assert(offsetof(CloudMdlDataObj::unknown001, unknownac) == 0xac, "");
static_assert(offsetof(CloudMdlDataObj::unknown001, unknownb0) == 0xb0, "");
static_assert(offsetof(CloudMdlDataObj::unknown001, unknownb4) == 0xb4, "");
static_assert(offsetof(CloudMdlDataObj::unknown001, unknownb6) == 0xb6, "");
static_assert(offsetof(CloudMdlDataObj::unknown001, unknownb7) == 0xb7, "");
static_assert(sizeof(CloudMdlDataObj::unknown001) == 0xd0, "");
static_assert(sizeof(CloudMdlDataObj::unknown002) == 0x08, "");
static_assert(offsetof(CloudMdlDataObj::unknown003, unknown28) == 0x28, "");
static_assert(sizeof(CloudMdlDataObj::unknown003) == 0x50, "");

} // namespace cloud
