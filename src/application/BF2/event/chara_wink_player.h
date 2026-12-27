#pragma once
#include "mm_mtl/bitflag.h"
#include "types.h"

namespace event {

class CharaWeightPlayer;

class CharaWinkPlayer {
  friend class CharaPlayWink;

public:
  typedef void (CharaWinkPlayer::*State)();

  enum {
    FLAG_UNKNOWN_0 = 0,   // Inferred role: disable idle flag; original name unknown.
    FLAG_UNKNOWN_32 = 32, // Inferred role: max flag; original name unknown.
  };

  CharaWinkPlayer();
  virtual ~CharaWinkPlayer() {}

  void create(CharaWeightPlayer *weight);
  void destroy();
  void update(f32 delta);

  void open(bool isDirect);
  void idle(bool isDirect);
  void idle_start();
  void close(bool isDirect);
  void idle_waiting();
  void idle_wink();

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Role: stops or allows the idle winks. Single user: CharaPlayWink::update(const Param &) (0x71000d6654). The bit written in the caller (unknown006, set, an if with set and unknown004) keeps the
  // game's 253 instructions but swaps the two operands of the select.
  void setDisableIdle(bool isDisable) { unknown08.unknown006(FLAG_UNKNOWN_0, isDisable); }

private:
  mm::mtl::unknown027<FLAG_UNKNOWN_32> unknown08; // Inferred role: flags; original member name unknown.
  CharaWeightPlayer *m_charaWeightPlayer;         // Inferred role: weight; original member name unknown.
  State unknown18;                                // Inferred role: state; original member name unknown.
  int unknown28;                                  // Inferred role: counter; original member name unknown.
  const char *unknown30;                          // Inferred role: status; original member name unknown.
};

static_assert(sizeof(CharaWinkPlayer) == 0x38, "");

} // namespace event
