#include "battle/chain_attack_manager.h"

#include "battle/arts_data.h"
#include "battle/battle_global.h"
#include "battle/blade_change_manager.h"
#include "battle/btl_system_balance_access.h"
#include "battle/button_challenge.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/data_manager_battle.h"
#include "battle/group_data.h"
#include "battle/misc_battle.h"
#include "battle/talk_manager_battle.h"
#include "battle/ui_manager_battle.h"
#include "bdat.h"
#include "framework/effect/effect_manager.h"
#include "framework/memory/framework_memory.h"
#include "framework/reference_frame.h"
#include "fw/fw_transform.h"
#include "gf/camera/gimmick/gf_camera_gimmick.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/field/gf_fobj_dropitem.h"
#include "gf/game/gf_game_chain_attack.h"
#include "gf/game/gf_game_inside_battle_lock.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_mount.h"
#include "gf/game/gf_game_party.h"
#include "gf/gf_allocator.h"
#include "gf/menu/call/gf_menu_call_context.h"
#include "gf/menu/object/gf_menu_obj_chain_attack.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/gf_com_transform.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_util.h"
#include "gf/scom/gf_scom_fade.h"
#include "ml/rand.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mm_mtl/rtti.h"
#include "mm_mtl/vector.h"

namespace btl {

constexpr int DAMAGE_RATE_MIN = 1783;
constexpr int DAMAGE_RATE_MAX = 11782;

ChainAttackManager::ChainAttackManager() {
  unknown1938.unknown18 = 0;
  unknown1938.unknown14 = 0.0f;
  unknown1938.unknown10 = 0;
  unknown1938.m_menuCallContext = nullptr;
  unknown1938.unknown00 = nullptr;
  unknown1968 = 0;
  unknown1960 = nullptr;
  unknown1958 = nullptr;
  unknown1970 = 0;
  m_chainAttack = nullptr;
  unknown18 = nullptr;
  for (int i = 0; i < 3; i++) {
    unknown1974[i].unknown001();
  }
}

ChainAttackManager::~ChainAttackManager() {}

void ChainAttackManager::Initialize() { Reset(0); }

void ChainAttackManager::Start(gf::GF_OBJ_HANDLE *handle) {
  Reset(1);
  unknown08 = handle;
  BattleGlobal::get()->unknown65de_6 = true;
  for (int i = 0; i < 3; i++) {
    unknown19e1[i] = 0;
  }
}

void ChainAttackManager::Create() {
  // __LINE__ must be 90 as in the original file: it is an argument of operator new.
#line 90
  ChainAttackManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) ChainAttackManager();
  manager->Initialize();
}

void ChainAttackManager::Destroy() {
  if (get() != nullptr) {
    delete get();
  }
}

void ChainAttackManager::Finalize() {}

// Inferred role: ends the slow and the result camera; original name unknown. Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only
// the match proves; rename if a sibling build gives a symbol. User: Reset (0x7100018314), which takes the address of unknown1958 before DeleteSlow (0x71000183c0). Written in Reset, the address is
// taken after the call; a static helper taking the slow id by value or reference loads it before BattleGlobal.
void ChainAttackManager::PopResultCamera(mm::mtl::IntrusivePtr<fw::Camera> &camera) {
  BattleGlobal::get()->DeleteSlow(unknown1968);
  if (camera.get() != nullptr) {
    fw::CameraManager::get()->unknown20[0].pop(camera, 0.0f);
  }
}

void ChainAttackManager::Reset(int state) {
  if (m_chainAttack != nullptr) {
    gf::GfChainAttack::destroy();
    m_chainAttack = nullptr;
  }
  mm::mtl::safeRelease(unknown18);
  if (unknown1970 != 0) {
    if (fw::EffectManager::get() != nullptr) {
      fw::EffectManager::get()->dead(unknown1970);
    }
    unknown1970 = 0;
  }
  PopResultCamera(unknown1958);
  mm::mtl::safeRelease(unknown1960);
  unknown1958 = nullptr;
  unknown1960 = nullptr;
  unknown1968 = 0;
  for (int i = 0; i < 3; i++) {
    unknown1974[i].unknown001();
  }
  unknown20.clear();
  unknown1938.unknown002();
  for (int i = 0; i < 3; i++) {
    unknown19d2[i] = 3;
  }
  for (int i = 0; i < 3; i++) {
    unknown19e1[i] = 0;
  }
  unknown08 = gf::unknown020;
  unknown19cc = DAMAGE_RATE_MIN;
  unknown19c8 = 0;
  unknown19ca = 0;
  unknown1930 = 0;
  unknown1934 = 0;
  unknown1920 = 0.0f;
  unknown1924 = 0.0f;
  unknown1928 = 0.0f;
  unknown192c = 0.0f;
  unknown19ce = state;
  unknown19cf = 0;
  _19d0 = 0;
  unknown19d1 = 0;
  unknown19d5 = 0;
  unknown19df = 0;
  unknown19e0 = 0;
  unknown19e4_0 = 0;
  unknown19e4_1 = 0;
  unknown19e4_2 = 0;
  unknown19e4_3 = 0;
  unknown19e4_4 = 0;
  unknown19e4_5 = 0;
  unknown19e4_6 = 0;
  unknown19e4_7 = 0;
  unknown19e5_0 = 0;
  unknown19e5_1 = 0;
}

void ChainAttackManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void ChainAttackManager::PreUpdateProc(const fw::UpdateInfo &) { unknown19e4_4 = false; }

bool ChainAttackManager::IsExitChainAttack(int group) const {
  if (BattleGlobal::get()->IsGameOver()) {
    return true;
  }
  if (!BattleGlobal::get()->IsEnableBattle()) {
    return true;
  }
  if (group < 0) {
    group = unknown19d1;
  }
  // The game loads CharacterManager after getHandleDriver (0x71000186d0); as one expression it is loaded before the call (106 instructions).
  gf::GF_OBJ_HANDLE *handle = gf::GfGameParty::getHandleDriver(unknown19d2[group]);
  BattleCharacter *driver = CharacterManager::get()->GetCharacterConst(handle);
  if (driver == nullptr || !driver->IsBattle() || driver->IsDead(0)) {
    return true;
  }
  if (driver->unknownf93_3) {
    return true;
  }
  const CharacterParameter *driverParameter = driver->GetCharacterParameterConst(true);
  if (driverParameter == nullptr) {
    return true;
  }
  if (!driverParameter->unknown5df_6) {
    BattleCharacter *buddy = CharacterManager::get()->GetCharacterConst(driverParameter->unknown10);
    if (buddy == nullptr || !buddy->IsBattle() || buddy->IsDead(0)) {
      return true;
    }
  }
  if (gf::GfGameInsideBattleLock::get()->unknown20 && !gf::GfGameInsideBattleLock::isInside(unknown08)) {
    return true;
  }
  BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown08);
  if (target == nullptr || target->IsDead(2)) {
    return true;
  }
  const CharacterParameter *targetParameter = target->GetCharacterParameterConst(true);
  if (targetParameter == nullptr) {
    return true;
  }
  // One condition for both bounds gives the game's branches; two ifs give cset, and without driverY and targetY the loads change order.
  f32 driverY = driver->unknown10.y;
  f32 targetY = target->unknown10.y;
  if (targetY + targetParameter->unknown30 < driverY - 10.0f || driverY < targetY - (target->unknownf8f_7 ? target->unknownec + 10.0f : 10.0f)) {
    return true;
  }
  return false;
}

void ChainAttackManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

void ChainAttackManager::RecoveryRecastAll(f32 recast) {
  int num = unknown19d5;
  for (int i = 0; i < num; i++) {
    u8 group = unknown19d2[i];
    SP_ATTACK_DATA &data = unknown1974[group];
    for (int j = 0; j < 3; j++) {
      if (data.unknown00[j].unknown04 >= 0) {
        data.unknown00[j].unknown00 = mm::clamp(data.unknown00[j].unknown00 + recast, 0.0f, 1.0f);
      }
    }
  }
}

void ChainAttackManager::RecoveryRecastOne(int group, f32 recast) {
  SP_ATTACK_DATA &data = unknown1974[group];
  for (int j = 0; j < 3; j++) {
    if (data.unknown00[j].unknown04 >= 0) {
      data.unknown00[j].unknown00 = mm::clamp(data.unknown00[j].unknown00 + recast, 0.0f, 1.0f);
    }
  }
}

void ChainAttackManager::TurnButtonChllengeResultProc(TURN_BTN_RESULT_TYPE type) {
  if (type == TURN_BTN_RESULT_TYPE_UNKNOWN_0) {
    for (int i = 0; i < 3; i++) {
      unknown1974[i].unknown18 = mm::clamp<int>(unknown1974[i].unknown18 + 1, 1, 3);
    }
    RecoveryRecastAll(0.5f);
  } else if (type == TURN_BTN_RESULT_TYPE_UNKNOWN_1) {
    for (int i = 0; i < 3; i++) {
      unknown1974[i].unknown18 = mm::clamp<int>(unknown1974[i].unknown18 - 1, 1, 3);
    }
  }
}

int ChainAttackManager::GetAttrOrder(int attr) const {
  for (int i = 0; i < 9; i++) {
    u8 order = unknown19d6[i];
    if (order == 0) {
      break;
    }
    if (order == attr) {
      return i;
    }
  }
  return -1;
}

