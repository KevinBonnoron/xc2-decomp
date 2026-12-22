#include "gf/object/gf_obj_factory.h"

#include <string.h>

#include "anm/anm_reference_object.h"
#include "anm/anm_res_asm.h"
#include "arc/arc_data.h"
#include "bdat.h"
#include "gf/asset/gf_asset_def.h"
#include "gf/asset/gf_asset_factory.h"
#include "gf/asset/gf_asset_manager.h"
#include "gf/asset/gf_asset_pack_info.h"
#include "gf/asset/gf_asset_resource.h"
#include "gf/data/gf_bdat_chrbl.h"
#include "gf/data/gf_bdat_chrdr.h"
#include "gf/data/gf_bdat_chrenarrange.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_bdat_wrapper.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_blade.h"
#include "gf/data/gf_data_driver.h"
#include "gf/data/gf_data_enemy.h"
#include "gf/data/gf_data_mob.h"
#include "gf/data/gf_data_npc.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_data_party.h"
#include "gf/data/gf_object_type.h"
#include "gf/field/gf_fobj_dropitem.h"
#include "gf/field/gf_fobj_manager.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_allocator.h"
#include "gf/map/gf_map_manager.h"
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
#include "gf/object/gf_obj_setup.h"
#include "gf/object/gf_obj_util.h"
#include "gmk/gmk_bdat.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/unique_ptr.h"

namespace gf {
struct GF_ASSET_HANDLE;
struct GF_MOUNT_HANDLE;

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
// Role: the UI arm (types 6, 7, 12) of a blade, inlined in destroyComponent (0x710059aa54). Written in place, both arms of the type test start with getObj, which SimplifyCFG hoists above the test:
// 4837 of 4964 instructions differ for this arm, 4509, 4786 and 4736 for the driver, enemy and mob arms below (measured one at a time).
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
// The cleanups and removals stay written out: through unknown053 or unknown054 the function keeps 4964 instructions but 793 differ.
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
// Written out as in destroyUiEnemy: through unknown053 or unknown054 444 instructions differ.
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

// Ruling 8: the event arms of a driver, a blade and an enemy are written out. With helpers for the seven cleanups and the seven removals they end with, the arms are merged: 4593 instructions
// against 4964.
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
static u32 unknown006(const GfInitParamWeapon &param, const DataParamAcc &acc) {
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
    u32 blade = unknown006(param, acc);
    GfAppendUtil::setupPartyBlade(param.unknown1e4, param.unknown38, param.m_bladeID, driver, blade);
    info = GfObjUtil::getAppendInfo(param.unknown38, param.unknown1e4);
  } else if (param.unknown30 != unknown020) {
    DataParamAcc acc(param.unknown30);
    u32 blade = unknown006(param, acc);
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
    u32 blade = unknown006(param, acc);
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
    handle = manager->createGfObj(OBJECT_TYPE_BLADE, param);
    if (handle != unknown020) {
      unknown001(handle, asset, param);
    }
    manager->addHandle(handle);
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

GfExtendPacking::GfExtendPacking() : GfExtendResource(1), unknown10(nullptr), unknown18(nullptr) {}

GfExtendPacking::~GfExtendPacking() {
  anm::unknown001(unknown10);
  mm::mtl::safeRelease(unknown18);
}

const mm::mtl::RTTI *GfExtendPacking::getRTTI() const { return &m_rtti; }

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
  u32 type = GfObjUtil::getObjType(obj->unknownf8);
  if (type == OBJECT_TYPE_PC) {
    GfObjSetup *setup = GfObjUtil::getObjSetup(obj->unknownf8);
    GfBdatChrDr *bdat = GfBdatChrDr::get();
    u32 driver = setup->unknown10;
    u8 pitchLimit = bdat->getChrDrRotateLimitPitch(driver);
    u8 rollLimit = bdat->getChrDrRotateLimitRoll(driver);
    *pitch = pitchLimit * mm::DEG_TO_RAD;
    *roll = rollLimit * mm::DEG_TO_RAD;
    return true;
  }
  if (type == OBJECT_TYPE_BLADE) {
    GfObjSetup *setup = GfObjUtil::getObjSetup(obj->unknownf8);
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

} // namespace gf
