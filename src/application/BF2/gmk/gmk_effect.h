#pragma once
#include <stddef.h>

#include "gf/data/gf_bdat_wrapper.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_cond.h"
#include "gmk/gmk_list.h"
#include "gmk/gmk_manager.h"
#include "types.h"

namespace gmk {

class GmkEffectGobCustom;
class GmkEffectLocatorGob;

class GmkEffect : public AGmkBase {
public:
  struct Data {
    const char *unknown00; // Inferred role: effect name; original member name unknown.
    f32 unknown08;         // Inferred role: effect parameter copied to the send param; original member name unknown.
    s32 unknown0c;         // Inferred role: effect parameter, zero while updating; original member name unknown.
    u32 unknown10;         // Inferred role: effect color, 0xRRGGBB; original member name unknown.
    bool unknown14;        // Inferred role: weather condition, bit 0x10; original member name unknown.
    bool unknown15;        // Inferred role: weather condition, bit 0x01; original member name unknown.
    bool unknown16;        // Inferred role: weather condition, bit 0x02; original member name unknown.
    bool unknown17;        // Inferred role: weather condition, bit 0x04; original member name unknown.
    bool unknown18;        // Inferred role: weather condition, bit 0x08; original member name unknown.
    bool unknown19;        // Inferred role: time condition, bit 0x01; original member name unknown.
    bool unknown1a;        // Inferred role: time condition, bit 0x02; original member name unknown.
    bool unknown1b;        // Inferred role: time condition, bit 0x04; original member name unknown.
    bool unknown1c;        // Inferred role: time condition, bit 0x08; original member name unknown.
    bool unknown1d;        // Inferred role: time condition, bit 0x10; original member name unknown.
    bool unknown1e;        // Inferred role: time condition, bit 0x20; original member name unknown.
    bool unknown1f;        // Inferred role: indoor condition; original member name unknown.
    bool unknown20;        // Inferred role: outdoor condition; original member name unknown.
    bool unknown21;        // Inferred role: cloud sea condition, no cloud sea; original member name unknown.
    bool unknown22;        // Inferred role: cloud sea condition, cloud sea; original member name unknown.
    u8 _23[0x24 - 0x23];
    f32 unknown24;  // Inferred role: depop margin of the shape; original member name unknown.
    f32 unknown28;  // Inferred role: effect parameter copied to the send param; original member name unknown.
    f32 unknown2c;  // Inferred role: effect parameter copied to the send param; original member name unknown.
    f32 unknown30;  // Inferred role: effect parameter copied to the send param; original member name unknown.
    f32 unknown34;  // Inferred role: effect parameter copied to the send param; original member name unknown.
    bool unknown38; // Inferred role: snaps the effect to the ground; original member name unknown.
    u8 _39[0x3c - 0x39];
    s32 unknown3c; // Inferred role: effect locator index, negative for none; original member name unknown.
  };

  // Inferred role: matched pop and depop conditions; original type name unknown.
  enum unknown002 {
    UNKNOWN002_UNKNOWN_0 = 1 << 0, // Inferred role: pop condition matched; original name unknown.
    UNKNOWN002_UNKNOWN_1 = 1 << 1, // Inferred role: can pop, the player is inside the shape; original name unknown.
    UNKNOWN002_UNKNOWN_2 = 1 << 2, // Inferred role: can depop, the player is outside the shape; original name unknown.
  };

  struct BdatInfo {
    void create(CBdatWrapper bdat, int id, const AGmkBase &gmk);
    bool isPopCondMatched() const;

    u16 unknown00;                       // Inferred role: condition; original member name unknown.
    ScenarioFlagCond m_scenarioFlagCond; // Inferred role: scenario flag; original member name unknown.
    QuestFlagCond m_questFlagCond;       // Inferred role: quest flag; original member name unknown.
  };

  static const GmkType GMK_TYPE = GMK_TYPE_EFFECT; // Inferred name; shared by every gimmick class for the TGmkList templates.

