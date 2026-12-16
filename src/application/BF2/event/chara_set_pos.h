#pragma once
#include "event/i_cmd.h"
#include "gf/object/gf_obj_handle.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaSetPos : public ICmd {
  friend class CharaObj;

public:
  // Evidence: inlined in event::CharaObj::CharaObj (1.0.0: 0x71000bd624, the handle is stored as -1); the same holds for every command below.
  CharaSetPos() : unknown08(gf::unknown020) {}
  virtual RESULT update(const Param &param);

private:
  gf::GF_OBJ_HANDLE *unknown08; // Inferred role: handle; original member name unknown.
};

static_assert(sizeof(CharaSetPos) == 0x10, "");

} // namespace event
