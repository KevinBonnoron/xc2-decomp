#include "battle/ui_manager_battle.h"

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/blade_arts_manager.h"
#include "battle/btl_system_balance_access.h"
#include "battle/chain_attack_manager.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/character/elemental_combo_manager.h"
#include "battle/data_manager_battle.h"
#include "battle/group_data.h"
#include "battle/hate_ring_manager.h"
#include "battle/misc_battle.h"
#include "battle/sp_attack_manager.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "fw/fw_update_info.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_param_acc.h"
#include "gf/data/gf_game_flag.h"
#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/gf_menu_manager.h"
#include "gf/menu/gf_menu_reference.h"
#include "gf/menu/object/gf_menu_obj_action_window.h"
#include "gf/menu/object/gf_menu_obj_arts_palette.h"
#include "gf/menu/object/gf_menu_obj_battle_telop.h"
#include "gf/menu/object/gf_menu_obj_blade_change.h"
#include "gf/menu/object/gf_menu_obj_chain_icon.h"
#include "gf/menu/object/gf_menu_obj_damage_buff.h"
#include "gf/menu/object/gf_menu_obj_element_eff.h"
#include "gf/menu/object/gf_menu_obj_special_gauge.h"
#include "gf/object/component/pc/gf_pc_state_util.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_property.h"
#include "gf/object/gf_obj_util.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/bitflag.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/intrusive_ptr.h"

namespace fw {
class Camera;
} // namespace fw

namespace btl {

constexpr int TUTORIAL_COUNT = 32;

UIManager::UIManager() : unknown18(0.0f), unknown1c(false), unknown1d(false), unknown20(gf::unknown020), unknown28(false), unknown30(0), unknown34(-1.0f), unknown42(0), unknown43(0) {
  unknown44_0 = false;
  unknown44_1 = false;
  unknown44_2 = false;
  unknown44_3 = false;
  unknown44_4 = false;
  unknown44_5 = false;
  unknown44_6 = false;
  unknown44_7 = false;
  unknown45_0 = false;
  unknown45_1 = false;
  unknown45_2 = false;
  __builtin_memset(unknown3c, 0, sizeof(unknown3c));
  unknown38 = 1;
}

UIManager::~UIManager() {}

void UIManager::Create() {
  // __LINE__ must be 100 as in the original file: it is an argument of operator new.
#line 100
  UIManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) UIManager();
  manager->Initialize();
}

void UIManager::Initialize() {}

void UIManager::Destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

void UIManager::Finalize() {}

void UIManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void UIManager::PreUpdateProc(const fw::UpdateInfo &) {}

void UIManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

void UIManager::UpdateProc(const fw::UpdateInfo &updateInfo) {
  UpdateMenuData(updateInfo);
  UpdateElementalComboUI();
  UpdateRescueUI();
  UpdateTutorial(updateInfo);
}