f32 ChainAttackManager::GetBonusRate() const {
  f32 rate = 0.0f;
  if (unknown19ce == STATE_NONE) {
    return rate;
  }
  if (unknown19ce >= STATE_RESULT && unknown192c >= 0.2f) {
    return rate;
  }
  return NextFloat(static_cast<f32>(BtlSystemBalanceAccess::get()->unknown76) * 0.01f);
}

void ChainAttackManager::AddDamageRate(int rate) {
  if (rate != 0 && unknown19ce >= STATE_START_WAIT && unknown19ce < STATE_RESULT) {
    unknown19cc = mm::clamp<int>(unknown19cc + rate, DAMAGE_RATE_MIN, DAMAGE_RATE_MAX);
  }
}

// Inferred role: color of a 15 bit balance value (5 bits per channel, out of 30) with an alpha; original name unknown.
static inline mm::Col4 unknown001(u16 color, f32 alpha) { return mm::Col4((color >> 10) * (1.0f / 30.0f), ((color >> 5) & 0x1f) * (1.0f / 30.0f), (color & 0x1f) * (1.0f / 30.0f), alpha); }

// Inferred role: makes a character that is not idle show up again for the chain attack; original name unknown.
static inline void unknown002(BattleCharacter *character) {
  if (character->unknown107c != BattleCharacter::ACTION_ID_IDLE) {
    if (character->IsBattle()) {
      character->SetAction(BattleCharacter::ACTION_ID_IDLE, false, true, 0, 0.0f);
    }
    character->ResetAlphaRate(-1);
    character->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(17), 1.0f, 0.00333333365f, true);
  }
}

