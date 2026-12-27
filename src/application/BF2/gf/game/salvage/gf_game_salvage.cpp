#include "gf/game/salvage/gf_game_salvage.h"

#include "bdat.h"
#include "framework/sound/sound_manager.h"
#include "fw/fw_camera.h"
#include "fw/fw_pad.h"
#include "gf/camera/gimmick/gf_camera_gimmick.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/data/gf_data_map.h"
#include "gf/data/gf_data_util.h"
#include "gf/data/gf_game_flag.h"
#include "gf/event/gf_event.h"
#include "gf/event/gf_evt_model.h"
#include "gf/field/gf_field_sound.h"
#include "gf/game/event/gf_game_event.h"
#include "gf/game/gf_game_manager.h"
#include "gf/game/gf_game_party.h"
#include "gf/game/gf_game_speed.h"
#include "gf/game/gf_game_util.h"
#include "gf/gf_allocator.h"
#include "gf/object/component/animation/gf_com_asm.h"
#include "gf/object/component/behavior/gf_com_behavior_salvage.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/request/gf_req_scom.h"
#include "gmk/gmk_base.h"
#include "gmk/gmk_bdat.h"
#include "gmk/gmk_form.h"
#include "gmk/gmk_form_impl.h" // IWYU pragma: keep (the game instantiates GmkForm::create<GmkFormPc, GmkFormPcnpc> in this unit, after applyPartyForm, at 0x710037c27c)
#include "gmk/gmk_form_pc.h"
#include "gmk/gmk_manager.h"
#include "gmk/gmk_salvage.h"
#include "gmk/gmk_set.h"
#include "ml/dev_pad.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/reference_object.h"

namespace fw {
enum SoundCategory : int;
} // namespace fw