// Inferred role: palette info of an arts slot, cleared for an empty slot; user UIManager::UpdateMenuData (0x710008dba8). Original name unknown.
static void unknown003(gf::GfMenuReference::ArtsPaletteInfo &info, const ARTS_SLOT_DATA *slot) {
  if (slot->unknown00_0 != 0) {
    info.unknown00 = slot->unknown00_0;
    info.unknown02 = slot->unknown01_3;
    info.unknown04 = slot->unknown04;
  } else {
    info = gf::GfMenuReference::ArtsPaletteInfo();
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
// Inferred role: fills one node of the element combo chart and hands it to the menu; user UIManager::UpdateMenuData (0x710008dba8). Tried without it: the body
// at the 12 calls with the arguments substituted (1549 instructions) or held in locals (1636, 378 lines differ); a static function which takes the flags array
// instead of the member (1626, with and without inline).
inline void UIManager::setElemComboRoot(u32 index, u32 id, int attribute, u32 attributeFlags, int partyId, bool isAvailable) {
  gf::GfMenuReference::ElemComboRoot root;
  root.unknown00 = id;
  if (isAvailable) {
    if ((attributeFlags & (1 << attribute)) != 0) {
      root.unknown04.set(2);
    }
    for (int i = 0; i < 3; i++) {
      if ((unknown3c[i] & (1 << attribute)) != 0) {
        if (partyId == i) {
          root.unknown04.set(3);
        } else {
          root.unknown04.set(4);
        }
      }
    }
  }
  gf::GfMenuReference::setElemComboRootInfo(index, root);
}

void UIManager::UpdateMenuData(const fw::UpdateInfo &) {
  unknown44_7 = false;
  unknown45_0 = false;
  bool isLock = BattleGlobal::get()->unknown65de_0;
  gf::GfMenuManager::setBattleState(1, isLock);
  if ((BattleGlobal::get()->unknown65da & 1) != 0) {
    gf::GfMenuObjBladeChange::pushGroupUp();
  }

  CharacterManager *characterManager = CharacterManager::get();
  for (int i = 0; i < CHARACTER_COUNT; i++) {
    BattleCharacter *character = characterManager->GetCharacterConst(i);
    if (character != nullptr) {
      gf::GfObjProperty *property = gf::GfObjUtil::getProperty(character->unknown118);
      if (property != nullptr) {
        gf::GfObjPropertyCharacter *characterProperty = property->unknown10;
        if (characterProperty != nullptr) {
          bool isEnemy = character->IsEnemy();
          bool isBattle = character->IsBattle();
          bool isDisp = isEnemy & isBattle;
          if (!isEnemy && isBattle) {
            isDisp = !character->unknownf8d_3 && BattleGlobal::get()->IsEnableBattle();
          }
          characterProperty->unknown30 = isDisp;
        }
      }
    }
  }

  ChainAttackManager *chainAttack = ChainAttackManager::get();
  gf::GF_OBJ_HANDLE *leader = chainAttack->IsProc(true) && chainAttack->GetGroupIndex() >= 0 ? gf::GfGameParty::getHandleDriver(chainAttack->GetGroupIndex()) : Utility::GetLeader();
  int partyId = Misc::GetPartyID(leader);
  gf::GF_OBJ_HANDLE *partyDriver = gf::GfGameParty::getHandleDriver(partyId);
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(partyDriver);
  if (character == nullptr) {
    return;
  }
  bool isBattle = character->IsBattle() && !character->unknownf8d_3;
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  BattleCharacter *target = CharacterManager::get()->GetCharacterConst(character->unknown120);
  bool isDisp = false;
  if (!BattleGlobal::get()->IsGameOver() && isBattle && character->unknown107c != 3) {
    unknown44_7 = true;
    unknown45_0 = gf::GfMenuManager::isDispHud(0);
    isDisp = true;
  }

  bool isChain = chainAttack->IsProc(false);
  gf::GfMenuManager::setBattleState(3, isChain);
  if (isChain) {
    gf::GfMenuReference::setChainAttackActionPartyID(chainAttack->GetGroupIndex());
    gf::GfMenuReference::setChainAttackDamageRatio(chainAttack->GetDamageRate());
    gf::GfMenuReference::setChainAttackTotalDamage(chainAttack->unknown1930);
    gf::GfMenuReference::setChainAttackBurstCount(chainAttack->unknown19df);
  }
  gf::GfMenuReference::setHomuraModeInBattle(static_cast<gf::GfMenuReference::HOMURA_MODE>(unknown42));
  unknown42 = 0;
  if (!isDisp) {
    unknown43 = 0;
  }
  gf::GfMenuManager::setBattleState(4, unknown1c);
  gf::GfMenuManager::setBattleState(5, unknown1d);
  gf::GfMenuReference::setAwakeningRestTimeRatio(unknown18);
  unknown18 = 0.0f;
  unknown1c = false;
  unknown1d = false;

  fw::Camera *camera = BattleGlobal::get()->unknown5af0.unknown5b00.get();
  gf::GfMenuManager::setBattleState(6, camera != nullptr || (BladeArtsManager::get()->IsRegister(leader) && !character->IsBladeArtsEnd()) || SpAttackManager::get()->IsRegister(leader));
  gf::GfMenuManager::setBattleState(7, camera != nullptr);
  gf::GfMenuManager::setBattleState(0, isDisp);
  gf::GfMenuManager::setBattleState(2, character->IsDead(0));

  if (isDisp) {
    gf::GfMenuReference::setWeaponJustRange(character->unknown1107_4);
    bool isReverse = BattleGlobal::get()->unknown65e1_6;
    gf::GfMenuReference::setPaletteModeReverse(isReverse);
    const ARTS_PALETTE_DATA *palette = parameter->GetArtsPaletteDataConst(-1);
    if (isReverse) {
      for (int i = 0; i < 3; i++) {
        const ARTS_SLOT_DATA *slot = &palette->GetSlotDataConst(i, false);
        gf::GfMenuReference::ArtsPaletteInfo info;
        unknown003(info, slot);
        gf::GfMenuReference::setArtsPaletteInfo(i, info);
        gf::GfMenuReference::setArtsPaletteEnable(i, false, 0);
      }
    } else {
      for (int i = 0; i < 3; i++) {
        const ARTS_SLOT_DATA *slot = &palette->GetSlotDataConst(i, false);
        gf::GfMenuReference::ArtsPaletteInfo info;
        unknown003(info, slot);
        gf::GfMenuReference::setArtsPaletteInfo(i, info);
        bool isEnable = false;
        u32 disableFlags = 0;
        if (slot->unknown00_0 != 0) {
          int result = character->IsEnableArts(-1, i, 0, gf::unknown020);
          if (chainAttack->IsProc(true)) {
            result &= ~0x80;
          }
          if ((result & ~0x700) == 0) {
            isEnable = true;
          } else {
            disableFlags = (result & 6) | ((result >> 7) & 1);
          }
        }
        gf::GfMenuReference::setArtsPaletteEnable(i, isEnable, disableFlags);
      }
    }

    for (u32 i = 0; i < 4; i++) {
      gf::GfMenuReference::setReversePaletteBtnState(i, 0, i != 0 || Utility::IsSatisfyCondition(6));
      if (isReverse) {
        gf::GfMenuReference::setReversePaletteBtnState(i, 1, i == 3 ? unknown44_2 : i == 0 ? unknown44_1 : true);
        gf::GfMenuReference::setReversePaletteBtnState(i, 2, i == 3 ? unknown44_6 != 0 : i == 2 ? unknown44_5 != 0 : i == 1 ? unknown44_4 != 0 : i == 0 ? unknown44_3 != 0 : false);
      } else {
        gf::GfMenuReference::setReversePaletteBtnState(i, 1, false);
        gf::GfMenuReference::setReversePaletteBtnState(i, 2, false);
      }
    }
    unknown44_1 = false;
    unknown44_2 = false;
    unknown44_3 = false;
    unknown44_4 = false;
    unknown44_5 = false;
    unknown44_6 = false;
  } else {
    gf::GfMenuReference::setWeaponJustRange(false);
  }

  HateRingManager *hateRing = HateRingManager::get();
  if (hateRing != nullptr) {
    u32 hateNum = hateRing->GetHateEnemyNumAll();
    for (int i = 0; i < 3; i++) {
      gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(i);
      if (driver != gf::unknown020) {
        gf::GfObjProperty *property = gf::GfObjUtil::getProperty(driver);
        if (property != nullptr) {
          gf::GfObjPropertyDriver *driverProperty = property->getDriver();
          if (driverProperty != nullptr) {
            u32 num = (hateNum >> (i * 10)) & 0x3ff;
            driverProperty->unknown1a0 = num;
            if (hateNum != num << (i * 10)) {
              BattleCharacter *driverCharacter = CharacterManager::get()->GetCharacterConst(driver);
              if (driverCharacter != nullptr) {
                driverCharacter->NotifyHateElse();
              }
            }
          }
        }
      }
    }
  }

  if (!isDisp) {
    unknown44_0 = false;
  } else {
    if (!unknown44_0) {
      for (int i = 0; i < 3; i++) {
        int attributes = 0;
        gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(i);
        if (driver != gf::unknown020) {
          gf::DataParamAcc acc(driver);
          for (int slot = 0; slot < 5; slot++) {
            if (gf::GfGameParty::getBladeBdatId(i, slot) != 0) {
              attributes |= 1 << acc.getAttribute(slot, false);
            }
          }
        }
        unknown3c[i] = attributes;
      }
      unknown44_0 = true;
    }

    int comboId = 0;
    int stage = 0;
    if (target != nullptr) {
      comboId = target->GetCharacterParameterConst(true)->GetFightComboDataConst()->unknown00;
      stage = target->unknown180.unknownaa4_0;
    }
    bool isChainGauge = chainAttack->unknown19e4_6;
    for (int i = 0; i < 3; i++) {
      GROUP_DATA &group = DataManager::get()->unknown10758[i];
      int level = 0;
      f32 recast = 0.0f;
      if (isChainGauge) {
        level = chainAttack->GetSpAttackLevel(i);
      } else {
        gf::GF_OBJ_HANDLE *bladeHandle = gf::GfGameParty::getHandleBlade(i, -1);
        if (BattleCharacter *blade = CharacterManager::get()->GetCharacterConst(bladeHandle)) {
          if (const CharacterParameter *bladeParameter = blade->GetCharacterParameterConst(true)) {
            recast = bladeParameter->GetArtsPaletteDataConst(-1)->GetSlotDataConst(15, false).unknown04;
            if (recast >= 1.0f) {
              level = 4;
              recast = 0.0f;
            } else if (recast > 0.0f) {
              level = 3;
            } else {
              int k = 0;
              bool isFull;
              f32 slotRecast;
              do {
                slotRecast = bladeParameter->GetArtsPaletteDataConst(-1)->GetSlotDataConst(k, false).unknown04;
                isFull = !(slotRecast < 1.0f);
                level += isFull;
              } while (++k < 3 && isFull);
              recast = slotRecast < 1.0f ? slotRecast : 0.0f;
            }
          }
        }
      }

      bool isCombo = stage > 0 && level > 0 && target != nullptr;
      for (int j = 0; j < 5; j++) {
        GROUP_BLADE_DATA *data = group.unknown001(j);
        if (data->unknown28_3) {
          data->unknown28_1 = false;
          data->unknown28_2 = false;
          gf::GF_OBJ_HANDLE *blade = gf::GfGameParty::getHandleBlade(i, j);
          if (blade != gf::unknown020) {
            gf::GfObjProperty *property = gf::GfObjUtil::getProperty(blade);
            if (property != nullptr) {
              gf::GfObjPropertyBlade *bladeProperty = property->getBlade();
              if (bladeProperty != nullptr) {
                bool isEnd;
                f32 ratio;
                if (isChainGauge) {
                  ratio = chainAttack->GetSpAttackRecast(i, j);
                  isEnd = ratio >= 1.0f;
                } else if (data->IsCoolTimeEnd()) {
                  isEnd = true;
                  ratio = 1.0f;
                } else {
                  ratio = data->GetCoolTimeRatio();
                  isEnd = false;
                }
                bladeProperty->unknown1b0 = ratio;
                bladeProperty->unknown1a4 = static_cast<u32>(data->unknown00);
                bladeProperty->unknown1ac = recast;
                bladeProperty->unknown1a8 = level;
                if (!isChainGauge) {
                  bool isFightCombo = false;
                  bool isElementalCombo = false;
                  if (isEnd) {
                    // The block is needed: without it one row differs, and neither a helper (returning or filling the flag) nor a second `if (isEnd && isCombo)` gives the game's code.
                    {
                      const ARTS_PALETTE_DATA *bladePalette = parameter->GetArtsPaletteDataConst(j);
                      bool isReady1 = (bladePalette->unknown233_0 >> 2) & 1;
                      bool isReady2 = (bladePalette->unknown233_0 >> 3) & 1;
                      bool isReady3 = (bladePalette->unknown233_0 >> 4) & 1;
                      switch (comboId) {
                      case 1:
                        isFightCombo = isReady1;
                        break;
                      case 2:
                        isFightCombo = isReady2;
                        break;
                      case 3:
                        isFightCombo = isReady3;
                        break;
                      }
                    }

                    if (isCombo) {
                      gf::DataParamAcc acc(blade);
                      int attribute = acc.getAttribute(-1, false);
                      BattleCharacter *bladeCharacter = CharacterManager::get()->GetCharacterConst(blade);
                      isElementalCombo =
                          target->unknown180.IsEnableElementalCombo(attribute, level, true, bladeCharacter != nullptr && bladeCharacter->IsBlade() && bladeCharacter->unknowncc8 == 1003);
                    }
                  }
                  bladeProperty->unknown1b4.unknown006(0, isFightCombo);
                  bladeProperty->unknown1b4.unknown006(1, isElementalCombo);
                  data->unknown28_1 = isFightCombo;
                  data->unknown28_2 = isElementalCombo;
                }
              }
            }
          }
        }
      }
    }
  }

  u32 attributeFlags = 0;
  for (int i = 0; i < 3; i++) {
    gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(i);
    if (driver != gf::unknown020) {
      gf::DataParamAcc acc(driver);
      attributeFlags |= 1 << acc.getAttribute(-1, false);
    }
  }

  if (isLock && target != nullptr) {
    int combo = target->unknown180.GetElementalComboID(false);
    u8 stage = target->unknown180.unknownaa4_0;
    int first = BattleGlobal::get()->GetFirstStageElementalComboData(combo);
    setElemComboRoot(0, first, 0, attributeFlags, partyId, stage < 1);
    const BattleGlobal::ELEMENTAL_COMBO_FLOW_DATA *flow = BattleGlobal::get()->GetElementalComboFlowData(first);
    int count = 0;
    for (int i = 1; i < 9; i++) {
      if (flow->unknown02[i][0] != 0) {
        setElemComboRoot(count == 0 ? 1 : 2, flow->unknown02[i][0], i, attributeFlags, partyId, stage < 2);
        const BattleGlobal::ELEMENTAL_COMBO_FLOW_DATA *child = BattleGlobal::get()->GetElementalComboFlowData(flow->unknown02[i][0]);
        int childCount = 0;
        for (int j = 1; j < 9; j++) {
          if (child->unknown02[j][0] != 0) {
            setElemComboRoot(count == 0 ? (childCount == 0 ? 3 : 4) : (childCount == 0 ? 5 : 6), child->unknown02[j][0], j, attributeFlags, partyId, stage < 3);
            childCount++;
          }
        }
        for (; childCount < 2; childCount++) {
          setElemComboRoot(count == 0 ? (childCount == 0 ? 3 : 4) : (childCount == 0 ? 5 : 6), 0, 0, attributeFlags, partyId, stage < 3);
        }
        count++;
      }
    }
    for (; count < 2; count++) {
      setElemComboRoot(count == 0 ? 1 : 2, 0, 0, attributeFlags, partyId, stage < 2);
    }
  } else {
    // Ruling 8: UpdateMenuData (0x710008dba8) resets roots 0 through 5, then 4 again, not 6.
    // A loop for 0 through 5 gives 1532 instructions instead of 1631; iterating over all seven indices gives 1496.
    setElemComboRoot(0, 0, 0, attributeFlags, partyId, true);
    setElemComboRoot(1, 0, 0, attributeFlags, partyId, true);
    setElemComboRoot(2, 0, 0, attributeFlags, partyId, true);
    setElemComboRoot(3, 0, 0, attributeFlags, partyId, true);
    setElemComboRoot(4, 0, 0, attributeFlags, partyId, true);
    setElemComboRoot(5, 0, 0, attributeFlags, partyId, true);
    setElemComboRoot(4, 0, 0, attributeFlags, partyId, true);
  }

  u8 effect = DataManager::get()->unknown132a3;
  gf::GfMenuReference::setElementComboParty(1, effect, effect == 0 ? 0.0f : 1.0f);
}

void UIManager::UpdateElementalComboUI() { unknown08.unknown002(); }

void UIManager::ExitElementalComboDirectionUI(u32 id) {
  if (id != 0 && !unknown08.unknown0d && unknown08.unknown08 == id) {
    gf::GfMenuObjElementEff::cancel(unknown08.unknown00);
    unknown08.unknown0d = true;
  }
}

void UIManager::SetKakuseiData(bool isEnableKakusei, bool isKakusei, f32 kakuseiRestTimeRatio) {
  this->unknown1c = isEnableKakusei;
  this->unknown18 = kakuseiRestTimeRatio;
  this->unknown1d = isKakusei;
}

void UIManager::RegisterRescueUI(gf::GF_OBJ_HANDLE *handle) { unknown20 = handle; }

u32 UIManager::StartElementalComboDirectionUI(int attribute) {
  if (unknown08.unknown00 == nullptr) {
    unknown08.unknown00 = gf::GfMenuCallContext::create();
  } else {
    unknown08.unknown00->reset();
  }

  u32 id = 0;
  if (unknown08.unknown00 != nullptr) {
    id = unknown38;
    unknown38 = id < 0xfffffffe ? id + 1 : 1;
    gf::GfMenuObjElementEff::StartParam param;
    param.attribute = attribute;
    gf::GfMenuObjElementEff::start(unknown08.unknown00, param);
  }

  unknown08.unknown08 = id;
  unknown08.unknown0c = attribute;
  unknown08.unknown0d = false;
  return id;
}

void UIManager::DispChainUI(gf::GF_OBJ_HANDLE *handle) {
  gf::GfMenuObjChainIcon::OpenParam param;
  param.unknown00 = handle;
  gf::GfMenuObjChainIcon::open(param);
}

void UIManager::NotifyMapChange() {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_MNU_TUTORIAL);
  int top = Bdat::getIdTop(bdat);
  int base = 0xc710 - top;
  if (gf::GfGameFlag::getLocal(1, base + 0xc) != 0) {
    gf::GfGameFlag::setLocal(1, base + 0xd, 1);
  }
}

void UIManager::RegisterTutorial(u32 tutorial, f32 time, bool isRequest) {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_MNU_TUTORIAL);
  int top = Bdat::getIdTop(bdat);
  if (gf::GfGameFlag::getLocal(1, tutorial + 0xc710 - top) == 0) {
    unknown30 |= 1 << (tutorial - 1);
    unknown34 = unknown34 > time ? unknown34 : time;
    if (isRequest) {
      unknown45_1 = true;
      unknown45_2 = tutorial != 1;
    }
  }
}