  GmkEffect();
  ~GmkEffect() override { dispose(); }
  GmkType getGmkType() const override;
  void create(const CreateInfo &info) override;
  void dispose() override;
  void update(f32 deltaTime) override;
  void debugDraw() const override;
  void debugUpdateMmf() override;
  void createInst();
  void disposeInst(bool isFadeOut);
  void applyEffectParam(bool isUpdate) const;
  void updatePopDepopCond();
  void seqValidateResHandle(f32 deltaTime);
  void seqUpdate(f32 deltaTime);
  bool canPopInst() const;
  bool canDepopInst() const;
  void validateDisp() const;

  const Data *getData() const { return static_cast<const Data *>(m_createInfo.unknown08); }
  const BdatInfo *getBdatInfo() const { return reinterpret_cast<const BdatInfo *>(m_createInfo.unknown10); }

  u64 unknown48;                     // Role and original member name unknown.
  TimeCond m_timeCond;               // Inferred role: time cond; original member name unknown.
  WeatherCond m_weatherCond;         // Inferred role: weather cond; original member name unknown.
  InOutDoorCond m_inOutDoorCond;     // Inferred role: indoor and outdoor cond; original member name unknown.
  CloudCond m_cloudCond;             // Inferred role: cloud sea cond; original member name unknown.
  void (GmkEffect::*unknown90)(f32); // Inferred role: sequence; original member name unknown.
  void *unknowna0;                   // Role and original member name unknown.
  bool unknowna8;                    // Role and original member name unknown.
  u8 _a9[0xac - 0xa9];
  u32 unknownac;          // Role and original member name unknown.
  mutable bool unknownb0; // Role and original member name unknown.
  u8 _b1[0xb8 - 0xb1];
  u64 unknownb8;  // Inferred role: matched condition flags; original member name unknown.
  bool unknownc0; // Role and original member name unknown.
  bool unknownc1; // Inferred role: fade out inst; original member name unknown.
};

static_assert(sizeof(GmkEffect::BdatInfo) == 0xa, "");
static_assert(offsetof(GmkEffect, unknown48) == 0x48, "");
static_assert(offsetof(GmkEffect, m_timeCond) == 0x50, "");
static_assert(offsetof(GmkEffect, m_weatherCond) == 0x60, "");
static_assert(offsetof(GmkEffect, m_inOutDoorCond) == 0x70, "");
static_assert(offsetof(GmkEffect, m_cloudCond) == 0x80, "");
static_assert(offsetof(GmkEffect, unknown90) == 0x90, "");
static_assert(offsetof(GmkEffect, unknowna0) == 0xa0, "");
static_assert(offsetof(GmkEffect, unknowna8) == 0xa8, "");
static_assert(offsetof(GmkEffect, unknownac) == 0xac, "");
static_assert(offsetof(GmkEffect, unknownb0) == 0xb0, "");
static_assert(offsetof(GmkEffect, unknownb8) == 0xb8, "");
static_assert(offsetof(GmkEffect, unknownc0) == 0xc0, "");
static_assert(offsetof(GmkEffect, unknownc1) == 0xc1, "");
static_assert(sizeof(GmkEffect) == 0xc8, "");

template <> inline void unknown022<GmkEffectGobCustom>(u8 *record, const char *strings) {
  GmkEffect::Data *data = reinterpret_cast<GmkEffect::Data *>(record);
  data->unknown00 = strings + reinterpret_cast<u64>(data->unknown00);
}

typedef TGmkList<GmkEffect, GmkEffect::BdatInfo, 0x54434645, 8, GmkEffectGobCustom> GmkEffectList;

class GmkEffectLocator : public AGmkBase {
public:
  struct BdatInfo {
    void create(CBdatWrapper, int, const AGmkBase &) {}
  };

  static const GmkType GMK_TYPE = GMK_TYPE_EFFECT_LOCATOR; // Inferred name; shared by every gimmick class for the TGmkList templates.

  GmkEffectLocator() {}
  GmkType getGmkType() const override;
  bool isValid() const override;
};

static_assert(sizeof(GmkEffectLocator) == 0x48, "");

typedef TGmkList<GmkEffectLocator, GmkEffectLocator::BdatInfo, 0x434c4645, 1, GmkEffectLocatorGob> GmkEffectLocatorList;

} // namespace gmk