// Ruling 8: sharing the combo cleanup between states 2 and 7 gives 720 instructions instead of 734.
// The fades are written out. As one helper with the frame count they give 727 instructions against 734 (arguments by value, the two loads become one) and 720 (by reference).
bool ChainAttackManager::ChainAttackStartDirectionProc() {
  int state = unknown1938.unknown18;
  switch (state) {
  case 0: {
    const BtlSystemBalanceAccess::unknown000 &fade = BtlSystemBalanceAccess::get()->unknown6c[0];
    mm::Col4 color = unknown001(fade.unknown00, 1.0f);
    gf::SCOM_FADE::create(2, fade.unknown02, color);
    state = 1;
    break;
  }
  case 1:
    if (gf::GfGameManager::isFading(-1)) {
      break;
    }
    state = 2;
  case 2: {
    if (BladeChangeManager::get()->IsProcDisableCancel()) {
      break;
    }
    int num = unknown19d5;
    CharacterManager *manager = CharacterManager::get();
    for (int i = 0; i < num; i++) {
      u8 party = unknown19d2[i];
      gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(party);
      BladeChangeManager::get()->FinishBladeChange(driver);
      unknown002(manager->GetCharacterConst(driver));
      unknown002(manager->GetCharacterConst(gf::GfGameParty::getHandleBlade(party, -1)));
    }
    BattleGlobal::get()->DeleteElementalComboCamera();
    BattleGlobal::get()->SetElementalComboImmortal(gf::unknown020);
    BattleGlobal::get()->DeleteUniteComboDirection();
    state = 3;
    break;
  }
  case 3:
    ModifyPosition();
    state = 4;
    break;
  case 4: {
    m_chainAttack = gf::GfChainAttack::create();
    if (m_chainAttack == nullptr) {
      const BtlSystemBalanceAccess::unknown000 &fade = BtlSystemBalanceAccess::get()->unknown6c[0];
      mm::Col4 color = unknown001(fade.unknown00, 0.0f);
      gf::SCOM_FADE::create(2, fade.unknown03, color);
      unknown1938.unknown002();
      return true;
    }
    state = 5;
    break;
  }
  case 5: {
    if (m_chainAttack->getState() != 2) {
      break;
    }
    int num = unknown19d5;
    for (int i = 0; i < num; i++) {
      u8 party = unknown19d2[i];
      gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(party);
      if (driver == gf::unknown020) {
        continue;
      }
      BattleCharacter *character = CharacterManager::get()->GetCharacterConst(driver);
      if (character == nullptr) {
        continue;
      }
      gf::GF_OBJ_HANDLE *handle = m_chainAttack->getDriverByPartyId(party);
      if (handle == gf::unknown020) {
        continue;
      }
      gf::GfObjAcc acc(handle);
      gf::GfObj *object = acc.getObj();
      acc.setAlphaNormal(1.0f);
      gf::GfComTransform *transform = object->getComponent<gf::GfComTransform>();
      if (transform != nullptr) {
        const BtlSystemBalanceAccess *balance = BtlSystemBalanceAccess::get();
        fw::Transform &local = transform->unknown001()->unknown002();
        local.unknown00.x = balance->unknown80[i][0] * 0.05f;
        local.unknown00.z = balance->unknown80[i][1] * 0.05f;
      }
      gf::GfComAsm *comAsm = object->getComponent<gf::GfComAsm>();
      u32 motion;
      if (comAsm != nullptr) {
        if (i == 0) {
          motion = 1;
        } else {
          int value = static_cast<int>(ml::mtRandf1() * 426.0f);
          // Weighted choice out of 426; the loop gives the game's branch for the first weight and its cinc for the other two (0x710001b940 to 0x710001b96c).
          static const int weights[] = {128, 255, 43};
          int total = 0;
          for (motion = 0; motion < 2; motion++) {
            total += weights[motion];
            if (value < total) {
              break;
            }
          }
        }
        static const char *const formats[] = {"S_%02d_btidle", "S_%02d_weaponchange_01", "S_cheer"};
        mm::mtl::FixStr<32> name;
        int weaponType = character->GetWeaponType(true);
        if (!comAsm->setState(name.format(formats[motion], weaponType).c_str())) {
          motion = 0;
        }
      } else {
        motion = 0;
      }
      if (motion == 2) {
        gf::GfWeapon *weapon = m_chainAttack->getWeaponByPartyId(party);
        if (weapon != nullptr) {
          for (int hand = 0; hand < 2; hand++) {
            if (weapon->getCurrentHandles()[hand] != gf::unknown020) {
              gf::GfObjAcc weaponAcc(weapon->getCurrentHandles()[hand]);
              weaponAcc.setAlphaNormal(0.0f);
            }
          }
        }
      } else {
        gf::GfObjUtil::resetWeaponMotion(handle, static_cast<gf::OPTMNT>(-1));
        if (character->IsEnableBattleFace()) {
          comAsm->easeIn("S_eye_battle", 0.01f, static_cast<gf::AnimLayer>(3));
        }
      }
      unknown1938.unknown19[i] = motion;
      if (i == 0) {
        u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_CHAIN_ATTACK_START);
        int id = character->unknowncc8;
        int type = character->GetWeaponType(true);
        mm::mtl::FixStr<32> name;
        const char *column = (motion != 0 ? name.format("Wpn%02db", type) : name.format("Wpn%02d", type)).c_str();
        mm::mtl::IntrusivePtr<fw::Camera> camera = gf::GimmickCamera::create(reinterpret_cast<const char *>(Bdat::getValCheck(bdat, column, id, 7)), handle);
        fw::CameraManager::get()->unknown20[1].push(camera, 0.0f);
        gf::GimmickCamera *gimmick = camera.get() != nullptr ? mm::mtl::dynamicCast<gf::GimmickCamera>(camera.get()) : nullptr;
        gimmick->setCollision(true);
        gimmick->play();
        unknown1938.unknown00 = camera;
      }
    }
    fw::EffectManager *manager = fw::EffectManager::get();
    if (manager != nullptr) {
      u32 effect = manager->create("cmn_000_050", nullptr, true);
      unknown1938.unknown10 = effect;
      if (effect != 0) {
        manager->setParam(effect, mm::Vec3::zero, mm::Vec3::unit);
        manager->setViewnum(effect, 1);
      }
    }
    if (!unknown19e4_4) {
      TalkManager::get()->PlayNarrationVoice(static_cast<TalkManager::NARRATION_TYPE>(3), 1, 2);
      unknown19e4_4 = true;
    }
    unknown1938.m_menuCallContext = gf::GfMenuCallContext::create();
    if (unknown1938.m_menuCallContext != nullptr) {
      gf::GfMenuObjChainAttack::openStart(unknown1938.m_menuCallContext);
    }
    const BtlSystemBalanceAccess::unknown000 &fade = BtlSystemBalanceAccess::get()->unknown6c[0];
    mm::Col4 color = unknown001(fade.unknown00, 0.0f);
    gf::SCOM_FADE::create(2, fade.unknown03, color);
    state = 6;
    break;
  }
  case 6: {
    const BtlSystemBalanceAccess *balance = BtlSystemBalanceAccess::get();
    f32 waitTime = balance->unknown7d;
    unknown1938.unknown14 += 1.0f;
    if (unknown1938.unknown14 < waitTime) {
      break;
    }
    const BtlSystemBalanceAccess::unknown000 &fade = balance->unknown6c[1];
    mm::Col4 color = unknown001(fade.unknown00, 1.0f);
    gf::SCOM_FADE::create(2, fade.unknown02, color);
    unknown1938.unknown14 = 0.0f;
    state = 7;
    break;
  }
  case 7: {
    if (gf::GfGameManager::isFading(-1)) {
      break;
    }
    unknown1938.unknown14 += 1.0f;
    if (unknown1938.unknown14 < 60.0f && (BattleGlobal::get()->unknown5e8.IsProc() || !UIManager::get()->unknown44_7)) {
      break;
    }
    if (unknown1938.unknown00.get() != nullptr) {
      fw::CameraManager::get()->unknown20[1].pop(unknown1938.unknown00, 0.0f);
      unknown1938.unknown00 = nullptr;
    }
    gf::GfChainAttack::destroy();
    m_chainAttack = nullptr;
    if (unknown1938.unknown10 != 0 && fw::EffectManager::get() != nullptr) {
      fw::EffectManager::get()->remove(unknown1938.unknown10);
      unknown1938.unknown10 = 0;
    }
    mm::mtl::safeRelease(unknown1938.m_menuCallContext);
    BattleGlobal::get()->DeleteElementalComboCamera();
    BattleGlobal::get()->SetElementalComboImmortal(gf::unknown020);
    BattleGlobal::get()->DeleteUniteComboDirection();
    state = 8;
    break;
  }
  case 8: {
    const BtlSystemBalanceAccess::unknown000 &fade = BtlSystemBalanceAccess::get()->unknown6c[1];
    mm::Col4 color = unknown001(fade.unknown00, 0.0f);
    gf::SCOM_FADE::create(2, fade.unknown03, color);
    unknown1938.unknown002();
    return true;
  }
  }
  unknown1938.unknown18 = state;
  return false;
}

