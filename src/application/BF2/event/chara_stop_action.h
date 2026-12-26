#pragma once
#include "event/i_cmd.h"
#include "gf/object/gf_obj_handle.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaStopAction : public ICmd {
  friend class CharaObj;

public:
  CharaStopAction() : unknown08(gf::unknown020) {}
  virtual RESULT update(const Param &param);

private:
  gf::GF_OBJ_HANDLE *unknown08; // Inferred role: handle; original member name unknown.
};

static_assert(sizeof(CharaStopAction) == 0x10, "");

} // namespace event
