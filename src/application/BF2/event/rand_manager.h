#pragma once
#include "event/i_manager.h"
#include "event/rand_player.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace event {

class RandManager : public IManager, public mm::mtl::Singleton<RandManager> {
  friend class SeqManager;

public:
  enum {
    FLAG_UNKNOWN_0 = 1 << 0, // Inferred role: play flag; original name unknown.
    FLAG_UNKNOWN_1 = 1 << 1, // Inferred role: warp flag; original name unknown.
  };

  RandManager();
  virtual ~RandManager() {}
  void clear();
  void update();
  virtual void OnEventProc(MSG_TYPE type);
  bool play(int id);

private:
  u32 unknown10;           // Inferred role: flags; original member name unknown.
  RandPlayer m_randPlayer; // Inferred role: player; original member name unknown.
  // Never written by the game's constructors (0x71000e98f4, inlined in event::Manager::Manager); only the size of the static
  // Singleton<RandManager>::getPtr()::s_instance (2464 bytes, against 2456 without it) shows that the class ends 8 bytes later.
  u32 unknown998; // Inferred role: unknown; original member name unknown.
};

static_assert(sizeof(RandManager) == 0x9a0, "");

} // namespace event
