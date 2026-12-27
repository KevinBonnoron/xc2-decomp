#pragma once
#include "event/chara_eva_player.h"
#include "event/i_cmd.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace gf {
class GfEvtModel;
} // namespace gf

namespace event {

class CharaDysUpdater;

class CharaPlayEva : public ICmd {
  friend class CharaObj;

public:
  // The game zeroes the position of the eva player (0x71000bd624, the 12 bytes at +0x140 of it) after the player's constructor.
  CharaPlayEva() : unknown08(0), unknown10(nullptr), m_charaDysUpdater(nullptr), unknown20(nullptr), unknown28(nullptr) { setPos(mm::Vec3(0.0f, 0.0f, 0.0f)); }
  enum {
    FLAG_UNKNOWN_0 = 1 << 0, // Inferred role: chara flag; original name unknown.
    FLAG_UNKNOWN_1 = 1 << 1, // Inferred role: weapon flag; original name unknown.
    FLAG_UNKNOWN_2 = 1 << 2, // Inferred role: play flag; original name unknown.
    FLAG_UNKNOWN_3 = 1 << 3, // Inferred role: loop flag; original name unknown.
  };

  virtual RESULT update(const Param &param);
  virtual void term();

  void setPos(const mm::Vec3 &pos) { m_charaEvaPlayer.setPos(pos); }

private:
  u32 unknown08;                      // Inferred role: flags; original member name unknown.
  gf::GfEvtModel *unknown10;          // Inferred role: model; original member name unknown.
  CharaDysUpdater *m_charaDysUpdater; // Inferred role: dys updater; original member name unknown.
  void *unknown20;                    // Inferred role: data; original member name unknown.
  void *unknown28;                    // Inferred role: weapon data; original member name unknown.
  f32 unknown30;                      // Inferred role: life; original member name unknown.
  CharaEvaPlayer m_charaEvaPlayer;    // Inferred role: eva player; original member name unknown.
};

static_assert(sizeof(CharaPlayEva) == 0x190, "");

} // namespace event
