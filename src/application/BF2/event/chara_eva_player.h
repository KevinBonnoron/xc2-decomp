#pragma once
#include "event/chara_wpn_asm.h"
#include "mm_math/mm_vec3.h"
#include "types.h"

class CRchaEx;
namespace gf {
class GfEvtModel;
} // namespace gf

namespace event {

class CharaDysUpdater;
class CharaObj;

class CharaEvaPlayer {
public:
  enum {
    FLAG_UNKNOWN_0 = 1 << 0, // Inferred role: chara flag; original name unknown.
    FLAG_UNKNOWN_1 = 1 << 1, // Inferred role: weapon flag; original name unknown.
    FLAG_UNKNOWN_2 = 1 << 2, // Inferred role: sp motion flag; original name unknown.
    FLAG_UNKNOWN_3 = 1 << 3, // Inferred role: weapon obj flag; original name unknown.
  };

  CharaEvaPlayer();
  virtual ~CharaEvaPlayer();
  void stop();
  void update(f32 delta);
  void setSpMotWeapon(bool isSpMotion, void *data);
  void setScaleWeapon(f32 scale);
  void playTar(bool isPlay, const mm::Vec3 &tar);
  void playAction(int type);
  void setDispWeapon(int type);
  void setMountWeapon(int type);
  void setBattleWeapon(int type);
  void playFoot(bool isRight);
  void play(CharaObj *chara, gf::GfEvtModel *model, CharaDysUpdater *dysUpdater, void *data, void *weaponData, bool isChara, bool isWeapon, const char *name, const mm::Vec3 &offset);
  void stopTar();
  void stopAction();

  void setPos(const mm::Vec3 &pos) { this->unknown140 = pos; }
  const mm::Vec3 &unknown001() const { return unknown140; } // Inferred role: gets the position; original name unknown.

private:
  u32 unknown08;                      // Inferred role: flags; original member name unknown.
  CharaObj *m_charaObj;               // Inferred role: chara; original member name unknown.
  gf::GfEvtModel *unknown18;          // Inferred role: model; original member name unknown.
  CharaDysUpdater *m_charaDysUpdater; // Inferred role: dys updater; original member name unknown.
  void *unknown28;                    // Inferred role: weapon data; original member name unknown.
  CRchaEx *m_cRchaEx;                 // Inferred role: rcha; original member name unknown.
  f32 unknown38;                      // Inferred role: frame; original member name unknown.
  mm::Vec3 unknown40;                 // Inferred role: offset; original member name unknown.
  bool unknown50;                     // Inferred role: tar; original member name unknown.
  mm::Vec3 unknown60;                 // Inferred role: tar; original member name unknown.
  int unknown70;                      // Inferred role: action; original member name unknown.
  int unknown74;                      // Inferred role: face type; original member name unknown.
  int unknown78;                      // Inferred role: eye type; original member name unknown.
  int unknown7c;                      // Inferred role: disp weapon; original member name unknown.
  int unknown80;                      // Inferred role: mount weapon; original member name unknown.
  int unknown84;                      // Inferred role: battle weapon; original member name unknown.
  CharaWpnAsm unknown88;              // Inferred role: wpn asm right; original member name unknown.
  CharaWpnAsm unknowne0;              // Inferred role: wpn asm left; original member name unknown.
  mm::Vec3 unknown140;                // Inferred role: pos; original member name unknown.
};

static_assert(sizeof(CharaEvaPlayer) == 0x150, "");

} // namespace event
