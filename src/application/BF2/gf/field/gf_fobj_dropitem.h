#pragma once
#include <stddef.h>

#include "gf/field/gf_dropitem_param.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
} // namespace fw

namespace gf {

struct GF_OBJ_HANDLE;

struct GfDropitemInfo {
  // Inferred role: drop count and rate; original type name unknown. A struct of two bytes, passed as a whole: createDropitemInfos (0x71002f770c) stores both with one `strh` and tests the
  // two as one value, emitDropitems (0x71002f7cb4) reads them with `ldrb` and DropHeadPot (0x7100057b28) stores them with `strb`, which bit-fields do not give.
  struct unknown001 {
    unknown001(u8 number, u8 rate) : unknown00(number), unknown01(rate) {}
    // Inferred role: both as one value, the number in the low byte. Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the
    // match proves; rename if a sibling build gives a symbol. User: isDrop (gf_fobj_dropitem.cpp), in createDropitemInfos (0x71002f770c).
    u16 getPacked() const { return unknown00 | (unknown01 << 8); }

    u8 unknown00; // Inferred role: number of drops; original member name unknown. A byte: emitDropitems loads it with `ldrb [x9, #4]`.
    u8 unknown01; // Inferred role: percentage; original member name unknown. A byte: emitDropitems loads it with `ldrb [x9, #5]`.
  };

  GfDropitemInfo() : unknown00(0), unknown04(0, 0), unknown08(0), unknown0c(0.0f) {}

  s32 unknown00;        // Inferred role: item id; original member name unknown. Signed: GfFobjDropitem::emitDropitems (0x71002f7cb4) tests it with `cmp #1; b.lt`.
  unknown001 unknown04; // Inferred role: drop count and rate; original member name unknown.
  u8 _06[0x08 - 0x06];
  u32 unknown08; // Inferred role: gold; original member name unknown.
  f32 unknown0c; // Inferred role: parameter of the dropitem, copied as a float into the drop list by emitDropitems (a u32 gives a conversion); original member name unknown.
};

static_assert(offsetof(GfDropitemInfo, unknown04) == 0x04, "");
static_assert(offsetof(GfDropitemInfo, unknown08) == 0x08, "");
static_assert(offsetof(GfDropitemInfo, unknown0c) == 0x0c, "");
static_assert(sizeof(GfDropitemInfo) == 0x10, "");

class GfFobjDropitem {
public:
  struct BdatInfo {
    BdatInfo() : unknown00(0), unknown02(0), unknown04(false) {}
    void create(s32 id);

    u16 unknown00; // Inferred role: sound of the drop; original member name unknown.
    u16 unknown02; // Inferred role: sound of the pickup; original member name unknown.
    u8 unknown04;  // Role and original member name unknown.
  };

  struct EmitInfo {
    EmitInfo() : unknown00(mm::Vec3::zero), unknown10(0.0f), unknown14(3.1415927f), unknown18(0.0f), unknown1c(0.0f), unknown20(0.0f), unknown50(0), unknown54(0), unknown55(false) {}
    void createDropitemInfos(u8 *bdat, s32 row);
    bool isValid() const;

    mm::Vec3 unknown00;
    f32 unknown10; // Inferred role: rotation Y; original member name unknown.
    f32 unknown14; // Role and original member name unknown.
    f32 unknown18; // Role and original member name unknown.
    f32 unknown1c; // Role and original member name unknown.
    f32 unknown20; // Role and original member name unknown.
    u8 _24[0x28 - 0x24];
    mm::mtl::Vector<GfDropitemInfo> unknown28; // Inferred role: dropitems; original member name unknown.
    u32 unknown50;                             // Role and original member name unknown.
    u8 unknown54;                              // Inferred role: parameter id; original member name unknown.
    bool unknown55;                            // Role and original member name unknown.
  };

  GfFobjDropitem(GF_OBJ_HANDLE *handle);
  virtual ~GfFobjDropitem() {}
  void bindToGfObj(GF_OBJ_HANDLE *handle) const;
  void unbindToGfObj(GF_OBJ_HANDLE *handle) const;
  void initialize();
  void update(const fw::UpdateInfo &info);
  void destroy();
  void setEventDisp(bool isDisp);
  static u32 getBdatDefineFromItemId(s32 itemId);
  static u32 getResBdatIdFromItemId(s32 itemId);
  void applyGetItem(GF_OBJ_HANDLE *target) const;
  static bool applyGetItem(GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *target);
  static GF_OBJ_HANDLE *emitDropitem(u8 paramIndex, s32 itemId, f32 param);
  static GF_OBJ_HANDLE *emitDropgold(u8 paramIndex, u32 gold);
  static f32 emitDropitems(const EmitInfo &info);
  static void playSe(u16 id);
  void createGottenEffect(GF_OBJ_HANDLE *target) const;
  bool canGetItem(GF_OBJ_HANDLE *target, f32 margin) const;
  bool isEnableGet() const;
  void disposeEffect();
  void createEffect();

