#pragma once
#include "event/i_cmd.h"
#include "gf/object/gf_obj_handle.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaStopHead : public ICmd {
public:
  CharaStopHead() : unknown08(gf::unknown020), unknown10(0) {}
  virtual RESULT update(const Param &param);

private:
  gf::GF_OBJ_HANDLE *unknown08; // Inferred role: handle; original member name unknown.
  u64 unknown10;                // Role and original member name unknown; zeroed by the constructor (0x71000bd624).
};

static_assert(sizeof(CharaStopHead) == 0x18, "");

} // namespace event
