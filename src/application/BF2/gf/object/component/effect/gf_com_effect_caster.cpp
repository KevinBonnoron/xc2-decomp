#include "gf/object/component/effect/gf_com_effect_caster.h"

#include <float.h>
#include <stdlib.h>
#include <string.h>

#include "anm/anm_asm_listener.h"
#include "bdat.h"
#include "eflib/effect_send_param.h"
#include "framework/effect/effect_caster.h"
#include "framework/effect/effect_clip.h"
#include "framework/effect/effect_manager.h"
#include "framework/effect/effect_pack.h"
#include "framework/effect/effect_point.h"
#include "framework/framework.h"
#include "framework/memory/framework_memory.h"
#include "framework/object/updatable_object.h"
#include "framework/render/rim_bloom_calc.h"
#include "fw/fw_coli_check.h"
#include "fw/fw_model_object.h"
#include "fw/fw_transform.h"
#include "fw/fw_update_info.h"
#include "gf/asset/gf_asset_def.h"
#include "gf/asset/gf_asset_manager.h"
#include "gf/asset/gf_asset_resource.h"
#include "gf/asset/gf_extend_resource.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_weapon.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_util.h"
#include "gf/object/component/animation/gf_com_asm.h"      // IWYU pragma: keep
#include "gf/object/component/animation/gf_com_evt_anim.h" // IWYU pragma: keep
#include "gf/object/component/effect/gf_effect_caster.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/model/gf_com_model.h"       // IWYU pragma: keep
#include "gf/object/component/property/gf_com_property.h" // IWYU pragma: keep
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_factory.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_util.h"
#include "idcoli/idcoli_util_coli.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_mtl/delegate.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/unique_ptr.h"
#include "mm_mtl/vector.h"
#include "scn/scn_obj_acc.h"
#include "scn/scn_obj_model_dr_sys.h"

namespace ml {
class ScnObjModel;
} // namespace ml

// Named as the game's global symbol ASM_CB_NAME_EFFECT.
const char *ASM_CB_NAME_EFFECT = "asm_effect";

// Inferred role: set when the party leader's caster is set up; original variable name unknown.
static bool unknown003;

namespace {
// Inferred roles: effect point files selected by setupEfp (0x7100506134); original names unknown.
const gf::GfFileIdx FILE_IDX_UNKNOWN_2 = static_cast<gf::GfFileIdx>(2);
const gf::GfFileIdx FILE_IDX_UNKNOWN_3 = static_cast<gf::GfFileIdx>(3);
const gf::GfFileIdx FILE_IDX_UNKNOWN_9 = static_cast<gf::GfFileIdx>(9);
const gf::GfFileIdx FILE_IDX_UNKNOWN_35 = static_cast<gf::GfFileIdx>(35);
} // namespace

namespace gf {

// Inferred helper: stores the weapon effect resource data and size in the caster. The same block is
// written in both branches of setupEfTail (0x71005064f0 and 0x71005065b8); original name unknown.
static void unknown004(fw::EffectCasterBase *caster, GfAssetResource *resource) {
  void *data = resource->getAssetData();
  u32 size = resource->getAssetSize();
  caster->unknown20 = static_cast<fw::EffectCasterSend::MtxAndName *>(data);
  caster->unknown28 = size;
}

// Inferred helper: component-wise difference of two matrices; original name unknown.
static mm::Mat44 unknown002(const mm::Mat44 &a, const mm::Mat44 &b) {
  mm::Mat44 result;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      result.rows[i][j] = a.rows[i][j] - b.rows[i][j];
    }
  }
  return result;
}

