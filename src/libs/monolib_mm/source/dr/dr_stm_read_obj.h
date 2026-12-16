#pragma once
#include <stddef.h>

#include "dr/dr_res_chank_list.h"
#include "types.h"

namespace ml {

class DrCalcStmListObj;

class DrStmReadObj : public unknown199<DrStmReadObj> {
public:
  DrStmReadObj() : unknown199<DrStmReadObj>() {}
  virtual ~DrStmReadObj() {}
  virtual void release() = 0;
  virtual bool update() = 0;
  virtual u64 getAdder() = 0;

  u32 unknown18; // Inferred role: read type; original member name unknown.
  u32 unknown1c; // Inferred role: flags; original member name unknown.
};

static_assert(offsetof(DrStmReadObj, unknown18) == 0x18, "");
static_assert(offsetof(DrStmReadObj, unknown08) == 0x08, "");
static_assert(offsetof(DrStmReadObj, unknown10) == 0x10, "");
static_assert(offsetof(DrStmReadObj, unknown1c) == 0x1c, "");

class DrStmReadCheck : public DrStmReadObj {
public:
  DrStmReadCheck(const char *path);
  DrStmReadCheck(u32 size);
  ~DrStmReadCheck() override;
  void release() override;
  u64 getAdder() override;
  bool update() override;

  DrCalcStmListObj *m_drCalcStmListObj; // Inferred role: stm list; original member name unknown.
};

static_assert(offsetof(DrStmReadCheck, m_drCalcStmListObj) == 0x20, "");

} // namespace ml
