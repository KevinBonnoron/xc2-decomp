#pragma once
#include <stddef.h>

#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace anm {
class ResASM;
} // namespace anm

namespace mm {
namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace fw {

struct EffectAnnotationData {
  EffectAnnotationData(const EffectAnnotationData &other)
      : unknown00(other.unknown00), unknown24(other.unknown24), unknown28(other.unknown28), unknown4c(other.unknown4c), unknown54(other.unknown54), unknown78(other.unknown78),
        unknown9c(other.unknown9c), unknownc0(other.unknownc0), unknownd0(other.unknownd0), unknowne0(other.unknowne0), unknownf0(other.unknownf0) {}

  // Inferred helper types: the copy constructor copies these members as plain blocks; original names unknown.
  // The members are named by their offset in the block; their roles come from the readers (see the comments).
  struct unknown001 {
    f32 unknown00; // Inferred role: end frame (registerAsmAnnotation 0x7100168e94 compares and stores it as a float); original member name unknown.
    f32 unknown04; // Inferred role: life time (GfComEffectCaster::callbackImpl 0x7100508db8 reads it at 0x50); original member name unknown.
  };

  struct unknown002 {
    u32 unknown00;
    f32 unknown04; // Inferred role: scale (GfComEffectCaster::callbackImpl reads it at 0xc4); original member name unknown.
    u32 unknown08;
  };

  // initSub copies the two flags at 0xfa and 0xfb separately (0x71001696d8-0x71001696e4).
  // Layout from GfComEffectCaster::procMessageAsmCallback (0x710050354c), callbackImpl (0x7100508db8) and
  // procMsgFxForceCancel (0x7100503888), which read it at 0xf4-0x114 of the annotation.
  struct unknown003 {
    u32 unknown00;
    u8 unknown04;  // Inferred role: setup flag; original member name unknown.
    u8 unknown05;  // Inferred role: setup flag; original member name unknown.
    u8 unknown06;  // Inferred role: setup flag; original member name unknown.
    u8 unknown07;  // Inferred role: setup flag; original member name unknown.
    u8 unknown08;  // Inferred role: flag procMsgFxForceCancel tests (ldrb at 0x7100503934) with the effect handle before it ends the effect; original member name unknown.
    u8 unknown09;  // Inferred role: setup flag; original member name unknown.
    u8 unknown0a;  // Inferred role: setup flag; original member name unknown.
    u8 unknown0b;  // Inferred role: absolute scale flag; original member name unknown.
    u32 unknown0c; // Inferred role: setup value; original member name unknown.
    u32 unknown10; // Inferred role: setup value; original member name unknown.
    s32 unknown14; // Inferred role: caster type; original member name unknown.
    u16 unknown18; // Inferred role: caster type of the effect; original member name unknown.
    u16 unknown1a; // Inferred role: setup value; original member name unknown.
    u32 unknown1c; // Inferred role: started effect handle; original member name unknown.
    u8 unknown20;  // Inferred role: set by registerAsmAnnotation (0x7100168e94) to 1 with the start annotation and to 0 with the end annotation; original member name unknown.
    u8 unknown21;  // Inferred role: set by registerAsmAnnotation to 0 with the start annotation and to 1 with the end annotation; original member name unknown.
    u8 _22[0x24 - 0x22];
    u32 unknown24; // Inferred role: setup value read as 32 bits, its low byte goes to EffectSetUp::unknown4f (callbackImpl 0x7100508fb8); original member name unknown.
  };

  // initSub (0x71001694a8) clears the names and frames together. Without the clears, the two five-byte runs
  // at 0x74 and 0x98 stay separate stores in the opposite order, and two hoisted addresses move.
  // Zeroing the entire setup block instead of the individual fields gives 319 instructions instead of 324.
  EffectAnnotationData() {
    unknown00.clear();
    unknown28.clear();
    unknown54.clear();
    unknown78.clear();
    unknown9c.clear();
    unknown24 = 0.0f;
    unknown4c.unknown00 = 0.0f;
    unknownc0 = {};
    unknownf0.unknown00 = 0;
    unknownf0.unknown06 = 0;
    unknownf0.unknown07 = 0;
    unknownf0.unknown0c = 0;
    unknownf0.unknown10 = 0;
    unknownf0.unknown14 = 0;
    unknownf0.unknown08 = 1;
    unknownf0.unknown24 = 0;
    unknownf0.unknown04 = 0;
    unknownf0.unknown05 = 0;
    unknownf0.unknown20 = 0;
    unknownf0.unknown21 = 0;
    unknownf0.unknown18 = 0;
    unknownf0.unknown1a = 0;
    unknownf0.unknown1c = 0;
  }

  // Inferred layout from the copy constructor at 0x7100169b84; original member names unknown.
  mm::mtl::FixStr<32> unknown00;
  f32 unknown24; // Inferred role: start frame; registerAsmAnnotation (0x7100168e94) compares it with -1.0f and lowers it as a float; original member name unknown.
  mm::mtl::FixStr<32> unknown28;
  unknown001 unknown4c;
  mm::mtl::FixStr<32> unknown54;
  mm::mtl::FixStr<32> unknown78;
  mm::mtl::FixStr<32> unknown9c;
  unknown002 unknownc0;
  u32 unknowncc;      // Inferred role: not copied by the copy constructor; original member name unknown.
  mm::Vec3 unknownd0; // Inferred role: offset; the fourth component is not copied by the copy constructor; original member name unknown.
  mm::Vec3 unknowne0; // Inferred role: second vector; the fourth component is not copied by the copy constructor; original member name unknown.
  unknown003 unknownf0;
  u8 unknown118[0x120 - 0x118]; // Inferred role: not copied by the copy constructor; original member names unknown.
};

// Inferred layout from initSub (0x71001694a8): stride 0x118, strings at 0, 0x40, 0x80 and 0xc0,
// packed vectors at 0xdc and 0xe8. Original member names unknown.
struct EffectAnnotationTbl {
  char unknown00[0x40]; // Inferred role: start annotation name.
  char unknown40[0x40]; // Inferred role: end annotation name.
  char unknown80[0x3d]; // Inferred role: effect name.
  u8 unknownbd;         // Inferred role: setup flag.
  u8 unknownbe;         // Inferred role: setup flag.
  u8 unknownbf;         // Inferred role: scale is absolute.
  char unknownc0[0x1c]; // Inferred role: point name.
  mm::Vec3NA unknowndc;
  mm::Vec3NA unknowne8;
  u16 unknownf4;  // Inferred role: setup value.
  u8 unknownf6;   // Inferred role: setup flag.
  u8 unknownf7;   // Inferred role: setup flag.
  f32 unknownf8;  // Inferred role: life time.
  s32 unknownfc;  // Inferred role: caster type of the effect.
  f32 unknown100; // Inferred role: start frame.
  f32 unknown104; // Inferred role: end frame.
  f32 unknown108; // Inferred role: scale.
  u32 unknown10c; // Inferred role: setup value.
  u32 unknown110; // Inferred role: setup value.
  u8 unknown114;  // Inferred role: setup flag.
  u8 unknown115;  // Inferred role: setup flag.
  u8 unknown116;  // Inferred role: setup value.
  u8 unknown117;  // Inferred role: setup flag.
};

class EffectResData : public mm::mtl::ReferenceObject {
public:
  // Inferred role: setup tbl; original type name unknown.
  struct unknown004 {
    EffectAnnotationTbl *unknown00; // Inferred role: annotation tables; original member name unknown.
    u32 unknown08;                  // Inferred role: tables size in bytes; original member name unknown.
  };

  struct SetupInfo {
    mm::mtl::IAllocator *unknown00;                 // Inferred role: allocator; original member name unknown.
    mm::mtl::FixedVector<unknown004, 53> unknown08; // Inferred role: annotation tables; original member name unknown.
  };

  explicit EffectResData(mm::mtl::IAllocator *allocator);
  ~EffectResData() override;
  static EffectResData *createEffectResData(const SetupInfo &info);
  void init(const SetupInfo &info);
  void initSub(u32 count, EffectAnnotationTbl *tbl);
  void term();
  void registerAsmAnnotation(anm::ResASM *resAsm, u32 type, const char *name);

  mm::mtl::Vector<EffectAnnotationData> unknown10; // Inferred role: annotations; original member name unknown.
};

static_assert(offsetof(EffectAnnotationData, unknown24) == 0x24, "");
static_assert(offsetof(EffectAnnotationData, unknown28) == 0x28, "");
static_assert(offsetof(EffectAnnotationData, unknown4c) == 0x4c, "");
static_assert(offsetof(EffectAnnotationData, unknown54) == 0x54, "");
static_assert(offsetof(EffectAnnotationData, unknown78) == 0x78, "");
static_assert(offsetof(EffectAnnotationData, unknown9c) == 0x9c, "");
static_assert(offsetof(EffectAnnotationData, unknownc0) == 0xc0, "");
static_assert(offsetof(EffectAnnotationData, unknownd0) == 0xd0, "");
static_assert(offsetof(EffectAnnotationData, unknowne0) == 0xe0, "");
static_assert(offsetof(EffectAnnotationData, unknownf0) == 0xf0, "");
static_assert(offsetof(EffectAnnotationData::unknown003, unknown05) == 0x05, "");
static_assert(offsetof(EffectAnnotationData::unknown003, unknown06) == 0x06, "");
static_assert(offsetof(EffectAnnotationData::unknown003, unknown07) == 0x07, "");
static_assert(offsetof(EffectAnnotationData::unknown003, unknown08) == 0x08, "");
static_assert(offsetof(EffectAnnotationData::unknown003, unknown0a) == 0x0a, "");
static_assert(offsetof(EffectAnnotationData::unknown003, unknown0b) == 0x0b, "");
static_assert(offsetof(EffectAnnotationData::unknown003, unknown10) == 0x10, "");
static_assert(offsetof(EffectAnnotationData::unknown003, unknown14) == 0x14, "");
static_assert(offsetof(EffectAnnotationData::unknown003, unknown1c) == 0x1c, "");
static_assert(offsetof(EffectAnnotationData::unknown003, unknown24) == 0x24, "");
static_assert(sizeof(EffectAnnotationData::unknown003) == 0x28, "");
static_assert(sizeof(EffectAnnotationData) == 0x120, "");
static_assert(offsetof(EffectAnnotationTbl, unknownbf) == 0xbf, "");
static_assert(offsetof(EffectAnnotationTbl, unknowndc) == 0xdc, "");
static_assert(offsetof(EffectAnnotationTbl, unknown100) == 0x100, "");
static_assert(offsetof(EffectAnnotationTbl, unknown114) == 0x114, "");
static_assert(sizeof(EffectAnnotationTbl) == 0x118, "");
static_assert(sizeof(EffectResData::unknown004) == 0x10, "");
static_assert(offsetof(EffectResData::SetupInfo, unknown08) == 0x08, "");
static_assert(sizeof(EffectResData::SetupInfo) == 0x360, "");
static_assert(offsetof(EffectResData, unknown10) == 0x10, "");
static_assert(sizeof(EffectResData) == 0x38, "");

} // namespace fw
