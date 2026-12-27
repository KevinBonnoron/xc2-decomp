#pragma once
#include <stddef.h>

#include "event/i_cmd.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
class GfObj;
} // namespace gf
namespace mm {
struct Vec3;
}

namespace event {

class CharaDysUpdater;
class CharaIKUpdater;

class CharaPlayMotionABC : public ICmd {
  friend class CharaObj;

public:
  CharaPlayMotionABC();
  bool has(unsigned int index) const;
  virtual RESULT update(const Param &param);
  virtual void term();
  void stopMotion(gf::GfObj *obj);
  // inline, though updateBlend is out of line (0x71000d25bc): update passes a weightA which the body ignores; a strong definition in the unit drops it (decision 60).
  inline void updateBlend(gf::GfObj *obj, f32 weightA, f32 weightB, f32 weightC);
  void render(const mm::Vec3 &position, f32 eyeOffset);

private:
  inline void unknown002(gf::GfObj *obj, int index, f32 frame);
  inline void unknown003(gf::GfObj *obj, f32 delta);

  u32 unknown08; // Inferred role: flags; original member name unknown.
  u32 _0c;
  gf::GF_OBJ_HANDLE *unknown10;       // Inferred role: handle; original member name unknown.
  CharaIKUpdater *m_charaIKUpdater;   // Inferred role: ik; original member name unknown.
  CharaDysUpdater *m_charaDysUpdater; // Inferred role: dys; original member name unknown.
  s32 unknown28;                      // Role and original member name unknown.
  f32 unknown2c;                      // Role and original member name unknown.
  f32 unknown30;                      // Role and original member name unknown.
  s32 unknown34[3];                   // Inferred role: motion ids; original member name unknown.
  const char *unknown40[3];           // Inferred role: motion names; original member name unknown.
  f32 unknown58;                      // Role and original member name unknown.
  f32 unknown5c;                      // Role and original member name unknown.
  s32 unknown60;                      // Inferred role: current motion; original member name unknown.
  f32 unknown64;                      // Inferred role: blend rate of the current motion; original member name unknown.
  f32 unknown68[3];                   // Inferred role: motion weights; original member name unknown.
  f32 unknown74[3];                   // Inferred role: normalized weights before the change of motion; original member name unknown.

  friend struct CharaPlayMotionABCLayout;
};

struct CharaPlayMotionABCLayout {
  static_assert(offsetof(CharaPlayMotionABC, m_charaIKUpdater) == 0x18, "");
  static_assert(offsetof(CharaPlayMotionABC, m_charaDysUpdater) == 0x20, "");
  static_assert(offsetof(CharaPlayMotionABC, unknown28) == 0x28, "");
  static_assert(offsetof(CharaPlayMotionABC, unknown2c) == 0x2c, "");
  static_assert(offsetof(CharaPlayMotionABC, unknown34) == 0x34, "");
  static_assert(offsetof(CharaPlayMotionABC, unknown40) == 0x40, "");
  static_assert(offsetof(CharaPlayMotionABC, unknown58) == 0x58, "");
  static_assert(offsetof(CharaPlayMotionABC, unknown60) == 0x60, "");
  static_assert(offsetof(CharaPlayMotionABC, unknown64) == 0x64, "");
  static_assert(offsetof(CharaPlayMotionABC, unknown68) == 0x68, "");
  static_assert(offsetof(CharaPlayMotionABC, unknown74) == 0x74, "");
  static_assert(sizeof(CharaPlayMotionABC) == 0x80, "");
};

} // namespace event
