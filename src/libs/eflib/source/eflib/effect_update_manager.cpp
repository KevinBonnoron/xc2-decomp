#include <math.h>
#include <new>
#include <stddef.h>
#include <string.h>

#include "eflib/effect_send_param.h"
#include "eflib/effect_system_manager.h"
#include "framework/effect/effect_caster.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_polygon.h"
#include "grlib/cglib_render_target.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat34.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec4.h"
#include "mm_mtl/fixed_array.h"
#include "mm_mtl/fixed_vector.h"
#include "mtl/alloc_handle.h"
#include "ptlib/emitter/compute/particle_emitter_compute.h"
#include "ptlib/emitter/particle_emitter_manager.h"
#include "ptlib/emitter/particle_emitter_param.h"
#include "ptlib/forcefield/particle_force_field.h"
#include "ptlib/material/particle_material_manager.h"
#include "ptlib/particle_hash.h"
#include "ptlib/particle_heap_allocater.h"
#include "ptlib/particle_math.h"
#include "ptlib/particle_system.h"
#include "ptlib/renderer/particle_renderer_back_buffer.h"
#include "ptlib/renderer/particle_renderer_eff_state.h"
#include "ptlib/renderer/particle_renderer_manager.h"
#include "ptlib/renderer/particle_renderer_obj.h"
#include "ptlib/renderer/screen_render_manager.h"
#include "types.h"

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib
namespace effect {

class IEffectCallBack;

namespace {
SystemManager *s_instance;
} // namespace

// The assertion records its line number.
// The game passes 0x40 to mmAssert in SystemManager::get() (0x7100916cd8), so the assertion line is 64.
#line 63
SystemManager *SystemManager::get() {
  MM_ASSERT(getPtr());
  return getPtr();
}

SystemManager *&SystemManager::getPtr() { return s_instance; }

bool SystemManager::isValid() {
  if (getPtr() != nullptr) {
    if (getPtr()->unknown7824f == 0) {
      return true;
    }
  }
  return false;
}

void SystemManager::testRender(const ptlib::DrDrawWorkInfoEF *info) {
  if (!ptlib::screen::ScreenRenderManager::isValid()) {
    ptlib::screen::ScreenRenderManager::init();
    return;
  }
  if (!isValid()) {
    return;
  }
  ptlib::emitter::EmitterManager *manager = ptlib::emitter::EmitterManager::get();
  ptlib::emitter::EmitterManager::unknown007 *work = manager->unknown1778[manager->unknown1790];
  if (work == nullptr) {
    return;
  }
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  grlib::CGLibPolygon::setCullingOff();
  grlib::CGLibDepthCtl::setDepthControl(0, 0, GRL_COMPARE_UNKNOWN_7);
  ptlib::screen::ScreenRenderManager *screen = ptlib::screen::ScreenRenderManager::getPtr();
  if (getPtr()->unknown7824a) {
    if (ptlib::material::MaterialManager::get()->getMaterialByIdx(1) == nullptr) {
      ptlib::material::MaterialManager::get()->getMaterialByIdx(0);
    }
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    u32 index = 0;
    for (auto it = work->_0000.begin(); it != work->_0000.end(); index++, it++) {
      mm::Mat44 rect;
      mm::Col4 color(1.0f, 1.0f, 1.0f, 1.0f);
      mm::Vec3 position(0.1f, 0.1f, 0.1f);
      rect = mm::Mat44::identity;
      rect.rows[0][0] = (index % 32) * 36.0f + 10.0f;
      rect.rows[0][1] = 684.0f - (index / 32) * 36.0f;
      rect.rows[0][2] = 32.0f;
      rect.rows[0][3] = 32.0f;
      ptlib::material::MaterialTexture *texture = *it;
      if (!texture->unknown3d) {
        screen->RenderScreenDebug(info, rect, position, color, texture, false, mm::Vec4(0.0f, 0.0f, 1.0f, 1.0f));
      }
    }
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  }
  if (getPtr()->unknown7824b) {
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_3, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    mm::mtl::FixedVector<const grlib::CGLibTextureBuffer *, 24> textures;
    auto addTarget = [&](const auto &target) {
      if (target != nullptr)
        textures.push_back(target->unknown70);
    };
    auto addTexture = [&](const auto &texture) {
      if (texture != nullptr)
        textures.push_back(texture);
    };
    addTarget(info->unknown000);
    addTarget(info->unknown030);
    addTexture(info->unknown050);
    addTarget(info->unknown018);
    addTarget(info->unknown038);
    addTarget(info->unknown040);
    addTexture(info->unknown090);
    addTexture(info->unknown098);
    addTexture(info->unknown0a0);
    addTarget(info->unknown058);
    textures.push_back(ptlib::renderer::RenderManager::get()->getRenderGrObj()->getBackBuffer()->unknown18->unknown70);
    addTarget(info->unknown060);
    addTarget(info->unknown068);
    for (u32 i = 0; i < textures.size(); i++) {
      mm::Mat44 rect;
      mm::Col4 color(1.0f, 1.0f, 1.0f, 1.0f);
      mm::Vec3 position(0.1f, 0.1f, 0.1f);
      rect = mm::Mat44::identity;
      rect.rows[0][0] = (i % 6) * 200.0f + 10.0f;
      rect.rows[0][1] = (i / 6) * 200.0f + 10.0f;
      rect.rows[0][2] = 200.0f;
      rect.rows[0][3] = 200.0f;
      screen->RenderScreen(info, rect, position, color, textures[i], false, mm::Vec4(0.0f, 0.0f, 1.0f, 1.0f));
    }
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  }
}

SystemManager::SystemManager()
    : unknown09(true), unknown0a(true), unknown0b(false), unknown0c(true), unknown78248(false), _78249(0), unknown7824a(false), unknown7824b(false), unknown7824c(0), unknown7824d(0), unknown7824f(0) {
}

SystemManager::~SystemManager() {
  unknown220[0].clear();
  unknown220[1].clear();
}

SystemManager *SystemManager::create(const ptlib::DrDrawWorkInfoEF *info) {
// The allocation records its line number.
#line 551
  getPtr() = static_cast<SystemManager *>(ptlib::ParticleManager::sysAlloc(sizeof(SystemManager), 16, __FILE__, __LINE__));
  new (getPtr()) SystemManager();
  if (getPtr() != nullptr) {
    ptlib::ParticleManager::init(info);
    return getPtr();
  }
  ptlib::efAstMsg("0", "task create error!!");
  return nullptr;
}

void SystemManager::Init(const ptlib::DrDrawWorkInfoEF *info) { ptlib::ParticleManager::init(info); }

void SystemManager::destroy() {
  if (getPtr() != nullptr) {
    getPtr()->Term();
    getPtr()->~SystemManager();
    if (getPtr() != nullptr) {
      ptlib::ParticleManager::sysFree(getPtr());
      getPtr() = nullptr;
    }
  }
  ptlib::screen::ScreenRenderManager::term();
}

void SystemManager::Term() {
  ptlib::ParticleManager::get()->term();
  _78249 = 0;
}

void SystemManager::setUserFuncClear() {
  ptlib::ParticleManager::setUserAllocFunc(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
  ptlib::ParticleManager::setUserFileFunc(nullptr, nullptr);
  ptlib::ParticleManager::setUserOutputString(nullptr, nullptr);
  ptlib::ParticleManager::setUserDrFunc(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
}

void SystemManager::setUserAllocFunc(void *(*allocSys)(void *, u32, u32, const char *, u32), void (*freeSys)(void *, void *), void *(*allocRes)(void *, u32, u32, const char *, u32),
                                     void (*freeRes)(void *, void *), mtl::ALLOC_HANDLE (*getSysHandle)(), mtl::ALLOC_HANDLE (*getResHandle)()) {
  ptlib::ParticleManager::setUserAllocFunc(allocSys, freeSys, allocRes, freeRes, getSysHandle, getResHandle);
}

void SystemManager::setUserFileFunc(void *(*read)(const char *, int &), void (*readEnd)(void *)) { ptlib::ParticleManager::setUserFileFunc(read, readEnd); }

void SystemManager::setUserOutputString(void (*outputDebug)(const char *), void (*outputWarn)(const char *)) { ptlib::ParticleManager::setUserOutputString(outputDebug, outputWarn); }

void SystemManager::setUserDrFunc(void *(*createMdl)(const void *, const char *, int, const void *, int), void (*deleteMdl)(void *), void *(*createLgt)(u32, int), void (*deleteLgt)(u32, void *),
                                  void (*setMdlPos)(void *, void *), void (*setMdlMatrix)(void *, void *), void (*setMdlColor)(void *, void *), void (*setMdlAlpha)(void *, f32),
                                  void (*setMdlSpd)(void *, void *), void (*setLgtPos)(u32, void *, void *), void (*setLgtMatrix)(u32, void *, void *), void (*setLgtParam)(u32, void *, void *),
                                  void (*debugRenderer)(void *), void *(*createGrp)(int, int), void (*destroyGrp)(void *)) {
  ptlib::ParticleManager::setUserDrFunc(
      createMdl, deleteMdl, createLgt, deleteLgt, setMdlPos, setMdlMatrix, setMdlColor, setMdlAlpha, setMdlSpd, setLgtPos, setLgtMatrix, setLgtParam, debugRenderer, createGrp, destroyGrp);
}

void SystemManager::es_clearall(bool isForce) {
  // unknown7824f latches to 1 here; isValid then fails and addCommand reports an error.
  if (unknown7824f == 0) {
    unknown7824f = 1;
  }
  unknown78248 = isForce;
}

void SystemManager::begin() { ptlib::renderer::EffStateManager::get()->begin(); }

void SystemManager::memoryDump() { ptlib::HeapAllocaterManager::getPtr(ptlib::HeapAllocaterManager::HEAP_TYPE_UNKNOWN_0)->memoryDump(); }

void SystemManager::syncRenderBegin() {}

void SystemManager::syncRenderEnd() {}

void SystemManager::syncUpdateBegin() {}

void SystemManager::syncUpdateEnd() {}

void SystemManager::setIBLSaturation(f32 saturation) { ptlib::ParticleManager::get()->unknown158 = saturation; }

void SystemManager::setDirScale(f32 scale) { ptlib::ParticleManager::get()->unknown150 = scale; }

void SystemManager::setSpecScale(f32 scale) { ptlib::ParticleManager::get()->unknown14c = scale; }

void SystemManager::setResponsiveAA(f32 responsiveAA) { ptlib::ParticleManager::get()->unknown148 = responsiveAA; }

void SystemManager::setAllDisp(bool isDisp) { ptlib::ParticleManager::get()->unknown168 = isDisp; }

void SystemManager::setDisableCollision(bool isDisable) { ptlib::ParticleManager::get()->unknown168 = isDisable; }

void SystemManager::MainDraw(const ptlib::DrDrawWorkInfoEF *info, int viewIndex, bool isBlur) { ptlib::ParticleManager::get()->draw(info, viewIndex, isBlur); }

void SystemManager::es_pack_free_(u64 pack) { ptlib::ParticleManager::get()->emitter_pack_free(pack); }

void SystemManager::es_pack_regist(const char *name, void *data, u32 size) { ptlib::ParticleManager::get()->parse_efs(name, data, size); }

void *SystemManager::es_regist(const char *name, void *data, u32 value) {
  ptlib::FxHeader *header = ptlib::ParticleManager::get()->emitter_set_search(0, name, data, value);
  if (header == nullptr) {
    return ptlib::ParticleManager::get()->parse_efs(name, data, value);
  }
  return header;
}

void SystemManager::es_free(void *data) {
  if (data != nullptr) {
    ptlib::ParticleManager::get()->emitter_set_free(static_cast<ptlib::FxHeader *>(data), 0);
  }
}

SystemManager::CommandList *SystemManager::getCommand(u32 index) { return index == 0 ? &unknown220[0] : &unknown220[1]; }

f32 SystemManager::getGlobalSpeed() { return unknown78240[unknown7824c]; }

bool SystemManager::es_is_loop(void *data) const { return static_cast<ptlib::FxHeader *>(data)->unknown09 != 0; }

bool SystemManager::es_contais_cam_axis(void *data) { return static_cast<ptlib::FxHeader *>(data)->unknown0a != 0; }

const char *SystemManager::es_get_name(void *data) { return static_cast<ptlib::FxHeader *>(data)->unknown14; }

void SystemManager::log() { ptlib::efMsg("%04x log()", unknown7824e); }

void SystemManager::kizunaTail() {
  ptlib::emitter::EmitterManager *manager = ptlib::emitter::EmitterManager::getPtr();
  if (manager == nullptr) {
    return;
  }
  u32 src = manager->unknown1790;
  u32 dst = ~src & 1;
  // The game's FixedArray<KizunaWork, 8> constructor initializes both parity arrays before this copy.
  for (u32 i = 0; i < 8; i++) {
    manager->unknown00[dst][i] = manager->unknown00[src][i];
  }
}

SystemManager::CommandList *SystemManager::getCommandPtr(u32 index) { return index == 0 ? &unknown220[0] : &unknown220[1]; }

void SystemManager::updateKizunaPos(int index, KizunaWork &work) {
  ptlib::emitter::EmitterManager *manager = ptlib::emitter::EmitterManager::getPtr();
  if (manager == nullptr) {
    return;
  }
  ptlib::emitter::EmitterManager::KizunaWork &dest = manager->unknown00[manager->unknown1790][index];
  dest.unknown000 = work.unknown000;
  dest.unknown154.unknown00 = work.unknown154;
  dest.unknown154.unknown04 = work.unknown158;
  dest.unknown15c.unknown00 = work.unknown15c;
  dest.unknown15c.unknown04 = work.unknown160;
  // The game adjusts each accumulated angle by 100 once when it is strictly outside [-100, 100], so +100 and -100
  // stay where they are.
  f32 x = dest.unknown164.unknown00 + work.unknown164;
  if (x > 100.0f) {
    x -= 100.0f;
  }
  if (x < -100.0f) {
    x += 100.0f;
  }
  dest.unknown164.unknown00 = x;
  f32 y = dest.unknown164.unknown04 + work.unknown168;
  if (y > 100.0f) {
    y -= 100.0f;
  }
  if (y < -100.0f) {
    y += 100.0f;
  }
  dest.unknown164.unknown04 = y;
  dest.unknown16c = work.unknown16c;
  // The original copies the single-byte flags in this order rather than by offset; the order is observable in the game's
  // store sequence.
  dest.unknown148 = work.unknown148;
  dest.unknown14a = work.unknown14a;
  dest.unknown14c = work.unknown14c;
  dest.unknown14e = work.unknown14e;
  dest.unknown149 = work.unknown149;
  dest.unknown14b = work.unknown14b;
  dest.unknown14d = work.unknown14d;
  dest.unknown14f = work.unknown14f;
  dest.unknown150 = work.unknown150;
  dest.unknown140 = work.unknown140;
  dest.unknown151 = work.unknown151;
  dest.unknown152 = work.unknown152;
}

void SystemManager::addCommand(const EsCommand &command) {
  if (unknown7824f != 0) {
    ptlib::efMsg("addCommandError!!");
    return;
  }
  getCommandPtr(unknown7824c)->push_back(command);
}

void SystemManager::setGlobalSpeed(f32 speed) { unknown78240[unknown7824c == 0] = speed; }

void SystemManager::setCategorySpd(u32 category, f32 speed) { ptlib::emitter::EmitterManager::getPtr()->unknown1700[category] = speed; }

void SystemManager::getNum(u32 &emitterNum, u32 &particleNum, u32 &drawNum) {
  ptlib::emitter::EmitterManager *manager = ptlib::emitter::EmitterManager::get();
  ptlib::emitter::EmitterManager::unknown007 *work = manager->unknown1778[~manager->unknown1790 & 1];
  emitterNum = work->unknown4008.size();
  particleNum = work->unknown13a30.size();
  drawNum = work->_0000.size();
}

void SystemManager::getNumDetail(u32 &emitterNum, u32 &particleNum, u32 &drawNum, u32 &workNum) {
  ptlib::emitter::EmitterManager *manager = ptlib::emitter::EmitterManager::get();
  ptlib::emitter::EmitterManager::unknown007 *work = manager->unknown1778[~manager->unknown1790 & 1];
  emitterNum = work->unknownea7b8;
  particleNum = work->unknownea7bc;
  drawNum = work->unknownea7c0;
  workNum = work->unknownea7c4;
}

u32 SystemManager::getEmitterForm(u32 handle) {
  ptlib::emitter::EmitterManager *manager = ptlib::emitter::EmitterManager::get();
  ptlib::emitter::EmitterManager::unknown007 *work = manager->unknown1778[~manager->unknown1790 & 1];
  if (work == nullptr) {
    return 0;
  }
  if (handle >= work->unknown4008.size()) {
    return 0;
  }
  return work->unknown4008.begin()[handle].m_emitterForm;
}

void SystemManager::end() {}

void SystemManager::apply(const ptlib::DrDrawWorkInfoEF *info) {
  if (unknown09) {
    MainLoop(info);
  }
}

void SystemManager::opacityRender(const ptlib::DrDrawWorkInfoEF *info) {}

void SystemManager::updateCam(const ptlib::DrDrawWorkInfoEF *info) {
  if (info == nullptr) {
    return;
  }
  ptlib::CamParam &camParam = ptlib::ParticleManager::get()->getCamParam();
  camParam.m_viewMatrix = info->unknown110;
  camParam.unknown40 = info->unknown0d0;
  camParam.unknown12c = info->unknown560;
  camParam.unknown80.unknown009(info->unknown110, info->unknown190);
  mm::Mat34 &rotation = camParam.unknownc0;
  rotation = mm::Mat34::identity;
  for (u32 row = 0; row < 2; row++) {
    for (u32 column = 0; column < 3; column++) {
      rotation.rows[row][column] = info->unknown0d0.rows[row][column];
    }
  }
  f32 value01 = rotation.rows[0][1];
  f32 value10 = rotation.rows[1][0];
  f32 value02 = rotation.rows[0][2];
  f32 value12 = rotation.rows[1][2];
  rotation.rows[1][0] = value01;
  rotation.rows[0][1] = value10;
  f32 value21 = rotation.rows[2][1];
  f32 value20 = rotation.rows[2][0];
  rotation.rows[0][2] = value20;
  rotation.rows[2][0] = value02;
  rotation.rows[2][1] = value12;
  rotation.rows[1][2] = value21;
  mm::Vec3 position = info->unknown0b0;
  mm::Vec3 direction = info->unknown0c0 - position;
  direction.unknown002();
  camParam.unknown120 = atan2f(direction.y, sqrtf(direction.x * direction.x + direction.z * direction.z));
  camParam.unknown124 = -atan2f(direction.x, -direction.z);
  camParam.unknown128 = info->unknown0d0.rows[3][1];
}

void SystemManager::MainLoop(const ptlib::DrDrawWorkInfoEF *info) {
  if (info->unknown560 == 0) {
    unknown7824e++;
  }
  updateCam(info);
  if (info->unknown560 == 0) {
    es_command_core();
  }
  ptlib::ParticleManager::get()->move();
  if (info->unknown560 == 0 && unknown7824f >= 3) {
    unknown220[0].clear();
    unknown220[1].clear();
    ptlib::ParticleManager::get()->emitter_set_free_all(unknown78248);
    unknown78248 = false;
    unknown7824f = 0;
  }
  ptlib::emitter::ComputeManager::getPtr()->resetUpdate();
}

void SystemManager::alphaRender(const ptlib::DrDrawWorkInfoEF *info) {
  if (unknown0a) {
    ptlib::ParticleManager::get()->setDrInfo(info);
    updateCam(info);
    ptlib::emitter::ComputeManager::getPtr()->update(info->unknown560);
    MainDraw(info, info->unknown560, false);
  }
}

void SystemManager::tail(bool flag) {
  if (unknown7824f != 0) {
    unknown7824f++;
  }
  if (ptlib::forcefield::FfManager::getPtr() != nullptr) {
    for (u32 i = 0; i < unknown10.size(); i++) {
      ptlib::forcefield::FfManager::getPtr()->addForce(unknown10[i]);
    }
  }
  unknown10.clear();
  getCommandPtr(unknown7824c == 0)->clear();
  kizunaTail();
  ptlib::ParticleManager::get()->tail();
  for (size_t i = 0; i < unknown220[0].size(); i++) {
    EsCommand &command = unknown220[0][i];
    switch (command.unknown00) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 20:
    case 21:
      ptlib::HashManager::get()->add(command.unknown10);
      break;
    }
  }
  for (size_t i = 0; i < unknown220[1].size(); i++) {
    EsCommand &command = unknown220[1][i];
    switch (command.unknown00) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 20:
    case 21:
      ptlib::HashManager::get()->add(command.unknown10);
      break;
    }
  }
  if (!flag) {
    if (!ptlib::ParticleManager::getPtr()->getFxParam()->unknown0d) {
      unknown7824d = ~unknown7824d & 1;
    }
  }
  unknown7824c = ~unknown7824c & 1;
}

void SystemManager::blurRender(const ptlib::DrDrawWorkInfoEF *info) {
  if (info->unknown560 != 0) {
    return;
  }
  updateCam(info);
  MainDraw(info, info->unknown560, true);
}

int SystemManager::es_getDeadFlag(u32 handle) {
  if (ptlib::HashManager::getPtr() != nullptr) {
    return ptlib::HashManager::getPtr()->searchDead(handle);
  }
  return -1;
}

void SystemManager::lastRender(const ptlib::DrDrawWorkInfoEF *info) {}

void SystemManager::finalRender(const ptlib::DrDrawWorkInfoEF *info) { testRender(info); }

void SystemManager::getEFP(IEffectCallBack *callback, int, int, const char *name, mm::Mat44 &matrix, f32 *value) {
  if (callback != nullptr) {
    // The game's callback slots at +0x40 and +0x30 are getEfpMat and getMdlScl of EffectCasterSend.
    fw::EffectCasterSend *caster = static_cast<fw::EffectCasterSend *>(callback);
    if (name != nullptr) {
      caster->getEfpMat(matrix, name);
    }
    if (value != nullptr) {
      *value *= caster->getMdlScl();
    }
  }
}

void SystemManager::es_conv_param(ptlib::emitter::EmitterParam *param, const SendParam *src) {
  memcpy(param, src, sizeof(mm::Mat44));
  param->unknown6c = src->unknown60.x;
  param->unknown50.r = src->unknown70.x;
  param->unknown50.g = src->unknown70.y;
  param->unknown50.b = src->unknown70.z;
  param->unknown40 = src->unknown40;
  memcpy(&param->unknown60, &src->unknown50, sizeof(param->unknown60));
  param->unknown70 = src->unknowna2;
  param->unknown71 = src->unknowna3;
  param->unknown72 = src->unknowna4;
  param->unknown73 = src->unknowna5;
  param->speed = src->unknown80;
  param->unknown7c = src->unknown84;
  param->unknown74 = src->unknowna0;
  param->unknown76 = src->unknowna6;
  param->unknown77 = src->unknowna7;
  param->unknown80 = src->unknown88;
  param->unknown84 = src->unknown8c;
  param->unknown88 = src->unknown90;
  param->unknown8c = src->unknown94;
  memcpy(&param->unknown90, &src->unknown9c, sizeof(u32));
  param->unknown68 = src->unknown98;
  param->unknown94 = src->unknowna8;
}

void SystemManager::es_command_core() {
  if (unknown7824f != 0) {
    return;
  }
  CommandList *commands = getCommandPtr(unknown7824c == 0);
  ptlib::ParticleManager *manager = ptlib::ParticleManager::getPtr();
  manager->update_pause();
  manager->emitter_set_speed(0, getGlobalSpeed());

  for (size_t i = 0; i < commands->size(); i++) {
    EsCommand &command = (*commands)[i];
    if (command.unknown00 == 22) {
      es_pack_free_(command.unknown08);
    }
  }
  for (size_t i = 0; i < commands->size(); i++) {
    EsCommand &command = (*commands)[i];
    switch (command.unknown00) {
    case 21: {
      void *data = reinterpret_cast<void *>(command.unknown08);
      es_pack_regist(static_cast<const char *>(data) + offsetof(ptlib::FxHeader, unknown14), data, command.unknown10);
      break;
    }
    case 20: {
      void *data = reinterpret_cast<void *>(command.unknown08);
      es_regist(static_cast<const char *>(data) + offsetof(ptlib::FxHeader, unknown14), data, command.unknown10);
      break;
    }
    }
  }
  for (size_t i = 0; i < commands->size(); i++) {
    EsCommand &command = (*commands)[i];
    // Some commands leave +0x08 uninitialized. Copy its representation and only interpret it for commands that set it.
    u64 data;
    memcpy(&data, &command.unknown08, sizeof(data));
    switch (command.unknown00) {
    case 1:
      manager->set_pause(command.unknown10 != 0);
      break;
    case 2:
      manager->emitter_set_create(reinterpret_cast<ptlib::FxHeader *>(data), nullptr, command.unknown10, command.unknownd0.unknown00);
      break;
    case 3:
    case 5: {
      ptlib::FxHeader *header = reinterpret_cast<ptlib::FxHeader *>(data);
      ptlib::emitter::EmitterParam param;
      es_conv_param(&param, &command.unknown20);
      manager->emitter_set_create(header, &param, command.unknown10, command.unknownd0.unknown00);
      break;
    }
    case 4:
      // The assertion records its line number.
#line 1283
      MM_ASSERT(0);
      break;
    case 9: {
      ptlib::FxHeader *header = reinterpret_cast<ptlib::FxHeader *>(data);
      u32 handle = command.unknown10;
      ptlib::emitter::EmitterParam param;
      es_conv_param(&param, &command.unknown20);
      if (handle == 0xffffffff) {
        ptlib::efWng("エフェクト班以外がこのログをみたらバグです");
      } else if (header != nullptr) {
        manager->emitter_set_param(header, &param);
      } else {
        manager->emitter_set_param(command.unknown10, &param);
      }
      break;
    }
    case 10: {
      ptlib::emitter::EmitterParam param;
      es_conv_param(&param, &command.unknown20);
      manager->emitter_set_param(command.unknown10, &param);
      break;
    }
    case 11: {
      ptlib::emitter::EmitterParam param;
      es_conv_param(&param, &command.unknown20);
      manager->emitter_set_casparam(command.unknown10, command.unknownd0_2.unknown00, &param);
      break;
    }
    case 12: {
      const EsCommand::unknown004 &payload = command.unknownd0_3;
      const char *name = nullptr;
      if (payload.unknown08) {
        name = payload.unknown10;
      }
      manager->emitter_set_casname(command.unknown10, payload.unknown00, name, payload.unknown09, payload.unknown0c, static_cast<s16>(payload.unknown0a));
      break;
    }
    case 13:
      manager->emitter_set_alpha(command.unknown10, command.unknown20.unknown40.a);
      break;
    case 14:
      manager->emitter_set_viewnum(command.unknown10, command.unknown20.unknowna3);
      break;
    case 15:
      manager->emitter_set_nowait(command.unknown10, command.unknown20.unknowna4);
      break;
    case 16:
      manager->emitter_set_disp(command.unknown10, command.unknownd0_4);
      break;
    case 17:
      manager->emitter_set_speed(command.unknown10, command.unknown20.unknown80);
      break;
    case 18:
      manager->emitter_set_category(command.unknown10, command.unknown20.unknown9c);
      break;
    case 19: {
      ptlib::FxHeader *header = reinterpret_cast<ptlib::FxHeader *>(data);
      if (header != nullptr) {
        manager->emitter_set_fadeout(header, command.unknownd0_2.unknown08);
      } else if (command.unknown10 != 0) {
        manager->emitter_set_fadeout(command.unknown10, command.unknownd0_2.unknown08);
      } else {
        manager->emitter_set_fadeout(const_cast<void *>(command.unknownd0_2.unknown00), command.unknownd0_2.unknown08);
      }
      break;
    }
    }
  }
  for (size_t i = 0; i < commands->size(); i++) {
    EsCommand &command = (*commands)[i];
    switch (command.unknown00) {
    case 6: {
      ptlib::emitter::EmitterParam param;
      es_conv_param(&param, &command.unknown20);
      manager->emitter_set_param_pos_only(command.unknown10, &param);
      break;
    }
    case 7: {
      ptlib::emitter::EmitterParam param;
      es_conv_param(&param, &command.unknown20);
      manager->emitter_set_param_pos_only2(command.unknown10, &param);
      break;
    }
    }
  }
}

void SystemManager::es_pause(bool isPause) {
  EsCommand command;
  command.unknown00 = 1;
  command.unknown10 = isPause;
  addCommand(command);
}

u64 SystemManager::es_pack_regist(void *data, u32 size) {
  EsCommand command;
  command.unknown00 = 21;
  command.unknown08 = reinterpret_cast<u64>(data);
  command.unknown10 = size;
  addCommand(command);
  return reinterpret_cast<u64>(data);
}

void SystemManager::es_pack_free(u64 pack) {
  EsCommand command;
  command.unknown00 = 22;
  command.unknown08 = pack;
  addCommand(command);
}

u64 SystemManager::es_regist(void *data, u32 size) {
  EsCommand command;
  command.unknown00 = 20;
  command.unknown08 = reinterpret_cast<u64>(data);
  command.unknown10 = size;
  addCommand(command);
  return reinterpret_cast<u64>(data);
}

u32 SystemManager::es_create(void *data, bool isLoop) {
  u32 handle = 0;
  if (data != nullptr) {
    handle = ptlib::HashManager::get()->get_create_key();
    EsCommand command;
    command.unknown00 = 2;
    command.unknown08 = reinterpret_cast<u64>(data);
    command.unknown10 = handle;
    command.unknownd0.unknown00 = isLoop;
    addCommand(command);
  }
  return handle;
}

void SystemManager::es_set_param_pos_only(u32 handle, const SendParam *param) {
  EsCommand command;
  command.unknown00 = 6;
  command.unknown10 = handle;
  command.unknown08 = 0;
  command.unknown20 = *param;
  addCommand(command);
}

void SystemManager::es_set_param_pos_only2(u32 handle, const SendParam *param) {
  EsCommand command;
  command.unknown00 = 7;
  command.unknown10 = handle;
  command.unknown08 = 0;
  command.unknown20 = *param;
  addCommand(command);
}

void SystemManager::es_set_category(u32 handle, u32 category) {
  EsCommand command;
  command.unknown00 = 18;
  command.unknown08 = 0;
  command.unknown10 = handle;
  command.unknown20.unknown9c = category;
  addCommand(command);
}

void SystemManager::es_set_param(u32 handle, const SendParam *param) {
  EsCommand command;
  command.unknown00 = 9;
  command.unknown10 = handle;
  command.unknown08 = 0;
  command.unknown20 = *param;
  addCommand(command);
}

void SystemManager::es_set_param(void *data, const SendParam *param) {
  EsCommand command;
  command.unknown00 = 9;
  command.unknown08 = reinterpret_cast<u64>(data);
  command.unknown10 = 0;
  command.unknown20 = *param;
  addCommand(command);
}

void SystemManager::es_set_param(u32 handle, const SendParam *param, const IEffectCallBack *callback, int unknown, int category) {
  EsCommand command;
  command.unknown00 = 10;
  command.unknown10 = handle;
  command.unknownd0_2.unknown00 = callback;
  command.unknownd0_2.unknown08 = unknown;
  command.unknownd0_2.unknown0c = category;
  command.unknown20 = *param;
  addCommand(command);
}

void SystemManager::es_set_alpha(u32 handle, f32 alpha) {
  EsCommand command;
  command.unknown00 = 13;
  command.unknown08 = 0;
  command.unknown10 = handle;
  command.unknown20.unknown40.a = alpha;
  addCommand(command);
}

void SystemManager::es_set_speed(u32 handle, f32 speed) {
  EsCommand command;
  command.unknown00 = 17;
  command.unknown08 = 0;
  command.unknown10 = handle;
  command.unknown20.unknown80 = speed;
  addCommand(command);
}

void SystemManager::es_set_viewnum(u32 handle, int viewnum) {
  EsCommand command;
  command.unknown00 = 14;
  command.unknown08 = 0;
  command.unknown10 = handle;
  command.unknown20.unknowna3 = viewnum;
  addCommand(command);
}

u32 SystemManager::es_create(void *data, const SendParam *param, bool isLoop) {
  u32 handle = 0;
  if (data != nullptr) {
    handle = ptlib::HashManager::get()->get_create_key();
    EsCommand command;
    command.unknown00 = 3;
    command.unknown08 = reinterpret_cast<u64>(data);
    command.unknown10 = handle;
    command.unknownd0.unknown00 = isLoop;
    command.unknown20 = *param;
    addCommand(command);
  }
  return handle;
}

u32 SystemManager::es_create(void *data, const SendParam *param, const IEffectCallBack *callback, int unknown, int category, bool isLoop) {
  u32 handle = 0;
  if (data != nullptr) {
    handle = ptlib::HashManager::get()->get_create_key();
    EsCommand command;
    command.unknown00 = 5;
    command.unknown08 = reinterpret_cast<u64>(data);
    command.unknown10 = handle;
    command.unknown20 = *param;
    command.unknownd0.unknown00 = isLoop;
    command.unknownd0.unknown08 = callback;
    command.unknownd0.unknown10 = unknown;
    command.unknownd0.unknown14 = category;
    addCommand(command);
  }
  return handle;
}

u32 SystemManager::es_create_cas(void *data, const IEffectCallBack *callback, int unknown, f32 value, bool isLoop) {
  u32 handle = 0;
  if (data != nullptr) {
    handle = ptlib::HashManager::get()->get_create_key();
    EsCommand command;
    command.unknown00 = 4;
    command.unknown08 = reinterpret_cast<u64>(data);
    command.unknown10 = handle;
    command.unknownd0_1.unknown00 = isLoop;
    command.unknownd0_1.unknown08 = callback;
    command.unknownd0_1.unknown10 = unknown;
    command.unknownd0_1.unknown14 = value;
    addCommand(command);
  }
  return handle;
}

void SystemManager::es_set_param_cas(u32 handle, const IEffectCallBack *callback, const char *name, int unknown, f32 value, int category) {
  EsCommand command;
  command.unknown00 = 12;
  command.unknown10 = handle;
  command.unknownd0_3.unknown00 = callback;
  if (name != nullptr) {
    command.unknownd0_3.unknown08 = true;
    strcpy(command.unknownd0_3.unknown10, name);
  } else {
    command.unknownd0_3.unknown08 = false;
  }
  command.unknownd0_3.unknown09 = unknown;
  command.unknownd0_3.unknown0a = category;
  command.unknownd0_3.unknown0c = value;
  addCommand(command);
}

void SystemManager::es_set_param_cas(u32 handle, const IEffectCallBack *callback, const SendParam *param) {
  EsCommand command;
  command.unknown00 = 11;
  command.unknown10 = handle;
  command.unknownd0_2.unknown00 = callback;
  command.unknown20 = *param;
  addCommand(command);
}

void SystemManager::es_set_disp(u32 handle, int isDisp) {
  EsCommand command;
  command.unknown00 = 16;
  command.unknown08 = 0;
  command.unknown10 = handle;
  command.unknownd0_4 = isDisp;
  addCommand(command);
}

void SystemManager::es_fade_core(void *data, u32 handle, int frame) {
  if (data == nullptr && handle == 0) {
    return;
  }
  EsCommand command;
  command.unknown00 = 19;
  command.unknown08 = reinterpret_cast<u64>(data);
  command.unknown10 = handle;
  command.unknownd0_2.unknown00 = nullptr;
  command.unknownd0_2.unknown08 = frame;
  addCommand(command);
}

void SystemManager::es_remove_cas(void *callback) {
  if (callback != nullptr) {
    EsCommand command;
    command.unknown00 = 19;
    command.unknown08 = 0;
    command.unknown10 = 0;
    command.unknownd0_2.unknown00 = callback;
    command.unknownd0_2.unknown08 = -1;
    addCommand(command);
  }
}

int SystemManager::es_isalive(u32 handle) {
  if (handle == 0) {
    return 0;
  }
  CommandList *commands = getCommandPtr(unknown7824c);
  for (size_t i = 0; i < commands->size(); i++) {
    EsCommand &command = (*commands)[i];
    switch (command.unknown00) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 20:
    case 21:
      if (command.unknown10 == handle) {
        return 1;
      }
      break;
    }
  }
  if (ptlib::HashManager::getPtr() != nullptr) {
    if (ptlib::HashManager::getPtr()->check(handle)) {
      return 1;
    }
  }
  return 0;
}

} // namespace effect
