#pragma once
#include <stddef.h>

#include "grlib/cglib_vtx_vertex.h"
#include "types.h"

namespace grlib {
class CGLibSampler;
class CGLibTextureBuffer;
class CGLibVtxFetch;
} // namespace grlib

namespace ptlib {

struct DrDrawWorkInfoEF;

namespace material {
class MaterialTexture;
} // namespace material

enum FxVertexType {
  FX_VERTEX_TYPE_UNKNOWN_0 = 0,
  FX_VERTEX_TYPE_UNKNOWN_1 = 1,
};

namespace renderer {

// Layout evidence: RenderGrObj::renderStreamNum 0x710093c688 builds one of 0x60 bytes at sp+0x10 and passes it to EmitterObj::renderStreamNum.
class RenderSet {
public:
  RenderSet()
      : unknown00(2), unknown01(1), unknown02(1), unknown03(0), unknown04(0), unknown05(0), unknown06(0), unknown07(0), unknown08(0), unknown09(0), unknown0a(0), unknown0b(2), unknown0c(2),
        unknown0d(0), unknown0e(1), unknown0f(0), unknown18(0), unknown20(nullptr), unknown28(nullptr), unknown30(nullptr), unknown38(nullptr), unknown40(nullptr), unknown48(nullptr),
        unknown50(nullptr), unknown58(nullptr) {}

  u8 unknown00;                         // Inferred role: declaration index of the first attribute; original member name unknown.
  u8 unknown01;                         // Inferred role: declaration index of the second attribute; original member name unknown.
  u8 unknown02;                         // Inferred role: declaration index of the third attribute; original member name unknown.
  u8 unknown03;                         // Inferred role: set to 2 by EmitterArg::unknown138; original member name unknown.
  u8 unknown04;                         // Inferred role: clamp s of the first texture; original member name unknown.
  u8 unknown05;                         // Inferred role: clamp t of the first texture; original member name unknown.
  u8 unknown06;                         // Inferred role: clamp s of the second texture; original member name unknown.
  u8 unknown07;                         // Inferred role: clamp t of the second texture; original member name unknown.
  u8 unknown08;                         // Inferred role: clamp s of the third texture; original member name unknown.
  u8 unknown09;                         // Inferred role: clamp t of the third texture; original member name unknown.
  u8 unknown0a;                         // Inferred role: clamp r of the third texture; original member name unknown.
  u8 unknown0b;                         // Inferred role: sampler selection of StreamObj::renderStreamNum; original member name unknown.
  u8 unknown0c;                         // Inferred role: opaque, 2 by default; original member name unknown.
  u8 unknown0d;                         // Inferred role: draw kind of the emitter; original member name unknown.
  u8 unknown0e;                         // Inferred role: declaration index of the fourth attribute; original member name unknown.
  u8 unknown0f;                         // Inferred role: non-zero for the axis mode 6; original member name unknown.
  bool unknown10;                       // Inferred role: flag argument of RenderGrObj::renderStreamNum; original member name unknown.
  bool unknown11;                       // Inferred role: non-zero EmitterParam::unknown77; original member name unknown.
  u32 unknown14;                        // Inferred role: offset of the compute block; original member name unknown.
  u32 unknown18;                        // Inferred role: int argument of RenderGrObj::renderStreamNum; original member name unknown.
  const DrDrawWorkInfoEF *unknown20;    // Inferred role: draw work info; original member name unknown.
  material::MaterialTexture *unknown28; // Inferred role: first texture; original member name unknown.
  material::MaterialTexture *unknown30; // Inferred role: second texture; original member name unknown.
  material::MaterialTexture *unknown38; // Inferred role: third texture; original member name unknown.
  material::MaterialTexture *unknown40; // Inferred role: third texture again for some draw types; original member name unknown.
  material::MaterialTexture *unknown48; // Inferred role: fourth texture; original member name unknown.
  grlib::CGLibTextureBuffer *unknown50; // Inferred role: texture of a render target of the draw work info; original member name unknown.
  grlib::CGLibTextureBuffer *unknown58; // Inferred role: texture of the white back buffer; original member name unknown.
};

static_assert(offsetof(RenderSet, unknown00) == 0x00, "");
static_assert(offsetof(RenderSet, unknown01) == 0x01, "");
static_assert(offsetof(RenderSet, unknown02) == 0x02, "");
static_assert(offsetof(RenderSet, unknown03) == 0x03, "");
static_assert(offsetof(RenderSet, unknown04) == 0x04, "");
static_assert(offsetof(RenderSet, unknown05) == 0x05, "");
static_assert(offsetof(RenderSet, unknown06) == 0x06, "");
static_assert(offsetof(RenderSet, unknown07) == 0x07, "");
static_assert(offsetof(RenderSet, unknown08) == 0x08, "");
static_assert(offsetof(RenderSet, unknown09) == 0x09, "");
static_assert(offsetof(RenderSet, unknown0a) == 0x0a, "");
static_assert(offsetof(RenderSet, unknown0b) == 0x0b, "");
static_assert(offsetof(RenderSet, unknown0c) == 0x0c, "");
static_assert(offsetof(RenderSet, unknown0d) == 0x0d, "");
static_assert(offsetof(RenderSet, unknown0e) == 0x0e, "");
static_assert(offsetof(RenderSet, unknown0f) == 0x0f, "");
static_assert(offsetof(RenderSet, unknown10) == 0x10, "");
static_assert(offsetof(RenderSet, unknown11) == 0x11, "");
static_assert(offsetof(RenderSet, unknown14) == 0x14, "");
static_assert(offsetof(RenderSet, unknown18) == 0x18, "");
static_assert(offsetof(RenderSet, unknown20) == 0x20, "");
static_assert(offsetof(RenderSet, unknown28) == 0x28, "");
static_assert(offsetof(RenderSet, unknown30) == 0x30, "");
static_assert(offsetof(RenderSet, unknown38) == 0x38, "");
static_assert(offsetof(RenderSet, unknown40) == 0x40, "");
static_assert(offsetof(RenderSet, unknown48) == 0x48, "");
static_assert(offsetof(RenderSet, unknown50) == 0x50, "");
static_assert(offsetof(RenderSet, unknown58) == 0x58, "");
static_assert(sizeof(RenderSet) == 0x60, "");

enum STREAM_SIZE_TYPE {
  STREAM_SIZE_TYPE_UNKNOWN_20 = 0x14,
  STREAM_SIZE_TYPE_UNKNOWN_24 = 0x18,
  STREAM_SIZE_TYPE_UNKNOWN_28 = 0x1c,
  STREAM_SIZE_TYPE_UNKNOWN_32 = 0x20,
  STREAM_SIZE_TYPE_UNKNOWN_36 = 0x24,
  STREAM_SIZE_TYPE_UNKNOWN_40 = 0x28,
};

// Layout evidence: init 0x710093f210, initFetchVertex 0x710093f394, lockStream 0x710093f49c.
class StreamObj {
public:
  StreamObj() : unknown00(nullptr), unknown08(nullptr), unknown10(nullptr), unknown44(), unknown50(false) {}
  ~StreamObj() { releaseSub(); }