  BdatInfo unknown08; // Inferred role: bdat values of the drop; original member name unknown.
  s8 unknown0e;       // Inferred role: rarity of the item, index of its effect; original member name unknown.
  u8 _0f;
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: object; original member name unknown.
  u8 _18[0x20 - 0x18];
  mm::Vec3 unknown20;                      // Inferred role: velocity; original member name unknown.
  s32 unknown30;                           // Inferred role: state; original member name unknown.
  f32 unknown34;                           // Role and original member name unknown.
  f32 unknown38;                           // Role and original member name unknown.
  f32 unknown3c;                           // Role and original member name unknown.
  GfDropitemParamInst m_dropitemParamInst; // Inferred role: parameters of the drop; original member name unknown.
  bool unknown50;                          // Role and original member name unknown.
  u8 _51[0x54 - 0x51];
  u32 unknown54; // Inferred role: effect handle; original member name unknown.
  u8 _58[0x60 - 0x58];
};

static_assert(offsetof(GfFobjDropitem::EmitInfo, unknown28) == 0x28, "");
static_assert(offsetof(GfFobjDropitem::EmitInfo, unknown50) == 0x50, "");
static_assert(offsetof(GfFobjDropitem::EmitInfo, unknown54) == 0x54, "");
static_assert(offsetof(GfFobjDropitem, unknown08) == 0x08, "");
static_assert(offsetof(GfFobjDropitem, unknown20) == 0x20, "");
static_assert(offsetof(GfFobjDropitem, unknown34) == 0x34, "");
static_assert(offsetof(GfFobjDropitem, m_dropitemParamInst) == 0x40, "");
static_assert(offsetof(GfFobjDropitem, m_GF_OBJ_HANDLE) == 0x10, "");
static_assert(offsetof(GfFobjDropitem, unknown30) == 0x30, "");
static_assert(offsetof(GfFobjDropitem, unknown50) == 0x50, "");
static_assert(offsetof(GfFobjDropitem, unknown54) == 0x54, "");

// Layout from its constructor, create, dispose, update and seqWaitBeginDrop, and from GmkSalvageLocator,
// which embeds it at 0x60 and fills its CreateInfo. GfFieldTbox::isDropitemsEmitted reads m_dropitemsEmitted, and the
// destructors of GfFieldTbox and GmkSalvageLocator call dispose on their emitter.
class GfDropitemEmitter {
public:
  struct CreateInfo {
    CreateInfo() : unknown00(mm::Vec3::zero), unknown10(0.0f), unknown14(3.1415927f), unknown18(0.0f), unknown1c(0.0f), unknown20(0.0f), unknown24(0.0f), unknown28(nullptr), unknown30(0) {}

    mm::Vec3 unknown00; // Inferred role: position; original member name unknown.
    f32 unknown10;      // Inferred role: rotation Y; original member name unknown.
    f32 unknown14;      // Role and original member name unknown.
    f32 unknown18;      // Role and original member name unknown.
    f32 unknown1c;      // Inferred role: wait time before the drop; original member name unknown.
    f32 unknown20;      // Role and original member name unknown.
    f32 unknown24;      // Role and original member name unknown.
    u8 *unknown28;      // Inferred role: bdat of the dropitems; original member name unknown.
    int unknown30;      // Inferred role: row of the dropitems; original member name unknown.
  };

  GfDropitemEmitter(const CreateInfo *info = nullptr);
  ~GfDropitemEmitter() { dispose(); }
  void create(const CreateInfo &info);
  void dispose();
  void update(f32 deltaTime);
  void seqWaitBeginDrop(f32 deltaTime);
  void seqWaitEndDrop(f32 deltaTime);

  CreateInfo m_createInfo; // Inferred role: create info; original member name unknown.
  bool m_dropitemsEmitted;
  f32 unknown44;                             // Inferred role: elapsed time; original member name unknown.
  f32 unknown48;                             // Role and original member name unknown.
  void (GfDropitemEmitter::*unknown50)(f32); // Inferred role: sequence; original member name unknown.
};

static_assert(offsetof(GfDropitemEmitter::CreateInfo, unknown10) == 0x10, "");
static_assert(offsetof(GfDropitemEmitter::CreateInfo, unknown28) == 0x28, "");
static_assert(offsetof(GfDropitemEmitter::CreateInfo, unknown30) == 0x30, "");
static_assert(offsetof(GfDropitemEmitter, m_dropitemsEmitted) == 0x40, "");
static_assert(offsetof(GfDropitemEmitter, unknown44) == 0x44, "");
static_assert(offsetof(GfDropitemEmitter, unknown50) == 0x50, "");
static_assert(sizeof(GfDropitemEmitter) == 0x60, "");

} // namespace gf
