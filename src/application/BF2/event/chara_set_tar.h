#pragma once
#include "event/chara_tar_util.h"
#include "event/i_cmd.h"
#include "event/tar_axis.h"
#include "gf/object/gf_obj_handle.h"
#include "mm_math/mm_vec2.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

namespace gf {
struct GF_OBJ_HANDLE;
} // namespace gf

namespace event {

class CharaDysUpdater;
class CharaLensPlayer;
class CharaTarPlayer;
class CharaTarPlayerMot;
class IAttachActor;

class CharaSetTar : public ICmd {
  friend class CharaObj;
  friend class CharaPlayWink;

public:
  CharaSetTar()
      : unknown08(0), unknown10(gf::unknown020), m_charaTarPlayer(nullptr), m_charaTarPlayerMot(nullptr), m_charaLensPlayer(nullptr), m_charaDysUpdater(nullptr), m_iAttachActor(nullptr),
        unknown40(0.0f, 1.0f, 0.0f), unknown50(mm::Vec3::zero), unknown80(mm::Vec3::zero) {}
  void idle();
  // Inferred role: the setup that CharaObj::initModelStream inlines (the eye direction is computed before the stores); original name unknown.
  void unknown019(gf::GF_OBJ_HANDLE *handle, CharaTarPlayer *tarPlayer, CharaTarPlayerMot *tarPlayerMot, CharaLensPlayer *lensPlayer, CharaDysUpdater *dysUpdater, IAttachActor *attachActor) {
    mm::Vec3 eyeVec = CharaTarUtil::getCharaDefaultEyeVec(handle);
    unknown10 = handle;
    m_charaTarPlayer = tarPlayer;
    m_charaTarPlayerMot = tarPlayerMot;
    m_charaLensPlayer = lensPlayer;
    m_charaDysUpdater = dysUpdater;
    m_iAttachActor = attachActor;
    unknown40 = eyeVec;
  }
  virtual RESULT update(const Param &param);
  virtual void term();

  const mm::Vec3 &getTar() const { return unknown80; }

private:
  void unknown025(const Param &param, s32 aim);
  static mm::Vec2 calcLensUV(const mm::Vec3 &from, const mm::Vec3 &to);
  static mm::Vec3 calcWaistTar(const mm::Vec3 &from, const mm::Vec3 &to, const mm::Vec3 &base, const mm::Vec3 &origin);
  static mm::Vec3 rot2vec(const mm::Vec2 &rotation);
  static mm::Vec2 vec2rot(const mm::Vec3 &direction);
  static mm::Vec2 getSubRot(const mm::Vec2 &from, const mm::Vec2 &to);

  static mm::Vec2 JOY_LIMIT;  // Name from the game symbol _ZN5event11CharaSetTar9JOY_LIMITE (size 0x10, in .bss); not defined here.
  static mm::Vec2 LENS_LIMIT; // Name from the game symbol _ZN5event11CharaSetTar10LENS_LIMITE (size 0x10, in .bss); not defined here.

  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md, decision 2026-11-14 #26): inline flag helper, no game symbol gives its name; rename if a sibling build gives a symbol.
  void setFlag(u32 flag, bool isSet) {
    if (isSet) {
      unknown08 |= flag;
    } else {
      unknown08 &= ~flag;
    }
  }

  u32 unknown08;                // Inferred role: flags; original member name unknown.
  gf::GF_OBJ_HANDLE *unknown10; // Inferred role: handle; original member name unknown.
  // The five pointers and the x of unknown40 are zeroed by one 44 byte memset of the constructor (0x71000bd624).
  CharaTarPlayer *m_charaTarPlayer;       // Inferred role: tar player; original member name unknown.
  CharaTarPlayerMot *m_charaTarPlayerMot; // Inferred role: tar player mot; original member name unknown.
  CharaLensPlayer *m_charaLensPlayer;     // Inferred role: lens player; original member name unknown.
  CharaDysUpdater *m_charaDysUpdater;     // Inferred role: dys updater; original member name unknown.
  IAttachActor *m_iAttachActor;           // Inferred role: attach actor; original member name unknown.
  mm::Vec3 unknown40;                     // Inferred role: eye direction; original member name unknown. The constructor stores (0, 1, 0), as it does for CharaPlayWink::unknown40.

public:
  mm::Vec3 unknown50; // Inferred role: eye position; original member name unknown.
  TarAxis m_tarAxis;  // Inferred role: axis; original member name unknown.
  mm::Vec3 unknown80; // Inferred role: tar; original member name unknown.
  u32 unknown90;      // Inferred role: aim mode; original member name unknown.
  u8 _94[0x98 - 0x94];
  f32 unknown98; // Inferred role: remaining frames; original member name unknown.
  f32 unknown9c; // Inferred role: frames of the blend in; original member name unknown.
  f32 unknowna0; // Inferred role: frames of the blend out; original member name unknown.
  u8 _a4[0xb0 - 0xa4];
};

static_assert(sizeof(CharaSetTar) == 0xb0, "");

} // namespace event
