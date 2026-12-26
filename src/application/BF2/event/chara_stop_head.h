#pragma once
#include "event/i_cmd.h"
#include "gf/object/gf_obj_handle.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaWeightPlayer;

class CharaStopHead : public ICmd {
  friend class CharaObj;

public:
  CharaStopHead() : unknown08(gf::unknown020), m_charaWeightPlayer(nullptr) {}
  virtual RESULT update(const Param &param);

private:
  gf::GF_OBJ_HANDLE *unknown08;           // Inferred role: handle; original member name unknown.
  CharaWeightPlayer *m_charaWeightPlayer; // Inferred role: weight; original member name unknown (type-derived); zeroed by the constructor (0x71000bd624).
};

static_assert(sizeof(CharaStopHead) == 0x18, "");

} // namespace event