namespace gf {

constexpr u32 POINT_UNKNOWN_255 = 0xff;                 // Inferred role: salvager point max; original name unknown.
constexpr int SE_UNKNOWN_600 = 600;                     // Inferred role: se climb base; original name unknown.
constexpr u16 SCENARIO_CHASE_KIKU_UNKNOWN_4029 = 0xfbd; // Inferred role: scenario chase kiku start; original name unknown.
constexpr u16 SCENARIO_CHASE_KIKU_UNKNOWN_4041 = 0xfc9; // Inferred role: scenario chase kiku end; original name unknown.

static const char *unknown014[] = {
    // Inferred role: camera names; original name unknown.
    nullptr,
    "salvage_dive_start",
    "salvage_dive_success",
    "salvage_dive_great_success",
    "salvage_dive_failure",
    "salvage_climb00",
    "salvage_climb01",
    "salvage_climb02",
    "salvage_climb03",
};

GfGameSalvage::GfGameSalvage(const GfSetupParam &param)
    : m_fsm(getAllocator(ALLOCATOR_UNKNOWN_0)), unknowna0(false), unknownb0(0), unknownb4(0), m_evtModelSalvage(nullptr), m_GAME_VOICE_HANDLE(nullptr), m_climbAnimationType(ANIMATION_UNKNOWN_5),
      unknownd4(0), unknownd8(0) {
  initialize(param);
}

void GfGameSalvage::initialize(const GfSetupParam &) {
  m_fsm.beginSetup(this, STATE_MAX);
  m_fsm.registerState<StateSalvageWait>(STATE_UNKNOWN_0);
  m_fsm.registerState<StateSalvageTBoxCheck>(STATE_UNKNOWN_1);
  m_fsm.registerState<StateSalvageErrorMessage>(STATE_UNKNOWN_2);
  m_fsm.registerState<StateSalvageItemSelect>(STATE_UNKNOWN_3);
  m_fsm.registerState<StateSalvageSetupFadeOut>(STATE_UNKNOWN_4);
  m_fsm.registerState<StateSalvageLoad>(STATE_UNKNOWN_5);
  m_fsm.registerState<StateSalvageSetupFadeIn>(STATE_UNKNOWN_6);
  m_fsm.registerState<StateSalvageSkillCheck>(STATE_UNKNOWN_7);
  m_fsm.registerState<StateSalvageStartVoice>(STATE_UNKNOWN_8);
  m_fsm.registerState<StateSalvageDiveStart>(STATE_UNKNOWN_9);
  m_fsm.registerState<StateSalvageDiveWait>(STATE_UNKNOWN_10);
  m_fsm.registerState<StateSalvageDiveEnd>(STATE_UNKNOWN_11);
  m_fsm.registerState<StateSalvageDiveFadeOut>(STATE_UNKNOWN_12);
  m_fsm.registerState<StateSalvageDiveFadeWait>(STATE_UNKNOWN_13);
  m_fsm.registerState<StateSalvageDiveFadeIn>(STATE_UNKNOWN_14);
  m_fsm.registerState<StateSalvageClimbStart>(STATE_UNKNOWN_15);
  m_fsm.registerState<StateSalvageResult>(STATE_UNKNOWN_16);
  m_fsm.registerState<StateSalvageResultUi>(STATE_UNKNOWN_17);
  m_fsm.registerState<StateSalvagePartyFormDelay>(STATE_UNKNOWN_18);
  m_fsm.registerState<StateSalvageCamWait>(STATE_UNKNOWN_19);
  m_fsm.registerState<StateSalvageFinish>(STATE_UNKNOWN_20);
  m_fsm.endSetup();
  m_fsm.setState(STATE_UNKNOWN_0);
  unknowna0 = true;
}

GfGameSalvage::~GfGameSalvage() {}

void GfGameSalvage::build(const GfSetupParam &param) {
  // __LINE__ must be 160 as in the original file: its value changes the instruction order.
#line 160
  new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfGameSalvage(param);
}

void GfGameSalvage::destroy() {
  GfGameSalvage *salvage = get();
  salvage->finalize();
  delete salvage;
}

void GfGameSalvage::finalize() {
  m_fsm.cleanup();
  unknowna0 = false;
}

bool GfGameSalvage::isInitialized() { return get() != nullptr && get()->unknowna0; }

void GfGameSalvage::update(const fw::UpdateInfo &info) {
  if (get() != nullptr) {
    get()->m_fsm.update(&info);
  }
}

void GfGameSalvage::startSalvage(GF_OBJ_HANDLE *handle) {
  get()->m_GF_OBJ_HANDLE = handle;
  if (GfGameManager::getState() == GF_STATE_UNKNOWN_11 && !GfGameManager::isBattle() && get()->m_fsm.getState()->m_state == STATE_UNKNOWN_0) {
    get()->m_fsm.setState(STATE_UNKNOWN_1);
  }
}

bool GfGameSalvage::isStateWait() { return get()->m_fsm.getState()->m_state == STATE_UNKNOWN_0; }

void GfGameSalvage::cancelSalvage() {}

// Inferred role: creates the gimmick camera of a name of the table; original name unknown. The reference keeps the table from being folded, as in the game.
static inline mm::mtl::IntrusivePtr<fw::Camera> unknown302(const char *const &name, const mm::Vec3 &position, f32 rotation) { return GimmickCamera::create(name, position, rotation); }

void GfGameSalvage::createCameraDiveStart(const mm::Vec3 &position, f32 rotation) {
  fw::CameraManager *manager = fw::CameraManager::get();
  unknown80 = unknown302(unknown014[1], position, rotation);
  static_cast<GimmickCamera *>(unknown80.get())->setAuto(false);
  manager->unknown20[0].push(unknown80, 0.0f);
}

void GfGameSalvage::createCameraDive(AnimationType animation, const mm::Vec3 &position, f32 rotation) {
  fw::CameraManager *manager = fw::CameraManager::get();
  unknown88 = unknown302(unknown014[animation], position, rotation);
  static_cast<GimmickCamera *>(unknown88.get())->setAuto(false);
  manager->unknown20[0].push(unknown88, 0.0f);
}

void GfGameSalvage::createCameraClimb(AnimationType animation, const mm::Vec3 &position, f32 rotation) {
  fw::CameraManager *manager = fw::CameraManager::get();
  unknown90 = unknown302(unknown014[animation], position, rotation);
  static_cast<GimmickCamera *>(unknown90.get())->setAuto(false);
  manager->unknown20[0].push(unknown90, 0.0f);
}

void GfGameSalvage::createCameraCut01(const mm::Vec3 &position, f32 rotation) {
  unknown98 = GimmickCamera::create("salvage_cut01", position, rotation);
  static_cast<GimmickCamera *>(unknown98.get())->setAuto(false);
}

void GfGameSalvage::destroyCameraDiveStart() {
  fw::CameraManager *manager = fw::CameraManager::get();
  if (unknown80.get() != nullptr && unknown80.get()->unknowna0) {
    manager->unknown20[0].pop(unknown80, 0.0f);
  }
  unknown80 = nullptr;
}

void GfGameSalvage::destroyCameraDive() {
  fw::CameraManager *manager = fw::CameraManager::get();
  if (unknown88.get() != nullptr && unknown88.get()->unknowna0) {
    manager->unknown20[0].pop(unknown88, 0.0f);
  }
  unknown88 = nullptr;
}

void GfGameSalvage::destroyCameraClimb() {
  fw::CameraManager *manager = fw::CameraManager::get();
  if (unknown90.get() != nullptr && unknown90.get()->unknowna0) {
    manager->unknown20[0].pop(unknown90, 0.0f);
  }
  unknown90 = nullptr;
}

void GfGameSalvage::destroyCameraCut01() {
  fw::CameraManager *manager = fw::CameraManager::get();
  if (unknown98.get() != nullptr && unknown98.get()->unknowna0) {
    manager->unknown20[0].pop(unknown98, 1.0f);
  }
  unknown98 = nullptr;
}

void GfGameSalvage::playCameraDiveStart() {
  GimmickCamera *camera = static_cast<GimmickCamera *>(unknown80.get());
  if (camera != nullptr && camera->unknowna0) {
    camera->play();
  }
}

void GfGameSalvage::playCameraDive() {
  GimmickCamera *camera = static_cast<GimmickCamera *>(unknown88.get());
  if (camera != nullptr && camera->unknowna0) {
    camera->play();
  }
}

void GfGameSalvage::playCameraClimb() {
  GimmickCamera *camera = static_cast<GimmickCamera *>(unknown90.get());
  if (camera != nullptr && camera->unknowna0) {
    camera->play();
  }
}

void GfGameSalvage::playCameraCut01() {
  if (unknown98.get() != nullptr && !unknown98.get()->unknowna0) {
    fw::CameraManager::get()->unknown20[0].push(unknown98, 0.0f);
    if (unknown98.get() != nullptr) {
      static_cast<GimmickCamera *>(unknown98.get())->play();
    }
  }
}

bool GfGameSalvage::isCameraDiveStartEnd() {
  GimmickCamera *camera = static_cast<GimmickCamera *>(unknown80.get());
  if (camera != nullptr && camera->unknowna0) {
    return camera->isPlayEnd();
  }
  return true;
}

bool GfGameSalvage::isCameraDiveEnd() {
  GimmickCamera *camera = static_cast<GimmickCamera *>(unknown88.get());
  if (camera != nullptr && camera->unknowna0) {
    return camera->isPlayEnd();
  }
  return true;
}

bool GfGameSalvage::isCameraClimbEnd() {
  GimmickCamera *camera = static_cast<GimmickCamera *>(unknown90.get());
  if (camera != nullptr && camera->unknowna0) {
    return camera->isPlayEnd();
  }
  return true;
}

bool GfGameSalvage::isCameraCut01End() {
  GimmickCamera *camera = static_cast<GimmickCamera *>(unknown98.get());
  if (camera != nullptr && camera->unknowna0) {
    return camera->isPlayEnd();
  }
  return true;
}

bool GfGameSalvage::isCameraDive() {
  GimmickCamera *camera = static_cast<GimmickCamera *>(unknown88.get());
  if (camera != nullptr && camera->unknowna0) {
    return camera->isLoaded();
  }
  return true;
}

u8 *GfGameSalvage::getBindedBdatFp() const { return gmk::getBindedGmkInst(get()->m_GF_OBJ_HANDLE)->getBindedBdatFp(); }

int GfGameSalvage::getBindedBdatId() const { return gmk::getBindedGmkInst(get()->m_GF_OBJ_HANDLE)->m_createInfo.unknown18; }

namespace {

// Inferred role: traverser telling whether a treasure box of a salvage point near a position is waiting to be opened; original name unknown.
class unknown003 {
public:
  explicit unknown003(const mm::Vec3 &position) : unknown08(position), unknown10(false) {}

