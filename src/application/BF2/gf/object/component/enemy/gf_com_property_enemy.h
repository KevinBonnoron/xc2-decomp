#pragma once
#include <stddef.h>

#include "gf/object/component/enemy/gf_enemy_battle_property.h"
#include "gf/object/component/property/gf_com_property.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm

namespace gf {

class GfComPropertyEnemy : public GfComProperty {
public:
  static mm::mtl::RTTI m_rtti;

  GfComPropertyEnemy();
  ~GfComPropertyEnemy() override;
  const mm::mtl::RTTI *getRTTI() const override;
  void cleanup();
  bool isFieldDeadCondMatched() const;
  // Only declared: the game symbol of setup takes a `GfComPropertyEnemy::SetupInfo const &` (1.0.0: 0x710051ab5c) that the function never reads.
  struct SetupInfo {}; // createComponent (0x710058e1cc) passes an instance to setup.
  void setup(const SetupInfo &info);
  void flush();
  void writeBack();
  bool getWaterHeight(f32 &height) const;
  f32 getChestHeight() const;

  u8 _38[0x40 - 0x38];
  enemy::GfEnemyBattleProperty m_battleProperty; // Inferred role: battle property; named after the game accessor gf::enemy::StateBattleBase::GetBattleProperty.
  mm::Vec3 unknown60;                            // Inferred role: position; original member name unknown.
  mm::Quat unknown70;                            // Inferred role: rotation; original member name unknown.
  mm::Vec3 unknown80;                            // Inferred role: position of the previous flush; original member name unknown.
  mm::Quat unknown90;                            // Inferred role: rotation of the previous flush; original member name unknown.
};

static_assert(offsetof(GfComPropertyEnemy, m_battleProperty) == 0x40, "");
static_assert(offsetof(GfComPropertyEnemy, unknown60) == 0x60, "");
static_assert(offsetof(GfComPropertyEnemy, unknown70) == 0x70, "");
static_assert(offsetof(GfComPropertyEnemy, unknown80) == 0x80, "");
static_assert(offsetof(GfComPropertyEnemy, unknown90) == 0x90, "");
static_assert(sizeof(GfComPropertyEnemy) == 0xa0, "");

} // namespace gf
