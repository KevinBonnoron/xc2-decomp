#pragma once
#include "event/i_cmd.h"
#include "event/tar_axis.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaSetTar : public ICmd {
  friend class CharaObj;
  friend class CharaPlayWink;

public:
  CharaSetTar()
      : unknown08(0), unknown10(gf::unknown020), unknown18(0), unknown20(0), unknown28(0), unknown30(0), unknown38(0), unknown40(0.0f, 1.0f, 0.0f), unknown50(mm::Vec3::zero),
        unknown80(mm::Vec3::zero) {}
  void idle();
  virtual RESULT update(const Param &param);
  virtual void term();

  const mm::Vec3 &getTar() const { return unknown80; }

private:
  static mm::Vec2 calcLensUV(const mm::Vec3 &from, const mm::Vec3 &to);
  static mm::Vec3 calcWaistTar(const mm::Vec3 &from, const mm::Vec3 &to, const mm::Vec3 &base, const mm::Vec3 &origin);
  static mm::Vec3 rot2vec(const mm::Vec2 &rotation);
  static mm::Vec2 vec2rot(const mm::Vec3 &direction);
  static mm::Vec2 getSubRot(const mm::Vec2 &from, const mm::Vec2 &to);

  static mm::Vec2 JOY_LIMIT;  // Name from the game symbol _ZN5event11CharaSetTar9JOY_LIMITE (size 0x10, in .bss); not defined here.
  static mm::Vec2 LENS_LIMIT; // Name from the game symbol _ZN5event11CharaSetTar10LENS_LIMITE (size 0x10, in .bss); not defined here.

  u32 unknown08;                // Inferred role: flags; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown10; // Inferred role: handle; original member name unknown.
  u64 unknown18;                // Role and original member name unknown; zeroed with the next four members and the x of unknown40 by one 44 byte memset of the constructor (0x71000bd624).
  u64 unknown20;                // Role and original member name unknown.
  u64 unknown28;                // Role and original member name unknown.
  u64 unknown30;                // Role and original member name unknown.
  u64 unknown38;                // Role and original member name unknown.
  mm::Vec3 unknown40;           // Role and original member name unknown; the constructor stores (0, 1, 0), as it does for CharaPlayWink::unknown40.

public:
  mm::Vec3 unknown50; // Inferred role: eye position; original member name unknown.
  TarAxis m_tarAxis;  // Inferred role: axis; original member name unknown.
  mm::Vec3 unknown80; // Inferred role: tar; original member name unknown.
  u8 _90[0xb0 - 0x90];
};

static_assert(sizeof(CharaSetTar) == 0xb0, "");

} // namespace event
