#include "gf/object/component/property/gf_com_property.h"

#include "battle/utility_battle.h"
#include "bdat.h"
#include "framework/object/updatable_object.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_object_type.h"
#include "gf/game/gf_game_message.h"
#include "gf/menu/object/gf_menu_obj_damage_buff.h"
#include "gf/menu/object/gf_menu_obj_damage_value.h"
#include "gf/object/component/behavior/gf_com_behavior.h"
#include "gf/object/component/gf_com_sound.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/component/property/gf_env_property.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/unique_ptr.h" // IWYU pragma: keep

namespace gf {

GfComProperty::GfComProperty() {}

GfComProperty::~GfComProperty() {}

bool GfComProperty::recieveMessage(fw::MessageObject *sender, fw::Message &message) {
  switch (message.unknown00) {
  case MSG_GAME_UNKNOWN_16777259:
    procMsgGameChangeTarget(sender, static_cast<MsgGameChangeTarget &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777266:
    procMsgObjectDamage(sender, static_cast<MsgObjectDamage &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777267:
    procMsgObjectHealHp(sender, static_cast<MsgObjectHealHp &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777268:
    procMsgObjectMaxHp(sender, static_cast<MsgObjectMaxHp &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777269:
    procMsgObjectSetHp(sender, static_cast<MsgObjectSetHp &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777270:
    procMsgObjectDead(sender, static_cast<MsgObjectDead &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777274:
    procMsgObjectAlpha(sender, static_cast<MsgObjectAlpha &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777282:
    procMsgObjectNotifyChangeAttribute(sender, static_cast<MsgObjectNotifyChangeAttribute &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777283:
    procMsgObjectStopAutoHeal(sender, static_cast<MsgObjectStopAutoHeal &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777284:
    procMsgObjectInvincible(sender, static_cast<MsgObjectInvincible &>(message));
    return true;
  case MSG_OBJECT_UNKNOWN_16777285:
    procMsgObjectLimitHP(sender, static_cast<MsgObjectLimitHP &>(message));
    return true;
  default:
    return false;
  }
}

void GfComProperty::changeLayer(u32 oldLayer, u32 newLayer) {}

void GfComProperty::flush() {
  GfObjPropertyCharacter *character = GfObjUtil::getProperty(static_cast<GfObj *>(unknown08)->unknownf8)->unknown10;
  if (character != nullptr) {
    GfStatusProperty *status = unknown10.get();
    if (status != nullptr) {
      character->unknown00 = status->unknown0c;
      character->unknown04 = status->unknown10;
    }
    if (unknown18) {
      character->m_GF_OBJ_HANDLE = unknown18->handle;
    }
  }

  MsgObjectFlushProperty message;
  recieveMessage(static_cast<GfObj *>(unknown08), message);
}

void GfComProperty::procMsgGameChangeTarget(fw::MessageObject *object, MsgGameChangeTarget &message) {
  if (unknown18) {
    unknown18->handle = message.m_GF_OBJ_HANDLE;
    GfComBehavior *behavior = unknown08->getComponent<GfComBehavior>();
    if (behavior != nullptr) {
      behavior->recieveMessage(object, message);
    }
  }
}

void GfComProperty::procMsgObjectDead(fw::MessageObject *object, MsgObjectDead &message) {
  if (unknown10.get() != nullptr && unknown10->unknown10 != 0) {
    unknown10->unknown10 = 0;
    MsgObjectNotifyDead notify(0, static_cast<const MsgObjectDamage *>(static_cast<const fw::Message *>(&message)));
    notify.unknown08 = message.deadType;
    onDead(notify);
  }
}

void GfComProperty::onDead(MsgObjectNotifyDead &message) {
  GfComModel *model = unknown08->getComponent<GfComModel>();
  if (model != nullptr) {
    GfObj *object = static_cast<GfObj *>(unknown08);
    model->recieveMessage(object, message);
  }
  GfComBehavior *behavior = unknown08->getComponent<GfComBehavior>();
  if (behavior != nullptr) {
    GfObj *object = static_cast<GfObj *>(unknown08);
    behavior->recieveMessage(object, message);
  }

  SCOM_CHAR_DEAD::create(static_cast<GfObj *>(unknown08)->unknownf8, message);
}

void GfComProperty::onDamage(MsgObjectNotifyDamage &message) {
  GfComBehavior *behavior = unknown08->getComponent<GfComBehavior>();
  if (behavior != nullptr) {
    GfObj *object = static_cast<GfObj *>(unknown08);
    behavior->recieveMessage(object, message);
  }

  SCOM_CHAR_DMG::create(static_cast<GfObj *>(unknown08)->unknownf8, message);
}

void GfComProperty::procMsgObjectAlpha(fw::MessageObject *object, MsgObjectAlpha &message) { setAlpha(message.type, message.alpha); }

// The game (0x710057e544, 149 instructions) checks the alpha pointer once (`cbnz x8` at 0x710057e578) and keeps x8 for the slot read (0x710057e5a0), the slot store (0x710057e5b0) and the flag of
// the else arm (0x710057e620): one pointer taken before the type test, which only a reference to the pointee gives (each `unknown20->` has its own check and reload). The stores that follow
// reload and check it again (0x710057e5b4, 0x710057e5e0), and the loop over the six alphas is unrolled with the first pointer. Written through `unknown20->` in every place the function has
// 172 instructions (one check per use) and 165 with a pointer to the alphas taken before the test.
void GfComProperty::setAlpha(u32 type, f32 alpha) {
  if (unknown20) {
    GfAlphaProperty &property = *unknown20;
    if (type < OBJ_ALPHA_MAX) {
      if (property.unknown00[type] != alpha) {
        property.unknown00[type] = alpha;
        unknown20->unknown1c = true;
        unknown20->unknown18 = 1.0f;
        for (f32 value : unknown20->unknown00) {
          unknown20->unknown18 *= value;
        }
      }
    } else if (property.unknown1c) {
      property.unknown1c = false;
    }
  }
}

void GfComProperty::procMsgObjectNotifyChangeAttribute(fw::MessageObject *object, MsgObjectNotifyChangeAttribute &message) {
  GfComSound *sound = unknown08->getComponent<GfComSound>();
  if (sound != nullptr) {
    sound->unknown001(getSoundVariableName(SOUND_VARIABLE_UNKNOWN_1), message.unknown08);
  }
}

void GfComProperty::onHeal(MsgObjectNotifyHealHp &message) {
  GfComBehavior *behavior = unknown08->getComponent<GfComBehavior>();
  if (behavior != nullptr) {
    GfObj *object = static_cast<GfObj *>(unknown08);
    behavior->recieveMessage(object, message);
  }
}

const mm::mtl::RTTI *GfComProperty::getRTTI() const { return &m_rtti; }

void GfComProperty::procMsgObjectInvincible(fw::MessageObject *object, MsgObjectInvincible &message) {
  if (unknown10.get() != nullptr) {
    unknown10->unknown18 = message.invincible;
    unknown10->unknown19 = message.invincibleSub;
  }
}

void GfComProperty::procMsgObjectMaxHp(fw::MessageObject *object, MsgObjectMaxHp &message) {
  if (unknown10.get() != nullptr) {
    unknown10->unknown0c = message.maxHp;
  }
}

void GfComProperty::procMsgObjectSetHp(fw::MessageObject *object, MsgObjectSetHp &message) {
  if (unknown10.get() != nullptr) {
    unknown10->unknown10 = message.hp;
  }
}

void GfComProperty::procMsgObjectStopAutoHeal(fw::MessageObject *object, MsgObjectStopAutoHeal &message) {
  if (unknown10.get() != nullptr) {
    unknown10->unknown1a = message.isStop;
  }
}

void GfComProperty::procMsgObjectLimitHP(fw::MessageObject *object, MsgObjectLimitHP &message) {
  if (unknown10.get() != nullptr) {
    unknown10->unknown14 = message.limitHp;
  }
}

void GfComProperty::procMsgObjectDamage(fw::MessageObject *object, MsgObjectDamage &message) {
  if (message.unknown10 == 4) {
    if (unknown10.get() != nullptr) {
      if (unknown10->unknown10 > message.unknown08) {
        unknown10->unknown10 -= message.unknown08;
        MsgObjectNotifyDamage notify(&message);
        onDamage(notify);
      } else {
        unknown10->unknown10 = 0;
        MsgObjectNotifyDead notify(0, &message);
        notify.unknown08 = 4;
        onDead(notify);
      }
      message.unknown38 = true;
    }
    return;
  }
  if (unknown10.get() == nullptr) {
    return;
  }
  if (message.unknown30 || unknown10->unknown18) {
    if (message.unknown10 != 1 || (!unknown10->unknown19 && GfObjUtil::isBattle(static_cast<GfObj *>(unknown08)->unknownf8))) {
      if (!message.unknown2f || GfObjUtil::getObjType(static_cast<GfObj *>(unknown08)->unknownf8) == OBJECT_TYPE_PC) {
        return;
      }
      u8 *bdat = GfDataBdat::getFP(BDAT_BTL_BUFF);
      GfMenuObjDamageBuff::OpenParam param;
      param.unknown00 = 0;
      param.unknown04 = 0;
      param.unknown05 = 0;
      param.unknown10 = GfDataBdat::getFP(BDAT_BTL_BUFF_MS);
      param.unknown18 = Bdat::getVal(bdat, "Name", 10).valueU16;
      param.unknown1c = Bdat::getVal(bdat, "Icon", 10).valueU16;
      if (message.unknown18 != nullptr) {
        param.unknown20 = *message.unknown18;
      } else {
        param.unknown20 = unknown08->getComponent<GfComTransform>()->getPosition();
      }
      GfMenuObjDamageBuff::open(param);
      return;
    }
  }

  u32 damage = message.unknown08;
  u32 shownDamage = message.unknown0c;
  if (unknown30) {
    if (unknown30->invincible) {
      damage = 0;
    }
  }
  if (message.unknown10 != 1) {
    u32 limitHp = unknown10->unknown14;
    if (limitHp != 0) {
      u32 hp = unknown10->unknown10;
      if (limitHp + damage > hp) {
        shownDamage = hp > limitHp ? hp - limitHp : 0;
        damage = shownDamage;
      }
    }
  }

  GF_OBJ_HANDLE *attacker = message.m_GF_OBJ_HANDLE;
  if (attacker == unknown020) {
    GfObj *sender = object != nullptr ? mm::mtl::dynamicCast<GfObj>(object) : nullptr;
    attacker = sender != nullptr ? sender->unknownf8 : unknown020;
  }

  if (unknown10->unknown10 > damage) {
    unknown10->unknown10 -= damage;
    MsgObjectNotifyDamage notify(&message);
    notify.m_GF_OBJ_HANDLE = attacker;
    notify.unknown18 = message.unknown29;
    onDamage(notify);
  } else if (unknown10->unknown10 != 0) {
    unknown10->unknown10 = 0;
    MsgObjectNotifyDead notify(1, &message);
    switch (message.unknown10) {
    case 0:
    case 3:
      notify.unknown08 = 1;
      break;
    case 1:
      notify.unknown08 = 3;
      break;
    case 2:
      notify.unknown08 = 2;
      break;
    case 4:
      notify.unknown08 = 4;
      break;
    default:
      notify.unknown08 = 1;
      break;
    }
    notify.m_GF_OBJ_HANDLE = attacker;
    notify.unknown20 = message.unknown29;
    notify.unknown28 = message.unknown2d;
    onDead(notify);
  }

  if (message.unknown2f) {
    bool friendly = message.unknown28 & MsgObjectDamage::FLAG_UNKNOWN_0;
    GfMenuObjDamageValue::OpenParam param;
    if (friendly) {
      param.unknown00 = 1;
    } else if (message.unknown28 & MsgObjectDamage::FLAG_UNKNOWN_4) {
      param.unknown00 = 3;
    } else if (message.unknown28 & MsgObjectDamage::FLAG_UNKNOWN_5) {
      param.unknown00 = 4;
    } else {
      param.unknown00 = 0;
    }
    param.unknown04 = shownDamage;
    param.unknown08 = btl::Utility::GetDamageAttackerType(static_cast<GfObj *>(unknown08)->unknownf8, message.m_GF_OBJ_HANDLE, friendly);
    param.unknown0c = message.unknown2c;
    param.unknown10 = (message.unknown28 & MsgObjectDamage::FLAG_UNKNOWN_1) != 0;
    param.unknown11 = (message.unknown28 & MsgObjectDamage::FLAG_UNKNOWN_3) != 0;
    param.unknown12 = (message.unknown28 & MsgObjectDamage::FLAG_UNKNOWN_2) != 0;
    if (message.unknown18 != nullptr) {
      param.unknown20 = *message.unknown18;
    } else {
      param.unknown20 = unknown08->getComponent<GfComTransform>()->getPosition();
    }
    GfMenuObjDamageValue::open(param);
  }
  message.unknown38 = true;
}

void GfComProperty::procMsgObjectHealHp(fw::MessageObject *object, MsgObjectHealHp &message) {
  if (unknown10.get() != nullptr && (message.unknown21 || unknown10->unknown10 != 0)) {
    if (message.unknown0c == HEAL_TYPE_UNKNOWN_0 && unknown10->unknown1a) {
      return;
    }
    u32 hp = unknown10->unknown10;
    u32 maxHp = unknown10->unknown0c;
    if (message.unknown0c == HEAL_TYPE_UNKNOWN_1) {
      if (maxHp > hp) {
        message.unknown22 = true;
        message.unknown23 = true;
      }
      unknown10->unknown10 = unknown10->unknown0c;
    } else {
      if (maxHp > hp && message.unknown08 != 0) {
        // The sum reads the member again after the amount (the game's add has the hp operand on the left); the discarded
        // `unknown10.operator->()` is the third `_ptr != 0` assert of the clamp path (0x710057e158..0x710057e1b4, the asserts at 0x710057e16c, 0x710057e190 and 0x710057e1b0): the game
        // checks the status pointer once more between the clamp read and the store and drops the value.
        u32 newHp = message.unknown08 + unknown10->unknown10;
        if (maxHp <= newHp) {
          message.unknown22 = true;
          newHp = unknown10->unknown0c;
        }
        unknown10.operator->();
        unknown10->unknown10 = newHp;
        message.unknown23 = true;
      }
      if (message.unknown0c == HEAL_TYPE_UNKNOWN_2) {
        GfMenuObjDamageValue::OpenParam param;
        param.unknown00 = 1;
        param.unknown04 = message.unknown08;
        param.unknown08 = btl::Utility::GetDamageAttackerType(static_cast<GfObj *>(unknown08)->unknownf8, message.m_GF_OBJ_HANDLE, true);
        param.unknown10 = message.unknown20;
        if (message.unknown10 != nullptr) {
          param.unknown20 = *message.unknown10;
        } else {
          param.unknown20 = unknown08->getComponent<GfComTransform>()->getPosition();
        }
        GfMenuObjDamageValue::open(param);
      }
    }
    MsgObjectNotifyHealHp notify(&message, hp);
    onHeal(notify);
  }
}

} // namespace gf

template void mm::mtl::UniquePtr<gf::GfTargetProperty>::_safe_bool_helper::safe_bool_function() const;
template void mm::mtl::UniquePtr<gf::GfAlphaProperty>::_safe_bool_helper::safe_bool_function() const;
template void mm::mtl::UniquePtr<gf::GfDebugStatusProperty>::_safe_bool_helper::safe_bool_function() const;
