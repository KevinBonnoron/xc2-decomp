#pragma once
#include <stddef.h>

#include "event/i_cmd.h"
#include "gf/object/gf_obj_handle.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaDysUpdater;

class CharaTurnRot : public ICmd {
  friend class CharaObj;

public:
  CharaTurnRot() : unknown08(0), unknown10(gf::unknown020), m_charaDysUpdater(nullptr) {}
  virtual void init();
  virtual RESULT update(const Param &param);
  virtual void term();

private:
  u32 unknown08;                      // Inferred role: flags; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown10;       // Inferred role: handle; original member name unknown.
  CharaDysUpdater *m_charaDysUpdater; // Inferred role: dys; original member name unknown.

  friend struct CharaTurnRotLayout;
};

struct CharaTurnRotLayout {
  static_assert(offsetof(CharaTurnRot, m_charaDysUpdater) == 0x18, "");
  static_assert(sizeof(CharaTurnRot) == 0x20, "");
};

} // namespace event