void UIManager::DispSystemMessageUI(const BattleCharacter *character, int message, bool flag) {
  gf::GfMenuObjDamageBuff::OpenParam param;
  param.unknown00 = !flag;
  param.unknown10 = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF_MS);
  param.unknown18 = BtlSystemBalanceAccess::get()->unknownc6[message];
  param.unknown20 = character->unknown10;
  param.unknown20.y += character->GetCharacterParameterConst(true)->unknown38;
  gf::GfMenuObjDamageBuff::open(param);
}

void UIManager::DispUniteComboUI(const mm::Vec3 &position, int attribute, int combo) {
  gf::GfMenuObjDamageBuff::OpenUniteParam param;
  param.unknown10 = position;
  param.unknown00 = attribute;
  param.unknown04 = combo;
  gf::GfMenuObjDamageBuff::openUniteCombo(param);
}

void UIManager::DispBuffUI(const mm::Vec3 &position, int buff, bool flag) {
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF);
  u8 name = Bdat::getValCheck(bdat, "Name", buff, 1);
  if (name) {
    u32 textId = name;
    gf::GfMenuObjDamageBuff::OpenParam param;
    param.unknown00 = !Bdat::getFlagVal(bdat, "Flag", buff, "Buff");
    param.unknown04 = flag;
    param.unknown1c = static_cast<u16>(Bdat::getValCheck(bdat, "Icon", buff, 2));
    param.unknown10 = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF_MS);
    param.unknown18 = textId;
    param.unknown20 = position;
    gf::GfMenuObjDamageBuff::open(param);
  }
}

