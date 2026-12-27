#pragma once
#include "event/i_cmd.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_mtl/bitflag.h"
#include "types.h"

namespace gf {
class GfObj;
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaPlayAction;

class CharaPlayTalkAuto : public ICmd {
  friend class CharaObj;

public:
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // Sets up the command for CharaObj::initModel (0x71000c0b44); written out there in the same order it gives 4 other blocks.
  void setup(gf::GF_OBJ_HANDLE *handle, CharaPlayAction *action) {
    m_charaPlayAction = action;
    unknown10 = handle;
    unknown08.set(FLAG_UNKNOWN_0);
  }
  CharaPlayTalkAuto() : unknown08(), unknown10(gf::unknown020), m_charaPlayAction(nullptr), unknown20(-1.0f) {}
  enum {
    FLAG_UNKNOWN_0 = 0,   // Inferred role: message flag; original name unknown.
    FLAG_UNKNOWN_1 = 1,   // Inferred role: stanby flag; original name unknown.
    FLAG_UNKNOWN_2 = 2,   // Inferred role: play flag; original name unknown.
    FLAG_UNKNOWN_32 = 32, // Inferred role: max flag; original name unknown.
  };

  virtual ~CharaPlayTalkAuto();
  void stanby(f32 life);
  void play(gf::GfObj *obj);
  void idle();
  virtual void init();
  virtual RESULT update(const Param &param);
  virtual void term();

private:
  mm::mtl::unknown027<FLAG_UNKNOWN_32> unknown08; // Inferred role: flags; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown10;                   // Inferred role: handle; original member name unknown.
  CharaPlayAction *m_charaPlayAction;             // Inferred role: action; original member name unknown.
  f32 unknown20;                                  // Inferred role: life; original member name unknown.
};

static_assert(sizeof(CharaPlayTalkAuto) == 0x28, "");

} // namespace event
