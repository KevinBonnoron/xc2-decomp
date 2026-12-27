#pragma once
#include "event/i_manager.h"
#include "event/select_window.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace event {

class CharaObj;

class SelectManager : public IManager, public mm::mtl::Singleton<SelectManager> {
public:
  enum {
    FLAG_UNKNOWN_0 = 1 << 0, // Inferred role: active flag; original name unknown.
    FLAG_UNKNOWN_1 = 1 << 1, // Inferred role: select flag; original name unknown.
    FLAG_UNKNOWN_2 = 1 << 2, // Inferred role: wait flag; original name unknown.
  };

  SelectManager();
  // Inferred role: sets the talker type; original name unknown.
  void unknown001(u32 talkerType) { unknown14 = talkerType; }
  virtual ~SelectManager() {}
  void clear();
  void update();
  virtual void OnEventProc(MSG_TYPE type);
  bool play(SELECT_TYPE type, const char *label, mm::mtl::FixedVector<const char *, 16> &items, CharaObj *chara);
  int getResult() const;
  bool isActive() const;

private:
  u32 unknown10;               // Inferred role: flags; original member name unknown.
  u32 unknown14;               // Inferred role: talker type; original member name unknown.
  SelectWindow m_selectWindow; // Inferred role: window; original member name unknown.
  u8 _30[0x38 - 0x30];
  int unknown38; // Inferred role: selected; original member name unknown.
  int m_result;
  s32 unknown40; // Inferred role: wait; original member name unknown.
};

static_assert(sizeof(SelectManager) == 0x48, "");

} // namespace event
