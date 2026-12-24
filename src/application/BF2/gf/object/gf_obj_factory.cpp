#include "gf/object/gf_obj_factory.h"

#include <math.h>
#include <string.h>

#include "anm/anm_asm_importer.h"
#include "anm/anm_factory.h"
#include "anm/anm_pose.h"
#include "anm/anm_res_asm.h"
#include "anm/anm_skeleton.h"
#include "anm/anm_skeleton_importer.h"
#include "arc/arc_data.h"
#include "battle/ai/ai_manager.h"
#include "bdat.h"
#include "framework/anim/anim_res_asm_resolver.h"
#include "framework/coli/coli_object.h"
#include "framework/dynamics/force_calculator.h"
#include "framework/effect/effect_clip.h"
#include "framework/ik/ik_ground_interface.h"
#include "framework/ik/ik_look_solver.h"
#include "framework/ik/ik_placement_ground_solver.h"
#include "framework/ik/ik_slope_ground_solver.h"
#include "framework/ik/ik_two_chara_ground_solver.h"
#include "framework/object/component_object.h"
#include "framework/object/updatable_object_impl.h"
#include "framework/reference_frame.h"
#include "fw/fw_param_manager.h"
#include "gf/asset/gf_asset_def.h"
#include "gf/asset/gf_asset_factory.h"
#include "gf/asset/gf_asset_manager.h"
#include "gf/asset/gf_asset_pack.h"
#include "gf/asset/gf_asset_pack_info.h"
#include "gf/asset/gf_asset_path.h"
#include "gf/asset/gf_asset_resource.h"
#include "gf/asset/gf_asset_util.h"
#include "gf/asset/gf_slot_mapping.h"
#include "gf/data/gf_bdat_chrbl.h"
#include "gf/data/gf_bdat_chrdr.h"
#include "gf/data/gf_bdat_chrenarrange.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_item.h"
#include "gf/data/gf_bdat_rsc.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_character_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_mob.h"
#include "gf/data/gf_data_npc.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_party.h"
#include "gf/data/gf_data_weapon.h"
#include "gf/data/gf_object_type.h"
#include "gf/field/gf_fobj_dropitem.h"
#include "gf/field/gf_fobj_manager.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_scene.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_allocator.h"
#include "gf/map/gf_map_manager.h"
#include "gf/menu/model_view/gf_menu_dynamics_calculator.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/animation/gf_com_evt_anim.h"
#include "gf/object/component/animation/gf_com_pack_anim.h"
#include "gf/object/component/behavior/gf_com_behavior_event.h"
#include "gf/object/component/behavior/gf_com_behavior_extra.h"
#include "gf/object/component/behavior/gf_com_behavior_map_lod_anim.h"
#include "gf/object/component/behavior/gf_com_behavior_mob.h"
#include "gf/object/component/behavior/gf_com_behavior_npc.h"
#include "gf/object/component/behavior/gf_com_behavior_salvage.h"
#include "gf/object/component/behavior/gf_com_behavior_ui.h"
#include "gf/object/component/behavior/gf_com_behavior_weapon.h"
#include "gf/object/component/effect/gf_com_effect_caster.h"
#include "gf/object/component/enemy/gf_com_behavior_enemy.h"
#include "gf/object/component/enemy/gf_com_property_enemy.h"
#include "gf/object/component/env_sensor/gf_com_env_sensor.h"
#include "gf/object/component/gf_com_collider.h"
#include "gf/object/component/gf_com_dynamics.h"
#include "gf/object/component/gf_com_ik.h"
#include "gf/object/component/gf_com_sound.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/gf_com_visible.h"
#include "gf/object/component/gf_com_wind.h"
#include "gf/object/component/gimmick/gf_com_behavior_gmk.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/component/pc/gf_com_behavior_pc.h"
#include "gf/object/component/pc/gf_com_property_pc.h"
#include "gf/object/component/pc/gf_pc_asm_callback.h"
#include "gf/object/component/property/gf_com_property.h"
#include "gf/object/component/property/gf_com_property_event.h"
#include "gf/object/component/property/gf_env_property.h"
#include "gf/object/gf_append.h"
#include "gf/object/gf_append_info.h"
#include "gf/object/gf_append_util.h"
#include "gf/object/gf_init_param.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_manager.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gf/param/pccoli/gf_param_pccoli.h"
#include "gf/util/gf_util.h"
#include "gmk/gmk_bdat.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/hash.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/singleton.h"
#include "mm_mtl/unique_ptr.h"
#include "skd/skd_dynamics.h"

namespace gf {
struct GF_ASSET_HANDLE;
struct GF_MOUNT_HANDLE;

static GfExtendPacking *unknown007(GF_ASSET_HANDLE *asset, const char *asmName, GfFileIdx skeletonIndex, const char *skeletonName, u32 fileNum, const GfFileIdx *files,
                                   const anm::Skeleton *retargetSkeleton);
static void unknown008(GF_OBJ_HANDLE *handle, GfExtendPacking *packing);
static anm::Skeleton *unknown009(GF_ASSET_HANDLE *asset, GfFileIdx index, const char *name);
static bool unknown045(GF_ASSET_HANDLE *asset, GfFileIdx modelIndex, GfFileIdx motionIndex, GfFileIdx unknownIndex, GfFileIdx asmIndex, GfFileIdx skeletonIndex, GfFileIdx retargetIndex);
static anm::Skeleton *unknown046(GF_ASSET_HANDLE *asset, GfFileIdx index);

// Inferred role: registers a created object with its asset pack and its owner; original name unknown.
static void unknown001(GF_OBJ_HANDLE *handle, GF_ASSET_HANDLE *asset, const GfInitParam &param) {
  GFOBJ_INFO *info = GfObjManager::getObjInfo(handle);
  if (info != nullptr) {
    info->unknown02 = param.unknown24;
    info->m_GF_ASSET_HANDLE = asset;
    info->unknown88 = param.unknown38;
    if (GfObjManager::get() != nullptr && param.unknown38 != unknown020) {
      GfObjManager::get()->addFollowObj(handle);
    }
    AssetPackInfo *packInfo = GfAssetManager::getAssetPackInfo(asset);
    if (packInfo != nullptr) {
      packInfo->m_GF_OBJ_HANDLE = handle;
    }
  }
}

// Inferred role: creates the object of a parameter, gives it its asset and registers it; original name unknown. Inlined in GfObjFactory::createDriver (0x7100584aa0) and createBlade (0x7100586858).
static GF_OBJ_HANDLE *unknown058(GfObjManager *manager, u32 type, GF_ASSET_HANDLE *asset, const GfInitParam &param) {
  GF_OBJ_HANDLE *handle = manager->createGfObj(type, param);
  if (handle != unknown020) {
    unknown001(handle, asset, param);
  }
  manager->addHandle(handle);
  return handle;
}

// Inferred role: sets the motion of an npc setup from a row of FLD_NpcMobMotionId, as a stand motion; original name unknown. The game repeats this block in createGmkNpc (0x7100587680) and
// createGmkBlade (0x7100589464), and converts the row before the table lookup.
static void unknown002(GfObjSetupNpc *setup, u32 motion) {
  setup->unknown6c = reinterpret_cast<const char *>(Bdat::getValCheck(Bdat::getFP("FLD_NpcMobMotionId"), "cmdName", motion, gmk::BDAT_TYPE_UNKNOWN_7));
  if (!setup->unknown6c.empty()) {
    setup->unknown6c.unknown002(0) = 'S';
  }
}

// Inferred role: cleans up the component of type T if the object has one; original name unknown.
template <class T> static void unknown051(GfObj *obj) {
  if (obj->getComponent<T>() != nullptr) {
    obj->getComponent<T>()->cleanup();
  }
}

// Inferred role: removes the component of type T if the object has one; original name unknown.
template <class T> static void unknown052(GfObj *obj) {
  if (obj->getComponent<T>() != nullptr) {
    obj->removeComponentLocal(T::COMPONENT_INDEX);
  }
}

// Inferred role: cleans up a component already read, if there is one; original name unknown.
template <class T> static void unknown053(T *component) {
  if (component != nullptr) {
    component->cleanup();
  }
}

// Inferred role: removes a component already read, if there is one; original name unknown.
template <class T> static void unknown054(GfObj *obj, T *component) {
  if (component != nullptr) {
    obj->removeComponentLocal(T::COMPONENT_INDEX);
  }
}

// Inferred role: cleans up the animation state machine, model and transform, the cleanups most arms end with; original name unknown.
static void unknown055(GfObj *obj) {
  unknown051<GfComAsm>(obj);
  unknown051<GfComModel>(obj);
  unknown051<GfComTransform>(obj);
}

// Inferred role: the removals that go with unknown055; original name unknown.
static void unknown056(GfObj *obj) {
  unknown052<GfComAsm>(obj);
  unknown052<GfComModel>(obj);
  unknown052<GfComTransform>(obj);
}

// Inferred role: destroys the components of a weapon object (0x710059f7e4, PC_WEAPON types 10 to 13 and the types without an arm); original name unknown.
static void unknown050(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return;
  }
  GfObjUtil::unmountFromBone(handle);
  unknown051<GfComSound>(obj);
  unknown051<GfComEffectCaster>(obj);
  unknown055(obj);
  unknown052<GfComSound>(obj);
  unknown052<GfComProperty>(obj);
  unknown052<GfComModel>(obj);
  unknown052<GfComTransform>(obj);
  unknown052<GfComAsm>(obj);
  unknown052<GfComEffectCaster>(obj);
  unknown052<GfComBehaviorWeapon>(obj);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the UI arm (types 6, 7, 12) of a blade, inlined in destroyComponent (0x710059aa54). Written in place, both arms of the type test start with getObj, which SimplifyCFG hoists above the test.
// The driver, enemy and mob arms below are helpers for the same reason.
static void destroyUiBlade(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return;
  }
  unknown051<GfComBehaviorUI>(obj);
  unknown051<GfComSound>(obj);
  unknown051<GfComEffectCaster>(obj);
  unknown051<GfComDynamics>(obj);
  unknown055(obj);
  unknown052<GfComBehaviorUI>(obj);
  unknown052<GfComSound>(obj);
  unknown052<GfComEffectCaster>(obj);
  unknown052<GfComDynamics>(obj);
  unknown052<GfComProperty>(obj);
  unknown056(obj);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the UI arm of a driver, see destroyUiBlade.
static void destroyUiDriver(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return;
  }
  unknown051<GfComBehaviorUI>(obj);
  unknown051<GfComSound>(obj);
  unknown051<GfComDynamics>(obj);
  unknown051<GfComEffectCaster>(obj);
  unknown055(obj);
  unknown052<GfComBehaviorUI>(obj);
  unknown052<GfComSound>(obj);
  unknown052<GfComDynamics>(obj);
  unknown052<GfComEffectCaster>(obj);
  unknown052<GfComProperty>(obj);
  unknown056(obj);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the UI arm of an enemy, see destroyUiBlade.
// The cleanups and removals stay written out: through unknown053 or unknown054 the function no longer matches.
static void destroyUiEnemy(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return;
  }
  GfComSound *sound = obj->getComponent<GfComSound>();
  GfComEffectCaster *effect = obj->getComponent<GfComEffectCaster>();
  GfComProperty *property = obj->getComponent<GfComProperty>();
  GfComAsm *comAsm = obj->getComponent<GfComAsm>();
  GfComModel *model = obj->getComponent<GfComModel>();
  GfComTransform *transform = obj->getComponent<GfComTransform>();
  GfComDynamics *dynamics = obj->getComponent<GfComDynamics>();
  if (dynamics != nullptr) {
    dynamics->cleanup();
  }
  if (sound != nullptr) {
    sound->cleanup();
  }
  if (effect != nullptr) {
    effect->cleanup();
  }
  if (comAsm != nullptr) {
    comAsm->cleanup();
  }
  if (model != nullptr) {
    model->cleanup();
  }
  if (transform != nullptr) {
    transform->cleanup();
  }
  if (dynamics != nullptr) {
    obj->removeComponentLocal(GfComDynamics::COMPONENT_INDEX);
  }
  if (sound != nullptr) {
    obj->removeComponentLocal(GfComSound::COMPONENT_INDEX);
  }
  if (effect != nullptr) {
    obj->removeComponentLocal(GfComEffectCaster::COMPONENT_INDEX);
  }
  if (property != nullptr) {
    obj->removeComponentLocal(GfComProperty::COMPONENT_INDEX);
  }
  if (comAsm != nullptr) {
    obj->removeComponentLocal(GfComAsm::COMPONENT_INDEX);
  }
  if (model != nullptr) {
    obj->removeComponentLocal(GfComModel::COMPONENT_INDEX);
  }
  if (transform != nullptr) {
    obj->removeComponentLocal(GfComTransform::COMPONENT_INDEX);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: the UI arm of a mob, see destroyUiBlade.
// Written out as in destroyUiEnemy.
static void destroyUiMob(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return;
  }
  GfComSound *sound = obj->getComponent<GfComSound>();
  GfComProperty *property = obj->getComponent<GfComProperty>();
  GfComAsm *comAsm = obj->getComponent<GfComAsm>();
  GfComModel *model = obj->getComponent<GfComModel>();
  GfComTransform *transform = obj->getComponent<GfComTransform>();
  GfComDynamics *dynamics = obj->getComponent<GfComDynamics>();
  if (dynamics != nullptr) {
    dynamics->cleanup();
  }
  if (sound != nullptr) {
    sound->cleanup();
  }
  if (comAsm != nullptr) {
    comAsm->cleanup();
  }
  if (model != nullptr) {
    model->cleanup();
  }
  if (transform != nullptr) {
    transform->cleanup();
  }
  if (dynamics != nullptr) {
    obj->removeComponentLocal(GfComDynamics::COMPONENT_INDEX);
  }
  if (sound != nullptr) {
    obj->removeComponentLocal(GfComSound::COMPONENT_INDEX);
  }
  if (property != nullptr) {
    obj->removeComponentLocal(GfComProperty::COMPONENT_INDEX);
  }
  if (comAsm != nullptr) {
    obj->removeComponentLocal(GfComAsm::COMPONENT_INDEX);
  }
  if (model != nullptr) {
    obj->removeComponentLocal(GfComModel::COMPONENT_INDEX);
  }
  if (transform != nullptr) {
    obj->removeComponentLocal(GfComTransform::COMPONENT_INDEX);
  }
}

// Ruling 8: the event arms of a driver, a blade and an enemy are written out. With helpers for the seven cleanups and the seven removals they end with, the arms are merged and the function
// loses instructions.
void GfObjFactory::destroyComponent(GF_OBJ_HANDLE *handle) {
  if (GfObjManager::get() != nullptr) {
    GfObjManager::get()->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_3, handle);
  }
  GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
  switch (GfObjUtil::getObjType(handle)) {
  case OBJECT_TYPE_MAP: {
    GfObj *obj = GfObjUtil::getObj(handle);
    if (obj != nullptr) {
      unknown051<GfComModel>(obj);
      unknown052<GfComModel>(obj);
    }
    break;
  }
  case OBJECT_TYPE_MAP_LOD: {
    GfObj *obj = GfObjUtil::getObj(handle);
    if (obj != nullptr) {
      GfComTransform *transform = obj->getComponent<GfComTransform>();
      // Set inside the test: `bool hasBehavior = getComponent<T>() != nullptr` and a pointer local give an inverted flag (3 and 558 instructions differ).
      bool hasBehavior = false;
      if (obj->getComponent<GfComBehaviorMapLodAnim>() != nullptr) {
        hasBehavior = true;
      }
      unknown053(transform);
      if (hasBehavior) {
        obj->removeComponentLocal(GfComBehaviorMapLodAnim::COMPONENT_INDEX);
      }
      unknown054(obj, transform);
    }
    break;
  }
  case OBJECT_TYPE_PC: {
    if (!setup->isEvent()) {
      // Types 9 and 13. Written `== 9 || == 13` it becomes a switch whose weights move the blocks (1661 instructions differ); see GfAssetFactory::createAssetPackDriver.
      if ((setup->unknown1c | 4) == unknown030_13) {
        GfObj *obj = GfObjUtil::getObj(handle);
        if (obj != nullptr) {
          unknown051<GfComBehaviorSalvage>(obj);
          unknown051<GfComEnvSensor>(obj);
          unknown051<GfComSound>(obj);
          unknown051<GfComEffectCaster>(obj);
          unknown051<GfComIK>(obj);
          unknown055(obj);
          unknown052<GfComBehaviorSalvage>(obj);
          unknown052<GfComEnvSensor>(obj);
          unknown052<GfComSound>(obj);
          unknown052<GfComEffectCaster>(obj);
          unknown052<GfComProperty>(obj);
          unknown052<GfComIK>(obj);
          unknown056(obj);
        }
      } else if (isEventCharacter(setup->unknown1c)) {
        destroyUiDriver(handle);
      } else {
        GfObj *obj = GfObjUtil::getObj(handle);
        if (obj != nullptr) {
          GfGameUtil::resetFormationParam(handle);
          unknown051<GfComEnvSensor>(obj);
          unknown051<GfComSound>(obj);
          unknown051<GfComDynamics>(obj);
          unknown051<GfComEffectCaster>(obj);
          unknown051<GfComWind>(obj);
          unknown051<GfComBehaviorPc>(obj);
          unknown051<GfComPropertyPc>(obj);
          unknown051<GfComCollider>(obj);
          unknown051<GfComIK>(obj);
          unknown055(obj);
          unknown052<GfComEnvSensor>(obj);
          unknown052<GfComSound>(obj);
          unknown052<GfComDynamics>(obj);
          unknown052<GfComEffectCaster>(obj);
          unknown052<GfComWind>(obj);
          unknown052<GfComBehaviorPc>(obj);
          unknown052<GfComPropertyPc>(obj);
          unknown052<GfComCollider>(obj);
          unknown052<GfComIK>(obj);
          unknown056(obj);
        }
      }
    } else {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        unknown051<GfComEnvSensor>(obj);
        unknown051<GfComSound>(obj);
        unknown051<GfComDynamics>(obj);
        unknown051<GfComWind>(obj);
        unknown051<GfComEffectCaster>(obj);
        unknown051<GfComBehaviorEvent>(obj);
        unknown051<GfComPropertyEvent>(obj);
        unknown051<GfComIK>(obj);
        unknown051<GfComEvtAnim>(obj);
        unknown051<GfComModel>(obj);
        unknown051<GfComTransform>(obj);
        unknown052<GfComEnvSensor>(obj);
        unknown052<GfComSound>(obj);
        unknown052<GfComDynamics>(obj);
        unknown052<GfComWind>(obj);
        unknown052<GfComEffectCaster>(obj);
        unknown052<GfComBehaviorEvent>(obj);
        unknown052<GfComPropertyEvent>(obj);
        unknown052<GfComIK>(obj);
        unknown052<GfComEvtAnim>(obj);
        unknown052<GfComModel>(obj);
        unknown052<GfComTransform>(obj);
      }
    }
    break;
  }
  case OBJECT_TYPE_BLADE: {
    if (setup->isEvent()) {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        unknown051<GfComEnvSensor>(obj);
        unknown051<GfComSound>(obj);
        unknown051<GfComDynamics>(obj);
        unknown051<GfComWind>(obj);
        unknown051<GfComEffectCaster>(obj);
        unknown051<GfComBehaviorEvent>(obj);
        unknown051<GfComPropertyEvent>(obj);
        unknown051<GfComIK>(obj);
        unknown051<GfComEvtAnim>(obj);
        unknown051<GfComModel>(obj);
        unknown051<GfComTransform>(obj);
        unknown052<GfComEnvSensor>(obj);
        unknown052<GfComSound>(obj);
        unknown052<GfComDynamics>(obj);
        unknown052<GfComWind>(obj);
        unknown052<GfComEffectCaster>(obj);
        unknown052<GfComBehaviorEvent>(obj);
        unknown052<GfComPropertyEvent>(obj);
        unknown052<GfComIK>(obj);
        unknown052<GfComEvtAnim>(obj);
        unknown052<GfComModel>(obj);
        unknown052<GfComTransform>(obj);
      }
    } else if (isEventCharacter(setup->unknown1c)) {
      destroyUiBlade(handle);
    } else {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        GfGameUtil::resetFormationParam(handle);
        unknown051<GfComEnvSensor>(obj);
        unknown051<GfComSound>(obj);
        unknown051<GfComEffectCaster>(obj);
        unknown051<GfComDynamics>(obj);
        unknown051<GfComWind>(obj);
        unknown051<GfComBehaviorPc>(obj);
        unknown051<GfComPropertyPc>(obj);
        unknown051<GfComCollider>(obj);
        unknown051<GfComIK>(obj);
        unknown055(obj);
        unknown052<GfComEnvSensor>(obj);
        unknown052<GfComSound>(obj);
        unknown052<GfComEffectCaster>(obj);
        unknown052<GfComDynamics>(obj);
        unknown052<GfComWind>(obj);
        unknown052<GfComBehaviorPc>(obj);
        unknown052<GfComPropertyPc>(obj);
        unknown052<GfComCollider>(obj);
        unknown052<GfComIK>(obj);
        unknown056(obj);
      }
    }
    break;
  }
  case OBJECT_TYPE_ENEMY: {
    if (setup->isEvent()) {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        unknown051<GfComDynamics>(obj);
        unknown051<GfComWind>(obj);
        unknown051<GfComEnvSensor>(obj);
        unknown051<GfComSound>(obj);
        unknown051<GfComEffectCaster>(obj);
        unknown051<GfComBehaviorEvent>(obj);
        unknown051<GfComPropertyEvent>(obj);
        unknown051<GfComIK>(obj);
        unknown051<GfComEvtAnim>(obj);
        unknown051<GfComModel>(obj);
        unknown051<GfComTransform>(obj);
        unknown052<GfComDynamics>(obj);
        unknown052<GfComWind>(obj);
        unknown052<GfComEnvSensor>(obj);
        unknown052<GfComSound>(obj);
        unknown052<GfComEffectCaster>(obj);
        unknown052<GfComBehaviorEvent>(obj);
        unknown052<GfComPropertyEvent>(obj);
        unknown052<GfComIK>(obj);
        unknown052<GfComEvtAnim>(obj);
        unknown052<GfComModel>(obj);
        unknown052<GfComTransform>(obj);
      }
    } else if (isEventCharacter(setup->unknown1c)) {
      destroyUiEnemy(handle);
    } else {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        GfComSound *sound = obj->getComponent<GfComSound>();
        GfComEffectCaster *effect = obj->getComponent<GfComEffectCaster>();
        GfComBehaviorEnemy *behavior = obj->getComponent<GfComBehaviorEnemy>();
        GfComPropertyEnemy *property = obj->getComponent<GfComPropertyEnemy>();
        GfComCollider *collider = obj->getComponent<GfComCollider>();
        GfComAsm *comAsm = obj->getComponent<GfComAsm>();
        GfComModel *model = obj->getComponent<GfComModel>();
        GfComTransform *transform = obj->getComponent<GfComTransform>();
        GfComIK *ik = obj->getComponent<GfComIK>();
        GfComEnvSensor *envSensor = obj->getComponent<GfComEnvSensor>();
        GfComDynamics *dynamics = obj->getComponent<GfComDynamics>();
        GfComWind *wind = obj->getComponent<GfComWind>();
        unknown053(dynamics);
        unknown053(wind);
        unknown053(envSensor);
        unknown053(sound);
        unknown053(effect);
        unknown053(behavior);
        unknown053(property);
        unknown053(ik);
        unknown053(collider);
        unknown053(comAsm);
        unknown053(model);
        unknown053(transform);
        unknown054(obj, dynamics);
        unknown054(obj, wind);
        unknown054(obj, envSensor);
        unknown054(obj, sound);
        unknown054(obj, effect);
        unknown054(obj, behavior);
        unknown054(obj, property);
        unknown054(obj, ik);
        unknown054(obj, collider);
        unknown054(obj, comAsm);
        unknown054(obj, model);
        unknown054(obj, transform);
      }
    }
    break;
  }
  case OBJECT_TYPE_NPC: {
    if (setup->isEvent()) {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        GfComEnvSensor *envSensor = obj->getComponent<GfComEnvSensor>();
        GfComSound *sound = obj->getComponent<GfComSound>();
        GfComEffectCaster *effect = obj->getComponent<GfComEffectCaster>();
        GfComBehaviorEvent *behavior = obj->getComponent<GfComBehaviorEvent>();
        GfComPropertyEvent *property = obj->getComponent<GfComPropertyEvent>();
        GfComEvtAnim *evtAnim = obj->getComponent<GfComEvtAnim>();
        GfComModel *model = obj->getComponent<GfComModel>();
        GfComTransform *transform = obj->getComponent<GfComTransform>();
        GfComIK *ik = obj->getComponent<GfComIK>();
        GfComDynamics *dynamics = obj->getComponent<GfComDynamics>();
        GfComWind *wind = obj->getComponent<GfComWind>();
        unknown053(dynamics);
        unknown053(wind);
        unknown053(envSensor);
        unknown053(sound);
        unknown053(effect);
        unknown053(behavior);
        unknown053(property);
        unknown053(ik);
        unknown053(evtAnim);
        unknown053(model);
        unknown053(transform);
        unknown054(obj, dynamics);
        unknown054(obj, wind);
        unknown054(obj, envSensor);
        unknown054(obj, sound);
        unknown054(obj, effect);
        unknown054(obj, behavior);
        unknown054(obj, property);
        unknown054(obj, ik);
        unknown054(obj, evtAnim);
        unknown054(obj, model);
        unknown054(obj, transform);
      }
    } else if (!isEventCharacter(setup->unknown1c)) {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        GfComSound *sound = obj->getComponent<GfComSound>();
        GfComEffectCaster *effect = obj->getComponent<GfComEffectCaster>();
        GfComBehaviorNpc *behavior = obj->getComponent<GfComBehaviorNpc>();
        GfComCollider *collider = obj->getComponent<GfComCollider>();
        GfComProperty *property = obj->getComponent<GfComProperty>();
        GfComIK *ik = obj->getComponent<GfComIK>();
        GfComAsm *comAsm = obj->getComponent<GfComAsm>();
        GfComVisible *visible = obj->getComponent<GfComVisible>();
        GfComModel *model = obj->getComponent<GfComModel>();
        GfComTransform *transform = obj->getComponent<GfComTransform>();
        GfComDynamics *dynamics = obj->getComponent<GfComDynamics>();
        GfComWind *wind = obj->getComponent<GfComWind>();
        unknown053(dynamics);
        unknown053(wind);
        unknown053(sound);
        unknown053(effect);
        unknown053(behavior);
        unknown053(collider);
        unknown053(ik);
        unknown053(comAsm);
        if (model != nullptr) {
          model->cleanup();
        } else if (visible != nullptr) {
          visible->cleanup();
        }
        unknown053(transform);
        unknown054(obj, dynamics);
        unknown054(obj, wind);
        unknown054(obj, sound);
        unknown054(obj, effect);
        unknown054(obj, behavior);
        unknown054(obj, property);
        unknown054(obj, collider);
        unknown054(obj, ik);
        unknown054(obj, comAsm);
        // Two arms with the same removal: the one condition `model != nullptr || visible != nullptr`, here and in the mob case, gives 3901 differing instructions.
        if (model != nullptr) {
          obj->removeComponentLocal(GfComModel::COMPONENT_INDEX);
        } else if (visible != nullptr) {
          obj->removeComponentLocal(GfComModel::COMPONENT_INDEX);
        }
        unknown054(obj, transform);
      }
    }
    break;
  }
  case OBJECT_TYPE_MOB: {
    if (setup->isEvent()) {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        GfComEnvSensor *envSensor = obj->getComponent<GfComEnvSensor>();
        GfComSound *sound = obj->getComponent<GfComSound>();
        GfComBehaviorEvent *behavior = obj->getComponent<GfComBehaviorEvent>();
        GfComPropertyEvent *property = obj->getComponent<GfComPropertyEvent>();
        GfComEvtAnim *evtAnim = obj->getComponent<GfComEvtAnim>();
        GfComModel *model = obj->getComponent<GfComModel>();
        GfComTransform *transform = obj->getComponent<GfComTransform>();
        GfComDynamics *dynamics = obj->getComponent<GfComDynamics>();
        GfComWind *wind = obj->getComponent<GfComWind>();
        unknown053(dynamics);
        unknown053(wind);
        unknown053(envSensor);
        unknown053(sound);
        unknown053(behavior);
        unknown053(property);
        unknown053(evtAnim);
        unknown053(model);
        unknown053(transform);
        unknown054(obj, dynamics);
        unknown054(obj, wind);
        unknown054(obj, envSensor);
        unknown054(obj, sound);
        unknown054(obj, behavior);
        unknown054(obj, property);
        unknown054(obj, evtAnim);
        unknown054(obj, model);
        unknown054(obj, transform);
      }
    } else if (isEventCharacter(setup->unknown1c)) {
      destroyUiMob(handle);
    } else {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        GfComEnvSensor *envSensor = obj->getComponent<GfComEnvSensor>();
        GfComSound *sound = obj->getComponent<GfComSound>();
        GfComEffectCaster *effect = obj->getComponent<GfComEffectCaster>();
        GfComBehaviorMob *behavior = obj->getComponent<GfComBehaviorMob>();
        GfComProperty *property = obj->getComponent<GfComProperty>();
        GfComCollider *collider = obj->getComponent<GfComCollider>();
        GfComIK *ik = obj->getComponent<GfComIK>();
        GfComAsm *comAsm = obj->getComponent<GfComAsm>();
        GfComVisible *visible = obj->getComponent<GfComVisible>();
        GfComModel *model = obj->getComponent<GfComModel>();
        GfComTransform *transform = obj->getComponent<GfComTransform>();
        GfComDynamics *dynamics = obj->getComponent<GfComDynamics>();
        GfComWind *wind = obj->getComponent<GfComWind>();
        unknown053(dynamics);
        unknown053(wind);
        unknown053(envSensor);
        unknown053(sound);
        unknown053(effect);
        unknown053(behavior);
        unknown053(collider);
        unknown053(ik);
        unknown053(comAsm);
        if (model != nullptr) {
          model->cleanup();
        } else if (visible != nullptr) {
          visible->cleanup();
        }
        unknown053(transform);
        unknown054(obj, dynamics);
        unknown054(obj, wind);
        unknown054(obj, envSensor);
        unknown054(obj, sound);
        unknown054(obj, effect);
        unknown054(obj, behavior);
        unknown054(obj, property);
        unknown054(obj, collider);
        unknown054(obj, ik);
        unknown054(obj, comAsm);
        if (model != nullptr) {
          obj->removeComponentLocal(GfComModel::COMPONENT_INDEX);
        } else if (visible != nullptr) {
          obj->removeComponentLocal(GfComModel::COMPONENT_INDEX);
        }
        unknown054(obj, transform);
      }
    }
    break;
  }
  case OBJECT_TYPE_GIMMICK: {
    GfObj *obj = GfObjUtil::getObj(handle);
    if (obj != nullptr) {
      GfComSound *sound = obj->getComponent<GfComSound>();
      GfComBehaviorGmk *behavior = obj->getComponent<GfComBehaviorGmk>();
      GfComProperty *property = obj->getComponent<GfComProperty>();
      GfComCollider *collider = obj->getComponent<GfComCollider>();
      GfComAsm *comAsm = obj->getComponent<GfComAsm>();
      GfComModel *model = obj->getComponent<GfComModel>();
      GfComVisible *visible = obj->getComponent<GfComVisible>();
      GfComTransform *transform = obj->getComponent<GfComTransform>();
      GfComEffectCaster *effect = obj->getComponent<GfComEffectCaster>();
      unknown053(sound);
      unknown053(behavior);
      unknown053(collider);
      unknown053(comAsm);
      if (model != nullptr) {
        model->cleanup();
      } else if (visible != nullptr) {
        visible->cleanup();
      }
      unknown053(transform);
      unknown053(effect);
      unknown054(obj, sound);
      unknown054(obj, effect);
      unknown054(obj, property);
      unknown054(obj, behavior);
      unknown054(obj, collider);
      unknown054(obj, comAsm);
      if (model != nullptr || visible != nullptr) {
        obj->removeComponentLocal(GfComModel::COMPONENT_INDEX);
      }
      unknown054(obj, transform);
    }
    break;
  }
  case OBJECT_TYPE_FIELD_OBJ: {
    GfObj *obj = GfObjUtil::getObj(handle);
    if (obj != nullptr) {
      GfComProperty *property = obj->getComponent<GfComProperty>();
      GfComModel *model = obj->getComponent<GfComModel>();
      GfComVisible *visible = obj->getComponent<GfComVisible>();
      GfComTransform *transform = obj->getComponent<GfComTransform>();
      if (model != nullptr) {
        model->cleanup();
      } else if (visible != nullptr) {
        visible->cleanup();
      }
      unknown053(transform);
      unknown054(obj, property);
      if (model != nullptr || visible != nullptr) {
        obj->removeComponentLocal(GfComModel::COMPONENT_INDEX);
      }
      unknown054(obj, transform);
    }
    break;
  }
  case OBJECT_TYPE_PC_WEAPON: {
    if (setup->unknown1c >= unknown030_10 && setup->unknown1c <= unknown030_13) {
      unknown050(handle);
    } else if (isEventCharacter(setup->unknown1c)) {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        GfObjUtil::unmountFromBone(handle);
        unknown051<GfComSound>(obj);
        unknown051<GfComEffectCaster>(obj);
        unknown055(obj);
        unknown052<GfComSound>(obj);
        unknown052<GfComProperty>(obj);
        unknown052<GfComModel>(obj);
        unknown052<GfComTransform>(obj);
        unknown052<GfComAsm>(obj);
        unknown052<GfComEffectCaster>(obj);
        unknown052<GfComBehaviorWeapon>(obj);
      }
    } else if (setup->unknown1c == unknown030_3) {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        GfObjUtil::unmountFromBone(handle);
        unknown051<GfComEffectCaster>(obj);
        unknown051<GfComPackAnim>(obj);
        unknown051<GfComModel>(obj);
        unknown051<GfComTransform>(obj);
        unknown052<GfComProperty>(obj);
        unknown052<GfComModel>(obj);
        unknown052<GfComTransform>(obj);
        unknown052<GfComPackAnim>(obj);
        unknown052<GfComEffectCaster>(obj);
      }
    } else if (setup->isEvent()) {
      GfObj *obj = GfObjUtil::getObj(handle);
      if (obj != nullptr) {
        GfObjUtil::unmountFromBone(handle);
        unknown051<GfComSound>(obj);
        unknown051<GfComEffectCaster>(obj);
        unknown055(obj);
        unknown052<GfComSound>(obj);
        unknown052<GfComProperty>(obj);
        unknown052<GfComModel>(obj);
        unknown052<GfComTransform>(obj);
        unknown052<GfComAsm>(obj);
        unknown052<GfComEffectCaster>(obj);
      }
    } else {
      unknown050(handle);
    }
    break;
  }
  case OBJECT_TYPE_EVENT_OBJ: {
    GfObj *obj = GfObjUtil::getObj(handle);
    if (obj != nullptr) {
      GfComProperty *property = obj->getComponent<GfComProperty>();
      GfComDynamics *dynamics = obj->getComponent<GfComDynamics>();
      GfComEffectCaster *effect = obj->getComponent<GfComEffectCaster>();
      GfComEvtAnim *evtAnim = obj->getComponent<GfComEvtAnim>();
      GfComModel *model = obj->getComponent<GfComModel>();
      GfComTransform *transform = obj->getComponent<GfComTransform>();
      unknown053(dynamics);
      unknown053(effect);
      unknown053(evtAnim);
      unknown053(model);
      unknown053(transform);
      unknown054(obj, property);
      unknown054(obj, dynamics);
      unknown054(obj, effect);
      unknown054(obj, evtAnim);
      unknown054(obj, model);
      unknown054(obj, transform);
    }
    break;
  }
  case OBJECT_TYPE_EN_WEAPON: {
    GfObj *obj = GfObjUtil::getObj(handle);
    if (obj != nullptr) {
      GfObjUtil::unmountFromBone(handle);
      unknown051<GfComSound>(obj);
      unknown051<GfComEffectCaster>(obj);
      unknown055(obj);
      unknown052<GfComSound>(obj);
      unknown052<GfComProperty>(obj);
      unknown052<GfComModel>(obj);
      unknown052<GfComTransform>(obj);
      unknown052<GfComAsm>(obj);
      unknown052<GfComEffectCaster>(obj);
      unknown052<GfComBehaviorWeapon>(obj);
    }
    break;
  }
  case OBJECT_TYPE_OPTION: {
    GfObj *obj = GfObjUtil::getObj(handle);
    if (obj != nullptr) {
      GfComSound *sound = obj->getComponent<GfComSound>();
      GfComProperty *property = obj->getComponent<GfComProperty>();
      GfComModel *model = obj->getComponent<GfComModel>();
      GfComTransform *transform = obj->getComponent<GfComTransform>();
      unknown053(sound);
      unknown053(model);
      unknown053(transform);
      unknown054(obj, sound);
      unknown054(obj, property);
      unknown054(obj, model);
      unknown054(obj, transform);
    }
    break;
  }
  case OBJECT_TYPE_EXTRA: {
    GfObj *obj = GfObjUtil::getObj(handle);
    if (obj != nullptr) {
      GfComBehaviorExtra *behavior = obj->getComponent<GfComBehaviorExtra>();
      GfComSound *sound = obj->getComponent<GfComSound>();
      GfComProperty *property = obj->getComponent<GfComProperty>();
      GfComAsm *comAsm = obj->getComponent<GfComAsm>();
      GfComModel *model = obj->getComponent<GfComModel>();
      GfComTransform *transform = obj->getComponent<GfComTransform>();
      unknown053(behavior);
      unknown053(sound);
      unknown053(comAsm);
      unknown053(model);
      unknown053(transform);
      unknown054(obj, behavior);
      unknown054(obj, sound);
      unknown054(obj, property);
      unknown054(obj, comAsm);
      unknown054(obj, model);
      unknown054(obj, transform);
    }
    break;
  }
  case OBJECT_TYPE_UI_OBJ: {
    GfObj *obj = GfObjUtil::getObj(handle);
    if (obj != nullptr) {
      GfComSound *sound = obj->getComponent<GfComSound>();
      GfComProperty *property = obj->getComponent<GfComProperty>();
      GfComModel *model = obj->getComponent<GfComModel>();
      GfComTransform *transform = obj->getComponent<GfComTransform>();
      unknown053(sound);
      unknown053(model);
      unknown053(transform);
      unknown054(obj, sound);
      unknown054(obj, property);
      unknown054(obj, model);
      unknown054(obj, transform);
    }
    break;
  }
  default:
    break;
  }
  GfObjUtil::getObj(handle);
  GfAssetManager::destroyExtResource(GfObjUtil::getAssetHandle(handle));
}