void UIManager::DispElementalEffectUI(gf::GF_OBJ_HANDLE *handle, int caption) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return;
  }
  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter == nullptr) {
    return;
  }
  u8 name = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_ELEMENTAL_EFFECT), "Caption", caption, 1);
  if (name) {
    u32 textId = name;
    gf::GfMenuObjDamageBuff::OpenParam param;
    param.unknown00 = !character->IsPlayer();
    param.unknown10 = gf::GfDataBdat::getFP(gf::BDAT_BTL_BUFF_MS);
    param.unknown18 = textId;
    param.unknown20 = character->unknown10;
    param.unknown20.y += parameter->unknown38;
    gf::GfMenuObjDamageBuff::open(param);
  }
}

void UIManager::DispUniteComboUI(int unknown00, int unknown04, u16 name0, u16 name1, u16 name2, u8 argument0, u8 argument1, u8 argument2) {
  gf::GfMenuObjBattleTelop::OpenUniteParam param;
  param.unknown00 = unknown00;
  param.unknown04 = unknown04;
  if (name0 != 0) {
    gf::GfMenuObjBattleTelop::OpenUniteParam::unknown008 step = {0, argument0, name0};
    param.unknown08.push_back(step);
  }
  if (name1 != 0) {
    gf::GfMenuObjBattleTelop::OpenUniteParam::unknown008 step = {1, argument1, name1};
    param.unknown08.push_back(step);
  }
  if (name2 != 0) {
    gf::GfMenuObjBattleTelop::OpenUniteParam::unknown008 step = {2, argument2, name2};
    param.unknown08.push_back(step);
  }
  gf::GfMenuObjBattleTelop::openUniteCombo(param);
}