void ChainAttackManager::ModifyPositionDriver(gf::GF_OBJ_HANDLE *driver) {
  BattleCharacter *driverCharacter = CharacterManager::get()->GetCharacterConst(driver);
  if (driverCharacter == nullptr || !driverCharacter->IsBattle()) {
    return;
  }
  driverCharacter->ResetAlphaRate(-1);
  driverCharacter->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(17), 1.0f, 0.00333333365f, true);
  mm::Vec3 driverPos = driverCharacter->unknown10;
  const CharacterParameter *driverParameter = driverCharacter->GetCharacterParameterConst(true);
  if (driverParameter == nullptr) {
    return;
  }
  BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown08);
  if (target == nullptr) {
    return;
  }
  const CharacterParameter *targetParameter = target->GetCharacterParameterConst(true);
  if (targetParameter == nullptr) {
    return;
  }

  f32 attackDistance = 0.0f;
  const ARTS_PALETTE_DATA *palette = driverParameter->GetArtsPaletteDataConst(-1);
  const ARTS_SLOT_DATA *slot = nullptr;
  for (int i = 0; i < 3; i++) {
    slot = &palette->GetSlotDataConst(i, false);
    if (slot->unknown00_0 != 0) {
      break;
    }
    slot = nullptr;
  }
  if (slot != nullptr) {
    ARTS_DATA arts;
    slot->GetArtsData(arts);
    attackDistance = driverCharacter->GetArtsAttackDistance(arts);
  }
  f32 moveDistance = attackDistance * 0.8f + driverParameter->unknown2c * 2.0f;
  mm::Vec3 targetPos = target->unknown10;

  if (Misc::CalcLengthXZ(driverPos, targetPos) <= moveDistance && driverCharacter->unknownf90_1) {
    mm::Vec3 turnDirection;
    Misc::CalcDirectionXZ(driverPos, targetPos, turnDirection);
    driverCharacter->TurnDirection(turnDirection, true, false);
    return;
  }

  mm::Vec3 direction;
  direction.x = driverPos.x - targetPos.x;
  direction.y = driverPos.y - targetPos.y;
  direction.z = driverPos.z - targetPos.z;
  if (!Misc::NormalizeXZ(direction)) {
    return;
  }
  mm::Vec3 endPos = direction * moveDistance;
  endPos += targetPos;
  f32 landHeight = driverCharacter->GetPosLandHeight(endPos, 0.5f, -1.0f);
  if (landHeight > endPos.y - 2999.0f) {
    f32 groundHeight = Misc::GetLandHeight(endPos, 5.0f, true);
    endPos.y = landHeight > groundHeight ? landHeight : groundHeight;
  } else {
    endPos.y = targetPos.y;
  }

  BattleCharacter::CHECK_VALID_POS_DATA data(endPos, 0.25f);
  data.unknown20 = targetPos;
  data.unknown40 = 8.5f;
  data.unknown44 = 0.5f;
  data.unknown48 = 0.25f;
  data.unknown4c = 0.25f;
  data.unknown50 = 8;
  data.unknown54 = 6;
  data.unknown58 = true;
  bool isValid = driverCharacter->CheckValidPosition(data);
  if (!isValid) {
    data.unknown10 = targetPos;
    data.unknown20 = targetPos;
    data.unknown40 = 8.5f;
    data.unknown44 = 0.5f;
    data.unknown48 = targetParameter->unknown2c + driverParameter->unknown2c;
    data.unknown4c = 0.25f;
    data.unknown50 = 8;
    data.unknown54 = 6;
    data.unknown58 = false;
    data.unknown30 = direction;
    data.unknown59 = true;
    isValid = driverCharacter->CheckValidPosition(data);
  }
  if (isValid) {
    endPos = data.unknown00;
    driverCharacter->SetPosition(endPos, true);
    mm::Vec3 warpDirection;
    Misc::CalcDirectionXZ(endPos, targetPos, warpDirection);
    driverCharacter->SetWarpPostureByDir(warpDirection);
  } else {
    mm::Vec3 turnDirection;
    Misc::CalcDirectionXZ(driverPos, targetPos, turnDirection);
    driverCharacter->TurnDirection(turnDirection, true, false);
  }
  driverCharacter->unknown050();
}

