#pragma once
#include <stddef.h>

#include "event/chara_walk_calculator.h"
#include "event/i_cmd.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_math/mm_vec3.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaDysUpdater;
class CharaIKUpdater;

class CharaWalkPos : public ICmd {
  friend class CharaObj;

public:
  CharaWalkPos() : unknown08(gf::unknown020), m_charaIKUpdater(nullptr), m_charaDysUpdater(nullptr), unknown20(0), unknown24(0), unknown28(0) {}
  virtual RESULT update(const Param &param);
  virtual void term();

private:
  // Inferred role: restores gravity and sets the walk command's foot IK state; original name unknown.
  void unknown001(bool secondFoot);

  gf::GF_OBJ_HANDLE *unknown08;              // Inferred role: handle; original member name unknown.
  CharaIKUpdater *m_charaIKUpdater;          // Inferred role: ik updater; original member name unknown.
  CharaDysUpdater *m_charaDysUpdater;        // Inferred role: dys updater; original member name unknown.
  int unknown20;                             // Inferred role: gravity off mode, gravity is restored when 0; original member name unknown.
  int unknown24;                             // Role and original member name unknown; zeroed by the constructor (one 64 bit store with unknown20).
  int unknown28;                             // Inferred role: walk state, 2 while turning; original member name unknown.
  CharaWalkCalculator m_charaWalkCalculator; // Inferred role: calculator; original member name unknown.
  mm::Vec3 unknownc0;                        // Inferred role: position before the walk, reference of adjestPosY; original member name unknown.

  friend struct CharaWalkPosLayout;
};

struct CharaWalkPosLayout {
  static_assert(offsetof(CharaWalkPos, m_charaIKUpdater) == 0x10, "");
  static_assert(offsetof(CharaWalkPos, m_charaDysUpdater) == 0x18, "");
  static_assert(offsetof(CharaWalkPos, unknown20) == 0x20, "");
  static_assert(offsetof(CharaWalkPos, unknown28) == 0x28, "");
  static_assert(sizeof(CharaWalkPos) == 0xd0, "");
};

} // namespace event
