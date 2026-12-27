#pragma once
#include <stddef.h>

#include "event/i_cmd.h"
#include "gf/object/gf_obj_handle.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace mm {
struct Vec3;
}

namespace event {

class CharaPlayFacial;
class CharaWeightPlayer;

class CharaPlayTalk : public ICmd {
  friend class CharaObj;

public:
  CharaPlayTalk() : unknown08(0), unknown10(gf::unknown020), m_charaPlayFacial(nullptr), m_charaWeightPlayer(nullptr), unknown28(-1.0f), unknown2c(0), unknown30(0.0f) {}
  enum {
    FLAG_UNKNOWN_0 = 1 << 0, // Inferred role: play flag; original name unknown.
    FLAG_UNKNOWN_1 = 1 << 1, // Inferred role: loop flag; original name unknown.
    FLAG_UNKNOWN_2 = 1 << 2, // Role and original name unknown.
    FLAG_UNKNOWN_3 = 1 << 3, // Inferred role: manual flag; original name unknown.
  };

  virtual void init();
  void play(bool isManual, f32 life, s32 type, bool isBdat, bool isLip, f32 lipWeight, f32 lipSpeed, f32 headWeight, f32 headSpeed);
  void idle();
  virtual RESULT update(const Param &param);
  virtual void term();
  void render(const mm::Vec3 &position, f32 eyeOffset);

  bool isManual() const { return (unknown08 & FLAG_UNKNOWN_3) != 0; }

private:
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md, decision 2026-11-14 #26): inline flag helper, no game symbol gives its name; rename if a sibling build gives a symbol.
  void setFlag(u32 flag, bool isSet) {
    if (isSet) {
      unknown08 |= flag;
    } else {
      unknown08 &= ~flag;
    }
  }
  u32 unknown08;                          // Inferred role: flags; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown10;           // Inferred role: handle; original member name unknown.
  CharaPlayFacial *m_charaPlayFacial;     // Role and original member name unknown.
  CharaWeightPlayer *m_charaWeightPlayer; // Inferred role: weight; original member name unknown (type-derived); zeroed by the constructor (0x71000bd624).
  f32 unknown28;                          // Role and original member name unknown.
  u32 unknown2c;                          // Role and original member name unknown; zeroed by the constructor (a 32 bit store of its own).
  f32 unknown30;                          // Inferred role: lip sync frame, advanced by update; original member name unknown; zeroed by the constructor.
  u8 _34[0x38 - 0x34];
  const char *unknown38; // Role and original member name unknown.
  bool unknown40;        // Role and original member name unknown.
  bool unknown41;        // Role and original member name unknown.
  u8 _42[0x44 - 0x42];
  f32 unknown44; // Role and original member name unknown.
  f32 unknown48; // Role and original member name unknown.
  f32 unknown4c; // Role and original member name unknown.
  f32 unknown50; // Role and original member name unknown.
  f32 unknown54; // Role and original member name unknown.
  f32 unknown58; // Role and original member name unknown.
  f32 unknown5c; // Role and original member name unknown.
  f32 unknown60; // Role and original member name unknown.
  f32 unknown64; // Role and original member name unknown.
  f32 unknown68; // Role and original member name unknown.
  f32 unknown6c; // Role and original member name unknown.
  f32 unknown70; // Role and original member name unknown.
  f32 unknown74; // Role and original member name unknown.

  friend struct CharaPlayTalkLayout;
};

struct CharaPlayTalkLayout {
  static_assert(offsetof(CharaPlayTalk, m_charaPlayFacial) == 0x18, "");
  static_assert(offsetof(CharaPlayTalk, unknown28) == 0x28, "");
  static_assert(offsetof(CharaPlayTalk, unknown38) == 0x38, "");
  static_assert(offsetof(CharaPlayTalk, unknown40) == 0x40, "");
  static_assert(offsetof(CharaPlayTalk, unknown44) == 0x44, "");
  static_assert(offsetof(CharaPlayTalk, unknown64) == 0x64, "");
  static_assert(offsetof(CharaPlayTalk, unknown68) == 0x68, "");
  static_assert(offsetof(CharaPlayTalk, unknown74) == 0x74, "");
  static_assert(sizeof(CharaPlayTalk) == 0x78, "");
};

} // namespace event