  void init(STREAM_SIZE_TYPE sizeType, u32 count, FxVertexType vertexType);
  void initSub();
  void initVertex();
  void initFetchVertex();
  void release();
  void releaseSub();
  void *lockStream(const DrDrawWorkInfoEF *info);
  void unlockStream(const DrDrawWorkInfoEF *info, u32 count);
  void renderStreamNum(RenderSet &renderSet, const DrDrawWorkInfoEF *info);
  grlib::CGLibSampler *getSampler(u32 clamp);
  grlib::CGLibSampler *getSampler(u32 clampS, u32 clampT);
  grlib::CGLibSampler *getSampler(u32 clampS, u32 clampT, u32 clampR);

  grlib::CGLibVtxFetch *unknown00;  // Inferred role: vertex fetch; original member name unknown.
  grlib::CGLibVtxFetch *unknown08;  // Inferred role: instance vertex fetch; original member name unknown.
  grlib::CGLibVtxVertex *unknown10; // Inferred role: vertex buffer in use; original member name unknown.
  grlib::CGLibVtxVertex unknown18;  // Inferred role: owned vertex buffer; original member name unknown.
  u32 unknown40;                    // Inferred role: index buffer number; original member name unknown.
  STREAM_SIZE_TYPE unknown44;       // Inferred role: size type; original member name unknown.
  u32 unknown48;                    // Inferred role: instance buffer offset; original member name unknown.
  FxVertexType unknown4c;           // Inferred role: vertex type; original member name unknown.
  bool unknown50;                   // Inferred role: valid; original member name unknown.
  // init_sub (0x71009242c8) allocates 2001 entries of 0x70 bytes, and term steps by 0x70 (0x7100924aa8).
  u8 _51[0x70 - 0x51];
};

static_assert(sizeof(StreamObj) == 0x70, "");
static_assert(offsetof(StreamObj, unknown08) == 0x08, "");
static_assert(offsetof(StreamObj, unknown10) == 0x10, "");
static_assert(offsetof(StreamObj, unknown18) == 0x18, "");
static_assert(offsetof(StreamObj, unknown40) == 0x40, "");
static_assert(offsetof(StreamObj, unknown44) == 0x44, "");
static_assert(offsetof(StreamObj, unknown48) == 0x48, "");
static_assert(offsetof(StreamObj, unknown4c) == 0x4c, "");
static_assert(offsetof(StreamObj, unknown50) == 0x50, "");

} // namespace renderer
} // namespace ptlib
