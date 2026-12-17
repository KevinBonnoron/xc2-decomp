#include "cloud/cloud_obj_reduction.h"

#include "cloud/cloud_uniform.h"
#include "grlib/cglib_texture.h"
#include "mm_math/mm_col4.h"

namespace cloud {

namespace {
// Inferred role: clear mask covering every target; original name unknown.
const GrlClaerMask unknown001 = static_cast<GrlClaerMask>(0xf);
} // namespace

CloudObjReduction::CloudObjReduction() {
  unknown00.release();
  unknown00.setup(CloudUniform::s_nUniformBlockSize[UNKNOWN001_UNKNOWN_15]);
  unknown38.release();
  unknown38.setup(CloudUniform::s_nUniformBlockSize[UNKNOWN001_UNKNOWN_16]);
  unknown2b4c = -1;
  unknown2b48 = -1;
  unknown2b54 = false;
}

CloudObjReduction::~CloudObjReduction() {
  unknown2ae8.release();
  unknown2b00.release();
  unknown2b18.release();
  unknown2b30.release();
  unknownf90.release();
  unknown1720.release();
  unknown70.release();
  unknown438.release();
  unknown800.release();
  unknownbc8.release();
  unknown1358.release();
  unknown1ae8.release();
  unknown22e8.release();
  unknown00.release();
  unknown38.release();
  unknown2b30.release();
  unknown2b18.release();
  unknown2b00.release();
  unknown2ae8.release();
}

u32 CloudObjReduction::getDepthSize(u32 &size, u32 width, u32 height, GrlDepthFormat format) {
  u32 pixelSize;
  u32 alignment;
  grlib::CGLibTexture::getDepthPixelSize(pixelSize, alignment, width, height, format);
  u32 padding = (alignment - size % alignment) % alignment;
  u32 aligned = padding + size;
  size = pixelSize + aligned;
  return aligned;
}

u32 CloudObjReduction::getImgSize(u32 &size, u32 width, u32 height, GrlSurfaceFormat format, bool mipmap) {
  u32 mipmapCount = mipmap ? grlib::CGLibTexture::getMipMapCnt(width, height) : 0;
  u32 pixelSize;
  u32 alignment;
  grlib::CGLibTexture::getDefPixelSize(pixelSize, alignment, width, height, mipmapCount, format);
  u32 padding = (alignment - size % alignment) % alignment;
  u32 aligned = padding + size;
  size = pixelSize + aligned;
  return aligned;
}

void CloudObjReduction::skyBufferClear() { unknownf90.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), unknown001); }

void CloudObjReduction::mdlBufferClear() { unknown1358.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), unknown001); }

void CloudObjReduction::planeBufferClear() {
  unknown438.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), unknown001);
  unknown800.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), unknown001);
  unknownbc8.clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), unknown001);
}

} // namespace cloud
