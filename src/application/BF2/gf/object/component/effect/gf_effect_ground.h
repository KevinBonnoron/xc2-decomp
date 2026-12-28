#pragma once
#include "mm_math/mm_mat44.h"
#include "types.h"

namespace mm {
struct Vec3;
} // namespace mm

namespace effect {
struct SendParam;
} // namespace effect

namespace gf {
class GfComEffectCaster;
class GfEnvProperty;
struct GfCharaWaterInfo;
struct MsgFxFootPrint;

class GfEffectGround {
public:
  // Inferred from GfComEffectCaster::convertSwimEffectState, which keeps the states below 3; original enumerator names
  // unknown.
  enum SwimEffectState {
    SWIM_EFFECT_STATE_UNKNOWN_0 = 0,
    SWIM_EFFECT_STATE_UNKNOWN_1 = 1,
    SWIM_EFFECT_STATE_UNKNOWN_2 = 2,
    SWIM_EFFECT_STATE_UNKNOWN_3 = 3,
  };

  struct GroundEffectParam {
    mm::Mat44 unknown00; // Inferred role: ground matrix; original member name unknown.
    u32 unknown40;       // Inferred role: foot step effect of the object; original member name unknown.
    u32 unknown44;       // Inferred role: ground material; original member name unknown.
  };

  static bool getGroundEffectParam(const GfComEffectCaster *caster, int index, const char *&fileName, GroundEffectParam &param);
  static void calcGroundMtx(const mm::Vec3 &position, const mm::Vec3 &normal, mm::Vec3 &forward, mm::Mat44 &matrix);
  static u32 getWaterHeightState(const GfComEffectCaster *caster);
  static bool getGroundEffectFileName(const GfComEffectCaster *caster, u32 type, const char *&fileName);
  static u32 getGroundMaterial(GfEnvProperty *env, const GfComEffectCaster *caster);
  static bool getGroundEffectFileNameImpl(u32 type, u32 effectType, u32 material, const char *&fileName);
  static bool tryGetWaterDepth(const GfComEffectCaster *caster, const GfCharaWaterInfo *waterInfo, f32 &depth);
  static SwimEffectState calcSwimEffectParam(const GfComEffectCaster *caster, bool unknown1, bool unknown2, effect::SendParam &param);
  static bool isOnWaterSurface(const GfComEffectCaster *caster);
  static void emitFootStepEffect(const GfComEffectCaster *caster, const MsgFxFootPrint &message);
  static void emitSplashdownEffect(const GfComEffectCaster *caster, bool isBig);
  static u32 getWaterHeightStateImpl(f32 height, f32 first, f32 second);
};

} // namespace gf
