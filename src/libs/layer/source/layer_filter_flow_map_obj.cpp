#include "layer/layer_filter_flow_map_obj.h"

#include <math.h>

#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_texture_buffer.h"
#include "layer/layer_manager.h"
#include "layer/layer_obj_util.h"
#include "layer/layer_shd_manager.h"
#include "layer/layer_texture_obj.h"

namespace layer {

namespace {

struct unknown001 {
  u8 _00[0x24];
  u32 unknown24; // Inferred role: offset of the flow map texture resource; original member name unknown.
};

static_assert(offsetof(unknown001, unknown24) == 0x24, "");

} // namespace

LayerFilterFlowMapObj::LayerFilterFlowMapObj(u32 width, u32 height, const void *data) {
  m_filterType = 2;
  unknown430 = 0.2f;
  unknown434 = 0.02f;
  unknown428 = width;
  unknown42c = height;
  unknown438 = 0.0f;
  unknown43c = 0.5f;
  unknown418 = data;
  const unknown001 *header = static_cast<const unknown001 *>(data);
  if (header->unknown24 != 0) {
    m_layerTextureObj = LayerManager::get()->m_layerShdManager->m_layerTextureMan->createTextureObj(static_cast<const u8 *>(data) + header->unknown24);
  }
}

LayerFilterFlowMapObj::~LayerFilterFlowMapObj() {
  if (m_layerTextureObj != nullptr) {
    m_layerTextureObj->release();
    m_layerTextureObj = nullptr;
  }
}

void LayerFilterFlowMapObj::resourceInit() {
  m_cGLibRenderTarget.setTextureInfo(static_cast<f32>(unknown428), static_cast<f32>(unknown42c), GRL_SURFACE_FORMAT_R11G11B10F, false, 0);
  m_cGLibDblUniformBlock.setup(LayerObjUtil::getUniformBlockSizeAlOff(LAYER_UNI_TYPE_UNKNOWN_10));
  m_layerTextureObj->setupResource();
}

// 0x7100915fd8. The two scroll values advance by the same step and wrap at 1.0; the uniform is the position block (calcMatDef, inlined), the view port
// block (calcFilterUvParam, inlined) and the scroll block, the sizes of the blocks being added to the byte address (LAYER_UNIFORM_POS, then
// LAYER_UNIFORM_COL: the loads 0x71009160cc and 0x710091613c go through the GOT).
// `step` places the manager read and the product before the first store: written twice inside the two statements the instance pointer and the product
// are loaded again after the store to unknown438 (113 instructions); with it the two products are one (110). `fold` places the sum of the third block
// before the stores of the block (the stores through `scroll` may alias unknown438: without it unknown438 is read again after the store, 111).
void LayerFilterFlowMapObj::update(const LayerResMatrix &matrix, const LayerResColor &color, const LayerRenderView *view, f32 time) {
  f32 step = LayerManager::get()->unknown80 * time;
  unknown438 += unknown430 * step;
  unknown43c += unknown430 * step;
  if (unknown438 >= 1.0f) {
    unknown438 = 0.0f;
  }
  if (unknown43c >= 1.0f) {
    unknown43c = 0.0f;
  }
  u8 *uniform = static_cast<u8 *>(m_cGLibDblUniformBlock.getBuff());
  calcMatDef(static_cast<f32 *>(static_cast<void *>(uniform)), matrix);
  uniform += LayerObjUtil::LAYER_UNIFORM_POS;
  calcFilterUvParam(static_cast<f32 *>(static_cast<void *>(uniform)), view);
  uniform += LayerObjUtil::LAYER_UNIFORM_COL;
  f32 *scroll = static_cast<f32 *>(static_cast<void *>(uniform));
  f32 fold = fabsf(0.5f - unknown438) * 2.0f;
  scroll[0] = unknown438;
  scroll[1] = unknown43c;
  scroll[2] = fold;
  scroll[3] = unknown434;
  m_cGLibDblUniformBlock.updateData();
}

void LayerFilterFlowMapObj::render() {
  LayerShdManager *shader = LayerManager::get()->m_layerShdManager;
  shader->unknown003(2);
  shader->setupVertex(static_cast<LayerDefVertType>(3));
  shader->unknown4f0 = 8;
  m_cGLibRenderTarget.setRenderTarget();
  shader->unknown4f8 = 1;
  shader->setupShader(&m_cGLibDblUniformBlock);
  shader->setupTexture(*shader->getDefRenderTarget()->unknown70, static_cast<LayerSamplerType>(3), 0);
  shader->setupTexture(*m_layerTextureObj->getTexture(0), static_cast<LayerSamplerType>(3), 1);
  shader->renderQuadsIndex();
  grlib::CGLibCtlShader::setMemoryBarrierBit(2);
}

grlib::CGLibTextureBuffer *LayerFilterFlowMapObj::getTexture() { return m_cGLibRenderTarget.unknown70; }

void LayerFilterFlowMapObj::setParameter(f32 speed, f32 strength) {
  unknown430 = speed;
  unknown434 = strength;
}

} // namespace layer