  void operator()(const gmk::AGmkBase &gmk) {
    const gmk::GmkSalvage &salvage = static_cast<const gmk::GmkSalvage &>(gmk);
    const mm::Vec3 &position = salvage.m_createBaseInfo.m_xform->unknown00;
    f32 x = position.x - unknown08.x;
    f32 y = position.y - unknown08.y;
    f32 z = position.z - unknown08.z;
    if (x * x + y * y + z * z > 1.0f) {
      return;
    }
    u32 count = salvage.unknown88.size();
    for (u32 index = 0; index < count; index++) {
      const gmk::GmkSalvageLocator *locator = salvage.unknown88[index];
      if (locator != nullptr && locator->getData()->unknown00 == 2 && locator->unknownc0 != unknown020 && locator->unknownc8 == 0) {
        unknown10 = true;
        break;
      }
    }
  }

  const mm::Vec3 &unknown08;
  bool unknown10;
};

} // namespace

bool GfGameSalvage::isTboxExist() const {
  const mm::Vec3 &position = static_cast<gmk::GmkSalvage *>(gmk::getBindedGmkInst(get()->m_GF_OBJ_HANDLE))->m_createBaseInfo.m_xform->unknown00;
  unknown003 traverser(position);
  mm::mtl::PtrSingleton<gmk::GmkManager>::get()->traverseGmkInst(gmk::GMK_TYPE_SALVAGE, traverser);
  return traverser.unknown10;
}

namespace {

// Inferred role: traverser disposing the treasure boxes of the salvage points near a position; original name unknown.
class unknown004 {
public:
  explicit unknown004(const mm::Vec3 &position) : unknown08(position) {}