void GfObjFactory::destroyObj(GF_OBJ_HANDLE *handle) { GfObjUtil::destroy(handle); }

bool GfObjFactory::destroyObjHandle(GF_OBJ_HANDLE *handle) {
  GFOBJ_INFO *info = GfObjManager::getObjInfo(handle);
  GfAssetManager::destroy(info->m_GF_ASSET_HANDLE);
  info->m_GF_ASSET_HANDLE = unknown018;
  if (GfObjManager::get() != nullptr) {
    GfObjManager::get()->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_4, handle);
  }
  if (info->unknown18 != nullptr) {
    info->unknown18->setTerminate();
    info->unknown18 = nullptr;
  }
  return true;
}

GF_OBJ_HANDLE *GfObjFactory::createDebugMap(const GfInitParamMap &) { return unknown020; }

GF_OBJ_HANDLE *GfObjFactory::createSmnEnemy(int id, const mm::Vec3 &position, const mm::Vec3 &rotation, bool flag) {
  GF_OBJ_HANDLE *handle = createGmkEnemy(id, 0, 0, position, rotation, flag);
  if (handle != unknown020) {
    {
      DataParamAcc acc(handle);
      if (acc.getSDataEnemy()->unknown04_0) {
        GfObjUtil::destroy(handle);
        return unknown020;
      }
    }
    mm::mtl::dynamicCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(handle)->unknown30)->unknownb2 = true;
    return handle;
  }
  return unknown020;
}

bool checkSoundTriggerPlayer(GfComSound *sound, const fw::ResSoundTriggerInfo &info) {
  if (strcmp(info.unknown00, "S_jump_02") == 0 || strcmp(info.unknown00, "S_jumpdmg") == 0) {
    GfEnvProperty *env = static_cast<GfObj *>(sound->unknown08)->getComponent<GfComProperty>()->unknown28.get();
    const GfEnvProperty::unknown002 *ground = env->unknown004(GfEnvProperty::GROUND_INDEX_UNKNOWN_0);
    if ((env->unknown2d0 & 1) && ground != nullptr) {
      return !(ground->unknown00.y <= env->unknown280.unknown00);
    }
  }
  return true;
}

void setSkelType(u32 type, GfObjSetup *setup) {
  s32 skelType;
  switch (type) {
  case 1:
    skelType = 0;
    break;
  case 2:
    skelType = 4;
    break;
  case 3:
    skelType = 1;
    break;
  case 4:
    skelType = 3;
    break;
  case 5:
    skelType = 5;
    break;
  case 6:
    skelType = 6;
    break;
  case 7:
    skelType = 7;
    break;
  case 8:
    skelType = 8;
    break;
  case 9:
    skelType = 9;
    break;
  case 10:
    skelType = 10;
    break;
  default:
    skelType = -1;
    break;
  }
  setup->unknown68 = skelType;
}

GF_OBJ_HANDLE *GfObjFactory::createMap(const GfInitParamMapSeamless &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr || GfMapManager::getGfObjHandle() != unknown020) {
    return unknown020;
  }
  GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackMap(param);
  if (asset == unknown018) {
    return unknown020;
  }
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_MAP, param);
  if (handle != unknown020) {
    unknown001(handle, asset, param);
  }
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  GfObjUtil::addDebugName(handle);
  GfObj *obj = GfObjUtil::getObj(handle);
  if (obj != nullptr) {
    obj->setUpdateComponent(true);
  }
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createMapObj(const GfInitParamGimmick &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackGimmick(param);
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_GIMMICK, param);
  if (handle != unknown020) {
    unknown001(handle, asset, param);
  }
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  GfObjUtil::addDebugName(handle);
  GfObjAcc acc(handle);
  acc.setCameraFade(false);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
static bool loadedEventBlade(GF_OBJ_HANDLE *handle) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0x26), ASSET_TYPE_UNKNOWN_0) == nullptr) {
    return false;
  }
  if (unknown045(
          asset, static_cast<GfFileIdx>(0x1e), static_cast<GfFileIdx>(0x21), static_cast<GfFileIdx>(0x22), static_cast<GfFileIdx>(0x26), static_cast<GfFileIdx>(0x2a), static_cast<GfFileIdx>(0x2b))) {
    return true;
  }
  GfObjUtil::getObjSetup<GfObjSetupBlade>(handle);
  mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
  asmName += ".asm";
  mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
  skeletonName += ".skl";
  mm::mtl::FixedVector<GfFileIdx, 4> files;
  if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0x26), ASSET_TYPE_UNKNOWN_0) != nullptr) {
    files.push_back(static_cast<GfFileIdx>(0x26));
    files.push_back(static_cast<GfFileIdx>(0x27));
  }
  files.push_back(static_cast<GfFileIdx>(0x2b));
  files.push_back(static_cast<GfFileIdx>(0x22));
  anm::Skeleton *skeleton = unknown046(asset, static_cast<GfFileIdx>(0x2a));
  GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(0x21), skeletonName.c_str(), files.size(), &files[0], skeleton);
  unknown008(handle, packing);
  addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2c), packing);
  addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2d), packing);
  if (packing != nullptr) {
    GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
    packing->registerSoundTrigger();
  }
  return false;
}

// Inferred role: the event branch shared by the enemy and npc arms (0x710058d300, 0x710058d620); original name unknown.
template <typename Setup> static bool loadedEventCharacter(GF_OBJ_HANDLE *handle) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xe), ASSET_TYPE_UNKNOWN_0) != nullptr &&
      unknown045(asset, static_cast<GfFileIdx>(6), static_cast<GfFileIdx>(7), static_cast<GfFileIdx>(8), static_cast<GfFileIdx>(0xc), static_cast<GfFileIdx>(0xd), static_cast<GfFileIdx>(0xe))) {
    return true;
  }
  GfObjUtil::getObjSetup<Setup>(handle);
  mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
  asmName += ".asm";
  mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
  if (skeletonName.empty()) {
    return false;
  }
  skeletonName += ".skl";
  mm::mtl::FixedVector<GfFileIdx, 4> files;
  if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xc), ASSET_TYPE_UNKNOWN_0) != nullptr) {
    files.push_back(static_cast<GfFileIdx>(0xc));
  }
  if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xe), ASSET_TYPE_UNKNOWN_0) != nullptr) {
    files.push_back(static_cast<GfFileIdx>(0xe));
  }
  files.push_back(static_cast<GfFileIdx>(8));
  files.push_back(static_cast<GfFileIdx>(0xf));
  anm::Skeleton *skeleton = unknown046(asset, static_cast<GfFileIdx>(0xd));
  GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(7), skeletonName.c_str(), files.size(), &files[0], skeleton);
  unknown008(handle, packing);
  addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(4), packing);
  addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(5), packing);
  if (packing != nullptr) {
    GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
    packing->registerSoundTrigger();
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
static bool loadedEnemyBlade(GF_OBJ_HANDLE *handle) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xe), ASSET_TYPE_UNKNOWN_0) == nullptr) {
    return false;
  }
  GfObjUtil::getObjSetup<GfObjSetupEnemy>(handle);
  mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
  asmName += ".asm";
  mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
  skeletonName += ".skl";
  mm::mtl::FixedVector<GfFileIdx, 2> files;
  files.push_back(static_cast<GfFileIdx>(0xe));
  GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(7), skeletonName.c_str(), files.size(), &files[0], nullptr);
  unknown008(handle, packing);
  addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(4), packing);
  if (packing != nullptr) {
    GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
    packing->registerSoundTrigger();
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
static bool loadedEventMob(GF_OBJ_HANDLE *handle) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(6), ASSET_TYPE_UNKNOWN_0) == nullptr) {
    return false;
  }
  if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xe), ASSET_TYPE_UNKNOWN_0) != nullptr &&
      unknown045(asset, static_cast<GfFileIdx>(6), static_cast<GfFileIdx>(7), static_cast<GfFileIdx>(8), static_cast<GfFileIdx>(0xe), static_cast<GfFileIdx>(0xd), static_cast<GfFileIdx>(0xe))) {
    return true;
  }
  GfObjUtil::getObjSetup<GfObjSetupMob>(handle);
  mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
  asmName += ".asm";
  mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
  skeletonName += ".skl";
  mm::mtl::FixedVector<GfFileIdx, 3> files;
  if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xe), ASSET_TYPE_UNKNOWN_0) != nullptr) {
    files.push_back(static_cast<GfFileIdx>(0xe));
  }
  files.push_back(static_cast<GfFileIdx>(8));
  files.push_back(static_cast<GfFileIdx>(0xf));
  anm::Skeleton *skeleton = unknown046(asset, static_cast<GfFileIdx>(0xd));
  GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(7), skeletonName.c_str(), files.size(), &files[0], skeleton);
  unknown008(handle, packing);
  addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(4), packing);
  addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(5), packing);
  if (packing != nullptr) {
    GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
    packing->registerSoundTrigger();
  }
  return false;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
static bool loadedPcEventCharacter(GF_OBJ_HANDLE *handle) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
  mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
  asmName += "_98";
  asmName += ".asm";
  mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
  skeletonName += ".skl";
  mm::mtl::FixedVector<GfFileIdx, 29> files;
  files.push_back(static_cast<GfFileIdx>(0x28));
  files.push_back(static_cast<GfFileIdx>(0x22));
  for (int i = 0x30; i < 0x64; i++) {
    if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(i), ASSET_TYPE_UNKNOWN_0) != nullptr) {
      files.push_back(static_cast<GfFileIdx>(i));
    }
  }
  GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(0x21), skeletonName.c_str(), files.size(), &files.unknown001(0), nullptr);
  addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2c), packing);
  addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2e), packing);
  if (packing != nullptr) {
    packing->registerSoundTrigger();
  }
  return false;
}

bool GfObjFactory::loadedAsset(GF_OBJ_HANDLE *handle) {
  u32 objectType = GfObjManager::getObjInfo(handle)->unknown18->unknown28;
  GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
  switch (objectType) {
  case OBJECT_TYPE_PC: {
    if (setup->isEvent()) {
      GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
      GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
      mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
      asmName += ".asm";
      mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
      skeletonName += ".skl";
      mm::mtl::FixedVector<GfFileIdx, 28> files;
      files.push_back(static_cast<GfFileIdx>(0x26));
      files.push_back(static_cast<GfFileIdx>(0x22));
      for (int i = 0x30; i < 0x64; i++) {
        if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(i), ASSET_TYPE_UNKNOWN_0) != nullptr) {
          files.push_back(static_cast<GfFileIdx>(i));
        }
      }
      GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(0x21), skeletonName.c_str(), files.size(), &files.unknown001(0), nullptr);
      unknown008(handle, packing);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2c), packing);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2d), packing);
      if (packing != nullptr) {
        GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
        packing->registerSoundTrigger();
      }
    } else if ((setup->unknown1c | 4) == unknown030_13) {
      GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
      GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
      mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
      asmName += "_99";
      asmName += ".asm";
      mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
      skeletonName += ".skl";
      GfFileIdx files[] = {static_cast<GfFileIdx>(0x29), static_cast<GfFileIdx>(0x22)};
      GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(0x21), skeletonName.c_str(), 2, files, nullptr);
      unknown008(handle, packing);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2c), packing);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2f), packing);
      if (packing != nullptr) {
        GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
        packing->registerSoundTrigger();
      }
    } else if (setup->unknown1c == unknown030_7) {
      GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
      GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
      mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
      asmName += ".asm";
      mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
      skeletonName += ".skl";
      mm::mtl::FixedVector<GfFileIdx, 28> files;
      files.push_back(static_cast<GfFileIdx>(0x22));
      for (int i = 0x30; i < 0x64; i++) {
        if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(i), ASSET_TYPE_UNKNOWN_0) != nullptr) {
          files.push_back(static_cast<GfFileIdx>(i));
        }
      }
      GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(0x21), skeletonName.c_str(), files.size(), &files.unknown001(0), nullptr);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2c), packing);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2e), packing);
      if (packing != nullptr) {
        packing->registerSoundTrigger();
      }
    } else if (isEventCharacter(setup->unknown1c)) {
      return loadedPcEventCharacter(handle);
    } else {
      GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
      GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
      mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
      asmName += ".asm";
      mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
      skeletonName += ".skl";
      mm::mtl::FixedVector<GfFileIdx, 28> files;
      files.push_back(static_cast<GfFileIdx>(0x22));
      for (int i = 0x30; i < 0x64; i++) {
        if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(i), ASSET_TYPE_UNKNOWN_0) != nullptr) {
          files.push_back(static_cast<GfFileIdx>(i));
        }
      }
      GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(0x21), skeletonName.c_str(), files.size(), &files.unknown001(0), nullptr);
      unknown008(handle, packing);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2c), packing);
      if (packing != nullptr) {
        GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
        packing->registerSoundTrigger();
        pc::registerAsmCallback(handle, packing->unknown10, packing->unknown18);
      }
    }
    break;
  }
  case OBJECT_TYPE_BLADE: {
    if (setup->isEvent()) {
      return loadedEventBlade(handle);
    } else {
      GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
      if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0x2b), ASSET_TYPE_UNKNOWN_0) == nullptr) {
        return false;
      }
      if (unknown045(asset,
                     static_cast<GfFileIdx>(0x1e),
                     static_cast<GfFileIdx>(0x21),
                     static_cast<GfFileIdx>(0x22),
                     static_cast<GfFileIdx>(0x2b),
                     static_cast<GfFileIdx>(0x2a),
                     static_cast<GfFileIdx>(0x2b))) {
        return true;
      }
      GfObjUtil::getObjSetup<GfObjSetupBlade>(handle);
      mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
      asmName += ".asm";
      mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
      skeletonName += ".skl";
      mm::mtl::FixedVector<GfFileIdx, 4> files;
      files.push_back(static_cast<GfFileIdx>(0x2b));
      files.push_back(static_cast<GfFileIdx>(0x22));
      anm::Skeleton *skeleton = unknown046(asset, static_cast<GfFileIdx>(0x2a));
      GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(0x21), skeletonName.c_str(), files.size(), &files[0], skeleton);
      unknown008(handle, packing);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(0x2c), packing);
      if (packing != nullptr) {
        GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
        packing->registerSoundTrigger();
        pc::registerAsmCallback(handle, packing->unknown10, packing->unknown18);
      }
    }
    break;
  }
  case OBJECT_TYPE_ENEMY: {
    if (setup->isEvent()) {
      return loadedEventCharacter<GfObjSetupEnemy>(handle);
    } else if (setup->unknown1c == unknown030_5) {
      return loadedEnemyBlade(handle);
    } else {
      GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
      if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xe), ASSET_TYPE_UNKNOWN_0) == nullptr) {
        return false;
      }
      if (unknown045(asset, static_cast<GfFileIdx>(6), static_cast<GfFileIdx>(7), static_cast<GfFileIdx>(8), static_cast<GfFileIdx>(0xe), static_cast<GfFileIdx>(0xd), static_cast<GfFileIdx>(0xe))) {
        return true;
      }
      GfObjUtil::getObjSetup<GfObjSetupEnemy>(handle);
      mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
      asmName += ".asm";
      mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
      skeletonName += ".skl";
      mm::mtl::FixedVector<GfFileIdx, 4> files;
      files.push_back(static_cast<GfFileIdx>(0xe));
      files.push_back(static_cast<GfFileIdx>(8));
      files.push_back(static_cast<GfFileIdx>(0x10));
      anm::Skeleton *skeleton = unknown046(asset, static_cast<GfFileIdx>(0xd));
      GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(7), skeletonName.c_str(), files.size(), &files[0], skeleton);
      unknown008(handle, packing);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(4), packing);
      if (packing != nullptr) {
        GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
        packing->registerSoundTrigger();
      }
    }
    break;
  }
  case OBJECT_TYPE_NPC: {
    if (setup->isEvent()) {
      return loadedEventCharacter<GfObjSetupNpc>(handle);
    } else {
      GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
      if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(6), ASSET_TYPE_UNKNOWN_0) == nullptr) {
        return false;
      }
      if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xe), ASSET_TYPE_UNKNOWN_0) != nullptr &&
          unknown045(asset, static_cast<GfFileIdx>(6), static_cast<GfFileIdx>(7), static_cast<GfFileIdx>(8), static_cast<GfFileIdx>(0xe), static_cast<GfFileIdx>(0xd), static_cast<GfFileIdx>(0xe))) {
        return true;
      }
      GfObjUtil::getObjSetup<GfObjSetupNpc>(handle);
      mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
      asmName += ".asm";
      mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
      skeletonName += ".skl";
      mm::mtl::FixedVector<GfFileIdx, 3> files;
      if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xe), ASSET_TYPE_UNKNOWN_0) != nullptr) {
        files.push_back(static_cast<GfFileIdx>(0xe));
      }
      files.push_back(static_cast<GfFileIdx>(8));
      files.push_back(static_cast<GfFileIdx>(0xc));
      anm::Skeleton *skeleton = unknown046(asset, static_cast<GfFileIdx>(0xd));
      GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(7), skeletonName.c_str(), files.size(), &files[0], skeleton);
      unknown008(handle, packing);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(4), packing);
      if (packing != nullptr) {
        GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
        packing->registerSoundTrigger();
      }
    }
    break;
  }
  case OBJECT_TYPE_MOB: {
    if (setup->isEvent()) {
      return loadedEventMob(handle);
    } else {
      GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
      if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(6), ASSET_TYPE_UNKNOWN_0) == nullptr) {
        return false;
      }
      if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xe), ASSET_TYPE_UNKNOWN_0) != nullptr &&
          unknown045(asset, static_cast<GfFileIdx>(6), static_cast<GfFileIdx>(7), static_cast<GfFileIdx>(8), static_cast<GfFileIdx>(0xe), static_cast<GfFileIdx>(0xd), static_cast<GfFileIdx>(0xe))) {
        return true;
      }
      GfObjUtil::getObjSetup<GfObjSetupMob>(handle);
      mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
      asmName += ".asm";
      mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
      skeletonName += ".skl";
      mm::mtl::FixedVector<GfFileIdx, 3> files;
      if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0xe), ASSET_TYPE_UNKNOWN_0) != nullptr) {
        files.push_back(static_cast<GfFileIdx>(0xe));
      }
      files.push_back(static_cast<GfFileIdx>(8));
      files.push_back(static_cast<GfFileIdx>(0xf));
      anm::Skeleton *skeleton = unknown046(asset, static_cast<GfFileIdx>(0xd));
      GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(7), skeletonName.c_str(), files.size(), &files[0], skeleton);
      unknown008(handle, packing);
      addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(4), packing);
      if (packing != nullptr) {
        GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
        packing->registerSoundTrigger();
      }
    }
    break;
  }
  case OBJECT_TYPE_GIMMICK: {
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    GfAssetResource *resource = GfAssetManager::getResource(asset, static_cast<GfFileIdx>(2), ASSET_TYPE_UNKNOWN_0);
    if (resource == nullptr || resource->getAssetData() == nullptr) {
      return false;
    }
    GfObjUtil::getObjSetup<GfObjSetupGimmick>(handle);
    if (!GfAssetManager::isExist(asset, static_cast<GfFileIdx>(2))) {
      return false;
    }
    mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
    skeletonName += ".skl";
    mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
    asmName += ".asm";
    GfFileIdx files[] = {static_cast<GfFileIdx>(2)};
    GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(1), skeletonName.c_str(), 1, files, nullptr);
    unknown008(handle, packing);
    addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(6), packing);
    if (packing != nullptr) {
      GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
      packing->registerSoundTrigger();
    }
    break;
  }
  case OBJECT_TYPE_PC_WEAPON: {
    GfAppend *append = GfObjUtil::getAppend(handle, GFATTACH_UNKNOWN_0);
    if (append == nullptr) {
      append = GfObjUtil::getAppend(handle, GFATTACH_UNKNOWN_3);
    }
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    mm::mtl::FixStr<32> asmName(append->getAsmFileName());
    asmName += ".asm";
    mm::mtl::FixStr<32> skeletonName(append->getResourceName());
    skeletonName += ".skl";
    mm::mtl::FixedVector<GfFileIdx, 2> files;
    files.push_back(static_cast<GfFileIdx>(2));
    files.push_back(static_cast<GfFileIdx>(4));
    GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(1), skeletonName.c_str(), files.size(), &files[0], nullptr);
    addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(5), packing);
    if (packing != nullptr) {
      GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
      packing->registerSoundTrigger();
    }
    break;
  }
  case OBJECT_TYPE_EN_WEAPON: {
    GfAppend *append = GfObjUtil::getAppend(handle, GFATTACH_UNKNOWN_0);
    if (append == nullptr) {
      append = GfObjUtil::getAppend(handle, GFATTACH_UNKNOWN_3);
    }
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    mm::mtl::FixStr<32> asmName(util::getFilePtrFromPath(append->getMotionName()));
    asmName += ".asm";
    mm::mtl::FixStr<32> skeletonName(util::getFilePtrFromPath(append->getModelName()));
    skeletonName += ".skl";
    GfFileIdx files[] = {static_cast<GfFileIdx>(6)};
    GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(1), skeletonName.c_str(), 1, files, nullptr);
    addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(5), packing);
    if (packing != nullptr) {
      GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
      packing->registerSoundTrigger();
    }
    break;
  }
  case OBJECT_TYPE_EXTRA: {
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    if (GfAssetManager::getResource(asset, static_cast<GfFileIdx>(6), ASSET_TYPE_UNKNOWN_0) == nullptr) {
      return false;
    }
    GfObjUtil::getObjSetup<GfObjSetupExtra>(handle);
    mm::mtl::FixStr<32> asmName(GfAssetManager::getMotionInfo(asset));
    asmName += ".asm";
    mm::mtl::FixStr<32> skeletonName(GfAssetManager::getModelInfo(asset));
    skeletonName += ".skl";
    GfFileIdx files[] = {static_cast<GfFileIdx>(6)};
    GfExtendPacking *packing = unknown007(asset, asmName.c_str(), static_cast<GfFileIdx>(1), skeletonName.c_str(), 1, files, nullptr);
    unknown008(handle, packing);
    addExtendPackingSoundTrigger(asset, static_cast<GfFileIdx>(5), packing);
    if (packing != nullptr) {
      GfComEffectCaster::registerAsmCallbackEffect(handle, packing->unknown10, packing->unknown18);
      packing->registerSoundTrigger();
    }
    break;
  }
  }
  return false;
}

