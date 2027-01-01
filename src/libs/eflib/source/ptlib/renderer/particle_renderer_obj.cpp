#include "ptlib/renderer/particle_renderer_obj.h"

#include <algorithm>
#include <string.h>

#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_depth_ctl.h"
#include "grlib/cglib_render_target.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/fixed_vector.h"
#include "ptlib/emitter/compute/particle_emitter_compute.h"
#include "ptlib/emitter/particle_emitter.h"
#include "ptlib/emitter/particle_emitter_ext.h"
#include "ptlib/emitter/particle_emitter_manager.h"
#include "ptlib/emitter/particle_emitter_param.h"
#include "ptlib/emitter/particle_emitter_particle.h"
#include "ptlib/material/particle_material_manager.h"
#include "ptlib/particle_system.h"
#include "ptlib/renderer/particle_renderer_stream.h"
#include "ptlib/renderer/screen_render_manager.h"
// clang-format off
#include "particle_renderer_back_buffer.cpp"
#include "particle_renderer_shader.cpp"
#include "ptlib/particle_intrusive_list.h"
#include "ptlib/particle_math.h"
// clang-format on

namespace ptlib {
namespace renderer {

constexpr int ARG_DRAW_TYPE_NONE = 5;
constexpr int PRIORITY_MAX = 0xff;

namespace {
// Inferred role: blend functions selected by the packed blend type; original name unknown.
const GrlBlendFunc unknown003[11] = {GRL_BLEND_FUNC_UNKNOWN_1,
                                     GRL_BLEND_FUNC_UNKNOWN_2,
                                     GRL_BLEND_FUNC_UNKNOWN_3,
                                     GRL_BLEND_FUNC_UNKNOWN_4,
                                     GRL_BLEND_FUNC_UNKNOWN_5,
                                     GRL_BLEND_FUNC_UNKNOWN_6,
                                     GRL_BLEND_FUNC_UNKNOWN_7,
                                     GRL_BLEND_FUNC_UNKNOWN_8,
                                     GRL_BLEND_FUNC_UNKNOWN_9,
                                     GRL_BLEND_FUNC_UNKNOWN_10,
                                     GRL_BLEND_FUNC_UNKNOWN_11};
// Inferred role: blend combines selected by the packed blend type; original name unknown.
const GrlBlendCombine unknown004[5] = {GRL_BLEND_COMBINE_UNKNOWN_1, GRL_BLEND_COMBINE_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_4, GRL_BLEND_COMBINE_UNKNOWN_5, GRL_BLEND_COMBINE_UNKNOWN_3};
// Inferred role: writes the position, the compute index and the transform of a particle, shared by the screen and string attributes; original name unknown.
inline void unknown005(f32 *uniform, emitter::ParticleObj *particle) {
  memcpy(&uniform[0], &particle->m_particleParam.unknown00, sizeof(mm::Vec3NA));
  reinterpret_cast<u32 *>(uniform)[3] = particle->unknown148;
  memcpy(&uniform[4], &particle->m_particleParam.unknown84, sizeof(mm::Vec3NA));
  uniform[7] = particle->m_particleParam.unknownb8;
  memcpy(&uniform[8], &particle->m_particleParam.unknown50, sizeof(mm::Quat));
  memcpy(&uniform[12], &particle->m_particleParam.unknown90, sizeof(mm::Vec3NA));
}
// Inferred role: blend control type of an alpha mode, read by set_alpha_mode; original name unknown.
const u8 unknown006[] = {0x00, 0x02, 0x01, 0x03, 0x02, 0x01, 0x06, 0x05, 0x07, 0x08, 0x06, 0x05, 0x07, 0x04, 0x00, 0x20, 0x40, 0x60, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80};
static_assert(sizeof(unknown006) == 0x18, ""); // the game's run ends at 0x7100f8501c, where a u32 table starts.
} // namespace

void RenderGrObj::fxcore_setup_target_update(int index) {
  if (index == 0) {
    grlib::CGLibRenderTarget *target = unknown258->unknown000;
    int width = target->unknownbc;
    int height = target->unknownc0;
    if (unknown00.unknown18->unknownbc != width / 2 || unknown00.unknown18->unknownc0 != height / 2) {
      unknown00.setTextureAll(width, height, 0.0f, 0.0f, unknown258->unknown1d0);
    }
  }
  unknown00.bufferClear();
}

void RenderGrObj::draw_capture() {
  if (unknown258->unknown060 != nullptr && screen::ScreenRenderManager::isValid()) {
    screen::ScreenRenderManager *screenRenderManager = screen::ScreenRenderManager::getPtr();
    grlib::CGLibDepthCtl::setDepthControl(0, 0, GRL_COMPARE_UNKNOWN_7);
    grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
    unknown258->unknown060->setRenderTarget();
    screenRenderManager->RenderCapScreen(unknown258, unknown258->unknown000->unknown70, unknown258->unknown068->unknown70);
    *unknown258->unknown570 = 1;
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    unknown270 = 0;
  }
}

void RenderGrObj::blendReductionToCapture() {
  if (unknown258->unknown060 == nullptr || unknown258->unknown068 == nullptr) {
    return;
  }
  if (!screen::ScreenRenderManager::isValid()) {
    return;
  }
  screen::ScreenRenderManager *screenRenderManager = screen::ScreenRenderManager::getPtr();
  unknown258->unknown060->setRenderTarget();
  mm::Mat44 rect;
  mm::Col4 color(1.0f, 1.0f, 1.0f, 1.0f);
  mm::Vec3 position(1.0f, 1.0f, 1.0f);
  rect = mm::Mat44::identity;
  rect.rows[0][0] = 0.0f;
  rect.rows[0][1] = 0.0f;
  rect.rows[0][2] = static_cast<f32>(unknown258->unknown550);
  rect.rows[0][3] = static_cast<f32>(unknown258->unknown554);
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  screenRenderManager->RenderScreen(unknown258, rect, position, color, unknown258->unknown068->unknown70, false, mm::Vec4(0.0f, 0.0f, 1.0f, 1.0f));
  unknown258->unknown000->setRenderTarget();
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
}

u32 RenderGrObj::changeShader(u32 type, bool isSimple) {
  if (isSimple) {
    switch (type) {
    case 3:
      type = 4;
      break;
    case 6:
      type = 5;
      break;
    case 8:
      type = 7;
      break;
    }
  }
  return type;
}

void RenderGrObj::set_alpha_mode(int alphaMode, bool isDepthTest) {
  if (isDepthTest) {
    grlib::CGLibDepthCtl::setDepthControl(1, 0, GRL_COMPARE_UNKNOWN_3);
  } else {
    grlib::CGLibDepthCtl::setDepthControl(0, 0, GRL_COMPARE_UNKNOWN_7);
  }
  if ((alphaMode & 0x9f) != 0) {
    int type = alphaMode & 0xff9f;
    if (type < 0x80) {
      // The guard is 0x80 while the table holds 24 entries, so the modes above entry 0x17 read past its end (the game's behaviour, reproduced).
      type = unknown006[type];
    }
    myGX2SetBlendControl(type);
  }
}

void RenderGrObj::myGX2SetBlendControl(int type) {
  if (type >= 0x80) {
    // The original indexes the 11-entry function table and the 5-entry combine table with 4-bit fields, so it reads past their ends (original bug, reproduced).
    GrlBlendFunc source = unknown003[(type >> 8) & 0xf];
    GrlBlendFunc destination = unknown003[(type >> 12) & 0xf];
    GrlBlendCombine combine = unknown004[type & 0xf];
    grlib::CGLibColorCtl::setBlendControl(source, destination, combine, source, destination, combine, GRL_LOGIC_TYPE_UNKNOWN_3);
    return;
  }
  switch (type) {
  case 0:
    grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 1:
  case 5:
    grlib::CGLibColorCtl::setBlendControl(
        GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 2:
    grlib::CGLibColorCtl::setBlendControl(
        GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 3:
    grlib::CGLibColorCtl::setBlendControl(
        GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_3, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_3, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 4:
    grlib::CGLibColorCtl::setBlendControl(
        GRL_BLEND_FUNC_UNKNOWN_10, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_10, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 6:
    grlib::CGLibColorCtl::setBlendControl(
        GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 7:
    grlib::CGLibColorCtl::setBlendControl(
        GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    break;
  case 8:
    grlib::CGLibColorCtl::setBlendControl(
        GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_COMBINE_UNKNOWN_3, GRL_BLEND_FUNC_UNKNOWN_1, GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_COMBINE_UNKNOWN_3, GRL_LOGIC_TYPE_UNKNOWN_3);
    // The original has no break here and asserts after setting the blend (original bug, reproduced).
  default:
#line 1570
    MM_ASSERT(0);
    break;
  }
}

RenderGrObj::RenderGrObj() : unknown40(nullptr), unknown48(nullptr), unknown50(nullptr), unknown60(mm::Vec3::zero), unknown70(nullptr) {
  clear();
  unknown80.x = 0.0f;
  unknown80.y = 0.0f;
  unknown80.z = 0.0f;
  unknown80.w = 0.0f;
  unknown90.x = 0.0f;
  unknown90.y = 0.0f;
  unknown90.z = 0.0f;
  unknown90.w = 0.0f;
  unknowna0.x = 0.0f;
  unknowna0.y = 0.0f;
  unknowna0.z = 0.0f;
  unknowna0.w = 0.0f;
  unknown260 = nullptr;
  unknown270 = 0;
}

RenderGrObj::~RenderGrObj() { term(); }

void RenderGrObj::init(StaticAllocObj *allocator) {
  mm::Vec3 zero = mm::Vec3::zero;
  unknown40 = nullptr;
  unknown48 = nullptr;
  unknown50 = nullptr;
  unknown60 = zero;
  unknown70 = nullptr;
  unknown268 = allocator;
  unknownb0.init();
}

void RenderGrObj::clear() { unknown00.unknown002(); }

BackBuffer *RenderGrObj::getBackBuffer() { return &unknown00; }

grlib::CGLibTextureBuffer *RenderGrObj::getDummyTex() { return unknown00.unknown20->unknown70; }

grlib::CGLibRenderTarget *RenderGrObj::getReduceBuffer(u32 index) { return unknown258->unknown060; }

void RenderGrObj::fxcore_setup_target() {
  grlib::CGLibRenderTarget *target = unknown258->unknown000;
  grlib::CGLibRenderTarget *subTarget = unknown258->unknown068;
  unknown00.createAll(
      unknown268, static_cast<s32>(target->unknownbc), static_cast<s32>(target->unknownc0), static_cast<s32>(subTarget->unknownbc), static_cast<s32>(subTarget->unknownc0), unknown258->unknown1d0);
}

material::MaterialBase *RenderGrObj::tex_loadmem(int key, void *data, int size, int format, u8 *userData, bool isResident, void *owner) {
  material::MaterialBase *material = material::MaterialManager::getPtr()->create(key, material::eMaterialType_UNKNOWN_0, data, size, false, userData, owner, format);
  if (material != nullptr && isResident) {
    material->unknown3c = true;
  }
  return material;
}

void RenderGrObj::tex_freemem(int key, void *owner) {
  int materialKey = key;
  material::MaterialManager::getPtr()->destroyMateriaByKey(materialKey, owner);
}

void RenderGrObj::tex_freemem(void *material, void *owner) { material::MaterialManager::getPtr()->destroyMateriaByKey(material, owner); }

void RenderGrObj::fxcore_setup_target_core(int &width, int &height, int &subWidth, int &subHeight) {
  width = unknown258->unknown000->unknownbc;
  height = unknown258->unknown000->unknownc0;
  subWidth = unknown258->unknown068->unknownbc;
  subHeight = unknown258->unknown068->unknownc0;
}

void RenderGrObj::setEffectRenderTarget(grlib::CGLibRenderTarget *target, grlib::CGLibDepthBuffer *depth, grlib::CGLibRenderTarget *subTarget1, grlib::CGLibRenderTarget *subTarget2) {
  if (subTarget1 == nullptr) {
    if (depth == nullptr) {
      if (subTarget2 != nullptr) {
        target->setRenderTarget(*subTarget2);
        return;
      }
      target->setRenderTarget();
      return;
    }
    if (subTarget2 != nullptr) {
      target->setRenderTarget(*depth, *subTarget2);
      return;
    }
    target->setRenderTarget(*depth);
    return;
  }
  if (depth == nullptr) {
    if (subTarget2 != nullptr) {
      target->setRenderTarget(*subTarget1, *subTarget2);
      return;
    }
    target->setRenderTarget(*subTarget1);
    return;
  }
  if (subTarget2 != nullptr) {
    target->setRenderTarget(*depth, *subTarget1, *subTarget2);
    return;
  }
  target->setRenderTarget(*depth, *subTarget1);
}

void *RenderGrObj::lockStream(emitter::EmitterObj *emitter) {
  if (emitter != nullptr) {
    return emitter->lockStream(unknown258);
  }
  return nullptr;
}

void RenderGrObj::unlockStream(emitter::EmitterObj *emitter, int count) {
  if (emitter != nullptr) {
    emitter->unlockStream(unknown258, count);
  }
}

void RenderGrObj::term() {
  unknown00.unknown001();
  unknownb0.term();
}

bool RenderGrObj::draw_type1_setup(emitter::EmitterObj *emitter, DrawTailWork *work) {
  work->unknown00 = emitter::EmitterObj::move_type1_sort(nullptr, emitter);
  if (work->unknown00 == nullptr) {
    work->unknown00 = emitter->unknown40.m_size != 0 ? &*emitter->unknown40.begin() : nullptr;
    if (work->unknown00 == nullptr) {
      return true;
    }
  }
  work->unknown08 = 0;
  work->unknown14 = 0;
  work->unknown18 = 0;
  emitter::EmitterArg *arg = emitter->unknown98;
  work->unknown14 = arg->unknown106;
  work->unknown10 = arg->unknown120;
  return false;
}

void RenderGrObj::draw_common_atr_wpn_tail(WpnTailShdVtxLayout *layout, mm::Vec3 &position, emitter::ParticleObj *particle, emitter::ParticleObj *top, f32 alpha, u32 drawType, DrawTailWork *work) {
  layout->unknown00[0] = position.x;
  layout->unknown00[1] = position.y;
  layout->unknown00[2] = position.z;
  layout->unknown0c = particle->unknown148;
  memcpy(layout->unknown10, &particle->m_particleParam.unknown84, sizeof(mm::Vec3NA));
  layout->unknown1c = particle->m_particleParam.unknownb8;
  memcpy(layout->unknown20, &particle->m_particleParam.unknown50, sizeof(mm::Quat));
  memcpy(layout->unknown30, &particle->m_particleParam.unknown90, sizeof(mm::Vec3NA));
  layout->unknown3c = 1.0f - (!work->unknown1c ? top->m_particleParam.unknown60.y : top->m_particleParam.unknown60.z);
  switch (work->unknown18) {
  case 0:
    layout->unknown40[0] = particle->m_particleParam.unknown60.x;
    layout->unknown40[1] = particle->m_particleParam.unknown60.y;
    layout->unknown40[2] = particle->m_particleParam.unknown60.z;
    break;
  case 1:
    memset(layout->unknown40, 0, sizeof(layout->unknown40));
    break;
  case 2:
    layout->unknown40[0] = particle->m_particleParam.unknown60.x;
    layout->unknown40[1] = 0.0f;
    layout->unknown40[2] = 0.0f;
    break;
  }
  layout->unknown50 = particle->getExtParam().unknown17c;
  layout->unknown54 = particle->getExtParam().unknown180;
  switch (drawType) {
  case 1:
  case 3:
  case 4:
  case 6:
    layout->unknown58 = particle->getExtParam().unknowne4.unknown14 / static_cast<f32>(unknown258->unknown550);
    layout->unknown5c = -particle->getExtParam().unknowne4.unknown14 / static_cast<f32>(unknown258->unknown554);
    break;
  case 2:
  case 5:
    layout->unknown58 = particle->getExtParam().unknowne4.unknown14;
    layout->unknown5c = particle->getExtParam().unknown22c;
    break;
  }
}

void RenderGrObj::renderStreamNum(StreamUniform *uniform, emitter::EmitterObj *emitter, int count, u32 type, bool flag) {
  if (emitter == nullptr) {
    return;
  }
  emitter::ParticleObj *particle = emitter->unknown40.m_size != 0 ? &*emitter->unknown40.begin() : nullptr;
  if (particle == nullptr) {
    efMsg("particle alloc error!!");
    return;
  }
  emitter::EmitterArg *arg = emitter->unknown98;
  material::MaterialTexture *texture0 = emitter->unknowna0[particle->unknown140[arg->unknown18c[0].unknown00]];
  material::MaterialTexture *texture1 = emitter->unknowna0[particle->unknown140[arg->unknown18c[1].unknown00]];
  material::MaterialTexture *texture2 = emitter->unknowna0[particle->unknown140[arg->unknown14c]];
  material::MaterialTexture *texture3 = emitter->unknownb8;
  material::MaterialTexture *texture4 = nullptr;
  switch (emitter->unknown26e) {
  case 0:
    if (type == 15 || type == 10) {
      texture4 = texture2;
    }
    break;
  case 1:
  case 2:
  case 4:
  case 9:
    break;
  default:
#line 2075
    MM_ASSERT(0);
    break;
  }
  int blend = arg->unknown104 & 0x9f;
  if (blend < 0x80) {
    blend = unknown006[blend];
  }
  myGX2SetBlendControl(blend);
  RenderSet renderSet;
  switch (arg->unknown108 & 3) {
  case 0:
    renderSet.unknown01 = 2;
    break;
  case 1:
    renderSet.unknown01 = 1;
    break;
  case 2:
    renderSet.unknown01 = 2;
    break;
  default:
    efAstMsg("1", "not implement soft particle mode");
    break;
  }
  if (emitter->m_param.unknown74 != 0xffff) {
    renderSet.unknown01 = emitter->m_param.unknown74;
  }
  renderSet.unknown0e = arg->unknown99 == 1 ? 2 : 1;
  if (arg->unknown124 > 0.00001f) {
    renderSet.unknown02 = 2;
  }
  if (arg->unknown138 > 0.00001f) {
    renderSet.unknown03 = 2;
  }
  renderSet.unknown00 = type;
  if (arg->unknown00 == 12) {
    renderSet.unknown00 = 0xff;
  }
  renderSet.unknown0d = emitter->unknown26e;
  renderSet.unknown20 = unknown258;
  renderSet.unknown28 = texture0;
  renderSet.unknown30 = texture1;
  renderSet.unknown38 = texture2;
  renderSet.unknown40 = texture4;
  renderSet.unknown48 = texture3;
  renderSet.unknown10 = flag;
  renderSet.unknown50 = unknown258->unknown060->unknown70;
  renderSet.unknown18 = count;
  renderSet.unknown14 = emitter->unknown27e * emitter::ComputeUniform::s_nUniformBlockSize[1];
  renderSet.unknown04 = arg->unknown18c[0].unknown01;
  renderSet.unknown05 = arg->unknown18c[0].unknown02;
  renderSet.unknown06 = arg->unknown18c[1].unknown01;
  renderSet.unknown07 = arg->unknown18c[1].unknown02;
  renderSet.unknown08 = arg->unknown14d;
  renderSet.unknown09 = arg->unknown14e;
  renderSet.unknown0a = arg->unknown14f;
  renderSet.unknown11 = emitter->m_param.unknown77 != 0;
  renderSet.unknown0f = arg->unknown10 == 6;
  renderSet.unknown58 = unknown00.unknown20->unknown70;
  emitter->renderStreamNum(renderSet, unknown258);
}

void RenderGrObj::draw_common_atr_normal(f32 *uniform, emitter::ParticleObj *particle, f32 alpha, u32 drawType, f32 scaleX, f32 scaleY) {
  uniform[0] = particle->m_particleParam.unknown00.x + particle->m_particleParam.unknown40.x;
  uniform[1] = particle->m_particleParam.unknown00.y + particle->m_particleParam.unknown40.y;
  uniform[2] = particle->m_particleParam.unknown00.z + particle->m_particleParam.unknown40.z;
  reinterpret_cast<u32 *>(uniform)[3] = particle->unknown148;
  uniform[4] = particle->m_particleParam.unknown84.x;
  uniform[5] = particle->m_particleParam.unknown84.y;
  uniform[6] = particle->m_particleParam.unknown84.z + particle->unknown14c;
  uniform[7] = particle->m_particleParam.unknownb8;
  memcpy(&uniform[8], &particle->m_particleParam.unknown50, sizeof(mm::Quat));
  memcpy(&uniform[12], &particle->m_particleParam.unknown90, sizeof(mm::Vec3NA));
  uniform[15] = particle->getExtParam().unknownc0.unknown10;
  memcpy(&uniform[16], &particle->m_particleParam.unknown60, sizeof(mm::Vec3NA));
  uniform[19] = particle->getExtParam().unknowne4.unknown10;
  memcpy(&uniform[20], &particle->getExtParam().unknownc0.unknown00, sizeof(vec2f));
  memcpy(&uniform[22], &particle->getExtParam().unknownc0.unknown08, sizeof(vec2f));
  memcpy(&uniform[24], &particle->getExtParam().unknowne4.unknown00, sizeof(vec2f));
  memcpy(&uniform[26], &particle->getExtParam().unknowne4.unknown08, sizeof(vec2f));
  uniform[28] = particle->getExtParam().unknown17c;
  uniform[29] = particle->getExtParam().unknown180;
  switch (drawType) {
  case 1:
  case 9:
  case 11:
  case 12:
    uniform[30] = 0.0f;
    uniform[31] = 0.0f;
    break;
  case 4:
  case 5:
  case 7:
    uniform[30] = particle->getExtParam().unknowne4.unknown14;
    uniform[31] = particle->getExtParam().unknown22c;
    break;
  case 6:
  case 8:
    uniform[30] = particle->getExtParam().unknowne4.unknown14;
    uniform[31] = 1.0f;
    break;
  case 10:
  case 15:
    uniform[30] = 0.0f;
    uniform[31] = 0.0f;
    for (int i = 0; i < 3; i++) {
      uniform[32 + i] = particle->getExtParam().unknown108_f32[i];
    }
    uniform[35] = particle->getExtParam().unknown108_f32[6];
    uniform[36] = particle->getExtParam().unknown108_f32[3];
    uniform[37] = particle->getExtParam().unknown108_f32[4];
    uniform[38] = particle->getExtParam().unknowne4.unknown14;
    uniform[39] = 1.0f;
    break;
  case 14:
    uniform[30] = particle->getExtParam().unknowne4.unknown14;
    uniform[31] = 0.0f;
    uniform[32] = particle->getExtParam().unknownc0.unknown14;
    uniform[33] = particle->getExtParam().unknownc0.unknown18;
    uniform[34] = particle->getExtParam().unknownc0.unknown1c;
    uniform[35] = particle->getExtParam().unknownc0.unknown20;
    break;
  default:
    uniform[30] = particle->getExtParam().unknowne4.unknown14;
    uniform[31] = 0.0f;
    break;
  }
}

void RenderGrObj::draw_common_atr_strip(f32 *uniform, emitter::ParticleObj *particle, emitter::ParticleObj *top, f32 alpha, u32 drawType, DrawTailWork *work, mm::Vec3 position, mm::Vec3 direction,
                                        f32 scaleX, f32 scaleY) {
  memcpy(&uniform[0], &particle->m_particleParam.unknown00, sizeof(mm::Vec3NA));
  reinterpret_cast<u32 *>(uniform)[3] = particle->unknown148;
  if (particle->m_particleParam.unknownb8 < -2.5f) {
    memcpy(&uniform[4], &position, sizeof(mm::Vec3NA));
    uniform[7] = particle->m_particleParam.unknownb8;
    memcpy(&uniform[8], &direction, sizeof(mm::Vec3NA));
  } else {
    memcpy(&uniform[4], &particle->m_particleParam.unknown84, sizeof(mm::Vec3NA));
    uniform[7] = particle->m_particleParam.unknownb8;
    memcpy(&uniform[8], &particle->m_particleParam.unknown50, sizeof(mm::Quat));
  }
  memcpy(&uniform[12], &particle->m_particleParam.unknown90, sizeof(mm::Vec3NA));
  switch (work->unknown18) {
  case 0:
    uniform[16] = particle->m_particleParam.unknown60.x;
    uniform[17] = particle->m_particleParam.unknown60.y;
    uniform[18] = particle->m_particleParam.unknown60.z;
    break;
  case 1:
    memset(&uniform[16], 0, sizeof(mm::Vec3NA));
    break;
  case 2:
    uniform[16] = particle->m_particleParam.unknown60.x;
    uniform[17] = 0.0f;
    uniform[18] = 0.0f;
    break;
  case 3:
    uniform[16] = uniform[17] = uniform[18] = particle->getExtParam().getEmParent()->unknown98->unknown11c;
    break;
  }
  if (work->unknown1c) {
    uniform[15] = top->m_particleParam.unknown60.z;
  } else {
    uniform[15] = top->m_particleParam.unknown60.y;
  }
  uniform[19] = static_cast<f32>(work->unknown08) * top->m_particleParam.unknownb4;
  uniform[20] = particle->getExtParam().unknown17c;
  uniform[21] = particle->getExtParam().unknown180;
  uniform[22] = particle->getExtParam().unknowne4.unknown14 / static_cast<f32>(unknown258->unknown550);
  uniform[23] = -particle->getExtParam().unknowne4.unknown14 / static_cast<f32>(unknown258->unknown554);
}

void RenderGrObj::draw_common_atr_screen(f32 *uniform, emitter::ParticleObj *particle, f32 alpha, u32 drawType, f32 scaleX, f32 scaleY) {
  unknown005(uniform, particle);
  uniform[15] = particle->getExtParam().unknownc0.unknown10;
  memcpy(&uniform[16], &particle->m_particleParam.unknown60, sizeof(mm::Vec3NA));
  uniform[19] = particle->getExtParam().unknowne4.unknown10;
}

void RenderGrObj::draw_common_atr_string(f32 *uniform, emitter::ParticleObj *particle, emitter::ParticleObj *top, f32 alpha, u32 drawType, DrawTailWork *work, f32 scaleX, f32 scaleY) {
  unknown005(uniform, particle);
  switch (work->unknown18) {
  case 0:
    uniform[16] = particle->m_particleParam.unknown60.x;
    uniform[17] = particle->m_particleParam.unknown60.y;
    uniform[18] = particle->m_particleParam.unknown60.z;
    break;
  case 1:
    memset(&uniform[16], 0, sizeof(mm::Vec3NA));
    break;
  case 2:
    uniform[16] = particle->m_particleParam.unknown60.x;
    uniform[17] = 0.0f;
    uniform[18] = 0.0f;
    break;
  }
  if (work->unknown1c) {
    uniform[15] = top->m_particleParam.unknown60.z;
  } else {
    uniform[15] = top->m_particleParam.unknown60.y;
  }
  uniform[19] = static_cast<f32>(work->unknown08) * top->m_particleParam.unknownb4;
  uniform[20] = particle->getExtParam().unknown17c;
  uniform[21] = particle->getExtParam().unknown180;
  uniform[22] = particle->getExtParam().unknowne4.unknown14 / static_cast<f32>(unknown258->unknown550);
  uniform[23] = -particle->getExtParam().unknowne4.unknown14 / static_cast<f32>(unknown258->unknown554);
}

void RenderGrObj::draw_common_uconst(f32 *uniform, emitter::EmitterObj *emitter) {
  emitter::EmitterArg *arg = emitter->unknown98;
  if (arg == nullptr) {
    return;
  }
  f32 value94 = arg->unknown94;
  f32 value128 = arg->unknown128;
  if (emitter->unknown260 == 0xff) {
    value128 = -3.0f;
  }
  f32 value120 = arg->unknown120;
  f32 valuee0 = arg->unknowne0;
  f32 fade = emitter->calc_fade();
  uniform[0] = unknown80.x;
  uniform[1] = unknown80.y;
  uniform[2] = unknown80.z;
  uniform[3] = value94;
  uniform[4] = 0.0f;
  uniform[5] = 0.0f;
  uniform[6] = 0.0f;
  uniform[7] = 0.0f;
  uniform[8] = 0.0f;
  uniform[9] = 0.0f;
  uniform[10] = 0.0f;
  uniform[11] = 0.0f;
  uniform[12] = valuee0;
  uniform[13] = value128;
  uniform[14] = value120;
  uniform[15] = fade;
}

void RenderGrObj::draw_common_uparam(f32 *uniform, u32 *flags, emitter::EmitterObj *emitter) {
  flags[0] = 0;
  flags[1] = 0;
  flags[2] = 0;
  flags[3] = 0;
  emitter::EmitterArg *arg = emitter->unknown98;
  f32 value11c = arg->unknown11c;
  f32 value128 = arg->unknown128;
  if (arg->unknown104 == 0 || value11c < 0.0f) {
    value11c = 1000.0f;
  }
  if (ParticleManager::get()->getFxParam()->unknown12 != 0 && value128 > 0.0f) {
    value128 = 0.0f;
  }
  if (emitter->unknown260 == 0xff) {
    value128 = -3.0f;
  }
  f32 mode = (arg->unknown104 & 0xf0) == 0x90 || arg->unknown104 == 0xd ? 1.0f : 0.0f;
  uniform[4] = uniform[5] = uniform[6] = arg->unknown12c;
  f32 rate = arg->unknown130;
  f32 scale = 1.0f / unknown258->unknown544;
  uniform[7] = scale + rate * (1.0f - scale);
  if ((arg->unknown104 & 0xfe) == 4) {
    uniform[8] = arg->unknown134;
  } else {
    uniform[8] = 0.0f;
  }
  uniform[9] = arg->unknown124;
  uniform[10] = arg->unknown138;
  uniform[11] = (arg->unknown108 & 4) != 0 ? 1.0f : 0.0f;
  f32 fade = emitter->calc_fade();
  uniform[0] = value11c;
  uniform[1] = value128;
  uniform[2] = mode;
  uniform[3] = fade;
  if (emitter->m_param.unknown77 != 0) {
    *flags |= 1;
  }
  if (arg->unknown108 & 0x10) {
    *flags |= 2;
  }
  if (arg->unknown108 & 0x20) {
    *flags |= 4;
  }
}

void RenderGrObj::prioritySort(emitter::EmitterManager &emitterManager, int prioIdx, FxParam &fxParam, mm::mtl::FixedVector<sort::EmitterSort, EMITTER_SORT_MAX> &sorts) {
  const CamParam &camParam = ParticleManager::get()->getCamParam();
  if (!ParticleManager::get()->unknown168) {
    return;
  }
  for (emitter::EmitterObj *emitter = emitterManager.unknown1750; emitter != nullptr; emitter = emitter->unknownc8) {
    if (emitter->isRenderCheck() && emitter->unknown274 == prioIdx && emitter->m_param.unknown71 && emitter->m_param.unknown40.a > 0.0f && emitter->unknown98 != nullptr &&
        emitter->unknown98->unknown100 != ARG_DRAW_TYPE_NONE) {
      const mm::Mat44 &view = camParam.m_viewMatrix;
      sort::EmitterSort entry;
      entry.unknown00 = emitter->unknown98->unknownfc == 0;
      int priority = emitter->unknown260 + emitter->m_param.unknown70;
      if (priority < 0) {
        priority = 0;
      }
      if (priority > PRIORITY_MAX) {
        priority = PRIORITY_MAX;
      }
      entry.unknown01 = priority;
      entry.unknown04 = emitter->m_param.unknown00.unknown30.x * view.rows[0][2] + emitter->m_param.unknown00.unknown30.y * view.rows[1][2] + emitter->m_param.unknown00.unknown30.z * view.rows[2][2] +
                        view.rows[3][2];
      entry.unknown08 = false;
      entry.unknown10 = emitter;
      sorts.push_back(entry);
    }
  }
  std::stable_sort(sorts.begin(), sorts.end(), sort::Compare());
}

void RenderGrObj::drawSortAndNormal(emitter::EmitterManager &emitterManager, int prioIdx, FxParam &fxParam, int drawMode) {
  mm::mtl::FixedVector<sort::EmitterSort, EMITTER_SORT_MAX> sorts;
  const DrDrawWorkInfoEF *info = unknown258;
  prioritySort(emitterManager, info->unknown560, fxParam, sorts);
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  int count = sorts.size();
  if (count != 0) {
    // Inferred role: marks the first emitter whose priority reaches 0x5b, which renderEmitters captures the screen for.
    int previous = -1;
    for (sort::EmitterSort &entry : sorts) {
      if (previous <= 0x5a && entry.unknown01 >= 0x5b) {
        entry.unknown08 = true;
      }
      previous = entry.unknown01;
    }
    renderEmitters(sorts, drawMode);
  }
  if (drawMode == 1) {
    return;
  }
  unknown258->unknown000->setRenderTarget();
  grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
  screen::ScreenRenderManager *separateManager = screen::ScreenRenderManager::getPtr();
  if (separateManager != nullptr) {
    separateManager->RenderSeparate(info);
  }
  unknown258->unknown000->setRenderTarget();
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
  // Inferred role: centre and size of the radial copies, taken from the first particle of an emitter of type 0xd.
  f32 size = ParticleManager::get()->unknown14c;
  f32 x = 640.0f;
  f32 y = 360.0f;
  emitter::EmitterManager *manager = emitter::EmitterManager::getPtr();
  for (IntrusiveList<emitter::EmitterObj>::iterator it = manager->getEmitterActiveList().begin(); it != manager->getEmitterActiveList().end() && it.get() != nullptr; ++it) {
    if (it->unknown98 != nullptr && it->unknown98->unknown00 == 0xd && !it->unknown40.empty()) {
      x = it->unknown40.begin()->m_particleParam.unknown00.x;
      y = it->unknown40.begin()->m_particleParam.unknown00.y;
      size = it->unknown40.begin()->m_particleParam.unknown60.x;
    }
  }
  f32 radius = size * 0.5f;
  if (radius <= 0.000001f || unknown258->unknown560 != 0) {
    return;
  }
  screen::ScreenRenderManager *screenRenderManager = screen::ScreenRenderManager::getPtr();
  if (screenRenderManager != nullptr) {
    unknown00.unknown18->clearTexture(mm::Col4::black, GRL_CLAER_MASK_UNKNOWN_15);
    grlib::CGLibColorCtl::setBlendOffControl(GRL_LOGIC_TYPE_UNKNOWN_3);
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    grlib::CGLibCtlShader::setMemoryBarrierBit(4);
    unknown00.unknown18->setRenderTarget();
    {
      mm::Mat44 rect;
      mm::Col4 color(1.0f, 1.0f, 1.0f, 1.0f);
      mm::Vec3 position(1.0f, 1.0f, 1.0f);
      rect = mm::Mat44::identity;
      rect.rows[0][0] = 0.0f;
      rect.rows[0][1] = 0.0f;
      rect.rows[0][2] = static_cast<f32>(unknown258->unknown550);
      rect.rows[0][3] = static_cast<f32>(unknown258->unknown554);
      screenRenderManager->RenderScreen(unknown258, rect, position, color, unknown258->unknown000->unknown70, false, mm::Vec4(0.0f, 0.0f, 1.0f, 1.0f));
    }
    grlib::CGLibCtlShader::setMemoryBarrierBit(4);
    unknown258->unknown000->setRenderTarget();
    {
      mm::Mat44 rect;
      mm::Col4 color(0.0f, 0.0f, 0.0f, 1.0f);
      mm::Vec3 position(1.0f, 1.0f, 1.0f);
      rect = mm::Mat44::identity;
      rect.rows[0][0] = 0.0f;
      rect.rows[0][1] = 0.0f;
      rect.rows[0][2] = static_cast<f32>(unknown258->unknown550);
      rect.rows[0][3] = static_cast<f32>(unknown258->unknown554);
      screenRenderManager->RenderScreen(unknown258, rect, position, color, unknown00.unknown10->unknown70, false, mm::Vec4(0.0f, 0.0f, 1.0f, 1.0f));
    }
    grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_2, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
    const f32 step = radius * 0.25f;
    const f32 u = x / 1280.0f;
    const f32 v = y / 720.0f;
    for (u32 i = 0; i < 5; i++) {
      mm::Mat44 rect;
      mm::Col4 color(1.0f, 1.0f, 1.0f, 0.2f);
      mm::Vec3 position(1.0f, 1.0f, 1.0f);
      rect = mm::Mat44::identity;
      const f32 offset = step * i;
      const f32 dx = offset * 128.0f;
      rect.rows[0][0] = 0.0f - dx;
      const f32 dy = offset * 72.0f;
      rect.rows[0][1] = 0.0f - dy;
      rect.rows[0][2] = x + dx;
      rect.rows[0][3] = y + dy;
      screenRenderManager->RenderScreen(unknown258, rect, position, color, unknown00.unknown18->unknown70, false, mm::Vec4(0.0f, 0.0f, u, v));
      rect.rows[0][0] = x;
      rect.rows[0][1] = 0.0f - dy;
      rect.rows[0][2] = dx + 1280.0f;
      rect.rows[0][3] = y + dy;
      screenRenderManager->RenderScreen(unknown258, rect, position, color, unknown00.unknown18->unknown70, false, mm::Vec4(u, 0.0f, 1.0f, v));
      rect.rows[0][0] = 0.0f - dx;
      rect.rows[0][1] = y;
      rect.rows[0][2] = x + dx;
      rect.rows[0][3] = dy + 720.0f;
      screenRenderManager->RenderScreen(unknown258, rect, position, color, unknown00.unknown18->unknown70, false, mm::Vec4(0.0f, v, u, 1.0f));
      rect.rows[0][0] = x;
      rect.rows[0][1] = y;
      rect.rows[0][2] = dx + 1280.0f;
      rect.rows[0][3] = dy + 720.0f;
      screenRenderManager->RenderScreen(unknown258, rect, position, color, unknown00.unknown18->unknown70, false, mm::Vec4(u, v, 1.0f, 1.0f));
    }
  }
  grlib::CGLibColorCtl::setBlendControl(GRL_BLEND_FUNC_UNKNOWN_5, GRL_BLEND_FUNC_UNKNOWN_6, GRL_BLEND_COMBINE_UNKNOWN_1, GRL_LOGIC_TYPE_UNKNOWN_3);
}

} // namespace renderer
} // namespace ptlib