void ChainAttackManager::ModifyPositionBlade(gf::GF_OBJ_HANDLE *driver, gf::GF_OBJ_HANDLE *blade) {
  BattleCharacter *driverCharacter = CharacterManager::get()->GetCharacterConst(driver);
  BattleCharacter *bladeCharacter = CharacterManager::get()->GetCharacterConst(blade);
  if (bladeCharacter == nullptr) {
    return;
  }
  bladeCharacter->ResetAlphaRate(-1);
  bladeCharacter->RegisterAlphaAnimation(static_cast<BattleCharacter::ALPHA_PROC_ID>(17), 1.0f, 0.00333333365f, true);
  if (driverCharacter == nullptr || !driverCharacter->IsBattle() || !bladeCharacter->IsBattle()) {
    return;
  }
  mm::Vec3 driverPos;
  if (driverCharacter->unknownf8d_5) {
    driverPos = driverCharacter->unknown20;
  } else {
    driverPos = driverCharacter->unknown10;
  }
  BattleCharacter *target = CharacterManager::get()->GetCharacterConst(unknown08);
  if (target == nullptr) {
    return;
  }
  mm::Vec3 targetPos = target->unknown10;
  mm::Vec3 direction;
  Misc::CalcDirectionXZ(driverPos, targetPos, direction);
  mm::Vec3 position;
  BattleCharacter::CALC_BLADE_MOVE_POS_PARAM param;
  param.unknown00 = driverCharacter;
  param.unknown08 = bladeCharacter;
  param.unknown10 = &direction;
  param.unknown18 = 0;
  if (bladeCharacter->GetBladeMovePos(position, &param)) {
    bladeCharacter->SetPosition(position, true);
    mm::Vec3 warpDirection;
    Misc::CalcDirectionXZ(position, driverPos, warpDirection);
    bladeCharacter->SetWarpPostureByDir(warpDirection);
  } else {
    mm::Vec3 turnDirection;
    Misc::CalcDirectionXZ(bladeCharacter->unknown10, driverPos, turnDirection);
    bladeCharacter->TurnDirection(turnDirection, true, false);
  }
  bladeCharacter->unknown050();
}

void ChainAttackManager::ModifyPosition() {
  int num = unknown19d5;
  for (int i = 0; i < num; i++) {
    u8 group = unknown19d2[i];
    gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(group);
    ModifyPositionDriver(driver);
    ModifyPositionBlade(driver, gf::GfGameParty::getHandleBlade(group, -1));
  }
}