GF_OBJ_HANDLE *GfObjFactory::createEventObj(const GfInitParamEventObj &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackEventObj(param);
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_EVENT_OBJ, param);
  if (handle != unknown020) {
    unknown001(handle, asset, param);
  }
  manager->addHandle(handle);
  GfObjSetupEventObj *setup = GfObjSetup::createSetupParam(handle, param);
  GfAssetManager::setModelInfo(asset, setup->unknown6c.c_str());
  GfObjUtil::addDebugName(handle);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createUiObj(const GfInitParamUiObj &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackUiObj(param);
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_UI_OBJ, param);
  if (handle != unknown020) {
    unknown001(handle, asset, param);
  }
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  GfObjUtil::addDebugName(handle);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createMapLodAnim() {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GfInitParamMapLodAnim param;
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_MAP_LOD, param);
  GfObjSetup::createSetupParam(handle, param);
  manager->addHandle(handle);
  GfObjAcc acc(handle);
  acc.setCameraFade(false);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createGmkMapObj(const CBdatWrapper &bdat, int id) {
  CBdatWrapper mapObjList(GfDataBdat::getFP(BDAT_RSC_MAP_OBJ_LIST));
  u32 resource = bdat.getValCheck("RSC_ID", id, gmk::BDAT_TYPE_UNKNOWN_2);
  GfInitParamGimmick param;
  param.m_bladeID = resource & 0xffff;
  param.unknown48 = GIMMICK_TYPE_UNKNOWN_0;
  param.m_cBdatWrapper = &mapObjList;
  param.unknown44 = bdat.getValCheck("Priority", id, gmk::BDAT_TYPE_UNKNOWN_1) & 0xff;
  param.unknown90 = reinterpret_cast<void *>(bdat.getValCheck("name", id, gmk::BDAT_TYPE_UNKNOWN_7));
  param.unknown98 = Bdat::getFlagVal(mapObjList.unknown00, "flag", resource & 0xffff, "BigObj") != 0;
  GF_OBJ_HANDLE *handle = createMapObj(param);
  GfObjSetupGimmick *setup = GfObjUtil::getObjSetup<GfObjSetupGimmick>(handle);
  const char *stateName = reinterpret_cast<const char *>(bdat.getValCheck("StateName", id, gmk::BDAT_TYPE_UNKNOWN_7));
  if (stateName != nullptr && *stateName != '\0') {
    setup->unknown70 = stateName;
  }
  if (Bdat::getMember(bdat.unknown00, "mapobjcol") != nullptr) {
    setup->unknowna0 = Bdat::getFlagVal(bdat.unknown00, "flag", id, "mapobjcol") == 0;
  }
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createGmkTbox(const CBdatWrapper &bdat, int id) {
  CBdatWrapper tboxList(GfDataBdat::getFP(BDAT_RSC_TBOX_LIST));
  u32 resource = bdat.getValCheck("RSC_ID", id, gmk::BDAT_TYPE_UNKNOWN_2);
  GfInitParamGimmick param;
  param.m_bladeID = resource & 0xffff;
  param.m_cBdatWrapper = &tboxList;
  param.unknown48 = GIMMICK_TYPE_UNKNOWN_1;
  return createMapObj(param);
}

// Inferred role: sets up the belongings of an npc or mob object (setupBelonging, then one belonging object per append of the set, mounted on the object); original name unknown. Not inlined: the
// game keeps it out of line at 0x7100587af8 (164 instructions, called by createNpc 0x7100587974 and createMob 0x7100587e60 with the four 16-bit parameters of the init parameter as `u32`: the caller
// extends each with `and`/`ubfx`).
static void unknown003(GF_OBJ_HANDLE *handle, u32 mountPoint, u32 mountObject, u32 unknown3, u32 unknown4) {
  if (mountObject == 0) {
    return;
  }
  GfAppendUtil::setupBelonging(handle, mountPoint, mountObject, unknown3, unknown4);
  GfAppendInfo *info = GfObjUtil::getAppendInfo(handle, GFATTACH_UNKNOWN_2);
  if (info->unknown00[info->unknownb0].size() == 0) {
    return;
  }
  GF_MOUNT_HANDLE *mount = GfMountManager::createMount(handle, GFATTACH_UNKNOWN_2, OPTMNT_UNKNOWN_2);
  GfMountManager::addMountHandle(mount, handle);
  GfWeapon *weapon = GfMountManager::getAppendHandles(handle, GFATTACH_UNKNOWN_2);
  GfInitParamBelonging param;
  param.unknown38 = handle;
  param.unknown118 = mountPoint;
  param.unknown11a = mountObject;
  param.unknown11c = unknown3;
  param.unknown11e = unknown4;
  // The game compares the counter with the size as 32-bit values (0x7100587d4c `cmp w9, w8`, loop entry 0x7100587c3c `cbz w8`) where its first emptiness test is 64-bit (0x7100587b68 `cbz x8`); the
  // size is read again after every createBelonging call.
  for (u32 i = 0; i < static_cast<u32>(info->unknown00[info->unknownb0].size()); i++) {
    param.m_bladeID = info->unknown00[info->unknownb0][i]->getRscID();
    param.m_append = *info->unknown00[info->unknownb0][i];
    GF_OBJ_HANDLE *belonging = GfObjFactory::createBelonging(param);
    weapon->getCurrentHandles()[i] = belonging;
    GfMountManager::addMountHandle(mount, belonging);
  }
}

GF_OBJ_HANDLE *GfObjFactory::createGmkNpc(const CBdatWrapper &bdat, int id) {
  if (GfObjManager::get() == nullptr) {
    return unknown020;
  }
  u32 npc = bdat.getValCheck("NpcID", id, gmk::BDAT_TYPE_UNKNOWN_2) & 0xffff;
  CBdatWrapper npcList(GfDataNpc::getRscBdatFp(npc));
  GfInitParamNpc param;
  param.m_bladeID = npc;
  param.m_cBdatWrapper = &npcList;
  param.unknowna0 = bdat.getValCheck("MountPoint", id, gmk::BDAT_TYPE_UNKNOWN_2);
  param.unknowna2 = bdat.getValCheck("MountObject", id, gmk::BDAT_TYPE_UNKNOWN_2);
  param.unknown90 = true;
  param.unknown98 = reinterpret_cast<const char *>(bdat.getValCheck("name", id, gmk::BDAT_TYPE_UNKNOWN_7));
  GF_OBJ_HANDLE *handle = createNpc(param);
  if (handle == unknown020) {
    return unknown020;
  }
  GfObjSetupNpc *setup = GfObjUtil::getObjSetup<GfObjSetupNpc>(handle);
  u16 motion = bdat.getValCheck("Mot", id, gmk::BDAT_TYPE_UNKNOWN_2);
  if (motion) {
    unknown002(setup, motion);
  }
  // The group is widened where it is read (0x7100587908 `and w19, w0, #0xffff; cbz w19`), the member count is tested as a byte (0x7100587930) and widened again before the singleton is loaded for the
  // call (0x7100587938 `and w3, w0, #0xff`, then `ldr x0` of the instance).
  u32 group = static_cast<u16>(bdat.getValCheck("Group", id, gmk::BDAT_TYPE_UNKNOWN_2));
  if (group) {
    u8 memberNum = Bdat::getValCheck(Bdat::getFP("FLD_NpcGroupId"), "memberNum", group, gmk::BDAT_TYPE_UNKNOWN_1);
    if (memberNum) {
      u32 count = memberNum;
      GfObjManager::get()->setMultiBind(handle, group, count, false);
    }
  }
  return handle;
}

// The singleton test, the asset number test, createGfObj and the invalid handle test are written out here, in createMob and in createMobNull, as the game has them (0x7100587990 to 0x71005879c4,
// 0x7100587e7c to 0x7100587eb0): a helper that returns the handle reloads the singleton for the rest of the function, createNpc 98 instructions against 97 and createMob 83 against 82 (measured).
GF_OBJ_HANDLE *GfObjFactory::createNpc(const GfInitParamNpc &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr || GfGameManager::isAssetNumberInvalid()) {
    return unknown020;
  }
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_NPC, param);
  if (handle == unknown020) {
    return unknown020;
  }
  const char *model = GfDataNpc::getModelName(param.m_bladeID);
  if (model != nullptr && *model != '\0') {
    GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackNpc(param);
    unknown001(handle, asset, param);
  }
  manager->addHandle(handle);
  GfObjSetupNpc *setup = GfObjSetup::createSetupParam(handle, param);
  setup->setInitialScale(GfDataNpc::getScale(param.m_bladeID));
  if (setup->getScaleX() == 0.0f) {
    setup->setInitialScale(1.0f);
  }
  setSkelType(GfDataNpc::getRace(param.m_bladeID), setup);
  GfObjUtil::addDebugName(handle);
  unknown003(handle, param.unknowna0, param.unknowna2, param.unknowna4, param.unknowna6);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createGmkEvent(const CBdatWrapper &bdat, int id) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GfInitParamGimmick param;
  param.m_bladeID = id;
  param.unknown90 = reinterpret_cast<void *>(bdat.getValCheck("name", id, gmk::BDAT_TYPE_UNKNOWN_7));
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_GIMMICK, param);
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  GfObjUtil::addDebugName(handle);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createGmkCollection(const CBdatWrapper &bdat, int id) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GfInitParamGimmick param;
  param.m_bladeID = id;
  param.unknown90 = reinterpret_cast<void *>(bdat.getValCheck("name", id, gmk::BDAT_TYPE_UNKNOWN_7));
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_GIMMICK, param);
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  GfObjUtil::addDebugName(handle);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createGmkMapGimmick(const CBdatWrapper &bdat, int id) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GfInitParamGimmick param;
  param.m_bladeID = id;
  param.unknown90 = reinterpret_cast<void *>(bdat.getValCheck("name", id, gmk::BDAT_TYPE_UNKNOWN_7));
  param.unknown40 = 0;
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_GIMMICK, param);
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  GfObjUtil::addDebugName(handle);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createGmkCommonBlade(u32 blade) {
  GfInitParamNpc param;
  param.m_bladeID = blade;
  param.unknown90 = true;
  param.unknown98 = GfDataBlade::getDebugName(blade);
  return createNpc(param);
}

GF_OBJ_HANDLE *GfObjFactory::createGmkBlade(const CBdatWrapper &bdat, int id, int blade) {
  if (GfDataBlade::isCommonBlade(blade)) {
    return createGmkCommonBlade(blade);
  }
  CBdatWrapper npcList(GfDataNpc::getRscBdatFp(blade));
  GfInitParamNpc param;
  param.m_bladeID = blade;
  param.m_cBdatWrapper = &npcList;
  param.unknown90 = true;
  param.unknown98 = reinterpret_cast<const char *>(bdat.getValCheck("name", id, gmk::BDAT_TYPE_UNKNOWN_7));
  GF_OBJ_HANDLE *handle = createNpc(param);
  if (handle != unknown020) {
    GfObjSetupNpc *setup = GfObjUtil::getObjSetup<GfObjSetupNpc>(handle);
    u16 motion = bdat.getValCheck("Mot", id, gmk::BDAT_TYPE_UNKNOWN_2);
    if (motion) {
      unknown002(setup, motion);
    }
    return handle;
  }
  return unknown020;
}

GF_OBJ_HANDLE *GfObjFactory::createGmkMob(int id, u16 param2, u16 param3, u16 param4, u16 param5) {
  CBdatWrapper bdat(GfDataBdat::getFP(BDAT_RSC_MOB_LIST));
  GfInitParamMob param;
  param.m_bladeID = id;
  param.m_cBdatWrapper = &bdat;
  param.unknown90 = param2;
  param.unknown92 = param3;
  param.unknown94 = param4;
  param.unknown96 = param5;
  return createMob(param);
}

// Written out like createNpc (a helper that returns the handle gives 83 instructions against 82).
GF_OBJ_HANDLE *GfObjFactory::createMob(const GfInitParamMob &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr || GfGameManager::isAssetNumberInvalid()) {
    return unknown020;
  }
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_MOB, param);
  if (handle == unknown020) {
    return unknown020;
  }
  GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackMob(param);
  unknown001(handle, asset, param);
  manager->addHandle(handle);
  GfObjSetupMob *setup = GfObjSetup::createSetupParam(handle, param);
  setSkelType(GfDataMob::getRace(param.m_bladeID), setup);
  GfObjUtil::addDebugName(handle);
  unknown003(handle, param.unknown90, param.unknown92, param.unknown94, param.unknown96);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createMobNull() {
  GfInitParamMob param;
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr || GfGameManager::isAssetNumberInvalid()) {
    return unknown020;
  }
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_MOB, param);
  if (handle == unknown020) {
    return unknown020;
  }
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createGmkEnemy(int id, s8 levelOffset, u16 priority, const mm::Vec3 &position, const mm::Vec3 &rotation, bool flag) {
  GfBdatChrEnArrange *arrange = GfBdatChrEnArrange::get();
  u8 *enParam = GfDataBdat::getFP(BDAT_CHR_EN_PARAM);
  CBdatWrapper enemyList(GfDataBdat::getFP(BDAT_RSC_EN));
  u32 paramId = arrange->getChrEnArrangeParamID(id);
  u32 resource = Bdat::getValCheck(enParam, "ResourceID", paramId & 0xffff, gmk::BDAT_TYPE_UNKNOWN_2);
  u32 level = (arrange->getChrEnArrangeLv(id) & 0xffff) + levelOffset;
  GfInitParamEnemy param;
  param.unknown81 = flag;
  param.GfInitParam::m_bladeID = resource & 0xffff;
  param.unknown44 = priority;
  param.unknownae = levelOffset;
  param.m_cBdatWrapper = &enemyList;
  param.unknown98 = paramId & 0xffff;
  param.m_enArrangeID = id;
  u16 clamped = level < 1000 ? level : 999;
  if (static_cast<s32>(level) < 1) {
    clamped = 1;
  }
  param.unknownac = clamped;
  param.unknown60.x = position.x;
  param.unknown60.y = position.y;
  param.unknown60.z = position.z;
  param.unknown70.x = rotation.x;
  param.unknown70.y = rotation.y;
  param.unknown70.z = rotation.z;
  param.unknown80 = true;
  GF_OBJ_HANDLE *handle = createEnemy(param);
  if (handle != unknown020) {
    mm::mtl::dynamicCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(handle)->unknown30)->m_enArrangeID = id;
    return handle;
  }
  return unknown020;
}

GF_OBJ_HANDLE *GfObjFactory::createFieldObj(const GfInitParamFobj &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackFobj(param);
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_FIELD_OBJ, param);
  if (handle != unknown020) {
    unknown001(handle, asset, param);
  }
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  GfObjUtil::addDebugName(handle);
  if (param.unknown95) {
    // __LINE__ must be 2409 as in the original file: it is the line argument of the allocation.
#line 2409
    GfFobjDropitem *dropitem = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfFobjDropitem(handle);
    GfFobjManager::registFiledObj(dropitem);
  }
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

