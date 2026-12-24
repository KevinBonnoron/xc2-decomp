#include "gf/object/component/effect/gf_effect_ground.h"

#include "bdat.h"
#include "eflib/effect_send_param.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_manager.h"
#include "gf/object/component/effect/gf_com_effect_caster.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/component/property/gf_env_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/unique_ptr.h"

namespace gf {
namespace {

// Inferred role: ground material of a surface, its kind selecting a variation that depends on the time of day; original name unknown.
s32 unknown001(const s32 &material, const s32 &kind) {
  if (kind == 0 || (kind == 1 && !GfGameManager::isNight())) {
    return material;
  }
  return kind + 12;
}

} // namespace

u32 GfEffectGround::getWaterHeightStateImpl(f32 height, f32 first, f32 second) {
  if (height < first) {
    return 1;
  }
  if (height < second) {
    return 2;
  }
  return 3;
}

bool GfEffectGround::isOnWaterSurface(const GfComEffectCaster *caster) {
  GfComProperty *property = static_cast<GfObj *>(caster->unknown08)->getComponent<GfComProperty>();
  if (property->unknown28.get() != nullptr) {
    return property->unknown28.get()->unknown2d0 & 1;
  }
  return false;
}

u32 GfEffectGround::getWaterHeightState(const GfComEffectCaster *caster) {
  GfComProperty *property = static_cast<GfObj *>(caster->unknown08)->getComponent<GfComProperty>();
  GfEnvProperty *env = property->unknown28.get();
  if (env != nullptr && (env->unknown2d0 & 1)) {
    return getWaterHeightStateImpl(env->unknown280.unknown34, caster->unknown24, caster->unknown28);
  }
  return 0;
}

bool GfEffectGround::tryGetWaterDepth(const GfComEffectCaster *caster, const GfCharaWaterInfo *waterInfo, f32 &depth) {
  if (waterInfo != nullptr) {
    GfObjProperty *property = GfObjUtil::getProperty(static_cast<GfObj *>(caster->unknown08)->unknownf8);
    if (property == nullptr) {
      return false;
    }
    if (property->unknown18 != nullptr) {
      depth = waterInfo->unknown00 - property->unknown18->unknown30.unknown00.y;
      return true;
    }
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the ground matrix with the rows front, normal, side and position; its user is calcGroundMtx (0x7100502fd0, 88 instructions). Written in that function: 92 instructions (cross
// straight into forward), 90 with a front temporary (35 rows differ), 88 with memcpy of the rows (32 rows).
static mm::Mat44 makeGroundMatrix(const mm::Vec3 &front, const mm::Vec3 &up, const mm::Vec3 &side, const mm::Vec3 &position) {
  mm::Mat44 matrix;
  matrix.rows[0][0] = front.x;
  matrix.rows[0][1] = front.y;
  matrix.rows[0][2] = front.z;
  matrix.rows[0][3] = 0.0f;
  matrix.rows[1][0] = up.x;
  matrix.rows[1][1] = up.y;
  matrix.rows[1][2] = up.z;
  matrix.rows[1][3] = 0.0f;
  matrix.rows[2][0] = side.x;
  matrix.rows[2][1] = side.y;
  matrix.rows[2][2] = side.z;
  matrix.rows[2][3] = 0.0f;
  matrix.rows[3][0] = position.x;
  matrix.rows[3][1] = position.y;
  matrix.rows[3][2] = position.z;
  matrix.rows[3][3] = 1.0f;
  return matrix;
}

void GfEffectGround::calcGroundMtx(const mm::Vec3 &position, const mm::Vec3 &normal, mm::Vec3 &forward, mm::Mat44 &matrix) {
  mm::Vec3 side;
  side.unknown004(forward, normal);
  side.unknown006();
  mm::Vec3 front;
  front.unknown004(normal, side);
  forward.z = front.z;
  forward.y = front.y;
  forward.x = front.x;
  matrix = makeGroundMatrix(front, normal, side, position);
}

GfEffectGround::SwimEffectState GfEffectGround::calcSwimEffectParam(const GfComEffectCaster *caster, bool unknown1, bool unknown2, effect::SendParam &param) {
  GfEnvProperty *env = static_cast<GfObj *>(caster->unknown08)->getComponent<GfComProperty>()->unknown28.get();
  if (env == nullptr || !(env->unknown2d0 & 1)) {
    return SWIM_EFFECT_STATE_UNKNOWN_2;
  }
  f32 depth;
  if (!tryGetWaterDepth(caster, &env->unknown280, depth)) {
    return SWIM_EFFECT_STATE_UNKNOWN_2;
  }
  // The single-use bool reproduces the game's block shape (P2): the game negates the second flag with `eor w8, w22, #1` before its `tbz` (0x7100502e50),
  // where the inline `depth > 1.7f && !unknown2` gives `tbnz w22` (81 instructions against 82; the early-return and nested forms give the same).
  bool isDeep = depth > 1.7f && !unknown2;
  if (isDeep) {
    return SWIM_EFFECT_STATE_UNKNOWN_1;
  }
  if (!unknown1) {
    param.unknown00.rows[3][1] = env->unknown280.unknown00;
    return SWIM_EFFECT_STATE_UNKNOWN_0;
  }
  GfEnvProperty *callerEnv = static_cast<GfObj *>(caster->unknown08)->getComponent<GfComProperty>()->unknown28.get();
  if (callerEnv == nullptr || !(callerEnv->unknown2d0 & 1) || callerEnv->unknown280.unknown34 < caster->unknown24) {
    return SWIM_EFFECT_STATE_UNKNOWN_2;
  }
  param.unknown00.rows[3][1] = env->unknown280.unknown00;
  return SWIM_EFFECT_STATE_UNKNOWN_0;
}

bool GfEffectGround::getGroundEffectFileName(const GfComEffectCaster *caster, u32 type, const char *&fileName) {
  GfObjSetup *setup = GfObjUtil::getObjSetup(static_cast<GfObj *>(caster->unknown08)->unknownf8);
  if (setup != nullptr) {
    GfEnvProperty *env = static_cast<GfObj *>(caster->unknown08)->getComponent<GfComProperty>()->unknown28.get();
    if (env != nullptr) {
      return getGroundEffectFileNameImpl(type, setup->getFootStepEffect(), getGroundMaterial(env, caster), fileName);
    }
  }
  return false;
}

bool GfEffectGround::getGroundEffectFileNameImpl(u32 type, u32 effectType, u32 material, const char *&fileName) {
  fileName = nullptr;
  if (effectType != 0) {
    u8 *surfaceTable = GfDataBdat::getFP(BDAT_FX_ACT_SURFACE_TABLE);
    if (surfaceTable == nullptr) {
      return false;
    }
    u32 surface = Bdat::getVal(surfaceTable, material, type).valueU8;
    u8 *charaTable = GfDataBdat::getFP(BDAT_FX_SURFACE_CHARA_TABLE);
    if (charaTable == nullptr) {
      return false;
    }
    if (surface == 0) {
      return false;
    }
    u32 effect = Bdat::getVal(charaTable, effectType - 1, surface).valueU8;
    if (effect != 0) {
      u8 *fileNameTable = GfDataBdat::getFP(BDAT_FX_FILE_NAME);
      fileName = Bdat::getVal(fileNameTable, "file_name", effect).valueString;
      return fileName != nullptr;
    }
  }
  return false;
}

u32 GfEffectGround::getGroundMaterial(GfEnvProperty *env, const GfComEffectCaster *caster) {
  if (env->unknown2d0 & 1) {
    s32 material = unknown001(env->unknown280.unknown38, env->unknown280.unknown3c);
    GfEnvProperty *callerEnv = static_cast<GfObj *>(caster->unknown08)->getComponent<GfComProperty>()->unknown28.get();
    if (callerEnv != nullptr && (callerEnv->unknown2d0 & 1) && !(callerEnv->unknown280.unknown34 < caster->unknown24)) {
      switch (material) {
      case 1:
        material = 16;
        break;
      case 11:
        material = 17;
        break;
      case 13:
        material = 18;
        break;
      }
    }
    return material;
  }
  if (env->unknown003(GfEnvProperty::GROUND_INDEX_UNKNOWN_0)) {
    return unknown001(env->unknown00[0].unknown34, env->unknown00[0].unknown48);
  }
  return 0;
}

} // namespace gf