void ChainAttackManager::DropAllItem() {
  for (DROP_ITEM_DATA &data : unknown20) {
    int total = data.unknown20.size();
    if (data.unknowna4 > 0) {
      total++;
    }
    if (total > 0) {
      gf::GfFobjDropitem::EmitInfo info;
      info.unknown00 = data.unknown10;
      info.unknown28.setAllocator(fw::FrameworkMemory::getAllocator(5));
      info.unknown28.reserve(total);
      info.unknown54 = data.unknowna0;
      info.unknown10 = data.unknownac;
      info.unknown14 = data.unknownb0;
      if (data.unknowna4 > 0) {
        gf::GfDropitemInfo item;
        item.unknown04.unknown00 = mm::min(data.unknowna8, data.unknowna4);
        item.unknown04.unknown01 = 100;
        item.unknown08 = data.unknowna4;
        info.unknown28.push_back(item);
      }
      for (u32 id : data.unknown20) {
        gf::GfDropitemInfo item;
        item.unknown00 = id;
        item.unknown04.unknown00 = 1;
        item.unknown04.unknown01 = 100;
        info.unknown28.push_back(item);
      }
      gf::GfFobjDropitem::emitDropitems(info);
    }
    int num = data.unknown80.size();
    if (num > 0) {
      gf::GfFobjDropitem::EmitInfo info;
      info.unknown00 = data.unknown10;
      info.unknown28.setAllocator(fw::FrameworkMemory::getAllocator(5));
      info.unknown28.reserve(num);
      info.unknown54 = data.unknowna0;
      info.unknown10 = data.unknownac;
      info.unknown14 = data.unknownb0;
      for (u8 lv : data.unknown80) {
        gf::GfDropitemInfo item;
        // Only the cast matches (0x710001ca3c adds the zero-extended byte). Without it, with a switch, or as `55000 + lv` (ternary or if/else): 437 instructions against 427; with `u8 index` and no
        // cast, also as an if or a clamp: 428.
        u32 index = lv - 1;
        item.unknown00 = index < 3 ? 55001 + static_cast<u8>(index) : 55001;
        item.unknown04.unknown00 = 1;
        item.unknown04.unknown01 = 0;
        item.unknown08 = 0;
        item.unknown0c = BattleGlobal::get()->unknown5b60;
        info.unknown28.push_back(item);
      }
      gf::GfFobjDropitem::emitDropitems(info);
    }
    data.Reset();
  }
  unknown20.clear();
}

void ChainAttackManager::AddDropData(gf::GF_OBJ_HANDLE *handle, int gold, int goldNum, u32 *items, int itemNum, int type, const mm::Vec3 &position, f32 angle, f32 spread) {
  DROP_ITEM_DATA *drop = nullptr;
  for (DROP_ITEM_DATA &entry : unknown20) {
    if (entry.unknown00 == handle) {
      drop = &entry;
      break;
    }
  }
  DROP_ITEM_DATA data;
  if (drop == nullptr) {
    if (unknown20.size() == 32) {
      return;
    }
    drop = &data;
  }
  drop->unknown00 = handle;
  drop->unknown10 = position;
  drop->unknowna0 = type;
  drop->unknownac = angle;
  drop->unknownb0 = spread;
  for (int i = 0; i < itemNum; i++) {
    if (drop->unknown20.full()) {
      drop->unknown20.pop_front();
    }
    drop->unknown20.push(items[i]);
  }
  drop->unknowna4 += gold;
  drop->unknowna8 = drop->unknowna8 > goldNum ? drop->unknowna8 : goldNum;
  if (drop == &data) {
    unknown20.push_back(data);
  }
}

void ChainAttackManager::AddDropHealpotData(gf::GF_OBJ_HANDLE *handle, int num, int lvMin, int lvMax, int type, const mm::Vec3 &position, f32 angle, f32 spread) {
  DROP_ITEM_DATA *drop = nullptr;
  for (DROP_ITEM_DATA &entry : unknown20) {
    if (entry.unknown00 == handle) {
      drop = &entry;
      break;
    }
  }
  DROP_ITEM_DATA data;
  if (drop == nullptr) {
    if (unknown20.size() == 32) {
      return;
    }
    drop = &data;
  }
  drop->unknown00 = handle;
  drop->unknown10 = position;
  drop->unknowna0 = type;
  drop->unknownac = angle;
  drop->unknownb0 = spread;
  for (int i = 0; i < num; i++) {
    int level = lvMax;
    if (lvMax > lvMin) {
      level = (ml::mtRand() >> 2) % (lvMax - lvMin + 1) + lvMin;
    }
    if (drop->unknown80.full()) {
      drop->unknown80.pop_front();
    }
    drop->unknown80.push(static_cast<u8>(level));
  }
  if (drop == &data) {
    unknown20.push_back(data);
  }
}

void ChainAttackManager::UpdateDropPos() {
  for (DROP_ITEM_DATA &drop : unknown20) {
    Misc::GetObjectTransform(drop.unknown00, drop.unknown10, Misc::TRANS_TYPE_POSITION);
    BattleCharacter *character = CharacterManager::get()->GetCharacterConst(drop.unknown00);
    if (character != nullptr) {
      const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
      if (parameter != nullptr) {
        drop.unknown10.y += parameter->unknown38;
      }
    }
  }
}

f32 ChainAttackManager::GetDamageRate() const {
  if (unknown19ce == STATE_NONE) {
    return 1.0f;
  }
  return NextFloat((unknown19cc - DAMAGE_RATE_MIN + 100) * 0.01f);
}

int ChainAttackManager::GetSpAttackLevel(int group) const { return unknown1974[group].unknown18; }

