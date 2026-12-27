#include "layer/layer_obj_top_mask_obj.h"

#include "layer/layer_base.h"
#include "layer/layer_manager.h"
#include "layer/layer_obj_util.h"
#include "layer/layer_render_view.h"
#include "layer/layer_shd_manager.h"
#include "layer/layer_texture_obj.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_pnt.h"

namespace layer {

namespace {

struct unknown010 {
  u8 _00[0x08];
  u8 unknown08; // Inferred role: flags; original member name unknown.
  u8 _09[0x0c - 0x09];
  u32 unknown0c; // Inferred role: offset of the layout info; original member name unknown.
  u8 _10[0x24 - 0x10];
  u32 unknown24; // Inferred role: offset of the texture; original member name unknown.
  u8 _28[0x2c - 0x28];
  u32 unknown2c; // Inferred role: offset of the icon info; original member name unknown.
};

struct unknown011 {
  u8 _00[0x04];
  u32 unknown04; // Inferred role: width; original member name unknown.
  u8 _08[0x0c - 0x08];
  u32 unknown0c; // Inferred role: height; original member name unknown.
  f32 unknown10; // Inferred role: scale x; original member name unknown.
  f32 unknown14; // Inferred role: scale y; original member name unknown.
};

struct unknown012 {
  u32 unknown00; // Inferred role: icon max; original member name unknown.
  u8 _04[0x18 - 0x04];
  u32 unknown18; // Inferred role: offset of the icon entries; original member name unknown.
};

struct unknown013 {
  u8 _00[0x08];
  f32 unknown08; // Inferred role: u; original member name unknown.
  f32 unknown0c; // Inferred role: v; original member name unknown.
  f32 unknown10; // Inferred role: u offset; original member name unknown.
  f32 unknown14; // Inferred role: v offset; original member name unknown.
  u8 _18[0x1c - 0x18];
};

} // namespace

LayerObjTopMaskObj::LayerObjTopMaskObj(const void *data) {
  unknown18 = LAYER_OBJ_TYPE_MASK;
  unknowna8 |= 0x20000;
  m_layerResViewPortInfo = nullptr;
  unknown238 = nullptr;
  createWorkBuffer(data);
}

LayerObjTopMaskObj::~LayerObjTopMaskObj() {
  baseRelease();
  releaseWorkBuffer();
}

void LayerObjTopMaskObj::createWorkBuffer(const void *data) {
  m_resData = data;
  const unknown010 *header = static_cast<const unknown010 *>(data);
  if (header->unknown24 != 0) {
    m_layerTextureObj = LayerManager::get()->m_layerShdManager->m_layerTextureMan->createTextureObj(static_cast<const u8 *>(data) + header->unknown24);
  }
  if (header->unknown08 & 0x2) {
    unknown2d2 = reinterpret_cast<const unknown012 *>(static_cast<const u8 *>(m_resData) + header->unknown2c)->unknown00;
  } else {
    unknown2d2 = 0;
  }
  unknown2d0 = 0;
  m_cGLibDblUniformBlock.setup(0x50);
  const unknown011 *info = reinterpret_cast<const unknown011 *>(static_cast<const u8 *>(m_resData) + header->unknown0c);
  m_layerResRenderInfo.unknown00 = info->unknown10;
  m_layerResRenderInfo.unknown04 = info->unknown14;
  m_layerResRenderInfo.unknown08 = 1.0f;
  m_layerResRenderInfo.unknown0c = static_cast<f32>(info->unknown0c) / static_cast<f32>(info->unknown04);
  m_layerResRenderInfo.m_pixelX = 0;
  m_layerResRenderInfo.m_pixelY = 0;
  m_layerResRenderInfo.m_pixelWidth = info->unknown04;
  m_layerResRenderInfo.m_pixelHeight = info->unknown0c;
}

void LayerObjTopMaskObj::releaseWorkBuffer() {
  m_cGLibDblUniformBlock.release();
  if (m_layerTextureObj != nullptr) {
    m_layerTextureObj->release();
    m_layerTextureObj = nullptr;
  }
}

const grlib::CGLibTextureBuffer &LayerObjTopMaskObj::getTexture() const { return *m_layerTextureObj->getTexture(0); }

void LayerObjTopMaskObj::resourceInit() {
  if (m_layerTextureObj != nullptr) {
    m_layerTextureObj->setupResource();
  }
}

void LayerObjTopMaskObj::applyParams(const LayerRenderView *view, const LayerResMatrix &matrix, const LayerResColor &color) {
  m_layerResViewPortInfo = view->m_layerResViewPortInfo;
  m_layerResDispInfo.unknown001();
  LayerObjUtil::calcDispInfo(m_layerResDispInfo, matrix, m_layerResRenderInfo);
  if (unknowna8 & 0x90000) {
    return;
  }
  LayerShdManager *shader = LayerManager::get()->m_layerShdManager;
  mm::Pnt<f32> min(m_layerResDispInfo.unknown08.x * shader->m_screenWidth / shader->unknown558, m_layerResDispInfo.unknown08.y * shader->m_screenHeight / shader->unknown558);
  mm::Pnt<f32> max(m_layerResDispInfo.unknown00 * shader->m_screenWidth / shader->unknown558, m_layerResDispInfo.unknown04 * shader->m_screenHeight / shader->unknown558);
  m_layerViewPort.unknown00 = min.x;
  m_layerViewPort.unknown04 = min.y;
  m_layerViewPort.unknown08 = max.x - min.x;
  m_layerViewPort.unknown0c = max.y - min.y;
  unknown288 = 0;
  f32 *uniform = static_cast<f32 *>(m_cGLibDblUniformBlock.getBuff());
  f32 x = m_layerViewPort.unknown00 * shader->unknown558 / shader->m_screenWidth;
  f32 y = shader->unknown558 * m_layerViewPort.unknown04 / shader->m_screenHeight;
  f32 width = shader->unknown558 * m_layerViewPort.unknown08 / shader->m_screenWidth;
  f32 height = shader->unknown558 * m_layerViewPort.unknown0c / shader->m_screenHeight;
  f32 scaleX = 1.0f / width;
  f32 scaleY = 1.0f / height;
  uniform[0] = scaleX;
  uniform[1] = scaleY;
  uniform[2] = scaleX - 1.0f + x * -2.0f * scaleX;
  uniform[3] = -(scaleY - 1.0f - (y + y) * scaleY);
  if (unknown2d2 != 0) {
    const u8 *icon = static_cast<const u8 *>(m_resData) + static_cast<const unknown010 *>(m_resData)->unknown2c;
    const unknown013 *entry = reinterpret_cast<const unknown013 *>(icon + reinterpret_cast<const unknown012 *>(icon)->unknown18) + unknown2d0;
    uniform[4] = entry->unknown08;
    uniform[5] = entry->unknown0c;
    uniform[6] = entry->unknown10;
    uniform[7] = entry->unknown14;
  } else {
    uniform[4] = 1.0f;
    uniform[5] = 1.0f;
    uniform[6] = 0.0f;
    uniform[7] = 0.0f;
  }
  uniform[8] = color.m_mulCol.r;
  uniform[9] = color.m_mulCol.g;
  uniform[10] = color.m_mulCol.b;
  uniform[11] = color.m_mulCol.a;
  LayerObjUtil::updatePosMatrixUniformBlock(uniform + 12, matrix);
  m_cGLibDblUniformBlock.updateData();
}

void LayerObjTopMaskObj::setDrawList(LayerSortMan *sortMan, bool is3D) {}

} // namespace layer
