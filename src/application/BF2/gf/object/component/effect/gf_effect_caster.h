#pragma once
#include <stddef.h>

#include "framework/effect/effect_caster.h"
#include "mm_math/mm_mat44.h"
#include "types.h"

namespace fw {
class EffectPoint;
} // namespace fw

namespace gf {

class GfComEffectCaster;

// Layout evidence: GfComEffectCaster::setupCaster (0x71005062c4) allocates 0xb0 bytes with the vtable gf::EffectCaster (_ZTVN2gf12EffectCasterE, 0x710119ba20, loaded through the GOT slot
// 0x71011c2700), derived from fw::EffectCasterBase. EffectCaster::update (0x710050a77c) reads the matrix at 0x60 and multiplies it into the point transforms, EffectCaster::postUpdate (0x710050adf0)
// calls apply and applyEvent of the owner at 0x58 and copies the matrix at 0x60 into fw::EffectManager when the byte at 0xa0 is set, and GfComEffectCaster::getEfpMatrix (0x7100507848) multiplies a
// point transform with the matrix. update and postUpdate are declared under unknown names (unknown001 and unknown002) but neither is
// defined yet; the destructor (D0 0x710050ae80) is not declared. The four words at 0x44 belong to this class: the matched base constructor
// never writes them; the constructor is inlined in setupCaster, which stores them with two stur xzr at
// 0x7100506384 (+0x4c) and 0x7100506388 (+0x44). The source order is ascending, the instructions are not.
class EffectCaster : public fw::EffectCasterBase {
public:
  void unknown001(const fw::UpdateInfo &info) override;
  void unknown002(const fw::UpdateInfo &info) override;

  EffectCaster(const fw::EffectPoint *point, u32 layer) : EffectCasterBase(point, layer) {
    m_comEffectCaster = nullptr;
    unknowna0 = false;
    unknown60 = mm::Mat44::identity;
    unknown44 = 0;
    unknown48 = 0;
    unknown4c = 0;
    unknown50 = 0;
  }

  u32 unknown44;                        // Inferred role: zeroed by this constructor; original member name unknown.
  u32 unknown48;                        // Inferred role: zeroed by this constructor; original member name unknown.
  u32 unknown4c;                        // Inferred role: zeroed by this constructor; original member name unknown.
  u32 unknown50;                        // Inferred role: zeroed by this constructor; original member name unknown.
  GfComEffectCaster *m_comEffectCaster; // Inferred role: owner component; original member name unknown.
  mm::Mat44 unknown60;                  // Inferred role: root matrix of the caster; original member name unknown.
  bool unknowna0;                       // Inferred role: copy the matrix into the effect manager; original member name unknown.
  u8 _a1[0xb0 - 0xa1];
};

static_assert(offsetof(EffectCaster, unknown44) == 0x44, "");
static_assert(offsetof(EffectCaster, unknown48) == 0x48, "");
static_assert(offsetof(EffectCaster, unknown4c) == 0x4c, "");
static_assert(offsetof(EffectCaster, unknown50) == 0x50, "");
static_assert(offsetof(EffectCaster, m_comEffectCaster) == 0x58, "");
static_assert(offsetof(EffectCaster, unknown60) == 0x60, "");
static_assert(offsetof(EffectCaster, unknowna0) == 0xa0, "");
static_assert(sizeof(EffectCaster) == 0xb0, "");

} // namespace gf