// Inferred role: creates the object of one weapon append (0x710058a1d4, called for each append by createDriverWeapon through unknown005 and by createEnemyBladeWeapon); original name unknown.
static GF_OBJ_HANDLE *unknown004(GfInitParamWeapon &param, GF_OBJ_HANDLE *driver, GF_OBJ_HANDLE *blade) {
  // Read first in the function (0x710058a1d4, 313 instructions): the first JumpThreading then leaves the second `== unknown030_1` test alone, GVN keeps the two `add x0, x20, #152` apart and the later
  // JumpThreading threads, as in the game. Read after the singleton or at each test, the first JumpThreading threads before GVN and GVN shares the address in x24 (314); both blocks as a helper
  // inlined twice also give 314 (measured).
  u32 characterType = param.unknown08;
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GF_OBJ_HANDLE *handle;
  if (characterType == unknown030_1) {
    u32 mountIndex = param.m_append.getMountIndex();
    handle = manager->getExistFixedObj(GfDataParty::getFixedHandleForWeapon(param.unknown20, param.unknown94, param.m_append.unknown80 ? mountIndex + 4 : mountIndex));
    if (handle != unknown020) {
      return handle;
    }
  }
  if (param.unknown08 == unknown030_1) {
    u32 mountIndex = param.m_append.getMountIndex();
    param.unknown28 = GfDataParty::getFixedHandleForWeapon(param.unknown20, param.unknown94, param.m_append.unknown80 ? mountIndex + 4 : mountIndex);
  }
  GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackWeapon(param);
  if (asset == unknown018) {
    return unknown020;
  }
  // The createGfObj and unknown001 block is written out as in createMap, createMapObj and the other creators of this file: a static helper holding it also gives 313 instructions (measured), so it
  // is not proven and takes no name (AGENTS.md).
  handle = manager->createGfObj(OBJECT_TYPE_PC_WEAPON, param);
  if (handle != unknown020) {
    unknown001(handle, asset, param);
  }
  GFATTACH attach = param.unknown1e4;
  u16 mountIndex = param.m_append.getMountIndex();
  if (handle != unknown020) {
    GFOBJ_INFO *info = GfObjManager::getObjInfo(handle);
    if (info != nullptr) {
      info->unknownb8[attach].unknown08 = mountIndex;
    }
  }
  manager->addHandle(handle);
  GfObjSetupWeapon *setup = GfObjSetup::createSetupParam(handle, param);
  if (isEventCharacter(param.unknown08) || param.unknown08 == unknown030_8) {
    setup->unknown70 = true;
  }
  GfAppendInfo *driverInfo = GfObjUtil::getAppendInfo(driver, param.unknown1e4);
  if (driverInfo != nullptr && driverInfo->unknown00[1].size() != 0 && !param.m_append.unknown80) {
    setup->unknown70 = true;
  }
  // The accessor of the driver ends before the accessor of the new object: the game's GfObjAcc takes the stack slot of the DataParamAcc (0x710058a1e8 and 0x710058a3e0 both sp+24, the blade accessor
  // at sp+0).
  {
    DataParamAcc driverAcc(driver);
    u32 driverId = driverAcc.getValidDriverId();
    if (driverId == 0) {
      driverId = param.unknown128;
    }
    u32 bladeId = param.unknown12c;
    if (bladeId == 0) {
      DataParamAcc bladeAcc(blade);
      bladeId = bladeAcc.getBlade(param.unknown94, false);
      if (bladeId == 0) {
        bladeId = driverAcc.getBlade(param.unknown94, false);
      }
    }
    GF_OBJ_HANDLE *owner = param.unknown38;
    if (owner == unknown020) {
      if (driver == unknown020) {
        GfAppendUtil::setupWeapon(
            param.unknown1e4, *GfObjUtil::getAppendInfo(handle, param.unknown1e4), param.m_bladeID, param.unknown128, bladeId, param.unknown08 >= unknown030_10 && param.unknown08 <= unknown030_13);
      } else {
        GfAppendUtil::setupPartyBlade(param.unknown1e4, handle, param.m_bladeID, driverId, bladeId);
      }
    } else {
      if (param.unknown08 >= unknown030_10 && param.unknown08 <= unknown030_13) {
        GfAppendUtil::setupActViewer(param.unknown1e4, handle, param.m_bladeID, driverId, bladeId);
      } else if (param.unknown08 == unknown030_1 || param.unknown08 == unknown030_8 || isEventCharacter(param.unknown08)) {
        if (GfObjUtil::getObjType(owner) == OBJECT_TYPE_PC && param.unknown08 == unknown030_1) {
          owner = GfGameParty::getHandleBlade(param.unknown20, param.unknown94);
        }
        DataParamAcc ownerAcc(owner);
        GfAppendUtil::setupPartyBlade(param.unknown1e4, handle, ownerAcc.getEquipWeapon(-1, false), driverId, bladeId);
      } else if (param.isEvent()) {
        if (bladeId == 0) {
          DataParamAcc ownerAcc(owner);
          bladeId = ownerAcc.getBlade(-1, false);
        }
        DataParamAcc bladeAcc(OBJECT_TYPE_BLADE, bladeId, GIMMICK_TYPE_UNKNOWN_0);
        GfAppendUtil::setupPartyBlade(param.unknown1e4, handle, bladeAcc.getEquipWeapon(-1, false), driverId, bladeId);
      } else if (param.unknown08 == unknown030_5) {
        if (param.unknown1e8) {
          GfAppendUtil::setupEnemyBladeWithNoDriver(param.unknown1e4, handle, param.unknown12c, owner);
        } else {
          GfObjAcc driverObjAcc(driver);
          GfAppendUtil::setupEnemyBlade(param.unknown1e4, handle, driverObjAcc.getEnArrangeId(), driver, blade);
        }
      }
      GfMountManager::addMountHandle(GfObjUtil::getMountHandle(param.unknown38, GFATTACH_UNKNOWN_0), handle);
      GfObjUtil::setOwner(handle, param.unknown30);
    }
  }
  GfObjUtil::addDebugName(handle);
  GfObjAcc acc(handle);
  acc.setFlag(8, param.unknown90);
  acc.setFlag(9, param.unknown91);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

// Inferred role: creates the objects of the weapon appends of the selected set of an append info, one per append, or only the right or left one (0x7100589b98, called twice by createDriverWeapon);
// original name unknown.
static void unknown005(GfAppendHandles *handles, GfInitParamWeapon &param, GfAppendInfo &info) {
  if (param.unknown1e0) {
    if (info.unknown002() != 0) {
      param.m_append = *info.unknown00[info.unknownb0][0];
      handles->getCurrentHandles()[0] = unknown004(param, param.m_GF_OBJ_HANDLE, param.unknown30);
    }
  } else if (param.unknown1e1) {
    if (info.unknown002() >= 2) {
      param.m_append = *info.unknown00[info.unknownb0][1];
      handles->getCurrentHandles()[1] = unknown004(param, param.m_GF_OBJ_HANDLE, param.unknown30);
    }
  } else {
    for (u32 i = 0; i < info.unknown002(); i++) {
      param.m_append = *info.unknown00[info.unknownb0][i];
      handles->getCurrentHandles()[i] = unknown004(param, param.m_GF_OBJ_HANDLE, param.unknown30);
    }
  }
}

// Inferred role: the blade of the weapon parameter, or the blade of the accessor's object in the parameter's slot when the parameter has none; original name unknown. Called from the three arms of
// createDriverWeapon (0x7100589850, 210 instructions; the three blocks written out also give 210 and make the gate report the repeat, so the helper form is the natural one, P4).
static u32 unknown012(const GfInitParamWeapon &param, const DataParamAcc &acc) {
  u32 blade = param.unknown12c;
  if (blade == 0) {
    blade = acc.getBlade(param.unknown94, false);
  }
  return blade;
}

GfAppendHandles *GfObjFactory::createDriverWeapon(GfInitParamWeapon &param) {
  GfAppendInfo localInfo;
  GfAppendInfo *info;
  if (param.m_GF_OBJ_HANDLE != unknown020) {
    DataParamAcc acc(param.m_GF_OBJ_HANDLE);
    u32 driver = acc.getValidDriverId();
    u32 blade = unknown012(param, acc);
    GfAppendUtil::setupPartyBlade(param.unknown1e4, param.unknown38, param.m_bladeID, driver, blade);
    info = GfObjUtil::getAppendInfo(param.unknown38, param.unknown1e4);
  } else if (param.unknown30 != unknown020) {
    DataParamAcc acc(param.unknown30);
    u32 blade = unknown012(param, acc);
    u32 driver;
    if (acc.getObjType() == OBJECT_TYPE_PC) {
      driver = acc.getValidDriverId();
      param.unknown128 = driver;
    } else {
      driver = param.unknown128;
    }
    GfAppendUtil::setupWeapon(param.unknown1e4, localInfo, param.m_bladeID, driver, blade, param.unknown08 >= unknown030_10 && param.unknown08 <= unknown030_13);
    info = &localInfo;
  } else {
    DataParamAcc acc(OBJECT_TYPE_PC, param.unknown128, GIMMICK_TYPE_UNKNOWN_0);
    u32 blade = unknown012(param, acc);
    GfAppendUtil::setupWeapon(param.unknown1e4, localInfo, param.m_bladeID, param.unknown128, blade, param.unknown08 >= unknown030_10 && param.unknown08 <= unknown030_13);
    info = &localInfo;
  }
  GfAppendHandles *handles = GfMountManager::getAppendHandles(param.unknown38, param.unknown1e4);
  bool isCreate = true;
  if (handles != nullptr) {
    for (u32 i = 0; i < 10; i++) {
      if (handles->getCurrentHandles()[i] != unknown020) {
        isCreate = false;
        break;
      }
    }
  } else {
    handles = &param.m_appendHandles;
  }
  if (isCreate) {
    bool isAlternate = info->unknownb0 != 0;
    info->unknownb0 = 1;
    handles->unknowna8 = true;
    unknown005(handles, param, *info);
    info->unknownb0 = 0;
    handles->unknowna8 = false;
    unknown005(handles, param, *info);
    info->unknownb0 = isAlternate;
    handles->unknowna8 = isAlternate;
  }
  return handles;
}

GfAppendHandles *GfObjFactory::createEnemyBladeWeapon(GfInitParamWeapon &param, u32 enArrange, GF_OBJ_HANDLE *owner, GF_OBJ_HANDLE *blade) {
  if (param.unknown1e8) {
    GfAppendUtil::setupEnemyBladeWithNoDriver(param.unknown1e4, param.unknown38, param.unknown12c, blade);
  } else {
    GfAppendUtil::setupEnemyBlade(param.unknown1e4, param.unknown38, enArrange, owner, blade);
  }
  GfAppendInfo *info = GfObjUtil::getAppendInfo(param.unknown38, param.unknown1e4);
  GfAppendInfo localInfo;
  if (info == nullptr) {
    info = &localInfo;
  }
  GfAppendHandles *handles = GfMountManager::getAppendHandles(param.unknown38, param.unknown1e4);
  bool isCreate = true;
  if (handles != nullptr) {
    for (u32 i = 0; i < 10; i++) {
      if (handles->getCurrentHandles()[i] != unknown020) {
        isCreate = false;
        break;
      }
    }
  } else {
    handles = &param.m_appendHandles;
  }
  if (isCreate) {
    for (u32 i = 0; i < info->unknown002(); i++) {
      param.m_append = *info->unknown00[info->unknownb0][i];
      GF_OBJ_HANDLE *created = unknown004(param, owner, blade);
      if (handles != nullptr) {
        handles->getCurrentHandles()[i] = created;
      }
    }
  }
  return handles;
}

static GF_MOUNT_HANDLE *const unknown011 = reinterpret_cast<GF_MOUNT_HANDLE *>(-1); // Inferred role: invalid mount handle; original name unknown.

// Inferred role: fills the weapon list of a driver parameter from the selected weapon, the blade set or every weapon type; original name unknown (0x7100585a44, 377 instructions; called by
// createDriver and rebuildAssetHandle).
static void unknown015(GfInitParamDriver &param) {
  param.unknown98.clear();
  if (param.unknown90 != 0) {
    u32 weaponType = GfBdatItem::get()->getPcWpnWpnType(param.unknown90);
    u32 blade = GfDataBlade::getBladeByWeaponType(weaponType, param.m_bladeID, true);
    param.unknown98.push_back(GfInitParamDriver::unknown031(-1, weaponType, GfDataBlade::getAttribute(blade), blade));
  } else if (param.unknown08 == unknown030_7 || param.unknown08 == unknown030_1) {
    DataParamAcc acc(OBJECT_TYPE_PC, param.m_bladeID, GIMMICK_TYPE_UNKNOWN_0);
    int slotNum = GfDataDriver::getMaxSetBladeNum(param.m_bladeID);
    for (int slot = 0; slot < slotNum; slot++) {
      u32 blade = acc.getBlade(slot, false);
      DataParamAcc bladeAcc(OBJECT_TYPE_BLADE, blade, GIMMICK_TYPE_UNKNOWN_0);
      if (bladeAcc.isValid()) {
        u32 weaponType = bladeAcc.getWeaponType(slot, false);
        param.unknown98.push_back(GfInitParamDriver::unknown031(slot, weaponType, GfDataBlade::getAttribute(blade), blade));
      }
    }
  } else if (param.isAllWeapon()) {
    if (param.unknown1a4 == 0) {
      param.unknown1a4 = GfDataDriver::getDefaultWpnType(param.m_bladeID);
    }
    for (u32 weaponType = 1; weaponType < 20; weaponType++) {
      u32 blade = GfDataBlade::getBladeByWeaponType(weaponType, param.m_bladeID, true);
      if (blade != 0) {
        mm::mtl::FixStr<128> anim;
        bool hasAnim = GfDataDriver::getDriverAddAnim(anim, param.m_bladeID, weaponType);
        if (!anim.empty() && hasAnim) {
          param.unknown98.push_back(GfInitParamDriver::unknown031(-1, weaponType, GfDataBlade::getAttribute(blade), blade));
        }
      }
    }
    if (param.m_bladeID == DRIVER_UNKNOWN_1) {
      param.unknown98.push_back(GfInitParamDriver::unknown031(-1, 1, GfDataBlade::getAttribute(BLADE_HIKARI), BLADE_HIKARI));
      param.unknown98.push_back(GfInitParamDriver::unknown031(-1, 1, GfDataBlade::getAttribute(BLADE_HOMURI), BLADE_HOMURI));
      param.unknown98.push_back(GfInitParamDriver::unknown031(-1, 3, GfDataBlade::getAttribute(BLADE_UNKNOWN_1072), BLADE_UNKNOWN_1072));
      param.unknown98.push_back(GfInitParamDriver::unknown031(-1, 1, GfDataBlade::getAttribute(BLADE_HOMURA), BLADE_HOMURA, BLADE_UNKNOWN_1011));
      param.unknown98.push_back(GfInitParamDriver::unknown031(-1, 2, GfDataBlade::getAttribute(BLADE_UNKNOWN_1011), BLADE_UNKNOWN_1011, BLADE_HOMURA));
    }
    if (param.m_bladeID == DRIVER_UNKNOWN_2 || param.m_bladeID == DRIVER_UNKNOWN_3 || param.m_bladeID == DRIVER_UNKNOWN_6) {
      param.unknown98.push_back(GfInitParamDriver::unknown031(-1, 3, GfDataBlade::getAttribute(BLADE_UNKNOWN_1072), BLADE_UNKNOWN_1072));
    }
  } else if (param.isEvent()) {
    u32 blade = param.unknown1ac;
    if (blade == 0) {
      blade = GfDataDriver::getBlade(param.m_bladeID, -1);
    }
    DataParamAcc bladeAcc(OBJECT_TYPE_BLADE, blade, GIMMICK_TYPE_UNKNOWN_0);
    if (bladeAcc.isValid()) {
      u32 weaponType = bladeAcc.getWeaponType(-1, false);
      param.unknown98.push_back(GfInitParamDriver::unknown031(-1, weaponType, GfDataBlade::getAttribute(blade), blade));
    }
  }
}

// Inferred role: sets up the append of a new driver object and selects its blade and weapon from the weapon list; original name unknown (0x7100586028, 127 instructions; called by createDriver
// and createUiWeapon).
static void unknown016(GfInitParamDriver &param, GF_OBJ_HANDLE *handle) {
  DataParamAcc acc(handle);
  if (param.isAllWeapon()) {
    u32 weapon = param.unknown90;
    if (weapon == 0) {
      u32 weaponType = param.unknown1a4;
      if (weaponType == 0) {
        weaponType = GfDataBlade::getBladeWpnType(acc.getBlade(-1, false));
        if (weaponType == 0) {
          if (param.unknown98.size() != 0) {
            GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
            setup->unknown58 = param.unknown98.front().unknown04;
            weaponType = param.unknown98.front().unknown01;
          }
        }
      }
      GfBdatItem *item = GfBdatItem::get();
      for (u32 id = item->getPcWpnStart(); id < item->getPcWpnEnd(); id++) {
        if (weaponType == item->getPcWpnWpnType(id)) {
          weapon = id;
          param.unknown90 = id;
          break;
        }
      }
    }
    GfAppendUtil::setupActViewer(GFATTACH_UNKNOWN_0, handle, weapon, acc.getValidDriverId(), param.unknown98.front().unknown04);
  } else if (param.unknown08 == unknown030_7 || param.unknown08 == unknown030_1) {
    u32 weapon = acc.getEquipWeapon(-1, false);
    GfAppendUtil::setupPartyBlade(GFATTACH_UNKNOWN_0, handle, weapon, acc.getValidDriverId(), acc.getBlade(-1, false));
    if (!param.unknown1a2) {
      GfAppendUtil::setupExtraModel(handle, handle);
    }
  } else if (param.isEvent()) {
    if (!param.unknown1a2) {
      GfAppendUtil::setupExtraModel(handle, handle);
    }
  }
}

// Inferred role: gives a driver the blade and weapon of a weapon of the act viewer and creates it; original name unknown (0x7100586224, 164 instructions; called by createDriver and
// createActViewerWeapon).
static void unknown017(GF_OBJ_HANDLE *handle, u32 weapon) {
  GfObjSetupDriver *setup = GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
  u32 weaponType = GfBdatItem::get()->getPcWpnWpnType(weapon);
  u32 blade = 0;
  if (weapon != 0) {
    GfBdatItem *item = GfBdatItem::get();
    GfBdatChrBl *chrBl = GfBdatChrBl::get();
    u32 bladeWeaponType = item->getPcWpnWpnType(weapon);
    for (u32 id = chrBl->getChrBlStart(); id < chrBl->getChrBlEnd(); id++) {
      if (chrBl->getChrBlWeaponType(id) == bladeWeaponType) {
        blade = id;
        break;
      }
    }
  }
  for (u32 i = 0; i < setup->m_initParamDriver.unknown98.size(); i++) {
    if (setup->m_initParamDriver.unknown98[i].unknown01 == weaponType) {
      blade = setup->m_initParamDriver.unknown98[i].unknown04;
    }
  }
  if (blade != 0 && setup->unknown54) {
    setup->unknown58 = blade;
  }
  if (GfObjUtil::getMountHandle(handle, GFATTACH_UNKNOWN_0) == unknown011) {
    GF_MOUNT_HANDLE *mount = GfMountManager::createMount(handle, handle, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_2);
    GfMountManager::addMountHandle(mount, handle);
  }
  GfInitParamWeapon param;
  param.unknown08 = unknown030_10;
  param.m_bladeID = weapon;
  param.unknown90 = false;
  param.unknown30 = handle;
  param.unknown38 = handle;
  GfObjFactory::createDriverWeapon(param);
}

// Inferred role: offsets of the party drivers and of their blades from the leader, one per party id; original names unknown.
static const mm::Vec3 unknown010[] = {mm::Vec3(0.0f, 0.0f, 0.0f), mm::Vec3(3.0f, 0.0f, -3.0f), mm::Vec3(-3.0f, 0.0f, -3.0f)};
static const mm::Vec3 unknown013[] = {mm::Vec3(1.0f, 0.0f, -1.0f), mm::Vec3(1.0f, 0.0f, -1.0f), mm::Vec3(-1.0f, 0.0f, -1.0f)};

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: tells whether createBlade sets up the party append of a blade that is not held by an act viewer driver. User: GfObjFactory::createBlade (0x7100586858). Only this form gives the game's order
// of the tests (event range, 8, event bits).
static bool isPartyBladeEvent(const GfInitParam &param) {
  if (param.isEvent()) {
    return true;
  }
  return param.unknown08 == unknown030_8;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: sets up the append of a new blade object. User: GfObjFactory::createBlade (0x7100586858), which loads the driver before the first accessor.
static void setupBladeAppend(GfInitParamBlade &param, GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *driver) {
  DataParamAcc bladeAcc(handle);
  DataParamAcc ownerAcc(driver);
  u32 bladeId = bladeAcc.isValid() ? bladeAcc.getBdatId() : 0;
  u32 driverId = ownerAcc.isValid() && ownerAcc.getObjType() == OBJECT_TYPE_PC ? ownerAcc.getBdatId() : 0;
  if (param.unknown08 >= unknown030_10 && param.unknown08 <= unknown030_13) {
    if (param.unknown94 == 0) {
      param.unknown94 = bladeAcc.getEquipWeapon(-1, false);
    }
    GfAppendUtil::setupActViewer(static_cast<GFATTACH>(param.unknowna0), handle, param.unknown94, driverId, bladeId);
  } else if (param.unknown08 == unknown030_1 || isPartyBladeEvent(param)) {
    GfAppendUtil::setupPartyBlade(static_cast<GFATTACH>(param.unknowna0), handle, bladeAcc.getEquipWeapon(-1, false), driverId, bladeId);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the weapon of a trinity blade. User: createBladeWeapons, which looks the set up before the weapon parameter is constructed.
static void createTrinityBladeWeapon(GfInitParamBlade &param, GF_OBJ_HANDLE *handle, GF_OBJ_HANDLE *owner, const DataParamAcc &bladeAcc, int setId) {
  GfInitParamWeapon weaponParam;
  weaponParam.unknown007(param.unknown20, bladeAcc.getEquipWeapon(-1, false), setId, handle, owner);
  weaponParam.unknown50 = param.unknown50;
  GfObjFactory::createDriverWeapon(weaponParam);
}

// Inferred helper: mounts the object on the attach point of the owner when nothing is mounted there; original name unknown.
static void unknown014(GF_OBJ_HANDLE *owner, GF_OBJ_HANDLE *handle, GFATTACH attach, OPTMNT option) {
  if (GfObjUtil::getMountHandle(owner, attach) == unknown011) {
    GF_MOUNT_HANDLE *mount = GfMountManager::createMount(owner, handle, attach, option);
    GfMountManager::addMountHandle(mount, handle);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the weapon of a blade. User: GfObjFactory::createBlade (0x7100586858). Written in createBlade, the accessors and the weapon parameters take other frame slots.
static void createBladeWeapons(GfInitParamBlade &param, GF_OBJ_HANDLE *handle) {
  if (GfObjUtil::isTrinityBlade(handle)) {
    GF_OBJ_HANDLE *owner = param.unknown38;
    unknown014(owner, handle, GFATTACH_UNKNOWN_3, OPTMNT_UNKNOWN_1);
    DataParamAcc bladeAcc(handle);
    DataParamAcc ownerAcc(owner);
    createTrinityBladeWeapon(param,
                             handle,
                             owner,
                             bladeAcc,
                             GfDataDriver::getSetIdByBlade(ownerAcc.isValid() && ownerAcc.getObjType() == OBJECT_TYPE_PC ? ownerAcc.getBdatId() : 0, bladeAcc.isValid() ? bladeAcc.getBdatId() : 0));
  } else if (param.unknown94 != 0) {
    u32 weapon = param.unknown94;
    if (param.unknown08 >= unknown030_10 && param.unknown08 <= unknown030_13) {
      unknown014(handle, handle, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_3);
      DataParamAcc acc(handle);
      GfDataBlade::setBladeWeapon(acc.isValid() ? acc.getBdatId() : 0, weapon);
      GfInitParamWeapon weaponParam;
      weaponParam.unknown08 = unknown030_10;
      weaponParam.m_bladeID = weapon;
      weaponParam.unknown90 = false;
      weaponParam.unknown30 = handle;
      weaponParam.unknown38 = handle;
      GfObjFactory::createDriverWeapon(weaponParam);
    } else {
      unknown014(handle, handle, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_1);
      DataParamAcc acc(handle);
      GfDataBlade::setBladeWeapon(acc.isValid() ? acc.getBdatId() : 0, weapon);
      GfInitParamWeapon weaponParam;
      weaponParam.setupForEventBlade(weapon, handle);
      GfObjFactory::createDriverWeapon(weaponParam);
    }
  }
}

GF_OBJ_HANDLE *GfObjFactory::createBlade(GfInitParamBlade &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  if (param.getBladeID() == 0) {
    return unknown020;
  }
  GF_OBJ_HANDLE *handle;
  bool isExisting = false;
  if (param.unknown08 == unknown030_1) {
    param.unknown28 = GfDataParty::getFixedHandleForBlade(param.unknown20, param.unknown98);
    if (GfGameParty::getHandleBlade(param.unknown20, param.unknown98) != unknown020) {
      handle = GfGameParty::getHandleBlade(param.unknown20, -1);
      isExisting = true;
    }
  }
  if (!isExisting) {
    if (param.unknown08 == unknown030_1) {
      param.unknown009(mm::Vec3::zero, unknown010[param.unknown20] + unknown013[param.unknown20]);
    }
    GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackBlade(param);
    if (asset == unknown018) {
      return unknown020;
    }
    handle = unknown058(manager, OBJECT_TYPE_BLADE, asset, param);
    GfObjSetupBlade *setup = GfObjSetup::createSetupParam(handle, param);
    setSkelType(GfDataBlade::getRace(param.m_bladeID), setup);
    GfObjUtil::addDebugName(handle);
    GfObjAcc acc(handle);
    if (!GfObjUtil::isTrinityBlade(handle)) {
      acc.setFlag(8, param.unknown90);
      acc.setFlag(9, param.unknown91);
      acc.setFlag(26, false);
    }
    setupBladeAppend(param, handle, param.unknown38);
    if (acc.testFlag(8) && !acc.testFlag(9)) {
      manager->createGfObjProperty(handle);
    }
  }
  createBladeWeapons(param, handle);
  if (param.unknown20 != 0xffffffff && !GfObjUtil::isTrinityBlade(handle)) {
    manager->setMultiBind(handle, 0xfffe, GfGameParty::getPartyMemberNum(), true);
  }
  if (!isExisting) {
    manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  }
  return handle;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: gives an event driver the weapon of its event blade. User: GfObjFactory::createDriver (0x7100584aa0). Written in createDriver, the accessor and the weapon parameter take other frame slots.
static void createEventDriverWeapon(GfInitParamDriver &param, GF_OBJ_HANDLE *handle) {
  u32 blade = param.unknown1ac;
  if (blade == 0) {
    blade = GfDataDriver::getBlade(param.m_bladeID, -1);
  }
  DataParamAcc bladeAcc(OBJECT_TYPE_BLADE, blade, GIMMICK_TYPE_UNKNOWN_0);
  if (GfObjUtil::getMountHandle(handle, GFATTACH_UNKNOWN_0) == unknown011) {
    GF_MOUNT_HANDLE *mount = GfMountManager::createMount(handle, handle, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_2);
    GfMountManager::addMountHandle(mount, handle);
  }
  if (bladeAcc.getEquipWeapon(-1, false) != 0) {
    GfInitParamWeapon weaponParam;
    weaponParam.unknown08 = unknown030_2;
    if (param.unknown08 == unknown030_3) {
      weaponParam.unknown08 = unknown030_3;
    }
    if (param.unknown08 >= unknown030_10 && param.unknown08 <= unknown030_13) {
      weaponParam.unknown08 = unknown030_11;
    }
    weaponParam.m_bladeID = bladeAcc.getEquipWeapon(-1, false);
    weaponParam.unknown40 = 9;
    weaponParam.unknown90 = false;
    weaponParam.unknown12c = blade;
    weaponParam.unknown30 = handle;
    weaponParam.unknown38 = handle;
    weaponParam.m_GF_OBJ_HANDLE = handle;
    if (param.unknown83) {
      weaponParam.unknown83 = true;
    }
    GfObjFactory::createDriverWeapon(weaponParam);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the blades of a party driver and their weapons. User: GfObjFactory::createDriver (0x7100584aa0). Written in createDriver it keeps the invalid handle in a register (1015 instructions
// against 1001).
static void createPartyBlades(GfInitParamDriver &param, GF_OBJ_HANDLE *handle) {
  DataParamAcc acc(handle);
  int slotNum = GfDataDriver::getMaxSetBladeNum(param.m_bladeID);
  for (int slot = 0; slot < slotNum; slot++) {
    GF_OBJ_HANDLE *oldBlade = GfGameParty::getHandleBlade(param.unknown20, slot);
    u32 bladeId = GfGameParty::getBladeBdatId(param.unknown20, slot);
    GF_OBJ_HANDLE *blade;
    {
      GfInitParamBlade bladeParam;
      bladeParam.setupForParty(param.unknown20, slot, bladeId, handle, slot == acc.getBladeSet(false));
      blade = GfObjFactory::createBlade(bladeParam);
    }
    if (blade == unknown020) {
      continue;
    }
    GF_MOUNT_HANDLE *mount = GfObjUtil::getMountHandle(blade, GFATTACH_UNKNOWN_0);
    if (mount == unknown011) {
      mount = GfMountManager::createMount(handle, blade, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_2);
      GfMountManager::addMountHandle(mount, blade);
    }
    if (slot == acc.getBladeSet(false)) {
      GfMountManager::removeMountHandle(handle, GFATTACH_UNKNOWN_0);
      GfMountManager::addMountHandle(mount, handle);
    }
    {
      DataParamAcc bladeAcc(blade);
      if (bladeAcc.getEquipWeapon(-1, false) == 0) {
        continue;
      }
      GfInitParamWeapon weaponParam;
      weaponParam.unknown003(param.unknown20, slot, bladeAcc.getEquipWeapon(-1, false), handle, blade, handle, slot == acc.getBladeSet(false));
      weaponParam.unknown84 = param.unknown84;
      if (param.unknown83) {
        weaponParam.unknown83 = true;
      }
      GfObjFactory::createDriverWeapon(weaponParam);
    }
    if (oldBlade != unknown020 && slot == acc.getBladeSet(false)) {
      GfGameObj::enterStayObject(blade);
      GfGameObj::enterStayObjectMount(blade, GFATTACH_UNKNOWN_0);
      GfGameObj::setupEnterGameObj(blade, 0.5f);
      GfGameObj::setupEnterGameObjMount(blade, GFATTACH_UNKNOWN_0, 0.5f);
      GfMountManager::setAlphaMount(blade, GFATTACH_UNKNOWN_0, 1.0f);
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the extra mount npc of a new driver. User: GfObjFactory::createDriver (0x7100584aa0). Written in createDriver it gives 1000 instructions against 1001.
static void createExtraMount(GfInitParamDriver &param, GF_OBJ_HANDLE *handle) {
  bool isJiji = GfGameManager::isInMetJIJI();
  GfObjAcc acc(handle);
  u32 extraRsc = GfDataDriver::getExtraMountNpcRsc(acc.getDriverId());
  if (extraRsc != 0) {
    GfAppendInfo *info = GfObjUtil::getAppendInfo(handle, GFATTACH_UNKNOWN_1);
    if (info->unknown00[info->unknownb0].size() != 0) {
      GF_MOUNT_HANDLE *mount = GfMountManager::createMount(handle, GFATTACH_UNKNOWN_1, OPTMNT_UNKNOWN_2);
      GfMountManager::addMountHandle(mount, handle);
      GfWeapon *weapon = GfMountManager::getAppendHandles(handle, GFATTACH_UNKNOWN_1);
      GfInitParamExtra extra;
      extra.unknown001(handle, extraRsc, GfDataDriver::getExtraMountBone(acc.getDriverId()));
      extra.unknown24 = param.unknown24;
      for (u32 i = 0; i < static_cast<u32>(info->unknown00[info->unknownb0].size()); i++) {
        extra.m_bladeID = info->unknown00[info->unknownb0][i]->getRscID();
        extra.m_append = *info->unknown00[info->unknownb0][i];
        extra.unknown50 = isJiji ? 1.0f : 0.0f;
        extra.unknown84 = param.unknown84;
        GF_OBJ_HANDLE *created = GfObjFactory::createExtraModel(extra);
        weapon->getCurrentHandles()[i] = created;
        GfMountManager::addMountHandle(mount, created);
      }
    }
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the belonging objects of a new driver. User: GfObjFactory::createDriver (0x7100584aa0). Written in createDriver it gives 1000 instructions against 1001.
static void createDriverBelonging(GfInitParamDriver &param, GF_OBJ_HANDLE *handle) {
  DataParamAcc acc(handle);
  if (acc.isValid() && acc.getObjType() == OBJECT_TYPE_PC && acc.getBdatId() == DRIVER_UNKNOWN_1) {
    GfAppendUtil::setupBelongingForDriver(handle, param);
    GfAppendInfo *info = GfObjUtil::getAppendInfo(handle, GFATTACH_UNKNOWN_2);
    if (info->unknown00[info->unknownb0].size() != 0) {
      GF_MOUNT_HANDLE *mount = GfMountManager::createMount(handle, GFATTACH_UNKNOWN_2, OPTMNT_UNKNOWN_2);
      GfMountManager::addMountHandle(mount, handle);
      GfWeapon *weapon = GfMountManager::getAppendHandles(handle, GFATTACH_UNKNOWN_2);
      GfInitParamBelonging belonging;
      belonging.unknown118 = 1;
      belonging.unknown11a = 0;
      belonging.unknown11c = 2;
      belonging.unknown11e = 0;
      belonging.m_initParamDriver = nullptr;
      belonging.unknown38 = handle;
      belonging.unknown120 = true;
      belonging.unknown130 = false;
      for (u32 i = 0; i < static_cast<u32>(info->unknown00[info->unknownb0].size()); i++) {
        belonging.m_bladeID = info->unknown00[info->unknownb0][i]->getRscID();
        belonging.m_append = *info->unknown00[info->unknownb0][i];
        belonging.m_initParamDriver = &param;
        belonging.unknown24 = param.unknown24;
        belonging.unknown40 = param.unknown40 + 1;
        belonging.unknown84 = param.unknown84;
        GF_OBJ_HANDLE *created = GfObjFactory::createBelonging(belonging);
        weapon->getCurrentHandles()[i] = created;
        GfMountManager::addMountHandle(mount, created);
      }
    }
  }
}

GF_OBJ_HANDLE *GfObjFactory::createDriver(GfInitParamDriver &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  if (param.m_bladeID == 0) {
    return unknown020;
  }
  GF_OBJ_HANDLE *handle;
  bool isExisting = false;
  if (param.unknown08 == unknown030_1) {
    param.unknown28 = GfDataParty::getFixedHandleForDriver(param.unknown20);
    if (GfGameParty::getHandleDriver(param.unknown20) != unknown020) {
      isExisting = true;
    } else if (param.unknown08 == unknown030_1) {
      param.unknown009(mm::Vec3::zero, unknown010[param.unknown20]);
    }
  }
  if (!isExisting) {
    unknown015(param);
    GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackDriver(param);
    if (asset == unknown018) {
      return unknown020;
    }
    handle = unknown058(manager, OBJECT_TYPE_PC, asset, param);
    GfObjSetupDriver *setup = GfObjSetup::createSetupParam(handle, param);
    setSkelType(GfDataDriver::getRace(param.m_bladeID), setup);
    if (param.unknown08 == unknown030_1) {
      DataParamAcc acc(handle);
      u32 hp = acc.getHpMax(false) * param.unknown1a8;
      GfGameParty::createPartyStatusProperty(param.unknown20, acc.getHpMax(false), hp);
    }
    GfObjUtil::addDebugName(handle);
    unknown016(param, handle);
  } else {
    handle = GfGameParty::getHandleDriver(param.unknown20);
  }
  if (param.unknown08 == unknown030_1) {
    createPartyBlades(param, handle);
  } else if (param.unknown08 >= unknown030_10 && param.unknown08 <= unknown030_13 && !param.isEvent()) {
    unknown017(handle, param.unknown90);
  } else if (param.unknown08 == unknown030_7) {
    mm::mtl::dynamicCast<GfObjSetupDriver>(GfObjManager::getObjInfo(handle)->unknown30)->unknown6e = true;
    DataParamAcc acc(handle);
    u32 weapon = acc.getEquipWeapon(-1, false);
    if (acc.getBlade(-1, false) != 0) {
      GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
      if (GfObjUtil::getMountHandle(handle, GFATTACH_UNKNOWN_0) == unknown011) {
        GF_MOUNT_HANDLE *mount = GfMountManager::createMount(handle, handle, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_1);
        GfMountManager::addMountHandle(mount, handle);
      }
      GfInitParamWeapon weaponParam;
      weaponParam.unknown006(unknown030_7, weapon, setup->unknown18, handle);
      createDriverWeapon(weaponParam);
    }
  } else if (isEventCharacter(param.unknown08)) {
    createUiWeapon(handle, 0);
  } else if (param.isEvent()) {
    createEventDriverWeapon(param, handle);
  }
  if (!isExisting && !param.unknown1a2) {
    createExtraMount(param, handle);
  }
  if (!isExisting && !param.isEvent()) {
    createDriverBelonging(param, handle);
  }
  if (param.unknown20 != 0xffffffff) {
    manager->setMultiBind(handle, 0xfffe, GfGameParty::getPartyMemberNum(), true);
  }
  if (!isExisting) {
    manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  }
  return handle;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: sets the blade of a driver object and creates the weapon of the blade for it. User: GfObjFactory::createUiWeapon (0x71005864b4), which the game inlines it into. Forms tried without it:
// the block written in createUiWeapon gives the frame order of the declarations (DataParamAcc, GfInitParamDriver, DataParamAcc, GfInitParamWeapon) where the game keeps the last two first.
static void setBladeWeapon(GF_OBJ_HANDLE *handle, u32 blade) {
  GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
  setup->unknown58 = blade;
  if (GfObjUtil::getMountHandle(handle, GFATTACH_UNKNOWN_0) == unknown011) {
    GF_MOUNT_HANDLE *mount = GfMountManager::createMount(handle, handle, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_1);
    GfMountManager::addMountHandle(mount, handle);
  }
  DataParamAcc acc(handle);
  u32 weapon = acc.getEquipWeapon(-1, false);
  GfInitParamWeapon param;
  param.unknown004(unknown030_6, weapon, setup->unknown18, handle);
  GfObjFactory::createDriverWeapon(param);
}

bool GfObjFactory::createUiWeapon(GF_OBJ_HANDLE *handle, u32 blade) {
  DataParamAcc acc(handle);
  if (acc.getObjType() != OBJECT_TYPE_PC) {
    return false;
  }
  if (GfObjUtil::getAppendInfo(handle, GFATTACH_UNKNOWN_0) == nullptr) {
    return false;
  }
  GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
  GfWeapon *weapons = GfMountManager::getAppendHandles(handle, GFATTACH_UNKNOWN_0);
  if (weapons != nullptr) {
    weapons->setAlpha(0.0f);
    weapons->destroy();
  }
  setup->unknown58 = 0;
  GfMountManager::getMountType(handle, GFATTACH_UNKNOWN_0);
  GfMountManager::resetMountType(handle, GFATTACH_UNKNOWN_0);
  GfMountManager::setMountType(handle, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_1);
  u32 weapon = acc.getEquipWeapon(-1, false);
  GfInitParamDriver driverParam;
  driverParam.unknown005(acc.getValidDriverId(), weapon);
  unknown016(driverParam, handle);
  if (blade != 0) {
    setBladeWeapon(handle, blade);
    GfComAsm *comAsm = GfObjUtil::getObj(handle)->getComponent<GfComAsm>();
    if (comAsm != nullptr) {
      comAsm->setVariable("V_weaponselect", static_cast<int>(acc.getWeaponType(-1, false)));
    }
  }
  return true;
}

bool GfObjFactory::createActViewerWeapon(GF_OBJ_HANDLE *handle, u32 weaponType) {
  if (weaponType == 0) {
    return false;
  }
  GfObjAcc acc(handle);
  if (acc.getType() != OBJECT_TYPE_PC) {
    return false;
  }
  if (GfObjUtil::getAppendInfo(handle, GFATTACH_UNKNOWN_0) == nullptr) {
    return false;
  }
  GfBdatItem *item = GfBdatItem::get();
  u32 weapon = 0;
  for (u32 id = item->getPcWpnStart(); id < item->getPcWpnEnd(); id++) {
    if (item->getPcWpnWpnType(id) == weaponType) {
      weapon = id;
      break;
    }
  }
  if (weapon == 0) {
    return false;
  }
  GfWeapon *weapons = GfMountManager::getAppendHandles(handle, GFATTACH_UNKNOWN_0);
  if (weapons != nullptr) {
    weapons->destroy();
  }
  OPTMNT mountType = GfMountManager::getMountType(handle, GFATTACH_UNKNOWN_0);
  GfMountManager::resetMountType(handle, GFATTACH_UNKNOWN_0);
  GfMountManager::setMountType(handle, GFATTACH_UNKNOWN_0, mountType);
  GfInitParamDriver driverParam;
  driverParam.unknown005(acc.getDriverId(), weapon);
  unknown016(driverParam, handle);
  unknown017(handle, weapon);
  return true;
}

void GfObjFactory::rebuildAssetHandle(GF_OBJ_HANDLE *handle) {
  GFOBJ_INFO *info = GfObjManager::getObjInfo(handle);
  if (info->m_GF_ASSET_HANDLE == unknown018) {
    return;
  }
  GfAssetManager::destroy(info->m_GF_ASSET_HANDLE);
  info->m_GF_ASSET_HANDLE = unknown018;
  switch (GfObjUtil::getObjType(handle)) {
  case OBJECT_TYPE_PC: {
    GfObjSetupDriver *setup = GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
    unknown015(setup->m_initParamDriver);
    GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackDriver(setup->m_initParamDriver);
    if (handle != unknown020) {
      unknown001(handle, asset, setup->m_initParamDriver);
    }
    break;
  }
  case OBJECT_TYPE_BLADE: {
    GfObjSetupBlade *setup = GfObjUtil::getObjSetup<GfObjSetupBlade>(handle);
    GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackBlade(setup->m_initParamBlade);
    if (handle != unknown020) {
      unknown001(handle, asset, setup->m_initParamBlade);
      u32 mountIndex = info->unknownb8[GFATTACH_UNKNOWN_0].unknown08;
      GFOBJ_INFO *newInfo = GfObjManager::getObjInfo(handle);
      if (newInfo != nullptr) {
        newInfo->unknownb8[GFATTACH_UNKNOWN_0].unknown08 = mountIndex;
      }
    }
    break;
  }
  case OBJECT_TYPE_PC_WEAPON: {
    GfObjSetupWeapon *setup = GfObjUtil::getObjSetup<GfObjSetupWeapon>(handle);
    GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackWeapon(setup->m_initParamWeapon);
    if (handle != unknown020) {
      unknown001(handle, asset, setup->m_initParamWeapon);
      u32 mountIndex = info->unknownb8[GFATTACH_UNKNOWN_0].unknown08;
      GFOBJ_INFO *newInfo = GfObjManager::getObjInfo(handle);
      if (newInfo != nullptr) {
        newInfo->unknownb8[GFATTACH_UNKNOWN_0].unknown08 = mountIndex;
      }
    }
    break;
  }
  }
}

GF_OBJ_HANDLE *GfObjFactory::createExtraModel(GfInitParamExtra &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackExtra(param);
  if (asset == unknown018) {
    return unknown020;
  }
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_EXTRA, param);
  if (handle != unknown020) {
    unknown001(handle, asset, param);
  }
  u16 mountIndex = param.m_append.getMountIndex();
  if (handle != unknown020) {
    GFOBJ_INFO *info = GfObjManager::getObjInfo(handle);
    if (info != nullptr) {
      info->unknownb8[GFATTACH_UNKNOWN_1].unknown08 = mountIndex;
    }
  }
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  GfAppendUtil::setupExtraModel(handle, param.unknown38);
  GfObjUtil::addDebugName(handle);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createBelonging(GfInitParamBelonging &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackBelonging(param);
  if (asset == unknown018) {
    return unknown020;
  }
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_OPTION, param);
  if (handle != unknown020) {
    unknown001(handle, asset, param);
  }
  u16 mountIndex = param.m_append.getMountIndex();
  if (handle != unknown020) {
    GFOBJ_INFO *info = GfObjManager::getObjInfo(handle);
    if (info != nullptr) {
      info->unknownb8[GFATTACH_UNKNOWN_2].unknown08 = mountIndex;
    }
  }
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  if (!param.unknown120) {
    GfAppendUtil::setupBelonging(handle, param.unknown118, param.unknown11a, param.unknown11c, param.unknown11e);
  } else {
    GfAppendUtil::setupBelongingForDriver(handle, *param.m_initParamDriver);
  }
  GfObjUtil::addDebugName(handle);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

GF_OBJ_HANDLE *GfObjFactory::createEnWeapon(GfInitParamEnWeapon &param) {
  GfObjManager *manager = GfObjManager::get();
  if (manager == nullptr) {
    return unknown020;
  }
  GF_ASSET_HANDLE *asset = GfAssetFactory::createAssetPackEnWeapon(param);
  if (asset == unknown018) {
    return unknown020;
  }
  GF_OBJ_HANDLE *handle = manager->createGfObj(OBJECT_TYPE_EN_WEAPON, param);
  if (handle != unknown020) {
    unknown001(handle, asset, param);
  }
  u16 mountIndex = param.m_append.getMountIndex();
  if (handle != unknown020) {
    GFOBJ_INFO *info = GfObjManager::getObjInfo(handle);
    if (info != nullptr) {
      info->unknownb8[GFATTACH_UNKNOWN_0].unknown08 = mountIndex;
    }
  }
  manager->addHandle(handle);
  GfObjSetup::createSetupParam(handle, param);
  if (param.isEvent() || (param.unknown08 >= unknown030_10 && param.unknown08 <= unknown030_13)) {
    GfAppendUtil::setupEventActEnemy(param.unknown130, handle, param.getEnArrangeID());
  } else {
    GfAppendUtil::setupEnemy(param.unknown130, handle, param.getEnArrangeID(), param.m_GF_OBJ_HANDLE);
  }
  GfObjUtil::addDebugName(handle);
  manager->callGfObjListener(IGfObjListener::OBJEVT_UNKNOWN_1, handle);
  return handle;
}

void addExtendPackingSoundTrigger(GF_ASSET_HANDLE *handle, GfFileIdx index, GfExtendPacking *packing) {
  if (packing != nullptr) {
    GfAssetResource *resource = GfAssetManager::getResource(handle, index, ASSET_TYPE_UNKNOWN_0);
    if (resource != nullptr) {
      arc::CArcData archive(resource->getAssetData());
      u32 count = archive.getFiles();
      for (u32 i = 0; i < count; i++) {
        fw::SoundResTriggerImporter::unknown001 *trigger = fw::SoundResTriggerImporter::importBinary(archive.getFileAdr(i));
        if (trigger != nullptr) {
          packing->unknown20.push(trigger);
        }
      }
    }
  }
}

bool getSlopeIKLimit(GfObj *obj, f32 *pitch, f32 *roll) {
  u32 type = GfObjUtil::getObjType(obj->unknown001());
  if (type == OBJECT_TYPE_PC) {
    GfObjSetup *setup = GfObjUtil::getObjSetup(obj->unknown001());
    GfBdatChrDr *bdat = GfBdatChrDr::get();
    u32 driver = setup->unknown10;
    u8 pitchLimit = bdat->getChrDrRotateLimitPitch(driver);
    u8 rollLimit = bdat->getChrDrRotateLimitRoll(driver);
    *pitch = pitchLimit * mm::DEG_TO_RAD;
    *roll = rollLimit * mm::DEG_TO_RAD;
    return true;
  }
  if (type == OBJECT_TYPE_BLADE) {
    GfObjSetup *setup = GfObjUtil::getObjSetup(obj->unknown001());
    GfBdatChrBl *bdat = GfBdatChrBl::get();
    u32 blade = setup->unknown10;
    u8 pitchLimit = bdat->getChrBlRotateLimitPitch(blade);
    u8 rollLimit = bdat->getChrBlRotateLimitRoll(blade);
    *pitch = pitchLimit * mm::DEG_TO_RAD;
    *roll = rollLimit * mm::DEG_TO_RAD;
    return true;
  }
  return false;
}

static GfExtendPacking *unknown007(GF_ASSET_HANDLE *asset, const char *asmName, GfFileIdx skeletonIndex, const char *skeletonName, u32 fileNum, const GfFileIdx *files,
                                   const anm::Skeleton *retargetSkeleton) {
  // __LINE__ must be 2971 as in the original file: it is the line argument of the allocation.
#line 2971
  GfExtendPacking *packing = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) GfExtendPacking;
  GfAssetManager::setExtendResource(asset, 0, packing);
  arc::CArcData archives[4];
  for (u32 i = 0; i < fileNum; i++) {
    GfAssetResource *resource = GfAssetManager::getResource(asset, files[i], ASSET_TYPE_UNKNOWN_0);
    if (resource != nullptr) {
      archives[i] = arc::CArcData(resource->getAssetData());
    }
  }
  anm::Skeleton *skeleton = unknown009(asset, skeletonIndex, skeletonName);
  if (skeleton != nullptr && archives[0].unknown00 != nullptr) {
    anm::ResStateArray *states = anm::AsmImporter::import(archives[0].getFileAdr(asmName));
    if (states != nullptr) {
      fw::AnimResAsmResolver resolver(*getAllocator(ALLOCATOR_UNKNOWN_0));
      resolver.resolvePackFiles(*states, fileNum, archives);
      resolver.bindSkeleton(skeleton, retargetSkeleton);
      anm::Factory::createASMResource(*states, resolver, *getAllocator(ALLOCATOR_UNKNOWN_11), &packing->unknown10);
      return packing;
    }
  }
  return nullptr;
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: drops a weapon eab that is the appended one itself, and tells whether the eab of the weapon belongs to the appended one. User: unknown008 (0x710059ffe0). Written in unknown008, clang either
// keeps the second test of `resource` on the path without it or removes the test on both paths.
static bool filterWeaponEab(GfAssetResource *const &resource, GfAssetResource *&weapon) {
  if (resource != nullptr) {
    weapon = strcmp(resource->getAssetName(), weapon->getAssetName()) == 0 ? nullptr : weapon;
  }
  if (weapon != nullptr && resource != nullptr && (resource->getAssetName()[0xb] != weapon->getAssetName()[0xb] || resource->getAssetName()[0xc] != weapon->getAssetName()[0xc])) {
    return false;
  }
  return true;
}

static void unknown008(GF_OBJ_HANDLE *handle, GfExtendPacking *packing) {
  if (packing == nullptr) {
    return;
  }
  GfAssetResource *resource = GfObjUtil::getResourceEab(handle);
  fw::EffectResData::SetupInfo info;
  info.unknown00 = getAllocator(ALLOCATOR_UNKNOWN_0);
  if (resource != nullptr && resource->getAssetData() != nullptr && resource->getAssetSize() != 0) {
    fw::EffectResData::unknown004 table = {static_cast<fw::EffectAnnotationTbl *>(resource->getAssetData()), resource->getAssetSize()};
    info.unknown08.push_back(table);
  }
  mm::mtl::FixedVector<u32, 256> names;
  u32 weaponNum = GfObjUtil::getWeaponResourceEabNum(handle);
  for (u32 i = 0; i < weaponNum; i++) {
    GfAssetResource *weapon = GfObjUtil::getWeaponResourceEab(handle, i);
    if (weapon != nullptr) {
      u32 name = mm::mtl::hashStrCrc(weapon->getAssetName());
      if (mm::mtl::find(names.begin(), names.end(), name) == names.end()) {
        names.push_back(name);
        if (!filterWeaponEab(resource, weapon)) {
          continue;
        }
        if (weapon != nullptr && weapon->getAssetData() != nullptr && weapon->getAssetSize() != 0) {
          fw::EffectResData::unknown004 table = {static_cast<fw::EffectAnnotationTbl *>(weapon->getAssetData()), weapon->getAssetSize()};
          info.unknown08.push_back(table);
        }
      }
    }
  }
  if (!info.unknown08.empty()) {
    packing->unknown18 = fw::EffectResData::createEffectResData(info);
  }
}

static anm::Skeleton *unknown009(GF_ASSET_HANDLE *asset, GfFileIdx index, const char *name) {
  GfAssetResource *resource = GfAssetManager::getResource(asset, index, ASSET_TYPE_UNKNOWN_0);
  if (resource == nullptr) {
    return nullptr;
  }
  arc::CArcData archive(resource->getAssetData());
  if (name != nullptr && archive.unknown00 != nullptr) {
    void *data = archive.getFileAdr(name);
    if (data == nullptr) {
      return nullptr;
    }
    return anm::SkeletonImporter::import(data);
  }
  return anm::SkeletonImporter::import(resource->getAssetData());
}

static bool unknown045(GF_ASSET_HANDLE *asset, GfFileIdx modelIndex, GfFileIdx motionIndex, GfFileIdx unknownIndex, GfFileIdx asmIndex, GfFileIdx skeletonIndex, GfFileIdx retargetIndex) {
  bool result = false;
  if (GfAssetUtil::isRetargetLoad(asset)) {
    GfObjAcc acc(GfAssetManager::getObj(asset));
    GfAssetManager::getAssetPack(asset, skeletonIndex);
    GfAssetManager::getAssetPack(asset, unknownIndex);
  } else {
    GfAssetPack *asmPack = GfAssetManager::getAssetPack(asset, asmIndex);
    GfAssetManager::getAssetPack(asset, modelIndex);
    GfAssetPack *motionPack = GfAssetManager::getAssetPack(asset, motionIndex);
    GfAssetPack *retargetPack = GfAssetManager::getAssetPack(asset, retargetIndex);
    mm::mtl::FixStr<256> path;
    mm::mtl::FixStr<32> skeletonName;
    anm::ResStateArray *states = nullptr;
    {
      mm::mtl::FixStr<64> packName = util::getNoPathExtName(asmPack->m_assetType.getFileName(asmIndex).c_str());
      {
        mm::mtl::FixStr<64> asmName;
        asmName.format("%s.asm", packName.c_str());
        GfAssetResource *resource = GfAssetManager::getResource(asset, asmIndex, ASSET_TYPE_UNKNOWN_0);
        if (resource == nullptr) {
          return result;
        }
        arc::CArcData archive(resource->getAssetData());
        states = anm::AsmImporter::import(archive.getFileAdr(asmName.c_str()));
        if (states == nullptr || states->unknown48 == nullptr || strlen(states->unknown48) <= 2) {
          return result;
        }
      }
      skeletonName = states->unknown48;
      int dot = skeletonName.unknown004('.');
      if (dot != -1 && dot != 0) {
        skeletonName = skeletonName.substr(0, dot);
      }
    }
    path = GfAssetPath::getMdoModel();
    path += "xx/";
    path[path.length() - 3] = states->unknown48[0];
    path[path.length() - 2] = states->unknown48[1];
    path += skeletonName.c_str();
    GfAssetManager::getObj(asset);
    mm::mtl::FixStr<128> name;
    GfAssetFilesInfo info;
    info.m_GF_ASSET_HANDLE = asset;
    info.unknown08 = motionPack->getAssetType();
    info.unknown30 = name.c_str();
    name.format("%2d", info.unknown08);
    name += util::getNoPathExtName(path.c_str()).c_str();
    name += "Ret";
    GfAssetPack *pack = GfAssetManager::createAssetFiles(info);
    pack->m_assetType.addResource(skeletonIndex, (mm::mtl::FixStr<256>(path) += ".arc").c_str());
    GfAssetManager::getSlotMapping()->requestSlotLoad(asset, pack);
    pack->unknown258 = skeletonName.c_str();
    retargetPack->unknown258 = skeletonName.c_str();
    GfAssetUtil::setRetargetLoad(asset, true);
    return true;
  }
  return result;
}

static anm::Skeleton *unknown046(GF_ASSET_HANDLE *asset, GfFileIdx index) {
  GfAssetResource *resource = GfAssetManager::getResource(asset, index, ASSET_TYPE_UNKNOWN_0);
  if (resource == nullptr) {
    return nullptr;
  }
  GfAssetPack *pack = GfAssetManager::getAssetPack(asset, index);
  arc::CArcData archive(resource->getAssetData());
  mm::mtl::FixStr<32> skeletonName = pack->unknown258;
  mm::mtl::FixStr<32> fileName = skeletonName;
  fileName += ".skl";
  return anm::SkeletonImporter::import(archive.getFileAdr(fileName.c_str()));
}

// 0x71005a09f8. Inferred role: bind a model and restore its display flags; original name unknown.
static void unknown021(GF_OBJ_HANDLE *handle, GfFileIdx modelIndex, GfFileIdx skeletonIndex, const char *name, f32 scale, bool disableFade) {
  GfObjAcc acc(handle);
  GfComModel *model = acc.getObj()->getComponent<GfComModel>();
  GfComModel::SetupInfo info;
  info.unknown00 = modelIndex;
  info.m_skeleton = skeletonIndex >= 0 ? unknown009(acc.getAssetHandle(), skeletonIndex, name) : nullptr;
  info.m_GF_ASSET_HANDLE = acc.getAssetHandle();
  info.unknown14 = acc.getView();
  info.unknown24 = scale;
  info.unknown20 = disableFade;
  model->setup(info);
  if (acc.testFlag(22)) {
    acc.setRenderCameraFade(true);
  }
  if (acc.testFlag(23)) {
    acc.setEnableCollideModelClip(true);
  }
}

// 0x71005a0b34. Inferred role: initialize a single transform frame; original name unknown.
static void unknown022(GfObj *obj, const mm::Vec3 &position, const mm::Vec3 &rotation) {
  GfComTransform *transform = obj->getComponent<GfComTransform>();
  GfComTransform::SetupInfo info;
  info.frame_max = 1;
  info.unknown24 = false;
  info.unknown00 = position;
  // Ruling 8: the statements of mm::unknown005 written out here and in unknown025. Through that helper, or a sibling of it taking the rotation by value, this function costs 215 at the
  // inline threshold of 275: clang defers the callee, keeps this function small and inlines it at every call site, where the game calls it (written out: 310, 82 and 83 instructions as the
  // game).
  mm::Vec3 angle = rotation;
  f32 halfX = angle.x * 0.5f;
  f32 halfY = angle.y * 0.5f;
  f32 halfZ = angle.z * 0.5f;
  f32 sinX = sinf(halfX);
  f32 cosX = cosf(halfX);
  f32 sinY = sinf(halfY);
  f32 cosY = cosf(halfY);
  f32 sinZ = sinf(halfZ);
  f32 cosZ = cosf(halfZ);
  info.unknown10.x = sinX * cosY * cosZ - cosX * sinY * sinZ;
  info.unknown10.y = cosX * sinY * cosZ + sinX * cosY * sinZ;
  info.unknown10.z = cosX * cosY * sinZ - sinX * sinY * cosZ;
  info.unknown10.w = cosX * cosY * cosZ + sinX * sinY * sinZ;
  transform->setup(info);
}

// 0x71005a2efc. Inferred role: bind the object's effect resources; original name unknown.
static void unknown023(GfObj *obj, u32 type, f32 scale) {
  GfObjAcc acc(obj->unknownf8);
  GfComEffectCaster *caster = obj->getComponent<GfComEffectCaster>();
  if (caster != nullptr) {
    GfComEffectCaster::SetupInfo info;
    info.unknown08 = acc.getAssetHandle();
    info.unknown10 = caster->getLayer();
    info.unknown14 = acc.getView();
    info.unknown00 = type;
    info.unknown18 = scale;
    caster->setup(info);
  }
}

// 0x71005a2f9c. Inferred role: configure dynamics with the default force calculator; original name unknown.
static void unknown024(GfObj *obj, GfFileIdx index, const char *name, bool maxIterations) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(obj->unknown001());
  GfComDynamics *dynamics = obj->getComponent<GfComDynamics>();
  GfComDynamics::SetupInfo info = {nullptr, nullptr, {}, GfComDynamics::ITERATION_UNKNOWN_6};
  GfAssetResource *resource = GfAssetManager::getResource(asset, index, ASSET_TYPE_UNKNOWN_0);
  if (resource != nullptr) {
    void *data = resource->getAssetData();
    if (name != nullptr) {
      arc::CArcData archive(data);
      data = archive.getFileAdr(name);
    }
    info.resDynamics = skd::DynamicsImporter::import(data);
    if (maxIterations) {
      info.iterationCount = GfComDynamics::ITERATION_UNKNOWN_30;
    }
  }
  dynamics->setup(info);
}

// 0x71005a3318. Inferred role: set up the transform with a child frame; original name unknown.
static void unknown025(GfObj *obj, const mm::Vec3 &position, const mm::Vec3 &rotation) {
  GfComTransform *transform = obj->getComponent<GfComTransform>();
  GfComTransform::SetupInfo info;
  info.unknown00 = position;
  mm::Vec3 angle = rotation;
  f32 halfX = angle.x * 0.5f;
  f32 halfY = angle.y * 0.5f;
  f32 halfZ = angle.z * 0.5f;
  f32 sinX = sinf(halfX);
  f32 cosX = cosf(halfX);
  f32 sinY = sinf(halfY);
  f32 cosY = cosf(halfY);
  f32 sinZ = sinf(halfZ);
  f32 cosZ = cosf(halfZ);
  info.unknown10.x = sinX * cosY * cosZ - cosX * sinY * sinZ;
  info.unknown10.y = cosX * sinY * cosZ + sinX * cosY * sinZ;
  info.unknown10.z = cosX * cosY * sinZ - sinX * sinY * cosZ;
  info.unknown10.w = cosX * cosY * cosZ + sinX * sinY * sinZ;
  info.frame_max = 2;
  info.unknown24 = true;
  transform->setup(info);
}

// 0x71005a3464. Inferred role: bind the menu force calculator when dynamics are present; original name unknown.
static void unknown026(GfObj *obj, const char *name, const mm::mtl::IntrusivePtr<fw::ForceCalculator> &calculator) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(obj->unknown001());
  GfComDynamics *dynamics = obj->getComponent<GfComDynamics>();
  GfComDynamics::SetupInfo info = {nullptr, nullptr, {}, GfComDynamics::ITERATION_UNKNOWN_6};
  GfAssetResource *resource = GfAssetManager::getResource(asset, FILE_IDX_UNKNOWN_33, ASSET_TYPE_UNKNOWN_0);
  if (resource != nullptr) {
    void *data = resource->getAssetData();
    if (name != nullptr) {
      arc::CArcData archive(data);
      data = archive.getFileAdr(name);
    }
    info.resDynamics = skd::DynamicsImporter::import(data);
    info.forceCalculator = calculator;
  }
  dynamics->setup(info);
}

// 0x71005a35e0. Inferred role: initialize character collision; original name unknown.
static void unknown027(GfObj *obj, f32 height, f32 radius, int priority) {
  GfComCollider *collider = obj->getComponent<GfComCollider>();
  fw::unknown134 shape(height, radius);
  fw::ColiCharacterInfo info(fw::COLI_TYPE_UNKNOWN_1, priority, 3, &shape);
  info.unknown14 = 0x10000;
  collider->createColiCharacter(0, info, nullptr);
}

// 0x71005a3700. Inferred role: create the rotation solver for a posed model; original name unknown.
static void unknown028(GfObj *obj) {
  if (obj->getComponent<GfComModel>()->getPose() != nullptr) {
    GfComIK *ik = obj->getComponent<GfComIK>();
    DataParamAcc acc(obj->unknown001());
    ik->createBlowRotateIkSolver(acc.getRotateBone());
  }
}

// Inferred role: setup for an animation state in the first extension pack; original name unknown.
static void unknown029(GfObj *obj, const char *state, u8 frame, bool localSpace) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(obj->unknown001());
  GfComAsm::SetupInfo info;
  info.resAsm = nullptr;
  info.state = nullptr;
  info.startFrame = 0;
  info.isLocalSpace = true;
  GfExtendResource *resource = GfAssetManager::getExtentResource(asset, 0);
  if (resource != nullptr) {
    GfExtendPacking *packing = mm::mtl::dynamicCast<GfExtendPacking>(resource);
    if (packing != nullptr) {
      info.resAsm = packing->unknown10;
    }
  }
  info.state = state;
  info.startFrame = frame;
  info.isLocalSpace = localSpace;
  obj->getComponent<GfComAsm>()->setup(info);
}

// Inferred role: reset the saved transform for attached models; original name unknown.
static void unknown030(GF_OBJ_HANDLE *handle, GfObj *obj) {
  GFOBJ_INFO *info = GfObjManager::getObjInfo(handle);
  info->unknown50 = mm::Vec3::zero;
  info->unknown60 = mm::Quat::identity;
  unknown022(obj, mm::Vec3::zero, mm::Vec3::zero);
}

// Inferred role: bind an attachment skeleton from the model's archive; original name unknown.
static void unknown032(GF_OBJ_HANDLE *handle, GF_ASSET_HANDLE *asset) {
  if (GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_0)) {
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".skl";
    unknown021(handle, FILE_IDX_UNKNOWN_0, FILE_IDX_UNKNOWN_1, name.c_str(), 1.0f, false);
  }
}

// 0x710059a490. Inferred role: normal PC attachment setup; original name unknown.
static void unknown033(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
  obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
  obj->registComponentLocal(GfComBehaviorWeapon::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorWeapon>());
  obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
  if (!GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_2)) {
    mm::mtl::FixStr<256> message;
    message.format("武器モーションファイル[%s]が存在しません", GfAssetManager::getAssetPack(asset, FILE_IDX_UNKNOWN_2)->m_assetType.getFileName(FILE_IDX_UNKNOWN_2).c_str());
  }
  GfObjSetupWeapon *setup = GfObjUtil::getObjSetup<GfObjSetupWeapon>(handle);
  unknown030(handle, obj);
  unknown032(handle, asset);
  if (GfObjUtil::isExistAsm(handle)) {
    GF_OBJ_HANDLE *owner = GfGameUtil::getWeaponOwner(handle);
    bool battle = true;
    if (!setup->unknown70) {
      GfObjAcc acc(owner);
      battle = acc.isBattle();
      if (acc.getType() == OBJECT_TYPE_BLADE) {
        battle = true;
      }
    }
    mm::mtl::FixStr<32> state;
    GfGameUtil::makeWeaponStateIdle(state, owner, battle);
    unknown029(obj, state.c_str(), 0, true);
  }
  GfComProperty *property = obj->getComponent<GfComProperty>();
  GfObjAcc acc(handle);
  property->unknown011(setup->unknown60);
  acc.setAlphaNormal(setup->unknown50);
  unknown023(obj, 3, setup->unknown40);
  obj->getComponent<GfComSound>()->setup();
  GfObjUtil::createVolumeFade(handle);
}

// Inferred role: binds the model of a map object; original name unknown.
static void unknown036(GF_OBJ_HANDLE *handle, GfObj *obj) {
  if (obj->getComponent<GfComModel>() == nullptr) {
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  }
  GfObjUtil::getAssetHandle(handle);
  GfObjUtil::getObjSetup<GfObjSetupMap>(handle);
  if (obj->getComponent<GfComModel>() != nullptr) {
    unknown021(handle, FILE_IDX_UNKNOWN_0, FILE_IDX_UNKNOWN_FFFFFFFF, nullptr, 1.0f, false);
  }
}

// Inferred role: binds the model of a map object without its own model; original name unknown.
static void unknown037(GF_OBJ_HANDLE *handle, GfObj *obj) {
  if (obj->getComponent<GfComModel>() == nullptr) {
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  }
  GfObjUtil::getAssetHandle(handle);
  GfObjUtil::getObjSetup<GfObjSetupMap>(handle);
  GfObjAcc map(handle);
  GfComModel *model = map.getObj()->getComponent<GfComModel>();
  GfComModel::SetupInfo info;
  info.unknown00 = FILE_IDX_UNKNOWN_0;
  info.m_GF_ASSET_HANDLE = map.getAssetHandle();
  info.unknown14 = map.getView();
  info.unknown21 = true;
  model->setup(info);
}

// Inferred role: starts the idle state of an event animation; original name unknown.
static void unknown038(GfObj *obj, const char *state, bool isLocalSpace) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(obj->unknown001());
  GfComEvtAnim *anim = obj->getComponent<GfComEvtAnim>();
  GfExtendResource *resource = GfAssetManager::getExtentResource(asset, 0);
  if (resource != nullptr) {
    GfExtendPacking *packing = mm::mtl::dynamicCast<GfExtendPacking>(resource);
    GfComEvtAnim::SetupInfo info;
    info.resAsm = packing->unknown10;
    info.state = state;
    info.isLocalSpace = isLocalSpace;
    anim->setup(info);
  }
}

// Inferred role: components of a mob that is an event character; original name unknown.
static void unknown043(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  GfObjSetupMob *mob = GfObjUtil::getObjSetup<GfObjSetupMob>(handle);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
  obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
  unknown022(obj, mob->unknown20, mob->unknown30);
  if (GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_6)) {
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".skl";
    unknown021(handle, FILE_IDX_UNKNOWN_6, static_cast<GfFileIdx>(7), name.c_str(), mob->unknown40, false);
  }
  if (GfAssetManager::isExist(asset, static_cast<GfFileIdx>(8))) {
    unknown029(obj, mob->unknown6c.c_str(), 1, true);
  }
  obj->getComponent<GfComProperty>()->unknown011(mob->unknown60);
  obj->getComponent<GfComSound>()->setup();
  mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
  name += ".skd";
  unknown024(obj, static_cast<GfFileIdx>(7), name.c_str(), false);
}

// Inferred role: name of the bone of a label, null without one; original name unknown.
static const char *unknown039(const anm::Skeleton *skeleton, u32 label, u16 id) {
  if (skeleton == nullptr) {
    return nullptr;
  }
  const anm::Skeleton::unknown004 *bone = skeleton->getBoneFromLabel(static_cast<anm::LabelType>(label), id);
  return bone != nullptr ? bone->unknown00 : nullptr;
}

static void unknown035(GfObj *obj, u32 type, bool isEvent, u32 flags) {
  GfComIK *ik = obj->getComponent<GfComIK>();
  GfComIK::SetupInfo info;
  ik->setup(info);
  GfComModel *model = obj->getComponent<GfComModel>();
  if (model->unknown30 == nullptr) {
    return;
  }

  const anm::Skeleton *skeleton = model->unknown30->unknown18;
  fw::ParamManager *manager = fw::ParamManager::get();
  switch (type) {
  case 0:
  case 9: {
    const char *spine = unknown039(skeleton, 14, 0);
    const char *spineEnd = unknown039(skeleton, 14, 1);
    if (!(flags & 2)) {
      fw::LookIkSolver *look = ik->createLookIK(0.5f, 0.5f);
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 23 : 2];
        fw::ParamAdapter adapter = list->unknown007(0);
        look->createSpineIK(adapter, spine, spineEnd);
      }
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 22 : 1];
        fw::ParamAdapter adapter = list->unknown007(0);
        look->createLookAtIK(adapter, unknown039(skeleton, 12, 0));
      }
    }
    if (!(flags & 1)) {
      fw::PlacementGroundSolver *ground = ik->createPlacementGroundIK(0.35f);
      const char *foot0 = unknown039(skeleton, 4, 0);
      const char *knee0 = unknown039(skeleton, 2, 0);
      const char *hip0 = unknown039(skeleton, 0, 0);
      const char *foot1 = unknown039(skeleton, 5, 0);
      const char *knee1 = unknown039(skeleton, 3, 0);
      const char *hip1 = unknown039(skeleton, 1, 0);
      mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[4];
      fw::ParamAdapter adapter = list->unknown007(type == 9);
      ground->createFootPlacementIK(fw::IK_FOOT_INDEX_UNKNOWN_0, adapter, foot0, knee0, hip0, false);
      ground->createFootPlacementIK(fw::IK_FOOT_INDEX_UNKNOWN_1, adapter, foot1, knee1, hip1, false);
    }
    if (!(flags & 4)) {
      mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[9];
      fw::ParamAdapter adapter = list->unknown007(0);
      ik->createSpineRotateIkSolver(adapter, spine, spineEnd);
    }
    break;
  }
  case 1: {
    if (!(flags & 2)) {
      fw::LookIkSolver *look = ik->createLookIK(0.5f, 0.5f);
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 23 : 2];
        fw::ParamAdapter adapter = list->unknown007(1);
        look->createSpineIK(adapter, unknown039(skeleton, 14, 0), nullptr);
      }
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 22 : 1];
        fw::ParamAdapter adapter = list->unknown007(1);
        look->createLookAtIK(adapter, unknown039(skeleton, 12, 0));
      }
    }
    if (!(flags & 1)) {
      f32 pitch = 1.5707964f;
      f32 roll = 1.5707964f;
      getSlopeIKLimit(obj, &pitch, &roll);
      ik->createSlopeGroundIK(pitch, roll);
    }
    break;
  }
  case 2: {
    mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[3];
    fw::ParamAdapter adapter = list->unknown007(0);
    ik->createSphericalCoordinatesIkSolver(adapter, "EX_gunA");
    break;
  }
  case 3:
    ik->createRotateBodyIK("JD_hip");
    break;
  case 4: {
    if (!(flags & 2)) {
      fw::LookIkSolver *look = ik->createLookIK(0.5f, 0.5f);
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 23 : 2];
        fw::ParamAdapter adapter = list->unknown007(2);
        look->createSpineIK(adapter, unknown039(skeleton, 13, 0), nullptr);
      }
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 22 : 1];
        fw::ParamAdapter adapter = list->unknown007(2);
        look->createLookAtIK(adapter, unknown039(skeleton, 12, 0));
      }
    }
    if (!(flags & 1)) {
      f32 pitch = 1.5707964f;
      f32 roll = 1.5707964f;
      getSlopeIKLimit(obj, &pitch, &roll);
      fw::SlopeGroundSolver *ground = ik->createSlopeGroundIK(pitch, roll);
      const char *foot0 = unknown039(skeleton, 4, 0);
      const char *knee0 = unknown039(skeleton, 2, 0);
      const char *hip0 = unknown039(skeleton, 0, 0);
      const char *foot1 = unknown039(skeleton, 5, 0);
      const char *knee1 = unknown039(skeleton, 3, 0);
      const char *hip1 = unknown039(skeleton, 1, 0);
      const char *foot2 = unknown039(skeleton, 4, 1);
      const char *knee2 = unknown039(skeleton, 2, 1);
      const char *hip2 = unknown039(skeleton, 0, 1);
      const char *foot3 = unknown039(skeleton, 5, 1);
      const char *knee3 = unknown039(skeleton, 3, 1);
      const char *hip3 = unknown039(skeleton, 1, 1);
      mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[4];
      fw::ParamAdapter adapter = list->unknown007(0);
      ground->createFootPlacementIK(fw::IK_FOOT_INDEX_UNKNOWN_0, adapter, foot0, knee0, hip0, true);
      ground->createFootPlacementIK(fw::IK_FOOT_INDEX_UNKNOWN_1, adapter, foot1, knee1, hip1, true);
      ground->createFootPlacementIK(fw::IK_FOOT_INDEX_UNKNOWN_2, adapter, foot2, knee2, hip2, false);
      ground->createFootPlacementIK(fw::IK_FOOT_INDEX_UNKNOWN_3, adapter, foot3, knee3, hip3, false);
    }
    break;
  }
  case 5: {
    if (!(flags & 2)) {
      fw::LookIkSolver *look = ik->createLookIK(0.5f, 0.5f);
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 23 : 2];
        fw::ParamAdapter adapter = list->unknown007(0);
        look->createSpineIK(adapter, unknown039(skeleton, 14, 0), unknown039(skeleton, 14, 1));
      }
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 22 : 1];
        fw::ParamAdapter adapter = list->unknown007(0);
        look->createLookAtIK(adapter, unknown039(skeleton, 12, 0));
      }
    }
    if (!(flags & 1)) {
      fw::PlacementGroundSolver *ground = ik->createPlacementGroundIK(0.15f);
      const char *foot0 = unknown039(skeleton, 4, 0);
      const char *knee0 = unknown039(skeleton, 2, 0);
      const char *hip0 = unknown039(skeleton, 0, 0);
      const char *foot1 = unknown039(skeleton, 5, 0);
      const char *knee1 = unknown039(skeleton, 3, 0);
      const char *hip1 = unknown039(skeleton, 1, 0);
      mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[4];
      fw::ParamAdapter adapter = list->unknown007(0);
      ground->createFootPlacementIK(fw::IK_FOOT_INDEX_UNKNOWN_0, adapter, foot0, knee0, hip0, true);
      ground->createFootPlacementIK(fw::IK_FOOT_INDEX_UNKNOWN_1, adapter, foot1, knee1, hip1, true);
    }
    break;
  }
  case 6:
    if (!(flags & 2)) {
      fw::LookIkSolver *look = ik->createLookIK(0.5f, 0.5f);
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 23 : 2];
        fw::ParamAdapter adapter = list->unknown007(0);
        look->createSpineIK(adapter, unknown039(skeleton, 14, 0), unknown039(skeleton, 14, 1));
      }
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 22 : 1];
        fw::ParamAdapter adapter = list->unknown007(0);
        look->createLookAtIK(adapter, unknown039(skeleton, 12, 0));
      }
    }
    if (!(flags & 1)) {
      f32 pitch = 1.5707964f;
      f32 roll = 1.5707964f;
      getSlopeIKLimit(obj, &pitch, &roll);
      ik->createSlopeGroundIK(pitch, roll);
    }
    break;
  case 7: {
    if (!(flags & 2)) {
      fw::LookIkSolver *look = ik->createLookIK(0.5f, 0.5f);
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 23 : 2];
        fw::ParamAdapter adapter = list->unknown007(0);
        look->createSpineIK(adapter, unknown039(skeleton, 14, 0), unknown039(skeleton, 14, 1));
      }
      {
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 22 : 1];
        fw::ParamAdapter adapter = list->unknown007(0);
        look->createLookAtIK(adapter, unknown039(skeleton, 12, 0));
      }
    }
    if (!(flags & 1)) {
      {
        f32 pitch = 1.5707964f;
        f32 roll = 1.5707964f;
        getSlopeIKLimit(obj, &pitch, &roll);
        ik->createSlopeGroundIK(pitch, roll);
      }
      fw::PlacementGroundSolver *ground = ik->createPlacementGroundIK(0.35f);
      const char *foot0 = unknown039(skeleton, 4, 0);
      const char *knee0 = unknown039(skeleton, 2, 0);
      const char *hip0 = unknown039(skeleton, 0, 0);
      const char *foot1 = unknown039(skeleton, 5, 0);
      const char *knee1 = unknown039(skeleton, 3, 0);
      const char *hip1 = unknown039(skeleton, 1, 0);
      mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[4];
      fw::ParamAdapter adapter = list->unknown007(0);
      ground->createFootPlacementIK(fw::IK_FOOT_INDEX_UNKNOWN_0, adapter, foot0, knee0, hip0, false);
      ground->createFootPlacementIK(fw::IK_FOOT_INDEX_UNKNOWN_1, adapter, foot1, knee1, hip1, false);
    }
    break;
  }
  case 8:
    if (!(flags & 1)) {
      f32 pitch = 1.5707964f;
      f32 roll = 1.5707964f;
      getSlopeIKLimit(obj, &pitch, &roll);
      ik->createSlopeGroundIK(pitch, roll);
    }
    break;
  case 10: {
    if (!(flags & 2)) {
      fw::LookIkSolver *look = ik->createLookIK(0.5f, 0.5f);
      mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[isEvent ? 22 : 1];
      fw::ParamAdapter adapter = list->unknown007(0);
      look->createLookAtIK(adapter, unknown039(skeleton, 12, 0));
    }
    if (!(flags & 1)) {
      fw::TwoCharaGroundSolver *ground = ik->createTwoCharaGroundIK(0.35f, unknown039(skeleton, 15, 1), unknown039(skeleton, 15, 2));
      if (ground != nullptr) {
        {
          const char *foot0 = unknown039(skeleton, 4, 0);
          const char *knee0 = unknown039(skeleton, 2, 0);
          const char *hip0 = unknown039(skeleton, 0, 0);
          const char *foot1 = unknown039(skeleton, 5, 0);
          const char *knee1 = unknown039(skeleton, 3, 0);
          const char *hip1 = unknown039(skeleton, 1, 0);
          mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[4];
          fw::ParamAdapter adapter = list->unknown007(0);
          ground->createFootPlacementIKMain(fw::IK_FOOT_INDEX_UNKNOWN_0, adapter, foot0, knee0, hip0, false);
          ground->createFootPlacementIKMain(fw::IK_FOOT_INDEX_UNKNOWN_1, adapter, foot1, knee1, hip1, false);
        }
        const char *foot2 = unknown039(skeleton, 4, 1);
        const char *knee2 = unknown039(skeleton, 2, 1);
        const char *hip2 = unknown039(skeleton, 0, 1);
        const char *foot3 = unknown039(skeleton, 5, 1);
        const char *knee3 = unknown039(skeleton, 3, 1);
        const char *hip3 = unknown039(skeleton, 1, 1);
        mm::mtl::IntrusivePtr<fw::ParamList> list = manager->unknown408[4];
        fw::ParamAdapter adapter = list->unknown007(0);
        ground->createFootPlacementIKSub(fw::IK_FOOT_INDEX_UNKNOWN_2, adapter, foot2, knee2, hip2, false);
        ground->createFootPlacementIKSub(fw::IK_FOOT_INDEX_UNKNOWN_3, adapter, foot3, knee3, hip3, false);
      }
    }
    break;
  }
  }

  if (isEvent) {
    switch (GfObjUtil::getEyeRotControl(obj->unknown001())) {
    case 1:
    case 2:
    case 6:
      if (model->unknown30->unknown18->getBoneID("FC_eye_L") != anm::Skeleton::INVALID_BONE) {
        ik->createRotateEyeIkSolver(6, "FC_eye_L");
      }
      if (model->unknown30->unknown18->getBoneID("FC_eye_R") != anm::Skeleton::INVALID_BONE) {
        ik->createRotateEyeIkSolver(7, "FC_eye_R");
      }
      break;
    case 3:
      if (model->unknown30->unknown18->getBoneID("FC_eye_L") != anm::Skeleton::INVALID_BONE) {
        ik->createTransEyeIkSolver(6, "FC_eye_L");
      }
      if (model->unknown30->unknown18->getBoneID("FC_eye_R") != anm::Skeleton::INVALID_BONE) {
        ik->createTransEyeIkSolver(7, "FC_eye_R");
      }
      break;
    case 4:
    case 7:
      if (model->unknown30->unknown18->getBoneID("EX_eye_L") != anm::Skeleton::INVALID_BONE) {
        ik->createRotateEyeIkSolver(6, "EX_eye_L");
      }
      if (model->unknown30->unknown18->getBoneID("EX_eye_R") != anm::Skeleton::INVALID_BONE) {
        ik->createRotateEyeIkSolver(7, "EX_eye_R");
      }
      break;
    case 5:
      if (model->unknown30->unknown18->getBoneID("EX_eye_L") != anm::Skeleton::INVALID_BONE) {
        ik->createTransEyeIkSolver(6, "EX_eye_L");
      }
      if (model->unknown30->unknown18->getBoneID("EX_eye_R") != anm::Skeleton::INVALID_BONE) {
        ik->createTransEyeIkSolver(7, "EX_eye_R");
      }
      break;
    }
  }
}

