#pragma once
#include "event/anm_f32.h"
#include "event/i_cmd.h"
#include "gf/object/gf_obj_handle.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaFade : public ICmd {
  friend class CharaObj;

public:
  CharaFade() : unknown08(gf::unknown020) {}
  virtual RESULT update(const Param &param);

private:
  gf::GF_OBJ_HANDLE *unknown08; // Inferred role: handle; original member name unknown.
  AnmF32 m_anmF32;              // Inferred role: anm; original member name unknown.
};

static_assert(sizeof(CharaFade) == 0x120, "");

} // namespace event