void UIManager::NotifyInput(INPUT_TYPE type, int value) {
  switch (type) {
  case INPUT_TYPE_ARTS_PALETTE:
    gf::GfMenuObjArtsPalette::push(value);
    break;
  case INPUT_TYPE_BLADE_CHANGE:
    gf::GfMenuObjBladeChange::pushBladeChange(value);
    break;
  case INPUT_TYPE_SPECIAL_GAUGE:
    gf::GfMenuObjSpecialGauge::push();
    break;
  case INPUT_TYPE_REVERSE_PALETTE_0:
    unknown44_3 = true;
    break;
  case INPUT_TYPE_REVERSE_PALETTE_1:
    unknown44_4 = true;
    break;
  case INPUT_TYPE_REVERSE_PALETTE_2:
    unknown44_5 = true;
    break;
  case INPUT_TYPE_REVERSE_PALETTE_3:
    unknown44_6 = true;
    break;
  }
}

void UIManager::UpdateRescueUI() {
  if (unknown20 == gf::unknown020) {
    if (unknown28) {
      gf::GfMenuObjActionWindow::closeBattle();
      unknown28 = false;
    }
  } else if (!unknown28) {
    static u32 padKey = gf::pc::StateUtil::getFwPadKey("battle_rescue");
    gf::GfMenuObjActionWindow::OpenParam param;
    param.unknown00 = unknown20;
    param.unknown08 = padKey;
    gf::GfMenuObjActionWindow::openBattle(param);
    unknown28 = true;
  }
  unknown20 = gf::unknown020;
}

void UIManager::UpdateTutorial(const fw::UpdateInfo &updateInfo) {
  u32 tutorials = unknown30;
  if (tutorials != 0) {
    if (BattleGlobal::get()->unknown65de_0 && CharacterManager::get()->IsExistBattleEnemy(nullptr, gf::unknown020, false) && BattleGlobal::get()->IsEnableBattle()) {
      unknown34 -= updateInfo.unknown00;
      if (unknown34 > 0.0f) {
        return;
      }
      if (unknown45_2 && !unknown44_7) {
        return;
      }
      for (int tutorial = 1;; tutorial++) {
        if ((tutorials & 1) != 0) {
          gf::GfMenuManager::startTutorial(tutorial);
        }
        tutorials >>= 1;
        if (tutorials == 0 || tutorial >= TUTORIAL_COUNT) {
          break;
        }
      }
    }
    unknown30 = 0;
    unknown34 = -1.0f;
    unknown45_1 = false;
    unknown45_2 = false;
  }
}

} // namespace btl