inline int getPlayerColiPriority(u32 index) {
  static const int PLAYER_PRIO[] = {300, 4, 3, 1, 2, 0};
  return PLAYER_PRIO[index];
}

// Inferred role: sets up the extra model parts and shows the crystal of the np100201 model; original name unknown.
static void unknown040(GF_OBJ_HANDLE *handle) {
  GfObjAcc acc(handle);
  acc.setupExtraParts();
  if (strstr(GfObjUtil::getModelBaseName(handle), "np100201") != nullptr) {
    GfGameUtil::dispMetsuCrystal(handle, GfGameUtil::isDispMetsuCrystal());
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_MAP. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createMapComponent(GF_OBJ_HANDLE *handle) {
  bool hasModel = mm::mtl::dynamicCast<GfObjSetupMap>(GfObjManager::getObjInfo(handle)->unknown30)->unknown74;
  GfObj *obj = GfObjUtil::getObj(handle);
  if (hasModel) {
    unknown036(handle, obj);
  } else {
    unknown037(handle, obj);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_MAP_LOD. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createMapLodComponent(GF_OBJ_HANDLE *handle) {
  GfObjSetupMapLodAnim *lod = GfObjUtil::getObjSetup<GfObjSetupMapLodAnim>(handle);
  GfObj *obj = GfObjUtil::getObj(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComBehaviorMapLodAnim::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorMapLodAnim>());
  unknown022(obj, lod->unknown20, lod->unknown30);
  obj->getComponent<GfComBehaviorMapLodAnim>();
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_FIELD_OBJ. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createFieldObjComponent(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  GfObjSetupFieldObj *field = GfObjUtil::getObjSetup<GfObjSetupFieldObj>(handle);
  unknown022(obj, field->unknown20, field->unknown30);
  if (GfAssetManager::isExist(GfObjUtil::getAssetHandle(handle), FILE_IDX_UNKNOWN_0)) {
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    unknown021(handle, FILE_IDX_UNKNOWN_0, FILE_IDX_UNKNOWN_FFFFFFFF, nullptr, 1.0f, false);
  } else {
    obj->registComponentLocal(GfComVisible::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComVisible>());
    GfComVisible::SetupInfo info;
    obj->getComponent<GfComVisible>()->setup(info);
  }
  obj->getComponent<GfComProperty>()->unknown011(field->unknown60);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_EVENT_OBJ. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createEventObjComponent(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComEvtAnim::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEvtAnim>());
  obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
  obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  GfObjSetupEventObj *event = GfObjUtil::getObjSetup<GfObjSetupEventObj>(handle);
  unknown022(obj, event->unknown20, event->unknown30);
  if (GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_0)) {
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    if (GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_1)) {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, FILE_IDX_UNKNOWN_0, FILE_IDX_UNKNOWN_1, name.c_str(), 1.0f, true);
    } else {
      unknown021(handle, FILE_IDX_UNKNOWN_0, FILE_IDX_UNKNOWN_FFFFFFFF, nullptr, 1.0f, false);
    }
  }
  unknown023(obj, 8, event->unknown40);
  obj->getComponent<GfComDynamics>();
  {
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".skd";
    unknown024(obj, FILE_IDX_UNKNOWN_1, name.c_str(), false);
  }
  obj->getComponent<GfComProperty>()->unknown011(event->unknown60);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_EN_WEAPON. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createEnWeaponComponent(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  GfAppend *append = GfObjUtil::getAppend(handle, GFATTACH_UNKNOWN_0);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
  obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
  obj->registComponentLocal(GfComBehaviorWeapon::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorWeapon>());
  obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
  GfObjSetupEnWeapon *attachment = GfObjUtil::getObjSetup<GfObjSetupEnWeapon>(handle);
  unknown030(handle, obj);
  if (GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_0)) {
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".skl";
    unknown021(handle, FILE_IDX_UNKNOWN_0, FILE_IDX_UNKNOWN_1, name.c_str(), append->unknown7c * attachment->unknown40, false);
  }
  if (GfObjUtil::isExistAsm(handle)) {
    mm::mtl::FixStr<32> state;
    GfGameUtil::makeWeaponStateIdle(state, GfObjUtil::getOwner(handle), false);
    unknown029(obj, state.c_str(), 0, true);
  }
  obj->getComponent<GfComProperty>()->unknown011(attachment->unknown60);
  unknown023(obj, 4, append->unknown7c);
  obj->getComponent<GfComSound>()->setup();
  {
    GfObjAcc acc(handle);
    acc.setAlphaNormal(attachment->unknown50);
  }
  GfObjUtil::createVolumeFade(handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_OPTION. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createOptionComponent(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  GfObjSetupBelonging *option = GfObjUtil::getObjSetup<GfObjSetupBelonging>(handle);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  unknown030(handle, obj);
  unknown032(handle, asset);
  obj->getComponent<GfComProperty>()->unknown011(option->unknown60);
  GfObjAcc owner(handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_EXTRA. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createExtraComponent(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  GfObjSetupExtra *extra = GfObjUtil::getObjSetup<GfObjSetupExtra>(handle);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
  obj->registComponentLocal(GfComBehaviorExtra::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorExtra>());
  unknown030(handle, obj);
  unknown032(handle, asset);
  if (GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_6)) {
    unknown029(obj, "S_schedule_00_00", 0, true);
  }
  obj->getComponent<GfComProperty>()->unknown011(extra->unknown60);
  obj->getComponent<GfComSound>()->setup();
  obj->getComponent<GfComBehaviorExtra>()->setup();
  {
    GfObjAcc acc(handle);
    acc.setAlphaNormal(extra->unknown50);
  }
}

// Inferred role: the named file of the archive of an asset resource, null without the resource; original name unknown.
static void *unknown060(GF_ASSET_HANDLE *asset, GfFileIdx index, const char *name) {
  GfAssetResource *resource = GfAssetManager::getResource(asset, index, ASSET_TYPE_UNKNOWN_0);
  if (resource == nullptr) {
    return nullptr;
  }
  arc::CArcData archive(resource->getAssetData());
  return archive.getFileAdr(name);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_GIMMICK. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createGimmickComponent(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  GfObjSetupGimmick *gimmick = GfObjUtil::getObjSetup<GfObjSetupGimmick>(handle);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  obj->unknown110 = gimmick->unknown6c;
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  GfAssetResource *model = GfAssetManager::getResource(asset, FILE_IDX_UNKNOWN_0, ASSET_TYPE_UNKNOWN_0);
  if (model != nullptr) {
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  } else {
    obj->registComponentLocal(GfComVisible::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComVisible>());
  }
  GfAssetResource *motion = GfAssetManager::getResource(asset, FILE_IDX_UNKNOWN_2, ASSET_TYPE_UNKNOWN_0);
  if (motion != nullptr) {
    obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
  }
  GfAssetResource *effect = GfAssetManager::getResource(asset, static_cast<GfFileIdx>(4), ASSET_TYPE_UNKNOWN_0);
  if (effect != nullptr) {
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
  }
  obj->registComponentLocal(GfComCollider::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComCollider>());
  obj->registComponentLocal(GfComBehaviorGmk::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorGmk>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
  unknown022(obj, gimmick->unknown20, gimmick->unknown30);
  if (model != nullptr) {
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".skl";
    unknown021(handle, FILE_IDX_UNKNOWN_0, FILE_IDX_UNKNOWN_1, name.c_str(), gimmick->unknown40, false);
  } else {
    GfComVisible::SetupInfo info;
    obj->getComponent<GfComVisible>()->setup(info);
  }
  if (motion != nullptr) {
    unknown029(obj, gimmick->unknown70.c_str(), 0, true);
  }
  if (model != nullptr && gimmick->unknowna0) {
    {
      GfComCollider::SetupInfo info;
      obj->getComponent<GfComCollider>()->setup(info);
    }
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".chcl";
    void *data = unknown060(asset, FILE_IDX_UNKNOWN_1, name.c_str());
    if (data != nullptr) {
      GfComCollider *collider = obj->getComponent<GfComCollider>();
      fw::unknown135 shape(fw::unknown031::TYPE_UNKNOWN_5, data);
      fw::ColiCharacterInfo coli;
      coli.unknown80 = &shape;
      coli.unknown04 = fw::COLI_TYPE_UNKNOWN_0;
      coli.unknown08 = 1000;
      coli.unknown0c = 2;
      coli.unknown18 = gimmick->unknown40;
      coli.unknown14 = 0x80000;
      collider->createColiMoveCharacter(0, coli, nullptr);
    }
  }
  GfComBehaviorGmk *behavior = obj->getComponent<GfComBehaviorGmk>();
  behavior->setup();
  if (gimmick->unknown50 == 0.0f) {
    behavior->setActivateCollison(false);
  }
  obj->getComponent<GfComProperty>()->unknown011(gimmick->unknown60);
  if (effect != nullptr) {
    unknown023(obj, 5, gimmick->unknown40);
  }
  obj->getComponent<GfComSound>()->setup();
  GfObjAcc objAcc(handle);
  objAcc.setCollisionChar(false);
  objAcc.setAlphaNormal(gimmick->unknown50);
  GfObjUtil::createVolumeFade(handle);
  unknown040(handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_NPC. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createNpcComponent(GF_OBJ_HANDLE *handle, GfObjSetup *setup) {
  if (setup->isEvent()) {
    GfObj *obj = GfObjUtil::getObj(handle);
    GfObjSetupNpc *npc = GfObjUtil::getObjSetup<GfObjSetupNpc>(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComEvtAnim::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEvtAnim>());
    if (obj->getComponent<GfComModel>() != nullptr && npc->unknown1c != unknown030_3) {
      obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
      obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
    }
    obj->registComponentLocal(GfComPropertyEvent::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComPropertyEvent>());
    obj->registComponentLocal(GfComBehaviorEvent::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorEvent>());
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
    obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
    unknown022(obj, npc->unknown20, npc->unknown30);
    if (GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_6)) {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, FILE_IDX_UNKNOWN_6, static_cast<GfFileIdx>(7), name.c_str(), npc->unknown40, true);
    }
    if (GfAssetManager::isExist(asset, static_cast<GfFileIdx>(14)) || GfAssetManager::isExist(asset, static_cast<GfFileIdx>(12))) {
      unknown038(obj, "S_idle", false);
    }
    if (obj->getComponent<GfComIK>() != nullptr) {
      unknown035(obj, npc->unknown68, true, 1);
    }
    obj->getComponent<GfComBehaviorEvent>()->setup();
    GfComProperty *property = obj->getComponent<GfComProperty>();
    property->unknown011(npc->unknown60);
    property->unknown012();
    unknown023(obj, 6, npc->unknown40);
    obj->getComponent<GfComSound>()->setup();
    if (obj->getComponent<GfComEnvSensor>() != nullptr) {
      GfComEnvSensor::SetupInfo info;
      info.unknown00 = 3;
      info.unknown04 = 0;
      info.unknown0c = false;
      info.unknown08 = 2;
      obj->getComponent<GfComEnvSensor>()->setup(info);
    }
    if (GfComWind *wind = obj->getComponent<GfComWind>()) {
      GfComWind::SetupInfo info;
      info.radius = 0.5f;
      info.group = 4;
      info.isFollowFrame = false;
      wind->setup(info);
    }
    if (obj->getComponent<GfComDynamics>() != nullptr) {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skd";
      unknown024(obj, static_cast<GfFileIdx>(7), name.c_str(), npc->unknown1c == unknown030_3);
    }
    GfObjAcc collAcc(handle);
    collAcc.setCollisionChar(false);
    unknown040(handle);
  } else if (!isEventCharacter(setup->unknown1c)) {
    GfObj *obj = GfObjUtil::getObj(handle);
    obj->unknown110 = OBJECT_TYPE_NPC;
    GfObjSetupNpc *npc = GfObjUtil::getObjSetup<GfObjSetupNpc>(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    bool hasModel = GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_6);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    if (hasModel) {
      obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    } else {
      obj->registComponentLocal(GfComVisible::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComVisible>());
    }
    obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
    if (hasModel) {
      obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
      obj->registComponentLocal(GfComCollider::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComCollider>());
      obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
      obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
    }
    obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
    obj->registComponentLocal(GfComBehaviorNpc::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorNpc>());
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    unknown022(obj, npc->unknown20, npc->unknown30);
    if (hasModel) {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, FILE_IDX_UNKNOWN_6, static_cast<GfFileIdx>(7), name.c_str(), npc->unknown40, false);
    } else {
      GfComVisible::SetupInfo info;
      obj->getComponent<GfComVisible>()->setup(info);
    }
    unknown029(obj, npc->unknown6c.c_str(), 0, false);
    if (hasModel) {
      {
        GfComCollider::SetupInfo info;
        GfComCollider *collider = obj->getComponent<GfComCollider>();
        collider->setup(info);
      }
      fw::ColiCharacterInfo coli;
      coli.unknown04 = fw::COLI_TYPE_UNKNOWN_0;
      coli.unknown14 = 0x40000;
      coli.unknown08 = 900;
      coli.unknown0c = 2;
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".chcl";
      void *data = unknown060(asset, static_cast<GfFileIdx>(7), name.c_str());
      fw::unknown135 shape(fw::unknown031::TYPE_UNKNOWN_5, data);
      coli.unknown80 = &shape;
      fw::unknown134 character(1.0f, 0.5f);
      bool isColi = data != nullptr;
      if (!isColi) {
        int collisionId = GfDataNpc::getCollisionId(npc->unknown10);
        if (collisionId != 0) {
          u8 *bdat = GfDataBdat::getFP(0x9e);
          character.unknown04 = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, "Height", collisionId, 2))) * 0.01f;
          character.unknown08 = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, "Radius", collisionId, 2))) * 0.01f;
          coli.unknown80 = &character;
          isColi = true;
        }
      }
      if (isColi) {
        GfComCollider *moveCollider = obj->getComponent<GfComCollider>();
        moveCollider->createColiMoveCharacter(0, coli, nullptr);
        fw::ColiObject *object = moveCollider->unknown001();
        if (object != nullptr) {
          object->unknowne0 = npc->unknown40;
        }
      }
    }
    obj->getComponent<GfComProperty>()->unknown011(npc->unknown60);
    if (hasModel) {
      unknown035(obj, npc->unknown68, false, 1);
    }
    obj->getComponent<GfComBehaviorNpc>()->setup();
    unknown023(obj, 6, npc->unknown40);
    obj->getComponent<GfComSound>()->setup();
    if (GfComWind *wind = obj->getComponent<GfComWind>()) {
      GfComWind::SetupInfo info;
      info.radius = 0.5f;
      info.group = 4;
      info.isFollowFrame = false;
      wind->setup(info);
    }
    if (obj->getComponent<GfComDynamics>() != nullptr) {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skd";
      unknown024(obj, static_cast<GfFileIdx>(7), name.c_str(), false);
    }
    GfObjAcc(handle).setCollisionChar(false);
    unknown040(handle);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_MOB. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createMobComponent(GF_OBJ_HANDLE *handle, GfObjSetup *setup) {
  if (setup->isEvent()) {
    GfObj *obj = GfObjUtil::getObj(handle);
    GfObjSetupMob *mob = GfObjUtil::getObjSetup<GfObjSetupMob>(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComEvtAnim::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEvtAnim>());
    obj->registComponentLocal(GfComPropertyEvent::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComPropertyEvent>());
    obj->registComponentLocal(GfComBehaviorEvent::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorEvent>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    if (mob->unknown1c != unknown030_3) {
      obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
    }
    obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
    obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
    unknown022(obj, mob->unknown20, mob->unknown30);
    {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, FILE_IDX_UNKNOWN_6, static_cast<GfFileIdx>(7), name.c_str(), mob->unknown40, true);
    }
    obj->getComponent<GfComModel>();
    unknown038(obj, mob->unknown6c.c_str(), false);
    obj->getComponent<GfComBehaviorEvent>()->setup();
    GfComPropertyEvent *property = obj->getComponent<GfComPropertyEvent>();
    {
      GfComPropertyEvent::SetupInfo info;
      property->setup(info);
    }
    property->unknown011(mob->unknown60);
    obj->getComponent<GfComSound>()->setup();
    if (obj->getComponent<GfComEnvSensor>() != nullptr) {
      GfComEnvSensor::SetupInfo info;
      info.unknown00 = 3;
      info.unknown04 = 0;
      info.unknown0c = false;
      info.unknown08 = 2;
      obj->getComponent<GfComEnvSensor>()->setup(info);
    }
    if (GfComWind *wind = obj->getComponent<GfComWind>()) {
      GfComWind::SetupInfo info;
      info.radius = 0.5f;
      info.group = 4;
      info.isFollowFrame = false;
      wind->setup(info);
    }
    if (obj->getComponent<GfComDynamics>() != nullptr) {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skd";
      unknown024(obj, static_cast<GfFileIdx>(7), name.c_str(), mob->unknown1c == unknown030_3);
    }
  } else if (!isEventCharacter(setup->unknown1c)) {
    GfObj *obj = GfObjUtil::getObj(handle);
    obj->unknown110 = 2;
    GfObjSetupMob *mob = GfObjUtil::getObjSetup<GfObjSetupMob>(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    bool hasModel = GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_6);
    if (hasModel) {
      obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
      obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
      obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
      obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
      obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
    } else {
      obj->registComponentLocal(GfComVisible::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComVisible>());
    }
    obj->registComponentLocal(GfComCollider::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComCollider>());
    obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
    obj->registComponentLocal(GfComBehaviorMob::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorMob>());
    GfAssetResource *effect = GfAssetManager::getResource(asset, static_cast<GfFileIdx>(10), ASSET_TYPE_UNKNOWN_0);
    if (effect != nullptr) {
      obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    }
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    if (mob->getFootStep() != 0) {
      obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
    }
    unknown022(obj, mob->unknown20, mob->unknown30);
    if (hasModel) {
      {
        mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
        name += ".skl";
        unknown021(handle, FILE_IDX_UNKNOWN_6, static_cast<GfFileIdx>(7), name.c_str(), mob->unknown40, false);
      }
      unknown029(obj, mob->unknown6c.c_str(), 1, false);
    } else {
      GfComVisible::SetupInfo info;
      obj->getComponent<GfComVisible>()->setup(info);
    }
    {
      GfComCollider::SetupInfo info;
      obj->getComponent<GfComCollider>()->setup(info);
    }
    {
      fw::ColiCharacterInfo coli;
      coli.unknown04 = fw::COLI_TYPE_UNKNOWN_0;
      coli.unknown14 = 0x40000;
      coli.unknown08 = 800;
      coli.unknown0c = 2;
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".chcl";
      void *data = unknown060(asset, static_cast<GfFileIdx>(7), name.c_str());
      fw::unknown135 shape(fw::unknown031::TYPE_UNKNOWN_5, data);
      coli.unknown80 = &shape;
      fw::unknown134 character(1.0f, 0.5f);
      bool isColi = data != nullptr;
      if (!isColi) {
        int collisionId = static_cast<u16>(Bdat::getValCheck(GfDataBdat::getFP(0x95), "CollisionId", mob->unknown10, 2));
        if (collisionId != 0) {
          u8 *bdat = GfDataBdat::getFP(0x9e);
          character.unknown04 = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, "Height", collisionId, 2))) * 0.01f;
          character.unknown08 = static_cast<f32>(static_cast<u16>(Bdat::getValCheck(bdat, "Radius", collisionId, 2))) * 0.01f;
          coli.unknown80 = &character;
          isColi = true;
        }
      }
      if (isColi) {
        GfComCollider *moveCollider = obj->getComponent<GfComCollider>();
        moveCollider->createColiMoveCharacter(0, coli, nullptr);
        fw::ColiObject *object = moveCollider->unknown001();
        if (object != nullptr) {
          object->unknowne0 = mob->unknown40;
        }
      }
    }
    obj->getComponent<GfComProperty>()->unknown011(mob->unknown60);
    if (hasModel) {
      unknown035(obj, mob->unknown68, false, 1);
    }
    obj->getComponent<GfComBehaviorMob>()->setup();
    if (effect != nullptr) {
      unknown023(obj, 7, mob->unknown40);
    }
    obj->getComponent<GfComSound>()->setup();
    if (obj->getComponent<GfComEnvSensor>() != nullptr) {
      GfComEnvSensor::SetupInfo info;
      info.unknown00 = 3;
      info.unknown04 = 0;
      info.unknown08 = 0;
      info.unknown0c = false;
      obj->getComponent<GfComEnvSensor>()->setup(info);
    }
    if (GfComWind *wind = obj->getComponent<GfComWind>()) {
      GfComWind::SetupInfo info;
      info.radius = 0.5f;
      info.group = 4;
      info.isFollowFrame = false;
      wind->setup(info);
    }
    if (obj->getComponent<GfComDynamics>() != nullptr) {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skd";
      unknown024(obj, static_cast<GfFileIdx>(7), name.c_str(), false);
    }
    GfObjAcc(handle).setCollisionChar(false);
  } else {
    unknown043(handle);
  }
  unknown040(handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of the unknown030_3 weapon. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createCrystalWeaponComponent(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  obj->registComponentLocal(GfComPackAnim::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComPackAnim>());
  obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
  GfObjSetupWeapon *weapon = GfObjUtil::getObjSetup<GfObjSetupWeapon>(handle);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  unknown022(obj, weapon->unknown20, weapon->unknown30);
  if (GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_0)) {
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".skl";
    unknown021(handle, FILE_IDX_UNKNOWN_0, FILE_IDX_UNKNOWN_1, name.c_str(), 1.0f, true);
  }
  if (GfComPackAnim *anim = obj->getComponent<GfComPackAnim>()) {
    GfAssetResource *resource = GfAssetManager::getResource(asset, static_cast<GfFileIdx>(4), ASSET_TYPE_UNKNOWN_0);
    if (resource != nullptr) {
      GfComPackAnim::SetupInfo info;
      if (GfAssetManager::getResource(asset, FILE_IDX_UNKNOWN_2, ASSET_TYPE_UNKNOWN_0) != nullptr) {
        info.unknown00.push_back(GfAssetManager::getResource(asset, FILE_IDX_UNKNOWN_2, ASSET_TYPE_UNKNOWN_0)->getAssetData());
      }
      info.unknown00.push_back(resource->getAssetData());
      {
        mm::mtl::FixStr<64> name = util::getNoPathExtName(resource->getAssetName());
        name.format("%s_normal", name.c_str());
        info.unknown48 = name.c_str();
      }
      anim->setup(info);
    }
  }
  obj->getComponent<GfComProperty>()->unknown011(weapon->unknown60);
  unknown023(obj, 3, weapon->unknown40);
  GfObjUtil::createVolumeFade(handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_PC_WEAPON. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createPcWeaponComponent(GF_OBJ_HANDLE *handle, GfObjSetup *setup) {
  if (setup->unknown1c >= unknown030_10 && setup->unknown1c <= unknown030_13) {
    unknown033(handle);
  } else if (isEventCharacter(setup->unknown1c)) {
    GfObj *obj = GfObjUtil::getObj(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
    obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
    if (!GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_2)) {
      mm::mtl::FixStr<256> message;
      message.format("武器モーションファイル[%s]が存在しません", GfAssetManager::getAssetPack(asset, FILE_IDX_UNKNOWN_2)->m_assetType.getFileName(FILE_IDX_UNKNOWN_2).c_str());
    }
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComBehaviorWeapon::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorWeapon>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    GfObjSetupWeapon *weapon = GfObjUtil::getObjSetup<GfObjSetupWeapon>(handle);
    unknown030(handle, obj);
    unknown032(handle, asset);
    if (GfObjUtil::isExistAsm(handle) && GfObjUtil::getOwner(handle) != unknown020) {
      mm::mtl::FixStr<32> state;
      GfGameUtil::makeWeaponStateIdle(state, GfObjUtil::getOwner(handle), weapon->unknown70);
      unknown029(obj, state.c_str(), 0, true);
    }
    GfComProperty *property = obj->getComponent<GfComProperty>();
    {
      GfObjAcc acc(handle);
    }
    property->unknown011(weapon->unknown60);
    unknown023(obj, 3, weapon->unknown40);
    obj->getComponent<GfComSound>()->setup();
    {
      GfObjAcc acc(handle);
      acc.setAlphaNormal(weapon->unknown50);
    }
    GfObjUtil::createVolumeFade(handle);
  } else if (setup->unknown1c == unknown030_3) {
    createCrystalWeaponComponent(handle);
  } else if (setup->isEvent()) {
    GfObj *obj = GfObjUtil::getObj(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
    obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    GfObjSetupWeapon *weapon = GfObjUtil::getObjSetup<GfObjSetupWeapon>(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    unknown022(obj, weapon->unknown20, weapon->unknown30);
    if (GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_0)) {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, FILE_IDX_UNKNOWN_0, FILE_IDX_UNKNOWN_1, name.c_str(), 1.0f, true);
    }
    if (GfObjUtil::isExistAsm(handle)) {
      mm::mtl::FixStr<32> state;
      GF_OBJ_HANDLE *owner = GfObjUtil::getOwner(handle);
      if (owner != unknown020) {
        GfGameUtil::makeWeaponStateIdle(state, owner, weapon->unknown70);
      } else {
        GfGameUtil::makeWeaponStateIdle(state, weapon->m_initParamWeapon.unknown128, weapon->unknown70);
      }
      unknown029(obj, state.c_str(), 0, true);
    }
    obj->getComponent<GfComProperty>()->unknown011(weapon->unknown60);
    unknown023(obj, 3, weapon->unknown40);
    obj->getComponent<GfComSound>()->setup();
    GfObjUtil::createVolumeFade(handle);
  } else {
    unknown033(handle);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_BLADE. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createBladeComponent(GF_OBJ_HANDLE *handle, GfObjSetup *setup) {
  DataParamAcc acc(handle);
  GfObjUtil::getProperty(handle)->unknown40 = acc.getName();
  if (setup->isEvent()) {
    GfObj *obj = GfObjUtil::getObj(handle);
    GfObjSetupBlade *blade = GfObjUtil::getObjSetup<GfObjSetupBlade>(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComEvtAnim::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEvtAnim>());
    if (blade->unknown1c != unknown030_3) {
      obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
    }
    obj->registComponentLocal(GfComPropertyEvent::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComPropertyEvent>());
    obj->registComponentLocal(GfComBehaviorEvent::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorEvent>());
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
    obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    if (blade->unknown1c != unknown030_3) {
      obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
    }
    unknown022(obj, blade->unknown20, blade->unknown30);
    {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, static_cast<GfFileIdx>(0x1e), static_cast<GfFileIdx>(0x21), name.c_str(), blade->unknown40, true);
    }
    // The game calls it and drops the result (0x7100593850).
    obj->getComponent<GfComModel>();
    unknown038(obj, "S_idle", true);
    if (blade->unknown1c != unknown030_3) {
      unknown035(obj, blade->unknown68, true, 0);
    }
    obj->getComponent<GfComBehaviorEvent>()->setup();
    GfComPropertyEvent *property = obj->getComponent<GfComPropertyEvent>();
    {
      GfComPropertyEvent::SetupInfo info;
      property->setup(info);
    }
    property->unknown011(blade->unknown60);
    property->unknown012();
    unknown023(obj, 1, blade->unknown40);
    obj->getComponent<GfComWind>()->setup(GfComWind::SetupInfo(0.5f, 4, false));
    {
      mm::mtl::FixStr<32> dynamicsName(GfAssetManager::getModelInfo(asset));
      dynamicsName += ".skd";
      unknown024(obj, static_cast<GfFileIdx>(0x21), dynamicsName.c_str(), blade->unknown1c == unknown030_3);
    }
    GfComSound *sound = obj->getComponent<GfComSound>();
    sound->setup();
    sound->unknown128 = checkSoundTriggerPlayer;
    if (obj->getComponent<GfComEnvSensor>() != nullptr) {
      GfComEnvSensor::SetupInfo info;
      info.unknown00 = 3;
      info.unknown04 = 0;
      info.unknown0c = false;
      info.unknown08 = 2;
      obj->getComponent<GfComEnvSensor>()->setup(info);
    }
  } else if (isEventCharacter(setup->unknown1c)) {
    GfObjAcc objAcc(handle);
    GfObj *obj = GfObjUtil::getObj(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
    obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
    obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    obj->registComponentLocal(GfComBehaviorUI::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorUI>());
    GfObjSetupBlade *blade = GfObjUtil::getObjSetup<GfObjSetupBlade>(handle);
    unknown025(obj, blade->unknown20, blade->unknown30);
    {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, static_cast<GfFileIdx>(0x1e), static_cast<GfFileIdx>(0x21), name.c_str(), blade->unknown40, false);
    }
    unknown029(obj, "S_btidle", 0, true);
    GfComProperty *property = obj->getComponent<GfComProperty>();
    property->unknown011(blade->unknown60);
    property->unknown012();
    objAcc.setAlphaNormal(blade->unknown50);
    {
      mm::mtl::FixStr<32> dynamicsName(GfAssetManager::getModelInfo(asset));
      dynamicsName += ".skd";
      unknown026(obj, dynamicsName.c_str(), MenuForceCalculator::create());
    }
    unknown023(obj, 1, blade->unknown40);
    obj->getComponent<GfComSound>()->setup();
    GfComBehaviorUI::SetupInfo info;
    info.unknown00 = false;
    obj->getComponent<GfComBehaviorUI>()->setup(info);
  } else {
    GfObj *obj = GfObjUtil::getObj(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
    obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
    obj->registComponentLocal(GfComCollider::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComCollider>());
    obj->registComponentLocal(GfComPropertyPc::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComPropertyPc>());
    obj->registComponentLocal(GfComBehaviorPc::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorPc>());
    obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
    obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
    GfObjSetupBlade *blade = GfObjUtil::getObjSetup<GfObjSetupBlade>(handle);
    u32 formation = GfGameUtil::setFormationParam(handle);
    if (GfGameScene::get()->isRide(blade->unknown14) && GfGameParty::getLeader() != handle) {
      GfObjProperty *objProperty = GfObjUtil::getProperty(handle);
      if (objProperty != nullptr && objProperty->unknown18 != nullptr) {
        GfObjSetup *leader = GfObjUtil::getObjSetup(GfGameParty::getLeader());
        blade->unknown20 = leader->unknown20;
        blade->unknown30 = leader->unknown30;
      }
    }
    unknown025(obj, blade->unknown20, blade->unknown30);
    {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, static_cast<GfFileIdx>(0x1e), static_cast<GfFileIdx>(0x21), name.c_str(), blade->unknown40, false);
    }
    unknown029(obj, GfObjUtil::isTrinityBlade(handle) ? "S_btidle" : "S_idle", 0, true);
    {
      GfComCollider::SetupInfo colliderInfo;
      obj->getComponent<GfComCollider>()->setup(colliderInfo);
    }
    const PcColiParam *coli = getPcColiParameter();
    int priority = GfObjUtil::isTrinityBlade(handle) ? 0 : getPlayerColiPriority(formation);
    if (coli->type != 0) {
      unknown027(obj, coli->radiusShpere, coli->radiusShpere, priority);
    } else {
      unknown027(obj, coli->heightCapsule, coli->radiusCapsule, priority);
    }
    obj->unknown100->unknownb0 = priority;
    GfComPropertyPc *property = obj->getComponent<GfComPropertyPc>();
    {
      GfComPropertyPc::SetupInfo info;
      info.unknown00 = formation;
      info.unknown04 = 2;
      {
        mm::mtl::FixStr<32> modelName(GfAssetManager::getModelInfo(asset));
        if (strcmp(modelName.c_str(), "bl000501") == 0 || strcmp(modelName.c_str(), "bl301801") == 0) {
          info.unknown08 = coli->bakkyoHeadDist;
          info.unknown0c = true;
        }
      }
      property->setup(info);
      property->unknown10 = GfGameParty::getPartyStatusProperty(blade->unknown14);
      property->unknown012();
      property->unknown013();
      GfObjAcc objAcc(handle);
      property->unknown011(blade->unknown60);
      objAcc.setAlphaNormal(blade->unknown50);
      if (GfDataBlade::isDummyBlade(objAcc.getBladeId())) {
        objAcc.setAlphaLife(0.0f);
        objAcc.applyAlpha();
      }
      unknown035(obj, blade->unknown68, false, 0);
      unknown028(obj);
      obj->getComponent<GfComBehaviorPc>()->setup(GfComBehaviorPc::SetupInfo(3, true));
      obj->getComponent<GfComWind>()->setup(GfComWind::SetupInfo(0.5f, 4, false));
      {
        mm::mtl::FixStr<32> dynamicsName(GfAssetManager::getModelInfo(asset));
        dynamicsName += ".skd";
        unknown024(obj, static_cast<GfFileIdx>(0x21), dynamicsName.c_str(), false);
      }
    }
    unknown023(obj, 1, blade->unknown40);
    GfComSound *sound = obj->getComponent<GfComSound>();
    sound->setup();
    sound->unknown128 = checkSoundTriggerPlayer;
    {
      GfComEnvSensor::SetupInfo sensorInfo;
      sensorInfo.unknown0c = false;
      sensorInfo.unknown00 = 11;
      sensorInfo.unknown04 = 1;
      sensorInfo.unknown08 = 2;
      obj->getComponent<GfComEnvSensor>()->setup(sensorInfo);
      GfObjAcc acc(handle);
      acc.setCollisionChar(false);
    }
  }
  unknown040(handle);
  GfObjUtil::createVolumeFade(handle);
  GfGameUtil::setSaikaLensOff(handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_PC. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createPcComponent(GF_OBJ_HANDLE *handle, GfObjSetup *setup) {
  GfObjUtil::getProperty(handle)->unknown40 = GfDataDriver::getName(setup->unknown10);
  if (setup->isEvent()) {
    GfObj *obj = GfObjUtil::getObj(handle);
    GfObjUtil::getObjType(handle);
    GfObjSetupDriver *driver = GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComEvtAnim::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEvtAnim>());
    if (driver->unknown1c != unknown030_3) {
      obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
    }
    obj->registComponentLocal(GfComPropertyEvent::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComPropertyEvent>());
    obj->registComponentLocal(GfComBehaviorEvent::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorEvent>());
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
    obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    if (driver->unknown1c != unknown030_3) {
      obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
    }
    unknown022(obj, driver->unknown20, driver->unknown30);
    {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, static_cast<GfFileIdx>(0x1e), static_cast<GfFileIdx>(0x21), name.c_str(), 1.0f, true);
    }
    unknown038(obj, "S_idle", true);
    {
      DataParamAcc paramAcc(handle);
      if (GfComEvtAnim *anim = obj->getComponent<GfComEvtAnim>()) {
        anim->setVariable("V_weaponselect", static_cast<int>(GfDataWeapon::getAsmWeaponType(paramAcc.getWeaponType(-1, false))));
      }
    }
    GfComPropertyEvent *property = obj->getComponent<GfComPropertyEvent>();
    {
      GfComPropertyEvent::SetupInfo info;
      property->setup(info);
      property->unknown011(driver->unknown60);
    }
    property->unknown012();
    if (driver->unknown1c != unknown030_3) {
      unknown035(obj, driver->unknown68, true, 0);
    }
    obj->getComponent<GfComBehaviorEvent>()->setup();
    unknown023(obj, 0, driver->unknown40);
    obj->getComponent<GfComWind>()->setup(GfComWind::SetupInfo(0.5f, 4, false));
    {
      mm::mtl::FixStr<32> dynamicsName(GfAssetManager::getModelInfo(asset));
      dynamicsName += ".skd";
      unknown024(obj, static_cast<GfFileIdx>(0x21), dynamicsName.c_str(), driver->unknown1c == unknown030_3);
    }
    GfComSound *sound = obj->getComponent<GfComSound>();
    sound->setup();
    sound->unknown128 = checkSoundTriggerPlayer;
    if (obj->getComponent<GfComEnvSensor>() != nullptr) {
      GfComEnvSensor::SetupInfo info;
      info.unknown00 = 3;
      info.unknown04 = 0;
      info.unknown0c = false;
      info.unknown08 = 2;
      obj->getComponent<GfComEnvSensor>()->setup(info);
    }
  } else if ((setup->unknown1c | 4) == unknown030_13) {
    GfObj *obj = GfObjUtil::getObj(handle);
    GfObjUtil::getObjType(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
    obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
    obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
    obj->registComponentLocal(GfComBehaviorSalvage::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorSalvage>());
    GfObjSetupDriver *driver = GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
    unknown022(obj, driver->unknown20, driver->unknown30);
    {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, static_cast<GfFileIdx>(0x1e), static_cast<GfFileIdx>(0x21), name.c_str(), 1.0f, false);
    }
    unknown029(obj, "S_idle", 0, true);
    GfComProperty *property = obj->getComponent<GfComProperty>();
    property->unknown011(driver->unknown60);
    property->unknown012();
    unknown035(obj, driver->unknown68, false, 0);
    unknown023(obj, 0, driver->unknown40);
    obj->getComponent<GfComSound>()->setup();
    {
      GfComEnvSensor::SetupInfo info;
      info.unknown00 = 3;
      info.unknown04 = 0;
      info.unknown0c = false;
      info.unknown08 = 2;
      obj->getComponent<GfComEnvSensor>()->setup(info);
    }
    obj->getComponent<GfComBehaviorSalvage>()->setup();
  } else if (isEventCharacter(setup->unknown1c)) {
    GfObjAcc objAcc(handle);
    GfObj *obj = objAcc.getObj();
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
    obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    obj->registComponentLocal(GfComBehaviorUI::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorUI>());
    GfObjSetupDriver *driver = GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
    unknown025(obj, driver->unknown20, driver->unknown30);
    {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, static_cast<GfFileIdx>(0x1e), static_cast<GfFileIdx>(0x21), name.c_str(), 1.0f, false);
    }
    if (driver->unknown1c == unknown030_7) {
      mm::mtl::FixStr<32> state;
      GfGameUtil::makeStateIdle(state, handle, true);
      unknown029(obj, state.c_str(), 0, true);
    } else {
      unknown029(obj, "S_idle", 0, true);
    }
    GfComProperty *property = obj->getComponent<GfComProperty>();
    property->unknown011(driver->unknown60);
    unknown023(obj, 0, driver->unknown40);
    {
      mm::mtl::FixStr<32> dynamicsName(GfAssetManager::getModelInfo(asset));
      dynamicsName += ".skd";
      unknown026(obj, dynamicsName.c_str(), MenuForceCalculator::create());
    }
    obj->getComponent<GfComSound>()->setup();
    objAcc.setAlphaNormal(driver->unknown50);
    {
      GfComBehaviorUI::SetupInfo info;
      info.unknown00 = driver->unknown1c != unknown030_7;
      obj->getComponent<GfComBehaviorUI>()->setup(info);
    }
  } else {
    DataParamAcc paramAcc(handle);
    GfObj *obj = GfObjUtil::getObj(handle);
    GfObjUtil::getObjType(handle);
    GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
    obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
    obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
    obj->registComponentLocal(GfComCollider::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComCollider>());
    obj->registComponentLocal(GfComPropertyPc::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComPropertyPc>());
    obj->registComponentLocal(GfComBehaviorPc::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorPc>());
    obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
    obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
    obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
    obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
    obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
    GfObjSetupDriver *driver = GfObjUtil::getObjSetup<GfObjSetupDriver>(handle);
    u32 formation = GfGameUtil::setFormationParam(handle);
    unknown025(obj, driver->unknown20, driver->unknown30);
    {
      mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
      name += ".skl";
      unknown021(handle, static_cast<GfFileIdx>(0x1e), static_cast<GfFileIdx>(0x21), name.c_str(), 1.0f, false);
    }
    unknown029(obj, "S_idle", 0, true);
    {
      GfComCollider::SetupInfo colliderInfo;
      obj->getComponent<GfComCollider>()->setup(colliderInfo);
    }
    const PcColiParam *coli = getPcColiParameter();
    if (coli->type != 0) {
      unknown027(obj, coli->radiusShpere, coli->radiusShpere, getPlayerColiPriority(formation));
    } else {
      unknown027(obj, coli->heightCapsule, coli->radiusCapsule, getPlayerColiPriority(formation));
    }
    obj->unknown100->unknownb0 = getPlayerColiPriority(formation);
    GfComPropertyPc *property = obj->getComponent<GfComPropertyPc>();
    {
      GfComPropertyPc::SetupInfo info;
      info.unknown00 = formation;
      info.unknown04 = 1;
      property->setup(info);
    }
    property->unknown10 = GfGameParty::getPartyStatusProperty(driver->unknown14);
    property->unknown012();
    property->unknown013();
    property->unknown011(driver->unknown60);
    unknown035(obj, driver->unknown68, false, 0);
    unknown028(obj);
    obj->getComponent<GfComBehaviorPc>()->setup(GfComBehaviorPc::SetupInfo(3, true));
    {
      GfComWind *wind = obj->getComponent<GfComWind>();
      GfComWind::SetupInfo windInfo;
      windInfo.radius = 0.5f;
      windInfo.group = 4;
      windInfo.isFollowFrame = driver->unknown14 == 0;
      wind->setup(windInfo);
    }
    unknown023(obj, 0, driver->unknown40);
    {
      mm::mtl::FixStr<32> dynamicsName(GfAssetManager::getModelInfo(asset));
      dynamicsName += ".skd";
      unknown024(obj, static_cast<GfFileIdx>(0x21), dynamicsName.c_str(), false);
    }
    GfComSound *sound = obj->getComponent<GfComSound>();
    sound->setup();
    sound->unknown128 = checkSoundTriggerPlayer;
    {
      GfComEnvSensor::SetupInfo sensorInfo;
      sensorInfo.unknown0c = false;
      sensorInfo.unknown00 = 11;
      sensorInfo.unknown04 = 1;
      sensorInfo.unknown08 = 2;
      obj->getComponent<GfComEnvSensor>()->setup(sensorInfo);
    }
    GfObjAcc acc(handle);
    acc.setCollisionChar(false);
    u16 aiId = GfDataDriver::getAiID(driver->unknown10);
    if (aiId != 0) {
      mm::mtl::Singleton<ai::AiManager>::getPtr()->regist(handle, aiId);
    }
    // Ruling 8: the field branch has its own copy of the block below and returns, as the game does; one shared helper is not inlined and createComponent gets 12415 instructions against 12465.
    {
      DataParamAcc crystalAcc(handle);
      if (crystalAcc.isValid() && crystalAcc.getObjType() == OBJECT_TYPE_PC) {
        switch (crystalAcc.getBdatId()) {
        case 1:
          GfGameUtil::dispRexCrystal(handle, GfGameUtil::isDispRexCrystal());
          break;
        case 8:
          GfGameUtil::dispMetsuCrystal(handle, GfGameUtil::isDispMetsuCrystal());
          break;
        }
      }
    }
    return;
  }
  DataParamAcc crystalAcc(handle);
  if (crystalAcc.isValid() && crystalAcc.getObjType() == OBJECT_TYPE_PC) {
    switch (crystalAcc.getBdatId()) {
    case 1:
      GfGameUtil::dispRexCrystal(handle, GfGameUtil::isDispRexCrystal());
      break;
    case 8:
      GfGameUtil::dispMetsuCrystal(handle, GfGameUtil::isDispMetsuCrystal());
      break;
    }
  }
}

// Inferred role: registers the character with the AI when it has a script id; original name unknown.
static void unknown057(GF_OBJ_HANDLE *handle, u16 aiId) {
  if (aiId != 0) {
    mm::mtl::Singleton<ai::AiManager>::getPtr()->regist(handle, aiId);
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: move collider of an enemy blade from its collision resource. User: createEnemyBladeComponent, inlined in GfObjFactory::createComponent (0x710058e1cc).
// Written in place, createComponent gets one more instruction (12466 against 12465).
static void createEnemyResourceColi(GfObj *obj, const void *data, f32 scale) {
  GfComCollider *collider = obj->getComponent<GfComCollider>();
  fw::unknown135 shape(fw::unknown031::TYPE_UNKNOWN_5, data);
  fw::ColiCharacterInfo coli(100, 3, nullptr);
  coli.unknown80 = &shape;
  coli.unknown04 = static_cast<fw::ColiType>(1);
  coli.unknown08 = 400;
  coli.unknown14 = 0x20000;
  coli.unknown18 = scale;
  collider->unknown019(0, coli);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of an enemy in an event. User: GfObjFactory::createComponent (0x710058e1cc).
// With the four branches in one createEnemyComponent, that function is not inlined into createComponent.
static void createEnemyEventComponent(GF_OBJ_HANDLE *handle) {
  DataParamAcc paramAcc(handle);
  GfObj *obj = GfObjUtil::getObj(handle);
  GfObjSetupEnemy *enemy = GfObjUtil::getObjSetup<GfObjSetupEnemy>(handle);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  obj->registComponentLocal(GfComEvtAnim::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEvtAnim>());
  if (enemy->unknown68 != -1 && enemy->unknown1c != unknown030_3) {
    obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
  }
  obj->registComponentLocal(GfComPropertyEvent::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComPropertyEvent>());
  obj->registComponentLocal(GfComBehaviorEvent::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorEvent>());
  obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
  obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
  if (enemy->unknown1c != unknown030_3) {
    obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
  }
  obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
  obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
  unknown022(obj, enemy->unknown20, enemy->unknown30);
  {
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".skl";
    unknown021(handle, FILE_IDX_UNKNOWN_6, static_cast<GfFileIdx>(7), name.c_str(), enemy->unknown40, true);
  }
  if (GfAssetManager::isExist(asset, static_cast<GfFileIdx>(12))) {
    unknown038(obj, enemy->unknown74.c_str(), true);
  }
  if (obj->getComponent<GfComIK>() != nullptr) {
    unknown035(obj, enemy->unknown68, true, 0);
  }
  obj->getComponent<GfComBehaviorEvent>()->setup();
  GfComPropertyEvent *property = obj->getComponent<GfComPropertyEvent>();
  {
    GfComPropertyEvent::SetupInfo info;
    property->setup(info);
  }
  property->unknown011(enemy->unknown60);
  property->unknown012();
  unknown023(obj, 2, enemy->unknown40);
  obj->getComponent<GfComSound>()->setup();
  if (obj->getComponent<GfComEnvSensor>() != nullptr) {
    GfComEnvSensor::SetupInfo info;
    info.unknown00 = 3;
    info.unknown04 = 0;
    info.unknown0c = false;
    info.unknown08 = 2;
    obj->getComponent<GfComEnvSensor>()->setup(info);
  }
  obj->getComponent<GfComWind>()->setup(GfComWind::SetupInfo(0.5f, 4, false));
  {
    mm::mtl::FixStr<32> dynamicsName(GfAssetManager::getModelInfo(asset));
    dynamicsName += ".skd";
    unknown024(obj, static_cast<GfFileIdx>(7), dynamicsName.c_str(), enemy->unknown1c == unknown030_3);
  }
  unknown040(handle);
  GfObjUtil::createVolumeFade(handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of an enemy shown as an event character (types 6, 7, 12). User: GfObjFactory::createComponent (0x710058e1cc).
// With the four branches in one createEnemyComponent, that function is not inlined into createComponent.
static void createEnemyUiComponent(GF_OBJ_HANDLE *handle) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  GfObj *obj = GfObjUtil::getObj(handle);
  GfObjSetupEnemy *enemy = GfObjUtil::getObjSetup<GfObjSetupEnemy>(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
  obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
  obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
  unknown022(obj, enemy->unknown20, enemy->unknown30);
  {
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".skl";
    unknown021(handle, FILE_IDX_UNKNOWN_6, static_cast<GfFileIdx>(7), name.c_str(), enemy->unknown40, false);
  }
  if (GfAssetManager::isExist(asset, static_cast<GfFileIdx>(14))) {
    mm::mtl::FixStr<32> state("S_idle");
    unknown029(obj, state.c_str(), enemy->unknown98, true);
  }
  obj->getComponent<GfComProperty>()->unknown011(enemy->unknown60);
  unknown023(obj, 2, enemy->unknown40);
  obj->getComponent<GfComSound>()->setup();
  {
    mm::mtl::FixStr<32> dynamicsName(GfAssetManager::getModelInfo(asset));
    dynamicsName += ".skd";
    unknown024(obj, static_cast<GfFileIdx>(7), dynamicsName.c_str(), false);
  }
  unknown040(handle);
  GfObjUtil::createVolumeFade(handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of the blade object of an enemy (unknown030_5). User: GfObjFactory::createComponent (0x710058e1cc).
// With the four branches in one createEnemyComponent, that function is not inlined into createComponent.
static void createEnemyBladeComponent(GF_OBJ_HANDLE *handle) {
  GfMountManager::getHandle(handle, GFATTACH_UNKNOWN_0, OPTMNT_UNKNOWN_2);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  GfObj *obj = GfObjUtil::getObj(handle);
  obj->unknown110 = 2;
  GfObjSetupEnemy *enemy = GfObjUtil::getObjSetup<GfObjSetupEnemy>(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
  obj->registComponentLocal(GfComCollider::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComCollider>());
  obj->registComponentLocal(GfComPropertyEnemy::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComPropertyEnemy>());
  obj->registComponentLocal(GfComBehaviorEnemy::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorEnemy>());
  obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
  obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
  obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
  obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
  obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
  obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
  unknown022(obj, enemy->unknown20, enemy->unknown30);
  {
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".skl";
    unknown021(handle, FILE_IDX_UNKNOWN_6, static_cast<GfFileIdx>(7), name.c_str(), enemy->unknown40, false);
  }
  if (GfAssetManager::isExist(asset, static_cast<GfFileIdx>(14))) {
    unknown029(obj, enemy->unknown74.c_str(), enemy->unknown98, true);
  }
  {
    GfComCollider::SetupInfo colliderInfo;
    obj->getComponent<GfComCollider>()->setup(colliderInfo);
  }
  {
    bool isColiOff = GfBdatChrEnArrange::get()->isChrEnArrangeFlagChrColiOff(enemy->getEnArrangeID());
    mm::mtl::FixStr<32> coliName(GfAssetManager::getModelInfo(asset));
    coliName += ".chcl";
    void *data = unknown060(asset, static_cast<GfFileIdx>(7), coliName.c_str());
    if (data == nullptr || isColiOff) {
      f32 radius = GfBdatRsc::get()->getRscEnCharColli(enemy->unknown10) * enemy->unknown40;
      f32 height = radius * 2.01f;
      GfComCollider *collider = obj->getComponent<GfComCollider>();
      fw::unknown134 shape(height, radius);
      fw::ColiCharacterInfo coli(fw::COLI_TYPE_UNKNOWN_0, 400, 3, &shape);
      coli.unknown14 = 0x20000;
      coli.unknown04 = static_cast<fw::ColiType>(1);
      coli.unknown0c |= 3;
      collider->unknown019(0, coli);
    } else {
      createEnemyResourceColi(obj, data, enemy->unknown40);
    }
  }
  GfComPropertyEnemy *property = obj->getComponent<GfComPropertyEnemy>();
  {
    GfComPropertyEnemy::SetupInfo info;
    property->setup(info);
    DataParamAcc paramAcc(handle);
    u32 hpMax = paramAcc.getHpMax(false);
    property->unknown014(hpMax, hpMax);
    property->unknown012();
    property->unknown013();
    property->unknown011(enemy->unknown60);
  }
  if (enemy->unknown1c != unknown030_3) {
    unknown035(obj, enemy->unknown68, false, 0);
  }
  obj->getComponent<GfComBehaviorEnemy>()->setup();
  obj->getComponent<GfComSound>()->setup();
  {
    GfComEnvSensor::SetupInfo sensorInfo;
    sensorInfo.unknown00 = 3;
    sensorInfo.unknown04 = 0;
    sensorInfo.unknown08 = 1;
    sensorInfo.unknown0c = false;
    if (enemy->unknown68 == 0) {
      sensorInfo.unknown08 = 2;
    }
    sensorInfo.unknown0c = true;
    obj->getComponent<GfComEnvSensor>()->setup(sensorInfo);
  }
  obj->getComponent<GfComWind>()->setup(GfComWind::SetupInfo(0.5f, 4, false));
  {
    mm::mtl::FixStr<32> dynamicsName(GfAssetManager::getModelInfo(asset));
    dynamicsName += ".skd";
    unknown024(obj, static_cast<GfFileIdx>(7), dynamicsName.c_str(), false);
  }
  GfObjAcc(handle).setCollisionChar(false);
  unknown023(obj, 2, enemy->unknown40);
  unknown057(handle, Bdat::getValCheck(GfDataBdat::getFP(0x7a), "AiID", enemy->unknown6c, 2));
  unknown040(handle);
  GfObjUtil::createVolumeFade(handle);
  GfGameUtil::setSaikaLensOff(handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of an enemy on the field. User: GfObjFactory::createComponent (0x710058e1cc).
// With the four branches in one createEnemyComponent, that function is not inlined into createComponent.
static void createFieldEnemyComponent(GF_OBJ_HANDLE *handle) {
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  DataParamAcc paramAcc(handle);
  bool isTarget = paramAcc.isEnbaleTarget();
  GfObj *obj = GfObjUtil::getObj(handle);
  obj->unknown110 = isTarget ? 6 : 2;
  GfObjSetupEnemy *enemy = GfObjUtil::getObjSetup<GfObjSetupEnemy>(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
  obj->registComponentLocal(GfComAsm::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComAsm>());
  obj->registComponentLocal(GfComCollider::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComCollider>());
  obj->registComponentLocal(GfComPropertyEnemy::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComPropertyEnemy>());
  obj->registComponentLocal(GfComBehaviorEnemy::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComBehaviorEnemy>());
  obj->registComponentLocal(GfComEffectCaster::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEffectCaster>());
  obj->registComponentLocal(GfComIK::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComIK>());
  obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
  obj->registComponentLocal(GfComEnvSensor::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComEnvSensor>());
  obj->registComponentLocal(GfComDynamics::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComDynamics>());
  obj->registComponentLocal(GfComWind::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComWind>());
  unknown022(obj, enemy->unknown20, enemy->unknown30);
  {
    mm::mtl::FixStr<32> name(GfAssetManager::getModelInfo(asset));
    name += ".skl";
    unknown021(handle, FILE_IDX_UNKNOWN_6, static_cast<GfFileIdx>(7), name.c_str(), enemy->unknown40, false);
  }
  if (GfAssetManager::isExist(asset, static_cast<GfFileIdx>(14))) {
    unknown029(obj, enemy->unknown74.c_str(), enemy->unknown98, true);
  }
  {
    GfComCollider::SetupInfo colliderInfo;
    obj->getComponent<GfComCollider>()->setup(colliderInfo);
  }
  {
    fw::ColiCharacterInfo coli(100, 3, nullptr);
    if (GfBdatChrEnArrange::get()->isChrEnArrangeFlagFixed(enemy->getEnArrangeID())) {
      coli.unknown04 = fw::COLI_TYPE_UNKNOWN_0;
      coli.unknown08 = 710;
    } else {
      coli.unknown04 = static_cast<fw::ColiType>(1);
      switch (GfBdatChrEnArrange::get()->getChrEnArrangeChrSize(enemy->getEnArrangeID())) {
      case 1:
        coli.unknown08 = 500;
        break;
      case 2:
        coli.unknown08 = 600;
        break;
      case 3:
        coli.unknown08 = 700;
        break;
      case 0:
        coli.unknown08 = 400;
        break;
      default:
        coli.unknown08 = 400;
        break;
      }
    }
    coli.unknown0c |= 3;
    coli.unknown14 = 0x20000;
    mm::mtl::FixStr<32> coliName(GfAssetManager::getModelInfo(asset));
    coliName += ".chcl";
    void *data = unknown060(asset, static_cast<GfFileIdx>(7), coliName.c_str());
    fw::unknown135 shape(fw::unknown031::TYPE_UNKNOWN_5, data);
    coli.unknown80 = &shape;
    fw::unknown134 character(0.0f, 0.0f);
    bool isColiOff = GfBdatChrEnArrange::get()->isChrEnArrangeFlagChrColiOff(enemy->getEnArrangeID());
    if (data == nullptr || isColiOff) {
      coli.unknown80 = &character;
      f32 radius = GfBdatRsc::get()->getRscEnCharColli(enemy->unknown10);
      if (radius <= 0.0f) {
        radius = 1.0f;
      }
      character.unknown04 = radius * 2.01f;
      character.unknown08 = radius;
    }
    GfComCollider *collider = obj->getComponent<GfComCollider>();
    collider->createColiMoveCharacter(0, coli, nullptr);
    fw::ColiObject *object = collider->unknown001();
    if (object != nullptr) {
      object->unknowne0 = enemy->unknown40;
    }
  }
  GfComPropertyEnemy *property = obj->getComponent<GfComPropertyEnemy>();
  {
    GfComPropertyEnemy::SetupInfo info;
    property->setup(info);
  }
  u32 hpMax = paramAcc.getHpMax(false);
  u32 hp = hpMax;
  if (enemy->m_enemy->unknown4c != 0) {
    u32 value = paramAcc.getHpMax(false) * static_cast<f32>(enemy->m_enemy->unknown4c) / 100.0f;
    hp = paramAcc.getHpMax(false) > value ? value : hpMax;
  }
  u32 savedHpType = GfDataEnemy::getSavedHpType(paramAcc.isValid() ? paramAcc.getBdatId() : 0);
  if (savedHpType >= 4 && savedHpType <= 6) {
    u32 savedHp = GfDataEnemy::getSavedHp(savedHpType);
    if (savedHp != 0) {
      enemy->unknownb4 = savedHp;
    }
  }
  property->unknown014(hpMax, hp);
  property->unknown012();
  property->unknown013();
  property->unknown011(enemy->unknown60);
  unknown035(obj, enemy->unknown68, false, 0);
  unknown028(obj);
  obj->getComponent<GfComBehaviorEnemy>()->setup();
  obj->getComponent<GfComSound>()->setup();
  {
    GfComEnvSensor::SetupInfo sensorInfo;
    sensorInfo.unknown00 = 3;
    sensorInfo.unknown04 = 0;
    sensorInfo.unknown08 = 1;
    sensorInfo.unknown0c = false;
    if (enemy->unknown68 == 0) {
      sensorInfo.unknown08 = 2;
    }
    sensorInfo.unknown0c = true;
    obj->getComponent<GfComEnvSensor>()->setup(sensorInfo);
  }
  obj->getComponent<GfComWind>()->setup(GfComWind::SetupInfo(0.5f, 4, false));
  {
    mm::mtl::FixStr<32> dynamicsName(GfAssetManager::getModelInfo(asset));
    dynamicsName += ".skd";
    unknown024(obj, static_cast<GfFileIdx>(7), dynamicsName.c_str(), false);
  }
  GfObjAcc(handle).setCollisionChar(false);
  unknown023(obj, 2, enemy->unknown40);
  unknown057(handle, Bdat::getValCheck(GfDataBdat::getFP(0x7a), "AiID", enemy->unknown6c, 2));
  unknown040(handle);
  GfObjUtil::createVolumeFade(handle);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Role: creates the components of OBJECT_TYPE_UI_OBJ. User: GfObjFactory::createComponent (0x710058e1cc), where the frame slots are those of one inlined function per case.
static void createUiObjComponent(GF_OBJ_HANDLE *handle) {
  GfObj *obj = GfObjUtil::getObj(handle);
  GF_ASSET_HANDLE *asset = GfObjUtil::getAssetHandle(handle);
  obj->registComponentLocal(GfComTransform::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComTransform>());
  obj->registComponentLocal(GfComProperty::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComProperty>());
  obj->registComponentLocal(GfComSound::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComSound>());
  GfObjSetupUiObj *ui = GfObjUtil::getObjSetup<GfObjSetupUiObj>(handle);
  unknown025(obj, ui->unknown20, ui->unknown30);
  if (GfAssetManager::isExist(asset, FILE_IDX_UNKNOWN_0)) {
    obj->registComponentLocal(GfComModel::COMPONENT_INDEX, fw::ComponentObject::unknown001<GfComModel>());
    unknown021(handle, FILE_IDX_UNKNOWN_0, FILE_IDX_UNKNOWN_FFFFFFFF, nullptr, 1.0f, false);
  }
  obj->getComponent<GfComProperty>()->unknown011(ui->unknown60);
  {
    GfObjAcc acc(handle);
    acc.setAlphaNormal(ui->unknown50);
  }
  obj->getComponent<GfComSound>()->setup();
}

// Local reconstruction of 0x710058e1cc. Jump table 0x7100f74588; all paths join at 0x710059a198.
void GfObjFactory::createComponent(GF_OBJ_HANDLE *handle) {
  GfObjAcc acc(handle);
  GfObjSetup *setup = GfObjUtil::getObjSetup(handle);
  if (GfObjManager::get() != nullptr) {
    GfObjManager::get()->createGfObjProperty(handle);
  }
  switch (acc.getType()) {
  case OBJECT_TYPE_MAP:
    createMapComponent(handle);
    break;
  case OBJECT_TYPE_MAP_LOD:
    createMapLodComponent(handle);
    break;
  case OBJECT_TYPE_PC:
    createPcComponent(handle, setup);
    break;
  case OBJECT_TYPE_BLADE:
    createBladeComponent(handle, setup);
    break;
  case OBJECT_TYPE_ENEMY: {
    GfObjProperty *objProperty = GfObjUtil::getProperty(handle);
    {
      DataParamAcc acc(handle);
      objProperty->unknown10->unknown002(acc.getLevel(false));
    }
    if (setup->isEvent()) {
      createEnemyEventComponent(handle);
    } else if (isEventCharacter(setup->unknown1c)) {
      createEnemyUiComponent(handle);
    } else if (setup->unknown1c == unknown030_5) {
      createEnemyBladeComponent(handle);
    } else {
      createFieldEnemyComponent(handle);
    }
  } break;
  case OBJECT_TYPE_NPC:
    createNpcComponent(handle, setup);
    break;
  case OBJECT_TYPE_MOB:
    createMobComponent(handle, setup);
    break;
  case OBJECT_TYPE_GIMMICK:
    createGimmickComponent(handle);
    break;
  case OBJECT_TYPE_FIELD_OBJ:
    createFieldObjComponent(handle);
    break;
  case OBJECT_TYPE_PC_WEAPON:
    createPcWeaponComponent(handle, setup);
    break;
  case OBJECT_TYPE_EVENT_OBJ:
    createEventObjComponent(handle);
    break;
  case OBJECT_TYPE_EN_WEAPON:
    createEnWeaponComponent(handle);
    break;
  case OBJECT_TYPE_OPTION:
    createOptionComponent(handle);
    break;
  case OBJECT_TYPE_EXTRA:
    createExtraComponent(handle);
    break;
  case OBJECT_TYPE_UI_OBJ:
    createUiObjComponent(handle);
    break;
  }
  acc.setFlag(4, true);
}

} // namespace gf
