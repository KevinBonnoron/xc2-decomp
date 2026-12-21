// No game string names this file: named after its header, like the other dr_pixl_* sources of this directory.
#include "dr/dr_pixl_mem_man.h"
#include "grlib/cglib_texture.h"

template mm::mtl::PtrSingleton<ml::DrPixlMemMan>::~PtrSingleton();

namespace ml {

DrPixlMemMan::DrPixlMemMan() { setupMemBuff(); }

DrPixlMemMan::~DrPixlMemMan() { ; }

u32 DrPixlMemMan::getImgSize(u32 &offset, u32 width, u32 height, GrlSurfaceFormat format, bool hasMipMap) {
  u32 mipmap = hasMipMap ? grlib::CGLibTexture::getMipMapCnt(width, height) : 0;
  u32 size;
  u32 alignment;
  grlib::CGLibTexture::getDefPixelSize(size, alignment, width, height, mipmap, format);
  offset += (alignment - offset % alignment) % alignment;
  u32 start = offset;
  size += (alignment - size % alignment) % alignment;
  offset += size;
  return start;
}

u32 DrPixlMemMan::getCubeMapArrayImgSize(u32 &offset, u32 width, u32 height, u32 slice, GrlSurfaceFormat format, bool hasMipMap) {
  u32 mipmap = hasMipMap ? grlib::CGLibTexture::getMipMapCnt(width, height) : 0;
  u32 size;
  u32 alignment;
  grlib::CGLibTexture::getArrayCubePixelSize(size, alignment, width, height, slice, mipmap, format);
  offset += (alignment - offset % alignment) % alignment;
  u32 start = offset;
  size += (alignment - size % alignment) % alignment;
  offset += size;
  return start;
}

// Returns the aligned start of the block (the game keeps it in w0 until the return) and moves `offset` behind the block, whose size is aligned too.
u32 DrPixlMemMan::getDepthSize(u32 &offset, u32 width, u32 height, GrlDepthFormat format) {
  u32 size;
  u32 alignment;
  grlib::CGLibTexture::getDepthPixelSize(size, alignment, width, height, format);
  offset += (alignment - offset % alignment) % alignment;
  u32 start = offset;
  size += (alignment - size % alignment) % alignment;
  offset += size;
  return start;
}

} // namespace ml