bool GfComEffectCaster::recieveMessage(fw::MessageObject *sender, fw::Message &message) {
  bool isHandled = false;
  switch (message.unknown00) {
  case MSG_OBJECT_UNKNOWN_16777279:
    procMessageAsmCallback(sender, static_cast<MsgObjectNotifyAsmCallback &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777301:
    procMsgFxSplashdown(sender, static_cast<MsgFxSplashdown &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777288:
    procMsgFxForceCancel(sender, static_cast<MsgFxForceCancel &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777289:
    procMsgFxFootPrint(sender, static_cast<MsgFxFootPrint &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777290:
    procMsgFxHit(sender, static_cast<MsgFxHit &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777291:
    procMsgFxBuff(sender, static_cast<MsgFxBuff &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777292:
    procMsgFxCombo(sender, static_cast<MsgFxCombo &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777293:
    procMsgFxComboBuff(sender, static_cast<MsgFxComboBuff &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777296:
    procMsgFxWeapon(sender, static_cast<MsgFxWeapon &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777298:
    procMsgFxRimBloom(sender, static_cast<MsgFxRimBloom &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777299:
    procMsgFxRimBloomEnd(sender, static_cast<MsgFxRimBloomEnd &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777300:
    procMsgFxRimBloomTarget(sender, static_cast<MsgFxRimBloomTarget &>(message));
    isHandled = true;
    break;
  case MSG_FX_UNKNOWN_16777302:
    procMsgFxFootPrintEv(sender, static_cast<MsgFxFootPrintEv &>(message));
    isHandled = true;
    break;
  case MSG_OBJECT_UNKNOWN_16777271:
    procMsgObjectNotifyDamage(sender, static_cast<MsgObjectNotifyDamage &>(message));
    isHandled = true;
    break;
  case MSG_OBJECT_UNKNOWN_16777272:
    procMsgObjectNotifyDead(sender, static_cast<MsgObjectNotifyDead &>(message));
    isHandled = true;
    break;
  }
  return isHandled;
}

// Inferred helper: copies the name, layer and scale of an effect annotation into an EffectSetUp (procMsgFxBuff, procMsgFxWeapon); the scale is read from the caster inside the
// helper, as an argument the load moves above the stores (3 and 6 differing lines); original name unknown.
static void unknown007(GfComEffectCaster::EffectSetUp &setup, const fw::EffectAnnotationData *it, const GfComEffectCaster &caster) {
  setup.unknown28 = it->unknown54.c_str();
  setup.unknown44 = it->unknownf0.unknown18;
  setup.unknown38 = caster.unknown114a8 * it->unknownc0.unknown04;
  setup.unknown48 = it->unknownf0.unknown05;
  setup.unknown49 = it->unknownf0.unknown04;
}

// Inferred helper: copies the vector and flag setup of an effect annotation into an EffectSetUp (setup, procMsgFxBuff, procMsgFxWeapon, procMessageAsmCallback);
// original name unknown.
static void unknown006(GfComEffectCaster::EffectSetUp &setup, const fw::EffectAnnotationData *it) {
  setup.unknown00 = it->unknownd0;
  setup.unknown10 = it->unknowne0;
  setup.unknown4b = it->unknownf0.unknown09;
  setup.unknown4c = it->unknownf0.unknown0a;
  setup.unknown4d = it->unknownf0.unknown0a >> 8;
  if (setup.unknown4d != 0) {
    setup.unknown38 = it->unknownc0.unknown04;
  }
}

// The game assigns the result of each erase back to the string: after the erase it computes the length again, stores it, compares it with 0x80 and asserts at
// fixstr.h line 221 (0x7100503644-0x710050366c and 0x71005036d4-0x71005036fc), without a copy (clang folds the copy of a string onto itself). The loop reads the
// annotation table again at each iteration because effectStart is a call that may change it. The first five stores of the setup are written out here (ruling 8): the call of
// unknown007 gives 207 instructions as in the game, but the loop strength reduction then bases the annotation pointer on it + 196 where the game uses it + 268 (15 differing
// lines, 17 with the store of unknown3c before the call).
void GfComEffectCaster::procMessageAsmCallback(fw::MessageObject *object, MsgObjectNotifyAsmCallback &message) {
  const anm::AsmAnnotetion *annotation = message.unknown10;
  if (strcmp(annotation->unknown00, "weaponChange") == 0 && unknown30 != nullptr) {
    mm::mtl::FixStr<128> parameter;
    parameter = annotation->unknown10;
    f32 fade = 1.0f;
    const char *found = strstr(parameter.c_str(), "fadein_");
    if (found != nullptr) {
      parameter = parameter.erase(found - parameter.c_str(), 7);
      fade = atof(parameter.c_str());
    }
    found = strstr(parameter.c_str(), "fadeout_");
    if (found != nullptr) {
      parameter = parameter.erase(found - parameter.c_str(), 8);
      fade = atof(parameter.c_str());
    }
    for (fw::EffectAnnotationData *it = unknown30->unknown10.begin(); it != unknown30->unknown10.end(); it++) {
      if (it->unknownf0.unknown14 != 3) {
        continue;
      }
      EffectSetUp setup;
      setup.unknown28 = it->unknown54.c_str();
      setup.unknown44 = it->unknownf0.unknown18;
      setup.unknown38 = unknown114a8 * it->unknownc0.unknown04;
      setup.unknown48 = it->unknownf0.unknown05;
      setup.unknown49 = it->unknownf0.unknown04;
      setup.unknown3c = fade;
      unknown006(setup, it);
      it->unknownf0.unknown1c = effectStart(setup, it->unknown78.c_str());
    }
  }
}

void GfComEffectCaster::asmCallback(GfComAsm *, const CallBackCache &cache) { callbackImpl(cache); }

void GfComEffectCaster::evtAnimCallback(GfComEvtAnim *, const CallBackCache &cache) { callbackImpl(cache); }

// The game evaluates getComponent<GfComModel>() and constructs a GfObjAcc here without reading either
// result (0x7100508dd8-0x7100508e04); both calls have side effects, so the statements stay (ruling 5).
// The enter and frame cases write the setup fields out again (ruling 8): both cases store unknown4f between the stores of unknown4d and the test
// of unknown4d (0x7100508f34, 0x7100509044), so they cannot call unknown006 above. With the call the unit has 237 instructions as in the game, but the load of unknown4f moves
// (8 differing lines with the store of unknown4f after the call, 9 with it after unknown49, 22 before unknown46, 39 at the start of the case); the two
// separately scheduled blocks at 0x7100509044 and 0x7100508f34 are the shape.
void GfComEffectCaster::callbackImpl(const CallBackCache &cache) {
  static_cast<GfObj *>(unknown08)->getComponent<GfComModel>();
  GfObjAcc acc(static_cast<GfObj *>(unknown08));
  f32 scale = unknown114a8;
  switch (cache.unknown00) {
  case anm::AsmListener::CALLBACK_ENTER: {
    fw::EffectAnnotationData *data = static_cast<fw::EffectAnnotationData *>(cache.unknown08->unknown10_ptr);
    EffectSetUp setup;
    setup.unknown28 = data->unknown54.c_str();
    effectEnd(data->unknownf0.unknown1c);
    setup.unknown30 = m_effectCaster;
    setup.unknown38 = scale * data->unknownc0.unknown04;
    setup.unknown44 = data->unknownf0.unknown18;
    if (data->unknown4c.unknown04 > 0.0f) {
      setup.unknown3c = data->unknown4c.unknown04;
    }
    setup.unknown48 = data->unknownf0.unknown05;
    setup.unknown49 = data->unknownf0.unknown04;
    setup.unknown46 = data->unknownf0.unknown1a;
    setup.unknown00 = data->unknownd0;
    setup.unknown10 = data->unknowne0;
    setup.unknown4b = data->unknownf0.unknown09;
    setup.unknown4c = data->unknownf0.unknown0a;
    setup.unknown4d = data->unknownf0.unknown0a >> 8;
    setup.unknown4f = data->unknownf0.unknown24;
    if (setup.unknown4d != 0) {
      setup.unknown38 = data->unknownc0.unknown04;
    }
    data->unknownf0.unknown1c = effectStart(setup, data->unknown78.c_str());
    break;
  }
  case anm::AsmListener::CALLBACK_LEAVE: {
    fw::EffectAnnotationData *data = static_cast<fw::EffectAnnotationData *>(cache.unknown08->unknown10_ptr);
    effectEnd(data->unknownf0.unknown1c);
    data->unknownf0.unknown1c = 0;
    break;
  }
  case anm::AsmListener::CALLBACK_FRAME: {
    fw::EffectAnnotationData *data = static_cast<fw::EffectAnnotationData *>(cache.unknown08->unknown10_ptr);
    if (data->unknownf0.unknown1c != 0 && data->unknownf0.unknown14 != 1) {
      effectEnd(data->unknownf0.unknown1c);
      data->unknownf0.unknown1c = 0;
      break;
    }
    EffectSetUp setup;
    setup.unknown28 = data->unknown54.c_str();
    setup.unknown38 = scale * data->unknownc0.unknown04;
    setup.unknown44 = data->unknownf0.unknown18;
    setup.unknown46 = data->unknownf0.unknown1a;
    if (data->unknown4c.unknown04 > 0.0f) {
      setup.unknown3c = data->unknown4c.unknown04;
    }
    setup.unknown48 = data->unknownf0.unknown05;
    setup.unknown49 = data->unknownf0.unknown04;
    setup.unknown00 = data->unknownd0;
    setup.unknown10 = data->unknowne0;
    setup.unknown4b = data->unknownf0.unknown09;
    setup.unknown4c = data->unknownf0.unknown0a;
    setup.unknown4d = data->unknownf0.unknown0a >> 8;
    setup.unknown4f = data->unknownf0.unknown24;
    if (setup.unknown4d != 0) {
      setup.unknown38 = data->unknownc0.unknown04;
    }
    if (setup.unknown44 == 1) {
      setup.unknown30 = m_effectCaster;
    }
    data->unknownf0.unknown1c = effectStart(setup, data->unknown78.c_str());
    break;
  }
  default:
    break;
  }
}

void GfComEffectCaster::registerAsmCallbackEffect(GF_OBJ_HANDLE *handle, anm::ResASM *resAsm, fw::EffectResData *effectData) {
  if (resAsm != nullptr && effectData != nullptr) {
    effectData->registerAsmAnnotation(resAsm, 3, ASM_CB_NAME_EFFECT);
  }
}

void GfComEffectCaster::procMsgObjectNotifyDamage(fw::MessageObject *object, MsgObjectNotifyDamage &message) {}

void GfComEffectCaster::procMsgObjectNotifyDead(fw::MessageObject *object, MsgObjectNotifyDead &message) {}

bool GfComEffectCaster::getEfpMatrix(const char *name, mm::Mat44 &matrix) {
  if (m_effectCaster != nullptr) {
    if (m_effectCaster->unknown10 == nullptr) {
      return false;
    }
    int index = m_effectCaster->unknown10->getPointIndex(name);
    if (index != -1) {
      matrix.unknown009(m_effectCaster->unknown10->getPointTransform(index), m_effectCaster->unknown60);
      return true;
    }
  }
  return false;
}

void GfComEffectCaster::procMsgFxRimBloomEnd(fw::MessageObject *object, MsgFxRimBloomEnd &message) {
  unknown14 = false;
  if (unknown20 == -1.0f) {
    unknown20 = unknown1c;
  }
}

void GfComEffectCaster::procMsgFxRimBloomTarget(fw::MessageObject *object, MsgFxRimBloomTarget &message) {
  unknown18 = 10;
  unknown14 = false;
  unknown1c = 0.0f;
  unknown20 = -1.0f;
}

void GfComEffectCaster::procMsgFxForceCancel(fw::MessageObject *object, MsgFxForceCancel &message) {
  if (unknown30 == nullptr) {
    return;
  }
  for (fw::EffectAnnotationData *it = unknown30->unknown10.begin(); it != unknown30->unknown10.end(); ++it) {
    if (it->unknownf0.unknown08 != 0 && it->unknownf0.unknown1c != 0) {
      effectEnd(it->unknownf0.unknown1c);
      it->unknownf0.unknown1c = 0;
    }
  }
}

void GfComEffectCaster::procMsgFxFootPrint(fw::MessageObject *object, MsgFxFootPrint &message) { GfEffectGround::emitFootStepEffect(this, message); }

static const char *const unknown010[] = {"EFP_WLK_101", "EFP_WLK_001"}; // Inferred role: right and left foot effect points; original name unknown.

void GfComEffectCaster::procMsgFxFootPrintEv(fw::MessageObject *object, MsgFxFootPrintEv &message) {
  if (fw::EffectManager::get() == nullptr) {
    return;
  }
  int foot = message.unknown08 == 1 ? 0 : message.unknown08 == 0 ? 1 : -1;
  mm::mtl::FixStr<128> name("cmn_100_000");
  mm::Mat44 matrix;
  // The game does not check foot either: with -1 it reads the word before the table (0x7100505118).
  if (!getEfpMatrix(unknown010[foot], matrix)) {
    return;
  }
  u32 effect = fw::EffectManager::get()->create(name.c_str(), nullptr, true);
  message.unknown0c = effect;
  if (unknown10 != 0) {
    fw::EffectManager::get()->setViewnum(effect, unknown10);
  }
  effect::SendParam sendParam;
  sendParam.unknown00 = matrix;
  fw::ColiCheckConfig config;
  config.unknown08 = 0.0f;
  config.unknown04 = 0xffffffff;
  config.unknown0c = 0.0f;
  config.unknown14 = false;
  config.unknown00 = 9;
  config.unknown15 = false;
  config.unknown10 = 1;
  fw::TColiCheckResult<256> result;
  mm::Vec3 start = matrix.unknown004() + mm::Vec3(0.0f, 10.0f, 0.0f);
  mm::Vec3 end = matrix.unknown004() - mm::Vec3(0.0f, 10.0f, 0.0f);
  fw::ColiCheck::testLineChara(result, start, end, config);
  if (result.getCount() != 0) {
    sendParam.unknown40.r = result.getMaterial(0).unknown18.r / 255.0f;
    sendParam.unknown40.g = result.getMaterial(0).unknown18.g / 255.0f;
    sendParam.unknown40.b = result.getMaterial(0).unknown18.b / 255.0f;
    sendParam.unknown40.a = result.getMaterial(0).unknown18.a / 255.0f;
  }
  fw::EffectManager::get()->setParam(effect, &sendParam);
}

void GfComEffectCaster::procMsgFxSplashdown(fw::MessageObject *object, MsgFxSplashdown &message) { GfEffectGround::emitSplashdownEffect(this, message.unknown08); }

// Inferred tables of procMsgFxHit (0x71005039bc): the element of each hit index and the hit effect names of the three hit types by element; original names unknown.
static const s64 unknown012[9] = {8, 0, 1, 2, 3, 4, 5, 6, 7};
static const char *const unknown009[9] = {"cmn_001_000", "cmn_001_001", "cmn_001_002", "cmn_001_003", "cmn_001_004", "cmn_001_005", "cmn_001_006", "cmn_001_007", "cmn_001_008"};
static const char *const unknown013[9] = {"cmn_002_000", "cmn_002_001", "cmn_002_002", "cmn_002_003", "cmn_002_004", "cmn_002_005", "cmn_002_006", "cmn_002_007", "cmn_002_008"};
static const char *const unknown011[9] = {"cmn_003_000", "cmn_003_001", "cmn_003_002", "cmn_003_003", "cmn_003_004", "cmn_003_005", "cmn_003_006", "cmn_003_007", "cmn_003_008"};

void GfComEffectCaster::procMsgFxHit(fw::MessageObject *object, MsgFxHit &message) {
  GfObjAcc acc(static_cast<GfObj *>(unknown08));
  s64 element = static_cast<u32>(message.unknown34) < 9 ? unknown012[message.unknown34] : 0;
  mm::Vec3 rotation = mm::Vec3::zero;
  const char *name = nullptr;
  if (message.unknown40 != 0) {
    u8 *bdat = GfDataBdat::getFP(BDAT_BTL_HIT_EFFECT);
    u8 type = Bdat::getArrayValCheck(bdat, "type", message.unknown40, message.unknown3e, 1).valueU8;
    const char *effect = Bdat::getArrayValCheck(bdat, "name", message.unknown40, message.unknown3e, 7).valueString;
    mm::mtl::FixStr<16> columnX;
    mm::mtl::FixStr<16> columnY;
    mm::mtl::FixStr<16> columnZ;
    columnX.format("x%d", message.unknown3e);
    columnY.format("y%d", message.unknown3e);
    columnZ.format("z%d", message.unknown3e);
    f32 x = static_cast<s16>(Bdat::getValCheck(bdat, columnX.c_str(), message.unknown40, 5));
    f32 y = static_cast<s16>(Bdat::getValCheck(bdat, columnY.c_str(), message.unknown40, 5));
    f32 z = static_cast<s16>(Bdat::getValCheck(bdat, columnZ.c_str(), message.unknown40, 5));
    if (type) {
      message.unknown30 = type;
    }
    if (*effect != '\0') {
      name = effect;
    }
    rotation.x = x * mm::DEG_TO_RAD;
    rotation.y = y * mm::DEG_TO_RAD;
    rotation.z = z * mm::DEG_TO_RAD;
  }
  if (message.unknown3c != 0) {
    name = "cmn_001_030";
  } else if (message.unknown3d != 0) {
    name = "cmn_001_031";
  } else if (acc.getType() == OBJECT_TYPE_ENEMY) {
    if (name == nullptr) {
      name = "cmn_001_022";
    }
  } else if (message.unknown30 == 1) {
    if (name == nullptr) {
      name = message.unknown38 ? unknown009[element] : "cmn_001_021";
    }
  } else if (message.unknown30 == 2) {
    if (name == nullptr) {
      name = message.unknown38 ? unknown013[element] : "cmn_001_020";
    }
  } else if (message.unknown30 == 3) {
    if (name == nullptr) {
      name = unknown011[element];
    }
  } else if (name == nullptr) {
    return;
  }
  fw::EffectPack *pack = getWeaponEffectPack(name);
  u32 effect = fw::EffectManager::get()->create(name, pack, true);
  if (effect == 0) {
    return;
  }
  effect::SendParam sendParam;
  if (message.unknown3c != 0 || message.unknown3d != 0) {
    sendParam.unknown00.unknown011(mm::Vec3(0.0f, 0.0f, 0.0f));
  } else if (!rotation.unknown003()) {
    sendParam.unknown00.unknown011(mm::Vec3(rotation.x, rotation.y, rotation.z));
  } else {
    sendParam.unknown00.unknown011(mm::Vec3(0.0f, 3.1415927f, 0.0f));
    if (message.unknown30 == 1) {
      GfObj *weaponObj = GfGameObj::getObj(GfMountManager::getOptionRight(static_cast<GfObj *>(unknown08)->unknownf8, GFATTACH_UNKNOWN_0));
      GfComEffectCaster *weapon = weaponObj != nullptr ? weaponObj->getComponent<GfComEffectCaster>() : nullptr;
      if (weapon != nullptr) {
        f32 yaw = 0.0f;
        f32 pitch = 0.0f;
        const mm::Vec3 start = weapon->unknown113d0.unknown004();
        const mm::Vec3 end = weapon->unknown11410.unknown004();
        GfObjAcc owner(static_cast<GfObj *>(unknown08));
        const mm::Vec3 position = owner.getWorldTransform().unknown00;
        mm::Vec3 toWeapon = start - position;
        toWeapon.y = 0.0f;
        mm::Vec3 move = end - start;
        mm::Vec3 moveXZ(move.x, 0.0f, move.z);
        if (!toWeapon.unknown003() && !moveXZ.unknown003()) {
          toWeapon.unknown001();
          moveXZ.unknown001();
          move.unknown001();
          f32 yawCosine = moveXZ.unknown005(toWeapon);
          mm::clampRef(yawCosine, -1.0f, 1.0f);
          yaw = mm::acos(yawCosine);
          if (toWeapon.x * moveXZ.z - toWeapon.z * moveXZ.x < 0.0f) {
            yaw = -yaw;
          }
          f32 pitchCosine = moveXZ.unknown005(move);
          mm::clampRef(pitchCosine, -1.0f, 1.0f);
          pitch = mm::acos(pitchCosine);
        }
        mm::Quat first = mm::unknown025(mm::Vec3::unitZ, pitch);
        mm::Quat second = mm::unknown025(mm::Vec3::unitY, -1.5707964f - yaw);
        mm::unknown001(sendParam.unknown00, mm::Quat::mul(first, second));
      }
    }
  }
  mm::Mat44 worldMatrix;
  acc.getWorldTransform().unknown001(worldMatrix);
  sendParam.unknown00 = sendParam.unknown00 * worldMatrix;
  sendParam.unknown00.setTrans(mm::Vec3(message.unknown10));
  if (static_cast<GfObj *>(unknown08)->unknownf8 == GfGameManager::getPartyLeader()) {
    sendParam.unknowna8 = 1;
  }
  if (unknown10 != 0) {
    fw::EffectManager::get()->setViewnum(effect, unknown10);
  }
  fw::EffectManager::get()->setParam(effect, &sendParam);
}

// The game constructs a GfObjAcc here without reading it (0x7100504ad4); the constructor has side effects, so the statement stays (ruling 5).
void GfComEffectCaster::procMsgFxBuff(fw::MessageObject *object, MsgFxBuff &message) {
  GfComAsm *comAsm = static_cast<GfObj *>(unknown08)->getComponent<GfComAsm>();
  if (unknown30 == nullptr || comAsm == nullptr) {
    return;
  }
  GfObjAcc acc(static_cast<GfObj *>(unknown08));
  for (fw::EffectAnnotationData *it = unknown30->unknown10.begin(); it != unknown30->unknown10.end(); it++) {
    if (it->unknownf0.unknown14 != 9 || strstr(it->unknown00.c_str(), comAsm->getStateName(ANIM_LAYER_UNKNOWN_0)) == nullptr) {
      continue;
    }
    EffectSetUp setup;
    unknown007(setup, it, *this);
    setup.m_obj = message.unknown10;
    unknown006(setup, it);
    it->unknownf0.unknown1c = effectStart(setup, it->unknown78.c_str());
  }
}

void GfComEffectCaster::procMsgFxCombo(fw::MessageObject *object, MsgFxCombo &message) {
  EffectSetUp setup;
  setup.unknown28 = message.unknown10;
  setup.unknown44 = 0x100;
  setup.unknown4e = false;
  message.unknown18 = effectStart(setup, nullptr);
}

// The game constructs a GfObjAcc here without reading it (0x7100504d58); the constructor has side
// effects, so the statement stays (ruling 5).
void GfComEffectCaster::procMsgFxComboBuff(fw::MessageObject *object, MsgFxComboBuff &message) {
  GfObjAcc acc(static_cast<GfObj *>(unknown08));
  EffectSetUp setup;
  setup.unknown28 = message.unknown10;
  setup.unknown44 = 1;
  setup.unknown38 = unknown114a8;
  effectStart(setup, nullptr);
}

void GfComEffectCaster::procMsgFxWeapon(fw::MessageObject *object, MsgFxWeapon &message) {
  if (unknown30 == nullptr) {
    return;
  }
  for (fw::EffectAnnotationData *it = unknown30->unknown10.begin(); it != unknown30->unknown10.end(); it++) {
    if (it->unknownf0.unknown14 != 2) {
      continue;
    }
    switch (message.unknown08) {
    case 0: {
      EffectSetUp setup;
      unknown007(setup, it, *this);
      setup.unknown4a = 1;
      unknown006(setup, it);
      it->unknownf0.unknown1c = effectStart(setup, it->unknown78.c_str());
      break;
    }
    case 1:
      effectEnd(it->unknownf0.unknown1c);
      break;
    }
  }
}

void GfComEffectCaster::procMsgFxRimBloom(fw::MessageObject *object, MsgFxRimBloom &message) {
  if (unknown1c < 0.0f || message.unknown0c) {
    unknown18 = message.unknown08;
    unknown14 = true;
    unknown1c = 0.0f;
    unknown20 = -1.0f;
    message.unknown0d = true;
  }
}

void GfComEffectCaster::openDebugWindow(ml::WinProc *window) {}

// The game (0x71005054e8, 91 instructions) stores the members that its init list names and the default FixStr and vector fields first, then calls the two Mat44 copies
// (0x71005054e8+0x8c and +0xa4), then the body stores. The copies are body statements through the copy constructor: written `unknown113d0 = mm::Mat44::identity;` the unit has
// 94 instructions (the address of the second Mat44 is hoisted over the first call into a third callee-saved register) and as init-list entries they come after the
// default stores of unknown11478 and unknown1149c, which the game has before them. The stores of unknown10 and unknown14 sit at the end of the body, unknown10 before
// unknown114ac: 2 to 4 lines differ in each of the other placements tried (both at the end, both before unknown114ac, after unknown114a0, unknown14 first).
// The default stores of unknown11450 and unknown11464 are dead (assigned below).
GfComEffectCaster::GfComEffectCaster() : unknown24(FLT_MIN), unknown28(FLT_MIN), unknown30(nullptr), unknown38(nullptr), m_effectCaster(nullptr), m_effectPoint(nullptr), unknown1149c(0) {
  unknown113d0 = mm::Mat44(mm::Mat44::identity);
  unknown11410 = mm::Mat44(mm::Mat44::identity);
  unknown18 = 0;
  unknown1c = -1.0f;
  unknown20 = -1.0f;
  unknown11450 = "cmn_001_020";
  unknown11464 = "cmn_001_000";
  unknown114a0 = 0.0f;
  unknown114a4 = 1;
  unknown10 = 0;
  unknown114ac = -1;
  unknown14 = false;
}

GfComEffectCaster::~GfComEffectCaster() {
  unknown003 = false;
  cleanup();
}

void GfComEffectCaster::changeLayer(u32 oldLayer, u32 newLayer) {
  if (oldLayer != newLayer) {
    unknown113c0 = newLayer;
    if (m_effectCaster != nullptr) {
      m_effectCaster->changeLayer(oldLayer, newLayer);
    }
  }
}

const mm::mtl::RTTI *GfComEffectCaster::getRTTI() const { return &m_rtti; }

// The game (0x7100505c34, 290 instructions) reads the annotations of the extend packing again through it at each iteration (effectStart is a call that may change it) and
// stores the null pointer of the effect pack before it builds the pack (0x7100505c64); the unused argument of getEffectPack is erased (the callee is in this unit).
// The unknown30 store of the else arm (0x7100505dd4-0x7100505ddc) is the game's: the setup is zeroed by its constructor and the arm stores zero again. The GfObjAcc built before the loop
// (0x7100505f14) is never read, but its constructor is a call, so the statement stays (ruling 5).
void GfComEffectCaster::setup(const SetupInfo &info) {
  unknown38 = nullptr;
  unknown10 = info.unknown14;
  unknown113c0 = info.unknown10;
  unknown1149c = info.unknown00;
  unknown38 = getEffectPack(info.unknown08);
  unknown114a8 = info.unknown18;
  u32 weaponCount = GfObjUtil::getWeaponResourceEfbNum(static_cast<GfObj *>(unknown08)->unknownf8);
  for (u32 i = 0; i < weaponCount; i++) {
    GfAssetResource *resource = GfObjUtil::getWeaponResourceEfb(static_cast<GfObj *>(unknown08)->unknownf8, i);
    if (resource != nullptr) {
      const char *separator = strchr(resource->getAssetName(), '_');
      int type;
      if (separator != nullptr) {
        char number[4] = {};
        number[0] = separator[1];
        number[1] = separator[2];
        number[2] = '\0';
        type = atoi(number);
      } else {
        type = 0;
      }
      unknown001 entry;
      entry.unknown00 = fw::EffectPack::createFromMemory(resource->getAssetData(), resource->getAssetSize(), resource->getAssetName(), false);
      entry.unknown08 = type;
      unknown40.push_back(entry);
    }
  }
  setupEfp(info);
  if (m_effectCaster == nullptr) {
    setupCaster(m_effectPoint);
  }
  setupEfTail(1);
  GfComAsm *comAsm = static_cast<GfObj *>(unknown08)->getComponent<GfComAsm>();
  if (comAsm != nullptr) {
    comAsm->unknown70[3].unknown00 = ASM_CB_NAME_EFFECT;
    comAsm->unknown70[3].unknown08.bind(this, &GfComEffectCaster::asmCallback);
  } else {
    GfComEvtAnim *evtAnim = static_cast<GfObj *>(unknown08)->getComponent<GfComEvtAnim>();
    if (evtAnim != nullptr) {
      evtAnim->m_asm.unknown70[3].unknown00 = ASM_CB_NAME_EFFECT;
      evtAnim->m_asm.unknown70[3].unknown08.bind(this, &GfComEffectCaster::evtAnimCallback);
    }
  }
  GfExtendResource *resource = GfAssetManager::getExtentResource(GfObjUtil::getAssetHandle(static_cast<GfObj *>(unknown08)->unknownf8), 0);
  if (resource != nullptr && resource->getRTTI()->isKindOf(&GfExtendPacking::m_rtti)) {
    GfExtendPacking *packing = static_cast<GfExtendPacking *>(resource);
    if (packing->unknown18 != nullptr) {
      unknown30 = static_cast<fw::EffectResData *>(packing->unknown18);
      GfObjAcc acc(static_cast<GfObj *>(unknown08));
      for (fw::EffectAnnotationData *it = static_cast<fw::EffectResData *>(packing->unknown18)->unknown10.begin(); it != static_cast<fw::EffectResData *>(packing->unknown18)->unknown10.end(); it++) {
        if (it->unknownf0.unknown14 != 0) {
          continue;
        }
        EffectSetUp setup;
        setup.unknown28 = it->unknown54.c_str();
        if (it->unknownf0.unknown18 == 1) {
          setup.unknown30 = m_effectCaster;
        } else {
          setup.unknown30 = nullptr;
        }
        setup.unknown38 = unknown114a8 * it->unknownc0.unknown04;
        setup.unknown48 = it->unknownf0.unknown05;
        setup.unknown49 = it->unknownf0.unknown04;
        unknown006(setup, it);
        effectStart(setup, it->unknown78.c_str());
      }
    }
  }
}

void GfComEffectCaster::cleanup() {
  for (EventEfHandleTbl *tbl = unknownc3b0.begin(); tbl != unknownc3b0.end(); tbl++) {
    if (tbl->unknown28.get() != nullptr) {
      tbl->unknown28.get()->release();
      tbl->unknown28 = nullptr;
    }
  }
  unknownc3b0.clear();
  for (Param *param = unknown3a0.begin(); param != unknown3a0.end(); param++) {
    if (param->unknown58 != 0) {
      fw::EffectManager::get()->remove(param->unknown58);
    }
    if (param->unknown6e && m_effectPoint != nullptr) {
      m_effectPoint->unknown88(param->unknown34.c_str());
    }
  }
  unknown3a0.clear();
  mm::mtl::safeRelease(unknown38);
  for (u32 i = 0; i < unknown40.size(); i++) {
    MM_SAFE_RELEASE(unknown40[i].unknown00);
  }
  unknown40.clear();
  fw::EffectCasterBase *caster = m_effectCaster;
  if (caster != nullptr) {
    if (caster->unknown10 != nullptr) {
      caster->unknown10->unknown002();
      caster->unknown10 = nullptr;
    }
    caster->_40 = true;
    m_effectCaster = nullptr;
  }
  if (m_effectPoint != nullptr) {
    m_effectPoint->unknown002();
    m_effectPoint = nullptr;
  }
}

fw::EffectPack *GfComEffectCaster::getEffectPack(GF_ASSET_HANDLE *handle) {
  GfAssetResource *resource = GfObjUtil::getResourceEfb(static_cast<GfObj *>(unknown08)->unknownf8);
  if (resource != nullptr) {
    return fw::EffectPack::createFromMemory(resource->getAssetData(), resource->getAssetSize(), resource->getAssetName(), false);
  }
  return nullptr;
}

// The game constructs a GfObjAcc here without reading it (0x7100506150-0x7100506158); the constructor
// has side effects, so the statement stays (ruling 5).
void GfComEffectCaster::setupEfp(const SetupInfo &info) {
  GfObjAcc acc(static_cast<GfObj *>(unknown08));
  GfObj *obj = static_cast<GfObj *>(unknown08);
  GfAssetResource *resource;
  switch (unknown1149c) {
  case 2:
  case 6:
  case 7:
    resource = GfAssetManager::getResource(info.unknown08, FILE_IDX_UNKNOWN_9, ASSET_TYPE_UNKNOWN_0);
    break;
  case 0:
  case 1:
    resource = GfAssetManager::getResource(info.unknown08, FILE_IDX_UNKNOWN_35, ASSET_TYPE_UNKNOWN_0);
    break;
  case 3:
  case 5:
    resource = GfAssetManager::getResource(info.unknown08, FILE_IDX_UNKNOWN_3, ASSET_TYPE_UNKNOWN_0);
    break;
  case 4:
  case 8:
    resource = GfAssetManager::getResource(info.unknown08, FILE_IDX_UNKNOWN_2, ASSET_TYPE_UNKNOWN_0);
    break;
  default:
    return;
  }
  if (resource == nullptr) {
    return;
  }

  fw::EfpInitData init;
  init.unknown00 = info.unknown10;
  init.unknown04 = 1.0f;
  GfComModel *model = obj->getComponent<GfComModel>();
  if (model != nullptr) {
    init.unknown28.bind(model, &GfComModel::createBoneReferenceFrame);
    init.unknown48.bind(model, &GfComModel::destroyBoneReferenceFrame);
    init.unknown20 = model->unknown18;
  }
  init.unknown18 = fw::Framework::getAllocator();
  init.unknown10 = resource->getAssetData();
  init.unknown08 = resource->getAssetSize();
#line 570
  m_effectPoint = new (init.unknown18, 16, __FILE__, __LINE__) fw::EffectPoint(init);
  if (m_effectPoint != nullptr) {
    m_effectPoint->unknown001();
  }
}

const char *GfComEffectCaster::getEfpData(const char *name, mm::Mat44 &matrix) {
  if (m_effectCaster == nullptr || m_effectCaster->unknown10 == nullptr) {
    return nullptr;
  }
  const char *parentName = m_effectCaster->unknown10->getParentName(name);
  matrix = m_effectCaster->unknown10->getOffset(name);
  return parentName;
}

bool GfComEffectCaster::getWeaponEffectPack(mm::mtl::FixedVector<fw::EffectPack *, 8> &packs, int type, int) {
  packs.clear();
  for (const unknown001 &entry : unknown40) {
    if (entry.unknown08 == type) {
      packs.push_back(entry.unknown00);
    }
  }
  return !packs.empty();
}

fw::EffectPack *GfComEffectCaster::getWeaponEffectPack(const char *name) {
  if (strncmp(name, "cmn", 3) == 0) {
    return nullptr;
  }

  u32 weapon = calcWeaponID();
  for (u32 i = 0; i < unknown40.size(); i++) {
    if (unknown40[i].unknown08 == weapon && unknown40[i].unknown00 != nullptr && unknown40[i].unknown00->searchEfb(name) != nullptr) {
      fw::EffectPack *pack = unknown40[i].unknown00;
      if (pack != nullptr) {
        return pack;
      }
      break;
    }
  }

  fw::EffectPack *pack = unknown38;
  if (unknown1149c == 3 || unknown1149c == 4) {
    GF_OBJ_HANDLE *parent = GfObjUtil::getParentHandle(static_cast<GfObj *>(unknown08)->unknownf8);
    if (parent != unknown020) {
      pack = getEffectPack(GfObjUtil::getAssetHandle(parent));
    }
  }
  return pack;
}

// Inferred role: alpha of an object, zero while it is not displayed; original name unknown.
static inline f32 unknown008(const GfObjAcc &acc) {
  f32 alpha = acc.getAlpha();
  f32 disp = acc.isDisp(static_cast<OBJDISP>(0)) ? 1.0f : 0.0f;
  return alpha * disp;
}

void GfComEffectCaster::apply(const fw::UpdateInfo &info) {
  GF_OBJ_HANDLE *handle = static_cast<GfObj *>(unknown08)->unknownf8;
  GF_OBJ_HANDLE *leader = GfGameManager::getPartyLeader();
  f32 frameRate = info.unknown08;
  f32 animRate = 1.0f;
  GfComAsm *comAsm = static_cast<GfObj *>(unknown08)->getComponent<GfComAsm>();
  if (comAsm != nullptr) {
    if (comAsm->getStateName() != nullptr) {
      unknown11478 = comAsm->getStateName();
    }
    f32 localTime = comAsm->getLocalTime(ANIM_LAYER_UNKNOWN_0);
    if (localTime < unknown114a0) {
      unknown114a4 = 1;
    }
    unknown114a0 = localTime;
    frameRate = info.unknown08;
    animRate = frameRate * comAsm->getSpeed(ANIM_LAYER_UNKNOWN_0);
    if (animRate <= 0.000001f) {
      animRate = 0.00001f;
    }
  }

  GfObjAcc acc(static_cast<GfObj *>(unknown08));
  u32 weaponType = 0;
  bool isHidden = false;
  if (unknown1149c == 0) {
    {
      DataParamAcc paramAcc(acc.getHandle());
      weaponType = GfDataWeapon::getAsmWeaponType(paramAcc.getWeaponType(-1, false));
    }
    isHidden = weaponType == 1;
  }

  for (Param *param = unknown3a0.begin(); param != unknown3a0.end();) {
    f32 alpha = unknown008(acc);
    GfComEffectCaster *caster = this;
    if (param->unknownb0 != unknown020) {
      GfObj *obj = GfGameObj::getObj(param->unknownb0);
      if (obj != nullptr) {
        caster = obj->getComponent<GfComEffectCaster>();
      }
    }
    if (param->unknownb8) {
      if (param->unknowna8 != unknown020) {
        GfObjAcc targetAcc(param->unknowna8);
        if (targetAcc.isValid()) {
          GfComEffectCaster *target = targetAcc.getObj()->getComponent<GfComEffectCaster>();
          if (target != nullptr) {
            bool isLeader = param->unknowna8 == GfGameManager::getPartyLeader();
            updateParam(target, param, param->unknown70, isLeader);
          }
        }
      } else if (m_effectCaster != nullptr) {
        updateParam(caster, param, param->unknown70, handle == leader);
      }
    }
    if (caster != nullptr) {
      if (param->unknown68 >= 3 && param->unknown68 <= 6 && param->unknown6c != 0) {
        GfObjAcc casterAcc(static_cast<GfObj *>(caster->unknown08));
        alpha = unknown008(casterAcc);
      }
      fw::EffectManager::get()->setAlpha(param->unknown58, alpha);
      if (param->unknown6f != 0 && isHidden) {
        fw::EffectManager::get()->setAlpha(param->unknown58, 0.0f);
      }
    }
    f32 speed;
    if (param->unknown6d != 0) {
      speed = fw::EffectManager::get()->unknown358 * param->unknown30;
    } else if (param->unknowna3 != 0) {
      speed = animRate * param->unknown30;
    } else {
      speed = info.unknown08 * param->unknown30;
    }
    fw::EffectManager::get()->setSpeed(param->unknown58, speed);
    if (param->unknown28 >= 0.0f) {
      param->unknown28 += speed * (1.0f / 30.0f);
    }
    if (param->unknown24 >= 0.0f && param->unknown2c >= 0.0f) {
      param->unknown24 += info.unknown04 * 30.0f * (param->unknowna3 == 0 ? frameRate : animRate);
      if (param->unknown24 >= param->unknown2c) {
        effectEnd(param->unknown58);
        param->unknown24 = -1.0f;
      }
    }
    if (!fw::EffectManager::get()->isExist(param->unknown58)) {
      if (param->unknown6e && m_effectPoint != nullptr) {
        m_effectPoint->unknown88(param->unknown34.c_str());
      }
      param = unknown3a0.erase(param);
    } else {
      param++;
    }
  }

  if (unknown1149c == 3 || unknown1149c == 4) {
    mm::Mat44 &weaponMatrix = unknown113d0;
    unknown11410 = weaponMatrix;
    if (!getEfpMatrix("EFP_WPN_001", weaponMatrix)) {
      weaponMatrix = mm::Mat44::identity;
    }
  }

  if (unknown1c > -1.0f) {
    GfComModel *model = static_cast<GfObj *>(unknown08)->getComponent<GfComModel>();
    fw::ModelObject *modelObject = model != nullptr ? model->unknown18 : nullptr;
    if (modelObject != nullptr) {
      unknown1c += animRate * (1.0f / 30.0f);
      ml::ScnObjAccRimBloom rimBloom(modelObject->getInterface());
      fw::EffectManager *manager = fw::EffectManager::get();
      const fw::RimBloomCalc *const calcs = manager->m_rimBloomCalc;
      const fw::RimBloomCalc &calc = calcs[unknown18];
      const f32 *color = calc.unknownc60.unknown00;
      f32 end = calc.unknownc80;
      f32 rate = 1.0f;
      f32 time = unknown1c;
      f32 loopStart = calc.unknownc60.unknown18;
      f32 loopEnd = calc.unknownc60.unknown1c;
      if (0.0f < loopStart && 0.0f < loopEnd) {
        if (!unknown14) {
          f32 length = end - loopEnd;
          end = length + unknown20;
          rate = 1.0f - (time - unknown20) / length;
          time = unknown20;
        } else if (loopEnd <= time) {
          unknown1c = loopStart;
        }
      }
      f32 blackRatio;
      f32 emissive;
      f32 power;
      if (unknown1c < end) {
        blackRatio = rate * calc.getVal(time, 2);
        emissive = rate * calc.getVal(time, 0);
        power = calc.getVal(time, 1);
        power += (1.0f - power) * (1.0f - rate);
      } else {
        blackRatio = 0.0f;
        emissive = 0.0f;
        power = 0.0f;
        unknown1c = -1.0f;
      }
      rimBloom.setRimColor(mm::Col3(color[0], color[1], color[2]));
      rimBloom.setBlackRatio(blackRatio);
      rimBloom.setRimEmissive(emissive);
      rimBloom.setRimPower(power);
    }
  }

  if (unknown1149c == 0) {
    setupEfTail(weaponType);
  }
}

// Inferred table: the attribute names that effectStart appends to an effect name (0x710119b8f0, after the vtable); original name unknown.
static const char *const unknown005[] = {"none", "fire", "water", "wind", "earth", "volt", "ice", "light", "dark"};

u32 GfComEffectCaster::effectStart(const EffectSetUp &setup, const char *pointName) {
  u32 effect = 0;
  if (unknown3a0.size() <= 0xff) {
    // The game stores the defaults of the parameter in this order (0x7100506624-0x71005066bc): 0x58, the timer floats, the null frame, the zero run 0x6a..0x6f (one memset), 0x70, the empty
    // strings (length first, then the first byte: the stores of `= ""`), the handles, the zero run 0xb9..0xbf (one memset), the two vectors and the four flags 0xa0..0xa3 (one word).
    // The default constructors of the two FixStr come first in the IR but are dead stores that clang removes, because the strings are assigned again here; in the constructor order
    // (declaration order, strings first) the length of unknown00 merges with unknown24 into one 64 bit store and the timer floats become 64 bit constants.
    Param param;
    param.unknown58 = 0;
    param.unknown24 = 0.0f;
    param.unknown28 = -1.0f;
    param.unknown2c = 0.0f;
    param.unknown30 = 1.0f;
    param.unknown60 = nullptr;
    param.unknown6a = 0;
    param.unknown6c = 0;
    param.unknown6d = 0;
    param.unknown6e = false;
    param.unknown6f = 0;
    param.unknown70 = 1.0f;
    param.unknown00 = "";
    param.unknown34 = "";
    param.unknowna8 = unknown020;
    param.unknownb0 = unknown020;
    param.unknownb8 = true;
    param.unknownb9 = 0;
    param.unknownba = false;
    param.unknownbb = false;
    param.unknownbc = 0.0f;
    param.unknown80 = mm::Vec3::zero;
    param.unknown90 = mm::Vec3::zero;
    param.unknowna0 = 0;
    param.unknowna1 = 0;
    param.unknowna2 = 0;
    param.unknowna3 = 1;
    if (setup.unknown3c < 0.0f) {
      param.unknown24 = -1.0f;
      param.unknown2c = -1.0f;
    } else {
      param.unknown24 = 0.0f;
      param.unknown2c = setup.unknown3c;
    }
    if (pointName != nullptr) {
      param.unknown34 = pointName;
    }
    param.unknown70 = setup.unknown38;
    param.unknown6a = setup.unknown46;
    param.unknown68 = setup.unknown44;
    param.unknown6d = setup.unknown48;
    param.unknown6c = setup.unknown49;
    param.unknown6f = setup.unknown4a;
    param.unknown80 = setup.unknown00;
    param.unknown90 = setup.unknown10;
    param.unknowna0 = setup.unknown4b;
    param.unknowna1 = setup.unknown4c;
    param.unknowna2 = setup.unknown4d;
    param.unknowna3 = setup.unknown4e;
    param.unknown00 = setup.unknown28;
    param.unknownb9 = setup.unknown4f;
    param.unknown30 = setup.unknown40;
    if (strstr(param.unknown00.c_str(), "<wp>") != nullptr) {
      DataParamAcc paramAcc(static_cast<GfObj *>(unknown08)->unknownf8);
      int attribute = paramAcc.getAttribute(-1, false);
      const char *found = strstr(param.unknown00.c_str(), "<wp>");
      if (found != nullptr) {
        param.unknown00.erase(found - param.unknown00.c_str(), 4);
      }
      param.unknown00 += unknown005[attribute > 8 ? 0 : attribute];
    }
    fw::EffectPack *pack = getWeaponEffectPack(param.unknown00.c_str());
    if (isDynamicAnnotationEffect(param.unknownb9)) {
      const char *fileName = nullptr;
      if (getDynamicAnnotationEffectFileName(param.unknownb9, fileName)) {
        param.unknown58 = fw::EffectManager::get()->create(fileName, pack, true);
      } else {
        param.unknown58 = 0;
      }
    } else {
      param.unknown58 = fw::EffectManager::get()->create(param.unknown00.c_str(), pack, true);
    }
    if (param.unknown58 != 0) {
      if (unknown10 != 0) {
        fw::EffectManager::get()->setViewnum(param.unknown58, unknown10);
      }
      GfComEffectCaster *caster = this;
      fw::EffectCasterBase *casterBase = nullptr;
      fw::EffectPoint *point = m_effectPoint;
      GfObj *obj;
      switch (setup.unknown44) {
      case 1:
        casterBase = setup.unknown30;
        break;
      case 2:
        break;
      case 3:
      case 4:
      case 5:
      case 6:
        param.unknownb0 = getWeaponHandle(setup.unknown44);
        obj = GfGameObj::getObj(param.unknownb0);
        if (obj != nullptr) {
          caster = obj->getComponent<GfComEffectCaster>();
          if (caster != nullptr) {
            point = caster->m_effectPoint;
            if (setup.unknown44 == 5 || setup.unknown44 == 3) {
              casterBase = caster->m_effectCaster;
            }
          }
        }
        break;
      case 10:
        param.unknownb8 = false;
        casterBase = setup.unknown30;
        break;
      case 7:
      case 8:
      case 9:
      case 11:
        if (setup.unknown44 == 11) {
          param.unknownb8 = false;
        }
        obj = setup.m_obj;
        if (obj == nullptr) {
          GfObjAcc acc(static_cast<GfObj *>(unknown08));
          param.unknowna8 = acc.getTarget();
          obj = GfGameObj::getObj(param.unknowna8);
          if (obj == nullptr) {
            obj = static_cast<GfObj *>(unknown08);
          }
        }
        if (obj != nullptr) {
          caster = obj->getComponent<GfComEffectCaster>();
          if (caster != nullptr) {
            casterBase = caster->m_effectCaster;
          }
        }
        break;
      default:
        if (setup.unknown44 == 0x100) {
          param.unknownb8 = false;
        }
        break;
      }
      if (point != nullptr && param.unknown34.length() > 0 && strncmp(param.unknown34.c_str(), "EFP", 3) != 0) {
        param.unknown6e = true;
        param.unknown60 = point->unknown68(pointName);
      }
      if (casterBase != nullptr) {
        fw::EffectManager::get()->setParam(param.unknown58, casterBase, 1.0f);
      }
      GF_OBJ_HANDLE *handle = param.unknowna8;
      if (handle == unknown020) {
        handle = static_cast<GfObj *>(unknown08)->unknownf8;
      }
      bool isLeader = handle == GfGameManager::getPartyLeader();
      updateParam(caster, &param, param.unknown70, isLeader);
      unknown3a0.push_back(param);
      effect = param.unknown58;
    }
  }
  return effect;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the base matrix and scale of a param, from the caster's effect point, the bound frame, or the ground below the caster.
static void calcBaseMtx(GfComEffectCaster *caster, GfComEffectCaster::Param *param, mm::Mat44 &matrix, f32 &scale) {
  matrix = caster->m_effectCaster->unknown60;
  if (param->unknowna8 == unknown020) {
    if (param->unknown34.length() > 0) {
      if (param->unknown6e && param->unknown60.get() != nullptr) {
        param->unknown60->syncWorldMatrix();
        matrix = param->unknown60->unknown60;
      } else {
        fw::EffectPoint *point = caster->m_effectCaster->unknown10;
        if (point != nullptr) {
          int index = point->getPointIndex(param->unknown34.c_str());
          matrix.unknown009(caster->m_effectCaster->unknown10->getPointTransform(index), caster->m_effectCaster->unknown60);
          if (!param->unknowna2) {
            scale = caster->m_effectCaster->unknown10->getScale(index).x * scale;
          }
        }
      }
    }
    if (param->unknown68 != 0x100) {
      return;
    }
  }
  GfEnvProperty *env = static_cast<GfObj *>(caster->unknown08)->getComponent<GfComProperty>()->unknown28.get();
  if (env != nullptr) {
    if ((env->unknown2d0 & 1) != 0) {
      matrix.rows[3][1] = env->unknown280.unknown00;
      param->unknownbc = env->unknown280.unknown00;
      param->unknownbb = true;
    } else if (env->unknown003(0)) {
      matrix.rows[3][1] = env->unknown00[0].unknown00.y;
      param->unknownbc = env->unknown00[0].unknown00.y;
      param->unknownbb = true;
    } else if (param->unknownbb) {
      matrix.rows[3][1] = param->unknownbc;
    }
  }
}

void GfComEffectCaster::calcMtxAndScale(GfComEffectCaster *caster, Param *param, f32 time, bool unknown, effect::SendParam &sendParam) {
  mm::Mat44 matrix;
  f32 scale = time;
  if (caster != nullptr) {
    calcBaseMtx(caster, param, matrix, scale);
  }
  sendParam.unknown00 = matrix;
  f32 effectScale = param->unknowna2 ? 1.0f : unknown114a8;
  mm::Vec3 offset = param->unknown80 * effectScale;
  mm::Vec3 position = sendParam.unknown00.unknown004();
  memset(sendParam.unknown00.rows[3], 0, sizeof(f32) * 3);
  if (!param->unknowna0) {
    offset = sendParam.unknown00.unknown023(offset);
  }
  mm::Mat44 rotation;
  rotation.unknown011(param->unknown90);
  if (!param->unknowna1) {
    sendParam.unknown00 = rotation * sendParam.unknown00;
  } else {
    sendParam.unknown00 = rotation;
  }
  sendParam.unknown00.setTrans(position + offset);
  sendParam.unknown70 = param->unknown80;
  sendParam.unknown60 = mm::Vec3(scale, scale, scale);
  sendParam.unknowna6 = param->unknown6a;
}

// Decision 41: defined `inline` (linkonce) under its real name for the unused fourth argument. effectStart sets w3 for it (`cset w3, eq` at 0x7100506c10, `bl updateParam` at
// 0x7100506c20) although this body never reads it. clang's DeadArgumentElimination replaces an unused argument by undef at a call to a strong definition of the unit and keeps it at a call
// to a linkonce_odr one, so only an inline definition gives the game's call: as an ordinary definition effectStart has 433 instructions against 439 (measured, the code that computes
// the argument is dropped). The body is the game's; the standalone copy (94 instructions, matches) is emitted because effectStart calls it and stays a target listed by `check`.
inline void GfComEffectCaster::updateParam(GfComEffectCaster *caster, Param *param, f32 time, bool unknown) {
  effect::SendParam sendParam;
  calcMtxAndScale(caster, param, time, false, sendParam);
  u32 tag = calcFollowAnnotetionTag(param, sendParam);
  if (tag == 0) {
    fw::EffectManager::get()->setParam(param->unknown58, &sendParam);
  } else if (tag == 1) {
    sendParam.unknowna3 = 0;
    fw::EffectManager::get()->setParam(param->unknown58, &sendParam);
  } else if (tag == 2) {
    if (!param->unknownba) {
      effectEnd(param->unknown58);
    }
  }
}

void GfComEffectCaster::getWpnMat(mm::Mat44 &matrix) { matrix = unknown002(unknown113d0, unknown11410); }

fw::EffectPoint *GfComEffectCaster::getEffectPoint() { return m_effectPoint; }

f32 GfComEffectCaster::getHeightAboveGround() const {
  GfComProperty *property = static_cast<GfObj *>(unknown08)->getComponent<GfComProperty>();
  GfEnvProperty *env = property->unknown28.get();
  // The game reads the flags before testing the environment pointer (0x7100506d24).
  if ((env->unknown2d0 & 2) != 0 && env != nullptr) {
    GfObjAcc acc(static_cast<GfObj *>(unknown08));
    return acc.getWorldTransform().unknown00.y - env->unknown00[0].unknown00.y;
  }
  return FLT_MAX;
}

bool GfComEffectCaster::getValidEffectName(const char *name) const { return true; }

bool GfComEffectCaster::isDynamicAnnotationEffect(u8 type) const { return type != 0 && type != 0xe; }

bool GfComEffectCaster::getDynamicAnnotationEffectFileName(u8 type, const char *&fileName) const {
  fileName = nullptr;
  return GfEffectGround::getGroundEffectFileName(this, type, fileName);
}

u32 GfComEffectCaster::convertSwimEffectState(GfEffectGround::SwimEffectState state) {
  switch (state) {
  case GfEffectGround::SWIM_EFFECT_STATE_UNKNOWN_0:
    return 0;
  case GfEffectGround::SWIM_EFFECT_STATE_UNKNOWN_1:
    return 1;
  case GfEffectGround::SWIM_EFFECT_STATE_UNKNOWN_2:
    return 2;
  default:
    return 0;
  }
}

u32 GfComEffectCaster::calcWeaponID() const {
  DataParamAcc paramAcc(static_cast<GfObj *>(unknown08)->unknownf8);
  return GfDataWeapon::getEffWeaponType(paramAcc.getWeaponType(-1, false));
}

void GfComEffectCaster::setCaster(u32 effect) { fw::EffectManager::get()->setParam(effect, m_effectCaster, 1.0f); }

bool GfComEffectCaster::setSpeed(u32 effect, f32 speed) {
  Param *param = findEffectCasterParam(effect);
  if (param == nullptr) {
    return false;
  }

  param->unknown30 = speed;
  return true;
}

f32 GfComEffectCaster::getElapsedSecond(u32 effect) {
  Param *param = findEffectCasterParam(effect);
  if (param == nullptr) {
    return -1.0f;
  }

  return param->unknown28;
}

GfComEffectCaster::Param *GfComEffectCaster::findEffectCasterParam(u32 effect) {
  for (Param *param = unknown3a0.begin(); param != unknown3a0.end(); param++) {
    if (param->unknown58 == effect) {
      return param;
    }
  }
  return nullptr;
}

bool GfComEffectCaster::startTimer(u32 effect) {
  Param *param = findEffectCasterParam(effect);
  if (param == nullptr) {
    return false;
  }

  param->unknown28 = 0.0f;
  return true;
}

bool GfComEffectCaster::stopTimer(u32 effect) {
  Param *param = findEffectCasterParam(effect);
  if (param == nullptr) {
    return false;
  }

  param->unknown28 = -1.0f;
  return true;
}

bool GfComEffectCaster::addCasterEffectEv(u32 effect) {
  setCaster(effect);
  return true;
}

void GfComEffectCaster::effectEnd(u32 effect) {
  for (Param *param = unknown3a0.begin(); param != unknown3a0.end(); param++) {
    if (param->unknown58 == effect && param->unknown58 != 0) {
      fw::EffectManager::get()->dead(effect);
      param->unknownba = true;
      return;
    }
  }
}

void GfComEffectCaster::setupCaster(const fw::EffectPoint *point) {
  GfComTransform *transform = static_cast<GfObj *>(unknown08)->getComponent<GfComTransform>();
  mm::mtl::IntrusivePtr<fw::ReferenceFrame> &frame = transform->unknown001();
#line 626
  EffectCaster *caster = new (fw::Framework::getAllocator(), 16, __FILE__, __LINE__) EffectCaster(point, unknown113c0);
  m_effectCaster = caster;
  if (caster == nullptr) {
    return;
  }
  caster->unknown08 = frame.get();
  m_effectCaster->m_comEffectCaster = this;
  if (!unknown003 && static_cast<GfObj *>(unknown08)->unknownf8 == GfGameManager::getPartyLeader()) {
    unknown003 = true;
    m_effectCaster->unknowna0 = true;
  }
  GfComModel *model = static_cast<GfObj *>(unknown08)->getComponent<GfComModel>();
  if (model != nullptr && model->unknown18 != nullptr) {
    fw::EffectCasterBase *caster = m_effectCaster;
    ml::ScnObjModel *interface = model->unknown18->getInterface();
    caster->unknown18 = static_cast<ml::ScnObjModelDrSys *>(interface);
  }
}

void GfComEffectCaster::setupEfTail(u32 effect) {
  if (unknown1149c != 0) {
    if (unknown114ac == effect) {
      return;
    }
    GfAssetResource *resource = GfObjUtil::getWeaponResourceSwt(static_cast<GfObj *>(unknown08)->unknownf8, 0);
    if (resource == nullptr) {
      return;
    }
    unknown004(m_effectCaster, resource);
    unknown114ac = effect;
    return;
  }
  if (m_effectCaster == nullptr || unknown114ac == effect) {
    return;
  }
  u32 count = GfObjUtil::getWeaponResourceSwtNum(static_cast<GfObj *>(unknown08)->unknownf8);
  if (count == 0) {
    return;
  }
  for (u32 i = 0; i < count; i++) {
    GfAssetResource *resource = GfObjUtil::getWeaponResourceSwt(static_cast<GfObj *>(unknown08)->unknownf8, i);
    if (resource == nullptr) {
      continue;
    }
    const char *found = strchr(resource->getAssetName(), '_');
    if (found == nullptr) {
      continue;
    }
    char digits[4] = {};
    digits[0] = found[1];
    digits[1] = found[2];
    digits[2] = 0;
    if (atoi(digits) == effect) {
      unknown004(m_effectCaster, resource);
      unknown114ac = effect;
      return;
    }
  }
}

void GfComEffectCaster::addMountEffectEv(const EffectMountSetupEv &setup) {
  if (setup.unknown0 == 0) {
    return;
  }
  EventEfHandleTbl tbl;
  tbl.unknown00 = setup.unknown8;
  tbl.unknown24 = setup.unknown0;
  tbl.unknown28 = nullptr;
  tbl.unknown30 = setup.unknown30;
  tbl.unknown41 = setup.unknown41;
  tbl.unknown40 = setup.unknown40;
  tbl.unknown42 = setup.unknown42;
  if (tbl.unknown41) {
    if (m_effectPoint != nullptr) {
      tbl.unknown28 = m_effectPoint->unknown68(tbl.unknown00.c_str());
    } else {
      GfComModel *model = unknown08->getComponent<GfComModel>();
      if (model != nullptr) {
        tbl.unknown28 = model->createBoneReferenceFrame(tbl.unknown00.c_str());
      }
    }
  }
  unknownc3b0.push_back(tbl);
}

bool GfComEffectCaster::removeMountEffectEv(u32 effect) {
  for (EventEfHandleTbl *tbl = unknownc3b0.begin(); tbl != unknownc3b0.end(); tbl++) {
    if (tbl->unknown24 == effect) {
      if (tbl->unknown41) {
        if (m_effectPoint == nullptr) {
          GfComModel *model = unknown08->getComponent<GfComModel>();
          if (model != nullptr) {
            model->destroyBoneReferenceFrame(tbl->unknown00.c_str());
          }
        } else {
          m_effectPoint->unknown88(tbl->unknown00.c_str());
        }
      }
      unknownc3b0.erase(tbl);
      return true;
    }
  }
  return false;
}

void GfComEffectCaster::applyEvent(const fw::UpdateInfo &info) {
  for (EventEfHandleTbl *tbl = unknownc3b0.begin(); tbl != unknownc3b0.end();) {
    if (m_effectCaster != nullptr) {
      mm::Mat44 matrix;
      effect::SendParam sendParam;
      mm::Vec3 offset = tbl->unknown30;
      matrix = m_effectCaster->unknown60;
      if (tbl->unknown00.length() > 0) {
        if (tbl->unknown41 && tbl->unknown28.get() != nullptr) {
          tbl->unknown28->syncWorldMatrix();
          matrix = tbl->unknown28->unknown60;
        } else {
          fw::EffectPoint *point = m_effectCaster->unknown10;
          if (point != nullptr) {
            int index = point->getPointIndex(tbl->unknown00.c_str());
            matrix.unknown009(m_effectCaster->unknown10->getPointTransform(index), m_effectCaster->unknown60);
          }
        }
      }
      sendParam.unknown00 = matrix;
      matrix.setTrans(mm::Vec3(0.0f, 0.0f, 0.0f));
      if (!tbl->unknown40) {
        offset = matrix.unknown023(offset);
      }
      f32 x = offset.x;
      f32 y = offset.y;
      f32 z = offset.z;
      sendParam.unknown00.rows[3][0] += x;
      sendParam.unknown00.rows[3][1] += y;
      sendParam.unknown00.rows[3][2] += z;
      if (!tbl->unknown42) {
        fw::EffectManager::get()->setParamPosOnly(tbl->unknown24, &sendParam);
      } else {
        fw::EffectManager::get()->setParamPosOnly2(tbl->unknown24, &sendParam);
      }
    }
    if (!fw::EffectManager::get()->isExist(tbl->unknown24)) {
      if (tbl->unknown41) {
        if (m_effectPoint == nullptr) {
          GfComModel *model = unknown08->getComponent<GfComModel>();
          if (model != nullptr) {
            model->destroyBoneReferenceFrame(tbl->unknown00.c_str());
          }
        } else {
          m_effectPoint->unknown88(tbl->unknown00.c_str());
        }
      }
      tbl = unknownc3b0.erase(tbl);
    } else {
      tbl++;
    }
  }
}

GF_OBJ_HANDLE *GfComEffectCaster::getWeaponHandle(u16 weapon) {
  if (weapon == 3 || weapon == 4) {
    return GfGameUtil::getDriverWeaponRight(static_cast<GfObj *>(unknown08)->unknownf8);
  }
  if (weapon == 5 || weapon == 6) {
    return GfGameUtil::getDriverWeaponLeft(static_cast<GfObj *>(unknown08)->unknownf8);
  }
  return unknown020;
}

void GfComEffectCaster::getWpnMatOld1(mm::Mat44 &matrix) { matrix = unknown113d0; }

void GfComEffectCaster::getWpnMatOld2(mm::Mat44 &matrix) { matrix = unknown11410; }

void GfComEffectCaster::createFromFileName(const mm::Mat44 &matrix, const char *name) const {
  effect::SendParam param;
  param.unknown00 = matrix;
  u32 effect = fw::EffectManager::get()->create(name, nullptr, &param, true);
  if (unknown10 != 0) {
    fw::EffectManager::get()->setViewnum(effect, unknown10);
  }
}

u32 GfComEffectCaster::calcFollowAnnotetionTag(Param *param, effect::SendParam &sendParam) {
  switch (param->unknownb9) {
  case 0:
    return 0;
  case 4:
    GfEffectGround::calcSwimEffectParam(this, false, false, sendParam);
    return 0;
  case 7:
  case 8:
  case 9:
  case 13:
    return convertSwimEffectState(GfEffectGround::calcSwimEffectParam(this, false, false, sendParam));
  case 10:
  case 11:
    return convertSwimEffectState(GfEffectGround::calcSwimEffectParam(this, false, true, sendParam));
  case 12:
    return convertSwimEffectState(GfEffectGround::calcSwimEffectParam(this, true, false, sendParam));
  case 14:
    return getHeightAboveGround() > 3.0f ? 0 : 2;
  default:
    return GfEffectGround::isOnWaterSurface(this) ? 2 : 0;
  }
}

void EffectCaster::update(const fw::UpdateInfo &info) {
  if (unknown08.get() != nullptr) {
    unknown08->syncWorldMatrix();
    unknown60 = unknown08->unknown60;
    mm::Mat44 matrix(unknown60);
    setScl(1.0f);
    setEfpMat(unknown60, "root", 0);
    if (unknown10 != nullptr) {
      int index = 1;
      for (int i = 0; i < unknown10->getPointCount(); i++) {
        const char *name = unknown10->getPointName(i);
        if (unknown10->isDirty(i)) {
          matrix.unknown009(unknown10->getPointTransform(i), unknown60);
          setEfpMat(matrix, name, index);
          unknown10->setDirty(i, false);
          index++;
        }
      }
    }
  }
}

void EffectCaster::postUpdate(const fw::UpdateInfo &info) {
  if (m_comEffectCaster != nullptr) {
    m_comEffectCaster->apply(info);
    m_comEffectCaster->applyEvent(info);
    if (m_comEffectCaster != nullptr) {
      setMotionFrame(m_comEffectCaster->unknown114a0);
      setStateName(m_comEffectCaster->unknown11478.c_str());
    }
  }
  if (unknowna0) {
    fw::EffectManager::get()->unknown020(unknown60);
  }
}

} // namespace gf

namespace fw {

// The game emits the out-of-line copy of ReferenceFrame::syncWorldMatrix in this unit: 0x7100508cc8, between
// calcFollowAnnotetionTag (0x7100508b90) and convertSwimEffectState (0x7100508dac), called at 0x7100507f6c in
// GfComEffectCaster::calcMtxAndScale, 0x7100509e10 in GfComEffectCaster::applyEvent and 0x710050a7b0 in
// gf::EffectCaster::update. Its body is the call to getSyncedWorldMatrix, which keeps the statements.
void ReferenceFrame::syncWorldMatrix() { getSyncedWorldMatrix(); }

} // namespace fw

template gf::GfComEffectCaster::Param *mm::mtl::FixedVector<gf::GfComEffectCaster::Param, 256>::erase(gf::GfComEffectCaster::Param *);
template gf::GfComEffectCaster::EventEfHandleTbl *mm::mtl::FixedVector<gf::GfComEffectCaster::EventEfHandleTbl, 256>::erase(gf::GfComEffectCaster::EventEfHandleTbl *);
template void mm::mtl::Delegate<void(gf::GfComAsm *, const gf::CallBackCache &)>::memberFuncInvoker<gf::GfComEffectCaster>(const mm::mtl::Delegate<void(gf::GfComAsm *, const gf::CallBackCache &)> *,
                                                                                                                           gf::GfComAsm *, const gf::CallBackCache &);
template void
mm::mtl::Delegate<void(gf::GfComEvtAnim *, const gf::CallBackCache &)>::memberFuncInvoker<gf::GfComEffectCaster>(const mm::mtl::Delegate<void(gf::GfComEvtAnim *, const gf::CallBackCache &)> *,
                                                                                                                 gf::GfComEvtAnim *, const gf::CallBackCache &);
template mm::mtl::IntrusivePtr<fw::ReferenceFrame>
mm::mtl::Delegate<mm::mtl::IntrusivePtr<fw::ReferenceFrame>(const char *)>::memberFuncInvoker<gf::GfComModel>(const mm::mtl::Delegate<mm::mtl::IntrusivePtr<fw::ReferenceFrame>(const char *)> *,
                                                                                                              const char *);
template void mm::mtl::Delegate<void(const char *)>::memberFuncInvoker<gf::GfComModel>(const mm::mtl::Delegate<void(const char *)> *, const char *);