f32 ChainAttackManager::GetSpAttackRecast(int group, int blade) const {
  for (int i = 0; i < 3; i++) {
    int slotBlade = unknown1974[group].unknown00[i].unknown04;
    if (slotBlade >= 0 && slotBlade == blade) {
      return unknown1974[group].unknown00[i].unknown00;
    }
  }

  return 0.0f;
}

void ChainAttackManager::ElementalBurst(int attribute, bool isBurst) {
  if (unknown19ce == STATE_NONE || unknown19ce == STATE_UNKNOWN_22 || unknown19ce >= STATE_RESULT || attribute == 0) {
    return;
  }
  u16 attrMask = static_cast<u16>(unknown19ca | (1 << attribute));
  unknown19ca = attrMask;
  int attrCount = 0;
  for (int i = 1; i < 9; i++) {
    if (attrMask & (1 << i)) {
      attrCount++;
    }
  }
  if (attrCount < 1) {
    return;
  }
  if (unknown19e0 == 0 && unknown19cf <= 8) {
    gf::GfMenuObjChainAttack::openRoundExtend();
    unknown19e4_7 = true;
  }
  if (unknown19df != 0xff) {
    unknown19df++;
  }
  if (unknown19e0 != 0xff) {
    unknown19e0++;
  }
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_BALL_BREAK);
  u16 damageRate = static_cast<u16>(Bdat::getValCheck(bdat, "DamageRate", attrCount, 2));
  if (damageRate != 0 && unknown19ce >= STATE_START_WAIT && unknown19ce < STATE_RESULT) {
    unknown19cc = mm::clamp<int>(unknown19cc + damageRate, DAMAGE_RATE_MIN, DAMAGE_RATE_MAX);
  }
  u16 fbGauge = static_cast<u16>(Bdat::getValCheck(bdat, "FBGauge", unknown19e0, 2));
  int gauge = unknown19c8 + fbGauge;
  if (gauge > 300) {
    gauge = 300;
  }
  unknown19c8 = static_cast<u16>(gauge);
  unknown19e4_2 = gauge >= 300;
  RecoveryRecastAll(0.5f);
  if (!unknown19e4_4) {
    TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE_UNKNOWN_3, 2, 0);
    unknown19e4_4 = true;
  }
  if (isBurst) {
    f32 rate = BtlSystemBalanceAccess::get()->unknown7e * 0.01f;
    f32 time = BtlSystemBalanceAccess::get()->unknown7f * (1.0f / 30.0f);
    unknown1934 = BattleGlobal::get()->RegisterSlow(rate, time, 0.0f);
  }
}

int ChainAttackManager::GetOrderAttr(int order) const {
  if (order >= 0 && order <= 8) {
    return unknown19d6[order];
  }

  return 0;
}

bool ChainAttackManager::IsProc(bool isExcludeStartWait) const {
  if (unknown19ce == STATE_NONE) {
    return false;
  }

  if (isExcludeStartWait && IsStartWait()) {
    return false;
  }

  return true;
}

bool ChainAttackManager::IsResult() const { return unknown19ce >= STATE_RESULT; }

void ChainAttackManager::RecoveryKizuna(int partyId) {
  GROUP_DATA *group = &DataManager::get()->unknown10758[partyId];
  for (int i = 0; i < 5; i++) {
    if (group->GetBladeDataConst(i).unknown28_3) {
      GROUP_BLADE_DATA *blade = group->unknown001(i);
      if (blade->unknown00 < 300.0f) {
        blade->SetGauge(300.0f, false);
      }
    }
  }
}

void ChainAttackManager::AddTotalDamage(u32 damage) {
  if (unknown19ce >= STATE_START_WAIT && unknown19ce < STATE_RESULT) {
    unknown1930 += damage;
  }
}

int ChainAttackManager::GetGroupIndex() const {
  if (unknown19d1 > 2) {
    return -1;
  }

  u8 group = unknown19d2[unknown19d1];
  return group > 2 ? -1 : group;
}

bool ChainAttackManager::IsStartWait() const { return unknown19ce >= STATE_START_WAIT && unknown19ce < STATE_START_WAIT + 3; }

bool ChainAttackManager::IsSelectAction() const { return unknown19ce == STATE_SELECT_ACTION; }

bool ChainAttackManager::IsStopTime() const { return unknown19ce == STATE_SELECT_ACTION; }

bool ChainAttackManager::IsTargetDead() const {
  if (unknown19ce == STATE_NONE) {
    return true;
  }

  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(unknown08);
  if (character == nullptr) {
    return true;
  }

  return character->IsDead(BattleCharacter::DEAD_CHECK_IGNORE_CHAIN_ATTACK);
}

} // namespace btl
