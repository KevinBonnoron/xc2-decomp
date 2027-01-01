#include "ptlib/renderer/particle_renderer_stream.h"

#include "eflib/effect_system_manager.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_ctl_texture.h"
#include "grlib/cglib_ctl_vertex.h"
#include "grlib/cglib_dbl_uniform_block.h"
#include "grlib/cglib_dec_shader.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_sampler.h"
#include "grlib/cglib_vtx_fetch.h"
#include "grlib/cglib_vtx_index.h"
#include "grlib/cglib_vtx_instans.h"
#include "mm/mm_std_base.h"
#include "ptlib/emitter/compute/particle_emitter_compute.h"
#include "ptlib/material/particle_material_manager.h"
#include "ptlib/particle_system.h"
#include "ptlib/renderer/particle_renderer_eff_state.h"
#include "ptlib/renderer/particle_renderer_manager.h"
#include "ptlib/renderer/particle_renderer_obj.h"
#include "ptlib/renderer/particle_renderer_shader.h"

namespace ptlib {
namespace renderer {

void StreamObj::init(STREAM_SIZE_TYPE sizeType, u32 count, FxVertexType vertexType) {
  unknown50 = true;
  unknown44 = sizeType;
  unknown4c = vertexType;
  unknown48 = 0;
  if (vertexType == FX_VERTEX_TYPE_UNKNOWN_0) {
    unknown10 = &EffStateManager::get()->unknown500;
    unknown40 = 0;
  } else if (vertexType == FX_VERTEX_TYPE_UNKNOWN_1) {
    unknown18.createVertexBuff(0x9600, 0x60);
    unknown40 = 2;
    unknown10 = &unknown18;
  }
  initFetchVertex();
}

void StreamObj::initSub() {
  initVertex();
  initFetchVertex();
}

void StreamObj::release() {
  unknown18.delayRelease();
  unknown10 = nullptr;
}

void StreamObj::releaseSub() {
  unknown18.delayRelease();
  unknown10 = nullptr;
}

void StreamObj::initVertex() {
  if (unknown4c == FX_VERTEX_TYPE_UNKNOWN_0) {
    unknown10 = &EffStateManager::get()->unknown500;
    unknown40 = 0;
  } else if (unknown4c == FX_VERTEX_TYPE_UNKNOWN_1) {
    unknown18.createVertexBuff(0x9600, 0x60);
    unknown40 = 2;
    unknown10 = &unknown18;
  }
}

void StreamObj::initFetchVertex() {
  if (unknown4c == FX_VERTEX_TYPE_UNKNOWN_1) {
    unknown08 = &EffStateManager::get()->unknown400[1];
    unknown00 = &EffStateManager::get()->unknown400[1];
  } else {
    switch (unknown44) {
    case STREAM_SIZE_TYPE_UNKNOWN_20:
      unknown08 = &EffStateManager::get()->unknown470[1];
      unknown00 = &EffStateManager::get()->unknown400[1];
      break;
    case STREAM_SIZE_TYPE_UNKNOWN_24:
      unknown08 = &EffStateManager::get()->unknown470[2];
      unknown00 = &EffStateManager::get()->unknown400[2];
      break;
    case STREAM_SIZE_TYPE_UNKNOWN_28:
      unknown08 = &EffStateManager::get()->unknown470[3];
      unknown00 = &EffStateManager::get()->unknown400[3];
      break;
    case STREAM_SIZE_TYPE_UNKNOWN_32:
      unknown08 = &EffStateManager::get()->unknown470[4];
      unknown00 = &EffStateManager::get()->unknown400[4];
      break;
    case STREAM_SIZE_TYPE_UNKNOWN_36:
      unknown08 = &EffStateManager::get()->unknown470[5];
      unknown00 = &EffStateManager::get()->unknown400[5];
      break;
    case STREAM_SIZE_TYPE_UNKNOWN_40:
      unknown08 = &EffStateManager::get()->unknown470[6];
      unknown00 = &EffStateManager::get()->unknown400[6];
      break;
    default:
#line 172
      MM_ASSERT(0);
      break;
    }
  }
}

void *StreamObj::lockStream(const DrDrawWorkInfoEF *info) {
  if (unknown4c == FX_VERTEX_TYPE_UNKNOWN_1) {
    u32 size;
    void *buffer;
    unknown10->lock(&buffer, &size);
    u8 *data = static_cast<u8 *>(buffer);
    return effect::SystemManager::getPtr()->unknown7824d != 0 ? data + 0x4b00 : data;
  }
  unknown48 = EffStateManager::get()->unknown618.unknown08;
  return EffStateManager::get()->unknown618.getNextInstansBuff();
}

void StreamObj::unlockStream(const DrDrawWorkInfoEF *info, u32 count) {
  if (unknown4c == FX_VERTEX_TYPE_UNKNOWN_1) {
    if (effect::SystemManager::getPtr()->unknown7824d != 0) {
      unknown10->unlock(0x4b00, 0x4b00);
    } else {
      unknown10->unlock(0, 0x4b00);
    }
    return;
  }
  unknown48 = EffStateManager::get()->unknown618.unknown08;
  EffStateManager *manager = EffStateManager::get();
  manager->unknown618.unknown08 += count * unknown44 * 4;
  EffStateManager::get()->unknown618.updateInstansBuff();
}

namespace {
// Inferred role: shader type of each draw kind (RenderSet::unknown0d), the table at 0x7100f850b0; original name unknown.
const EffShdType unknown003[] = {
    EFF_SHD_TYPE_UNKNOWN_1,
    EFF_SHD_TYPE_UNKNOWN_2,
    EFF_SHD_TYPE_UNKNOWN_3,
    EFF_SHD_TYPE_UNKNOWN_4,
    EFF_SHD_TYPE_UNKNOWN_1,
    EFF_SHD_TYPE_UNKNOWN_3,
    EFF_SHD_TYPE_UNKNOWN_3,
    EFF_SHD_TYPE_UNKNOWN_3,
    EFF_SHD_TYPE_UNKNOWN_3,
    EFF_SHD_TYPE_UNKNOWN_5,
};
} // namespace

void StreamObj::renderStreamNum(RenderSet &renderSet, const DrDrawWorkInfoEF *info) {
  if (renderSet.unknown18 == 0) {
    return;
  }
  RenderGrObj *renderGrObj = RenderManager::getPtr()->getRenderGrObj();
  EffShdType shaderType = EFF_SHD_TYPE_UNKNOWN_0;
  if (renderSet.unknown00 != 0xff) {
    shaderType = unknown003[renderSet.unknown0d];
  }
  grlib::CGLibDecShader *shader = renderGrObj->unknownb0.getShaderByIndex(shaderType);
  if (renderSet.unknown0d != 4) {
    const unknown001 &offsets = renderGrObj->unknownb0.unknown60[shaderType];
    shader->setDeclarationIdx(offsets.unknown00, renderSet.unknown00);
    shader->setDeclarationIdx(offsets.unknown04, renderSet.unknown01);
    shader->setDeclarationIdx(offsets.unknown08, renderSet.unknown02);
    shader->setDeclarationIdx(offsets.unknown0c, renderSet.unknown0e);
    shader->setDeclarationIdx(offsets.unknown10, (info->unknown058 != nullptr && !renderSet.unknown10) ? 2 : 1);
  }
  bool flag = false;
  if (shaderType == EFF_SHD_TYPE_UNKNOWN_1 && renderSet.unknown11 != 0) {
    grlib::CGLibCtlVertex::setVertex(EffStateManager::get()->unknown528, EffStateManager::get()->unknown648[4][4] << 1);
    flag = true;
  } else {
    if (unknown4c == FX_VERTEX_TYPE_UNKNOWN_1) {
      if (effect::SystemManager::getPtr()->unknown7824d != 0) {
        grlib::CGLibCtlVertex::setVertex(*unknown10, 0x4b00);
      } else {
        grlib::CGLibCtlVertex::setVertex(*unknown10);
      }
    } else {
      grlib::CGLibCtlVertex::setVertex(*unknown10);
    }
  }
  grlib::CGLibCtlShader::setShader(*shader, *unknown08);

  // The setTexture call is written in both arms: with the buffer chosen first, clang selects it with csel and the game branches
  // (0x710093f748). Measured: a buffer local set by if/else 352 instructions, a conditional expression 352, a helper returning
  // the buffer 353, a helper for the whole call 354 (default texture as parameter) or 342 (renderSet as parameter), against 350.
  if (renderSet.unknown28 != nullptr) {
    grlib::CGLibCtlTexture::setTexture(renderSet.unknown28->unknown40, *getSampler(renderSet.unknown04, renderSet.unknown05), 0);
  } else {
    grlib::CGLibCtlTexture::setTexture(*renderSet.unknown58, *getSampler(renderSet.unknown04, renderSet.unknown05), 0);
  }
  if (renderSet.unknown30 != nullptr) {
    grlib::CGLibCtlTexture::setTexture(renderSet.unknown30->unknown40, *getSampler(renderSet.unknown06, renderSet.unknown07), 1);
  } else {
    grlib::CGLibCtlTexture::setTexture(*renderSet.unknown58, *getSampler(renderSet.unknown06, renderSet.unknown07), 1);
  }
  if (renderSet.unknown38 != nullptr) {
    grlib::CGLibCtlTexture::setTexture(renderSet.unknown38->unknown40, *getSampler(renderSet.unknown08, renderSet.unknown09, renderSet.unknown0a), 2);
  } else {
    grlib::CGLibCtlTexture::setTexture(*renderSet.unknown58, *getSampler(renderSet.unknown08, renderSet.unknown09, renderSet.unknown0a), 2);
  }
  if (renderSet.unknown48 != nullptr) {
    grlib::CGLibCtlTexture::setTexture(renderSet.unknown48->unknown40, *getSampler(renderSet.unknown0b), 6);
  } else {
    grlib::CGLibCtlTexture::setTexture(*renderSet.unknown58, *getSampler(renderSet.unknown0b), 6);
  }
  if (renderSet.unknown50 != nullptr) {
    grlib::CGLibCtlTexture::setTexture(*renderSet.unknown50, *getSampler(renderSet.unknown0b), 3);
  }
  if (renderSet.unknown40 != nullptr) {
    grlib::CGLibCtlTexture::setTexture(renderSet.unknown40->unknown40, *getSampler(renderSet.unknown08, renderSet.unknown09, renderSet.unknown0a), 4);
  }
  if (renderSet.unknown20->unknown018 != nullptr) {
    grlib::CGLibCtlTexture::setTexture(*renderSet.unknown20->unknown018->unknown70, EffStateManager::get()->unknown3e0, 5);
  }
  grlib::CGLibCtlTexture::setTexture(*info->unknown098, EffStateManager::get()->unknown360, 7);
  grlib::CGLibCtlTexture::setTexture(*info->unknown0a0, EffStateManager::get()->unknown360, 8);
  grlib::CGLibCtlTexture::setTexture(*info->unknown0a8, EffStateManager::get()->unknown360, 9);

  emitter::ComputeManager *computeManager = emitter::ComputeManager::getPtr();
  computeManager->unknown108[computeManager->unknown208].unknown08.setUniformBlock(4);
  if (emitter::ComputeManager::getPtr() != nullptr) {
    emitter::ComputeManager::getPtr()->unknown08.unknown08.setStorageBuffer(0);
    emitter::ComputeManager::getPtr()->unknown48.unknown08.setUniformBlock(2, renderSet.unknown14, emitter::ComputeUniform::s_nUniformBlockSize[1]);
    bool flag2 = renderSet.unknown0f != 0; // The game reads it before getPtr (0x710093fa38).
    computeManager = emitter::ComputeManager::getPtr();
    if (flag2) {
      computeManager->unknown188[computeManager->unknown208].unknown08.setUniformBlock(1);
    } else {
      computeManager->unknown88[computeManager->unknown208].unknown08.setUniformBlock(1);
    }
  }

  FxVertexType vertexType = unknown4c; // The game reads it before EffStateManager::get (0x710093fa64).
  EffStateManager *manager = EffStateManager::get();
  if (vertexType == FX_VERTEX_TYPE_UNKNOWN_1) {
    manager->unknown578[unknown40].drawIndex(renderSet.unknown18 * 2 - 2, 0);
    return;
  }
  grlib::CGLibCtlVertex::setInstanceVertex(manager->unknown618, unknown44 * 4, unknown48, 1, 1);
  EffStateManager *manager2 = EffStateManager::get();
  if (flag) {
    manager2->unknown550.drawInsIndex(renderSet.unknown18, EffStateManager::get()->unknown6d8[4][4], EffStateManager::get()->unknown690[4][4]);
  } else {
    manager2->unknown578[unknown40].drawInsIndex(renderSet.unknown18);
  }
}

grlib::CGLibSampler *StreamObj::getSampler(u32 clamp) {
  switch (clamp) {
  case 0:
  case 1:
    return EffStateManager::get()->unknown00;
  case 2:
  case 3:
    return &EffStateManager::get()->unknown00[13];
  case 4:
  case 5:
    return &EffStateManager::get()->unknown00[26];
  default:
    return EffStateManager::get()->unknown00;
  }
}

grlib::CGLibSampler *StreamObj::getSampler(u32 clampS, u32 clampT) {
  int s = clampS;
  if (s > 2) {
    s = 0;
  }
  EffStateManager *manager = EffStateManager::get();
  int t = clampT * 3;
  if (static_cast<int>(clampT) > 2) {
    t = 0;
  }
  return &manager->unknown00[t + s];
}

grlib::CGLibSampler *StreamObj::getSampler(u32 clampS, u32 clampT, u32 clampR) {
  int s = clampS;
  if (s > 2) {
    s = 0;
  }
  EffStateManager *manager = EffStateManager::get();
  int t = clampT * 3;
  if (static_cast<int>(clampT) > 2) {
    t = 0;
  }
  int index = t + s;
  int r = clampR * 9;
  if (static_cast<int>(clampR) > 2) {
    r = 0;
  }
  return &manager->unknown00[index + r];
}

} // namespace renderer
} // namespace ptlib