  void operator()(const gmk::AGmkBase &gmk) {
    const gmk::GmkSalvage &salvage = static_cast<const gmk::GmkSalvage &>(gmk);
    const mm::Vec3 &position = salvage.m_createBaseInfo.m_xform->unknown00;
    f32 x = position.x - unknown08.x;
    f32 y = position.y - unknown08.y;
    f32 z = position.z - unknown08.z;
    if (x * x + y * y + z * z > 1.0f) {
      return;
    }
    u32 count = salvage.unknown88.size();
    for (u32 index = 0; index < count; index++) {
      gmk::GmkSalvageLocator *locator = salvage.unknown88[index];
      if (locator != nullptr && locator->getData()->unknown00 == 2) {
        locator->unknownc8 = 0;
        locator->disposeGobInst(true);
      }
    }
  }

  const mm::Vec3 &unknown08;
};

} // namespace

void GfGameSalvage::execRaffle(const RaffleInfo &info) {
  gmk::GmkSalvage *salvage = static_cast<gmk::GmkSalvage *>(gmk::getBindedGmkInst(get()->m_GF_OBJ_HANDLE));
  gmk::GmkSalvage::RaffleInfo raffleInfo = {info.unknown00, info.unknown04, info.unknown08};
  salvage->createRaffle(raffleInfo);
  unknown004 traverser(salvage->m_createBaseInfo.m_xform->unknown00);
  mm::mtl::PtrSingleton<gmk::GmkManager>::get()->traverseGmkInst(gmk::GMK_TYPE_SALVAGE, traverser);
}

void GfGameSalvage::execPop() { static_cast<gmk::GmkSalvage *>(gmk::getBindedGmkInst(get()->m_GF_OBJ_HANDLE))->popByRaffleResult(); }

bool GfGameSalvage::getEventOrigin(mm::Mat44 &matrix) const {
  gmk::GmkSalvage *salvage = static_cast<gmk::GmkSalvage *>(gmk::getBindedGmkInst(get()->m_GF_OBJ_HANDLE));
  if (salvage->m_gmkSalvageLocator != nullptr) {
    salvage->m_gmkSalvageLocator->getMatrix(matrix, true);
    return true;
  }
  return false;
}

bool GfGameSalvage::getEventTbox(mm::Mat44 &matrix) const {
  const gmk::GmkSalvage *salvage = static_cast<const gmk::GmkSalvage *>(gmk::getBindedGmkInst(get()->m_GF_OBJ_HANDLE));
  gmk::GmkSalvageLocator *tbox = salvage->unknown88[0];
  if (tbox != nullptr) {
    tbox->getMatrix(matrix, true);
    return true;
  }
  return false;
}

bool GfGameSalvage::applyPartyForm() const {
  const gmk::GmkFormPc *formPc = static_cast<gmk::GmkSalvage *>(gmk::getBindedGmkInst(get()->m_GF_OBJ_HANDLE))->getGmkFormPc();
  if (formPc == nullptr) {
    return false;
  }
  gmk::GmkForm form(nullptr);
  bool result;
  if (form.create<gmk::GmkFormPc, gmk::GmkFormPcnpc>(*formPc)) {
    form.apply(4.0f);
    result = true;
  } else {
    result = false;
  }
  form.dispose();
  return result;
}

void GfGameSalvage::createModel() {
  if (m_evtModelSalvage == nullptr) {
    m_evtModelSalvage = GfGameEvent::createSalvage();
  }
}

void GfGameSalvage::destroyModel() { mm::mtl::safeRelease(m_evtModelSalvage); }

bool GfGameSalvage::isValidModel() {
  if (m_evtModelSalvage != nullptr) {
    return m_evtModelSalvage->isValid();
  }
  return false;
}

void GfGameSalvage::setModelTransform(const mm::Vec3 &position, f32 rotation) {
  if (m_evtModelSalvage != nullptr) {
    m_evtModelSalvage->setTransform(position, rotation);
  }
}

static const char *const unknown001[] = {"S_idle",
                                         "C_salvage",
                                         "C_success",
                                         "C_greatsuccess",
                                         "C_failure",
                                         "C_result_00",
                                         "C_result_01",
                                         "C_result_02",
                                         "C_result_03",
                                         "C_result_04",
                                         "C_result_05"}; // Inferred role: animation names of AnimationType; original name unknown.

GfComAsm *GfGameSalvage::getGfComAsm() const {
  if (m_evtModelSalvage == nullptr) {
    return nullptr;
  }
  GfObjAcc acc(m_evtModelSalvage->m_GF_OBJ_HANDLE);
  if (acc.isValid()) {
    GfObj *obj = acc.getObj();
    if (obj == nullptr) {
      return nullptr;
    }
    return obj->getComponent<GfComAsm>();
  }
  return nullptr;
}

GfComBehaviorSalvage *GfGameSalvage::getGfComBehaviorSalvage() const {
  if (m_evtModelSalvage == nullptr) {
    return nullptr;
  }
  GfObjAcc acc(m_evtModelSalvage->m_GF_OBJ_HANDLE);
  if (acc.isValid()) {
    GfObj *obj = acc.getObj();
    if (obj == nullptr) {
      return nullptr;
    }
    return obj->getComponent<GfComBehaviorSalvage>();
  }
  return nullptr;
}

static const char *const unknown002[] = {"BtnChallenge0", "BtnChallenge1", "BtnChallenge2"}; // Inferred role: columns of the button challenges; original name unknown.

u32 GfGameSalvage::getButtonChallengeId(int index) {
  u8 *bdat = getBindedBdatFp();
  int id = getBindedBdatId();
  return static_cast<u16>(Bdat::getValCheck(bdat, unknown002[index], id, 2));
}

void GfGameSalvage::setPartyDisp(bool isDisp) {
  if (!isDisp) {
    GfGameParty::refreshPartyMemberPosition();
  }
  int max = GfGameParty::getHierarchyMax();
  for (int i = 1; i <= max; i++) {
    GfObjAcc acc(GfGameParty::getHandleByHierarchy(i));
    acc.setAlphaEvent(isDisp ? 1.0f : 0.0f);
  }
}

void GfGameSalvage::playAnimation(AnimationType animation) {
  GfComAsm *comAsm = getGfComAsm();
  if (comAsm != nullptr) {
    const char *name = unknown001[animation];
    if (name[0] == 'S') {
      comAsm->setState(name, ANIM_LAYER_UNKNOWN_0);
    } else {
      comAsm->execCmd(name, ANIM_LAYER_UNKNOWN_0);
    }
  }
}

// Ruling 8: the statements of getGfComAsm written out. The call form gives 34 instructions (measured: the frame is set up before the test of m_evtModelSalvage),
// and so does the call after an explicit guard; the game has 37, with the early return shrink-wrapped (0x37c8a8, its own return at 0x37c92c).
bool GfGameSalvage::isAnimationEnd() const {
  if (m_evtModelSalvage == nullptr) {
    return true;
  }
  GfObjAcc acc(m_evtModelSalvage->m_GF_OBJ_HANDLE);
  if (acc.isValid()) {
    GfObj *obj = acc.getObj();
    if (obj != nullptr) {
      GfComAsm *comAsm = obj->getComponent<GfComAsm>();
      if (comAsm != nullptr) {
        return comAsm->isEnd(ANIM_LAYER_UNKNOWN_0);
      }
    }
  }
  return true;
}

void GfGameSalvage::playClimbReady() {
  if (m_evtModelSalvage != nullptr && m_evtModelSalvage->m_GF_OBJ_HANDLE != unknown020) {
    playAnimation(m_climbAnimationType);
    GfGameSpeed::setSalvageCharacterSpeed(0.01f);
  }
}

void GfGameSalvage::playSE(SEID id) {
  if (fw::SoundManager::get() != nullptr && GfFieldSound::get() != nullptr) {
    fw::SoundManager::get()->playSe(id, GfFieldSound::get()->getCommonPack(), 1.0f, static_cast<fw::SoundCategory>(0));
  }
}

void GfGameSalvage::playDiveVibration() {
  if (unknownd8 != 0) {
    fw::PadManager::playVibration(ml::PadVibrationInfo(unknownd8));
  }
}

void GfGameSalvage::playClimb() {
  if (m_evtModelSalvage != nullptr) {
    GF_OBJ_HANDLE *handle = m_evtModelSalvage->m_GF_OBJ_HANDLE;
    if (handle != unknown020) {
      GfGameSpeed::setSalvageCharacterSpeed(1.0f);
      SCOM_SALVAGE_VOICE::createResult(handle, static_cast<CV_SALVAGE_RESULT>(unknownd4));
      playSE(static_cast<SEID>(SE_UNKNOWN_600 + m_climbAnimationType));
    }
  }
}

// Ruling 8, as isAnimationEnd: the call form of getGfComAsm gives 34 instructions, the game 37 (early return shrink-wrapped, 0x37cedc, its own return at 0x37cf60).
bool GfGameSalvage::isClimbEnd() {
  if (m_evtModelSalvage == nullptr) {
    return true;
  }
  GfObjAcc acc(m_evtModelSalvage->m_GF_OBJ_HANDLE);
  if (acc.isValid()) {
    GfObj *obj = acc.getObj();
    if (obj != nullptr) {
      GfComAsm *comAsm = obj->getComponent<GfComAsm>();
      if (comAsm != nullptr) {
        return comAsm->isEnd(ANIM_LAYER_UNKNOWN_0);
      }
    }
  }
  return true;
}

void GfGameSalvage::playVoice(VoiceType voice) {
  if (m_evtModelSalvage != nullptr) {
    GF_OBJ_HANDLE *handle = m_evtModelSalvage->m_GF_OBJ_HANDLE;
    if (handle != unknown020) {
      int random = ml::mtRand() % 2;
      int cv;
      switch (voice) {
      case VOICETYPE_UNKNOWN_0:
        cv = random;
        break;
      case VOICETYPE_UNKNOWN_1:
        cv = random + 2;
        break;
      case VOICETYPE_UNKNOWN_2:
        cv = random + 4;
        break;
      case VOICETYPE_UNKNOWN_3:
        cv = random + 6;
        break;
      case VOICETYPE_UNKNOWN_4:
        cv = 8;
        break;
      case VOICETYPE_UNKNOWN_5:
        cv = 9;
        break;
      case VOICETYPE_UNKNOWN_6:
        cv = random + 10;
        break;
      default:
        cv = 0;
        break;
      }
      m_GAME_VOICE_HANDLE = SCOM_SALVAGE_VOICE::create(handle, static_cast<CV_SALVAGE>(cv));
    }
  }
}

bool GfGameSalvage::isVoiceEnd() {
  if (m_GAME_VOICE_HANDLE != nullptr) {
    return SCOM_SALVAGE_VOICE::isPlayEnd(m_GAME_VOICE_HANDLE);
  }
  return true;
}

GfGameSalvage::AnimationType GfGameSalvage::getClimbAnimationType() const { return m_climbAnimationType; }

void GfGameSalvage::playWireStart(f32 time, f32 speed, f32 length) {
  if (m_evtModelSalvage != nullptr) {
    GfGameUtil::startWireWithClose(m_evtModelSalvage->m_GF_OBJ_HANDLE, m_GF_OBJ_HANDLE, time, speed, length);
  }
}

void GfGameSalvage::addSalvagerPoint(u32 point) {
  if (point == 0) {
    return;
  }
  u32 current = GfGameFlag::getLocal(8, FLAG_UNKNOWN_2132);
  if (current < POINT_UNKNOWN_255) {
    u32 total = current + point;
    GfGameFlag::setLocal(8, FLAG_UNKNOWN_2132, mm::min(POINT_UNKNOWN_255, total));
  }
}

bool GfGameSalvage::isChaseKikuInSupervia() {
  if (GfGameManager::getMapID() == MAP_UNKNOWN_10) {
    u16 scenario = GfDataUtil::getScenarioFlag();
    return scenario >= SCENARIO_CHASE_KIKU_UNKNOWN_4029 && scenario <= SCENARIO_CHASE_KIKU_UNKNOWN_4041;
  }
  return false;
}

u32 GfGameSalvage::getTBoxNum() {
  RaffleRet ret;
  getRaffleResult(ret);
  return ret.unknown00;
}

bool GfGameSalvage::getRaffleResult(RaffleRet &ret) const {
  const gmk::GmkSalvage *salvage = static_cast<const gmk::GmkSalvage *>(gmk::getBindedGmkInst(get()->m_GF_OBJ_HANDLE));
  // Kernighan's bit count: LoopIdiomRecognize turns it into ctpop, which the game expands without popcnt (0x710037c640 to 0x710037c66c: ubfx, sub, the 0x3333... masks, mul 0x0101..., lsr 56).
  // The count is a local: counted in `ret.unknown00` the loop stays a loop (77 instructions).
  u32 count = 0;
  for (u64 bits = salvage->m_raffleResult.unknown18 & 7; bits != 0; bits &= bits - 1) {
    count++;
  }
  ret.unknown00 = count;
  ret.unknown08 = (salvage->m_raffleResult.unknown30 & 7) != 0;
  ret.unknown09 = salvage->m_raffleResult.isPowerfullEnemyExist();
  u8 *bdat = GfDataBdat::getFP(BDAT_FLD_SALVAGE_ITEM_SET);
  ret.unknown04 = 0;
  for (u32 i = 0; i < 3; i++) {
    int id = salvage->m_raffleResult.unknown20[i];
    if (id > 0) {
      u16 value = Bdat::getValCheck(bdat, "RSC_ID", id, gmk::BDAT_TYPE_UNKNOWN_2);
      if (ret.unknown04 < value) {
        ret.unknown04 = value;
      }
    }
  }
  return true;
}

void GfGameSalvage::createLog() {}

void GfGameSalvage::setLogSkill(bool, u32) {}

void GfGameSalvage::clearLogSkill() {}

void GfGameSalvage::setLogButtonChallenge(int, int) {}

void GfGameSalvage::clearLogButtonChallenge() {}

void GfGameSalvage::setLogButtonChallengeResult(int) {}

void GfGameSalvage::setLogLapsedTime(int) {}

// Inferred role: climb tables of the raffle results; original type name unknown.
struct unknown300 {
  int unknown00[4][3];  // Inferred role: climb pattern of a raffle result; original member name unknown.
  int unknown30[9][3];  // Inferred role: climb animations of a pattern; original member name unknown.
  int unknown9c[9][4];  // Inferred role: climb vibrations of a pattern; original member name unknown.
  int unknown12c[9][5]; // Inferred role: climb voices of a pattern; original member name unknown.
};

// Inferred role: climb tables; original name unknown. Not const: the game keeps it in the writable data.
static unknown300 unknown301 = {
    {{1, 5, 9}, {2, 6, 9}, {3, 7, 9}, {4, 8, 9}},
    {{5, 6, 7}, {5, 6, 7}, {7, 8, 9}, {8, 9, -1}, {5, 6, 7}, {5, 6, 7}, {7, 8, 9}, {8, 9, -1}, {10, -1, -1}},
    {{4, -1, -1, -1}, {4, 5, -1, -1}, {4, 18, -1, -1}, {4, 19, -1, -1}, {20, 4, -1, -1}, {20, 5, -1, -1}, {20, 18, -1, -1}, {20, 19, -1, -1}, {6, 18, 19, 5}},
    {{0, 1, 10, -1, -1}, {3, 4, 10, -1, -1}, {2, 3, 9, 10, -1}, {4, 5, 9, -1, -1}, {0, 1, 6, 10, -1}, {3, 4, 6, 10, -1}, {2, 3, 6, 9, 10}, {4, 5, 6, 9, -1}, {7, 8, -1, -1, -1}}};

void GfGameSalvage::calcClimb() {
  RaffleRet raffle;
  getRaffleResult(raffle);
  int row = 0;
  switch (raffle.unknown04) {
  case 4:
    row = 1;
    break;
  case 5:
    row = 2;
    break;
  case 6:
    row = 3;
    break;
  }
  int column = 2;
  if (!raffle.unknown09) {
    column = raffle.unknown08;
  }
  u32 pattern = unknown301.unknown00[row][column] - 1;
  size_t animationNum = 0;
  for (int value : unknown301.unknown30[pattern]) {
    if (value == -1) {
      break;
    }
    animationNum++;
  }
  m_climbAnimationType = static_cast<AnimationType>(unknown301.unknown30[pattern][static_cast<u32>(ml::mtRand() % animationNum)]);
  size_t voiceNum = 0;
  for (int value : unknown301.unknown12c[pattern]) {
    if (value == -1) {
      break;
    }
    voiceNum++;
  }
  unknownd4 = unknown301.unknown12c[pattern][static_cast<u32>(ml::mtRand() % voiceNum)];
  size_t vibrationNum = 0;
  for (int value : unknown301.unknown9c[pattern]) {
    if (value == -1) {
      break;
    }
    vibrationNum++;
  }
  // The game picks the vibration from the voice table with the vibration count.
  unknownd8 = unknown301.unknown12c[pattern][static_cast<u32>(ml::mtRand() % vibrationNum)];
}

} // namespace gf

template void mm::mtl::Delegate<void()>::memberFuncInvoker<gf::StateSalvageClimbStart>(const mm::mtl::Delegate<void()> *);
