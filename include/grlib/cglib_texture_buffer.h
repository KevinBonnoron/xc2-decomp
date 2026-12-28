#pragma once
#include <stddef.h>

#include "grlib/cglib_vtl_mem_pool.h"
#include "types.h"

// The original enumerator names are unknown.
enum GrlSurfaceFormat {
  GRL_SURFACE_FORMAT_UNKNOWN_0,  // Inferred role: no format.
  GRL_SURFACE_FORMAT_UNKNOWN_1,  // Inferred role: R8 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_2,  // Inferred role: R8 signed normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_3,  // Inferred role: R8 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_4,  // Inferred role: R8 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_5,  // Inferred role: R16 float.
  GRL_SURFACE_FORMAT_UNKNOWN_6,  // Inferred role: R16 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_7,  // Inferred role: R16 signed normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_8,  // Inferred role: R16 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_9,  // Inferred role: R16 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_10, // Inferred role: R32 float.
  GRL_SURFACE_FORMAT_UNKNOWN_11, // Inferred role: R32 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_12, // Inferred role: R32 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_13, // Inferred role: RG8 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_14, // Inferred role: RG8 signed normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_15, // Inferred role: RG8 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_16, // Inferred role: RG8 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_17, // Inferred role: RG16 float.
  GRL_SURFACE_FORMAT_UNKNOWN_18, // Inferred role: RG16 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_19, // Inferred role: RG16 signed normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_20, // Inferred role: RG16 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_21, // Inferred role: RG16 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_22, // Inferred role: RG32 float.
  GRL_SURFACE_FORMAT_UNKNOWN_23, // Inferred role: RG32 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_24, // Inferred role: RG32 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_25, // Inferred role: RGB8 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_26, // Inferred role: RGB8 signed normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_27, // Inferred role: RGB8 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_28, // Inferred role: RGB8 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_29, // Inferred role: RGB16 float.
  GRL_SURFACE_FORMAT_UNKNOWN_30, // Inferred role: RGB16 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_31, // Inferred role: RGB16 signed normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_32, // Inferred role: RGB16 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_33, // Inferred role: RGB16 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_34, // Inferred role: RGB32 float.
  GRL_SURFACE_FORMAT_UNKNOWN_35, // Inferred role: RGB32 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_36, // Inferred role: RGB32 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_37, // Inferred role: RGBA8 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_38, // Inferred role: RGBA8 signed normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_39, // Inferred role: RGBA8 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_40, // Inferred role: RGBA8 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_41, // Inferred role: RGBA16 float.
  GRL_SURFACE_FORMAT_UNKNOWN_42, // Inferred role: RGBA16 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_43, // Inferred role: RGBA16 signed normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_44, // Inferred role: RGBA16 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_45, // Inferred role: RGBA16 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_46, // Inferred role: RGBA32 float.
  GRL_SURFACE_FORMAT_UNKNOWN_47, // Inferred role: RGBA32 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_48, // Inferred role: RGBA32 signed integer.
  GRL_SURFACE_FORMAT_UNKNOWN_49, // Inferred role: 8-bit stencil.
  GRL_SURFACE_FORMAT_UNKNOWN_50, // Inferred role: 16-bit depth.
  GRL_SURFACE_FORMAT_UNKNOWN_51, // Inferred role: 24-bit depth.
  GRL_SURFACE_FORMAT_UNKNOWN_52, // Inferred role: 32-bit float depth.
  GRL_SURFACE_FORMAT_UNKNOWN_53, // Inferred role: 24-bit depth with 8-bit stencil.
  GRL_SURFACE_FORMAT_UNKNOWN_54, // Inferred role: 32-bit float depth with 8-bit stencil.
  GRL_SURFACE_FORMAT_UNKNOWN_55, // Inferred role: RGBX8 sRGB.
  GRL_SURFACE_FORMAT_UNKNOWN_56, // Inferred role: RGBA8 sRGB.
  GRL_SURFACE_FORMAT_UNKNOWN_57, // Inferred role: RGBA4 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_58, // Inferred role: RGB5 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_59, // Inferred role: RGB5A1 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_60, // Inferred role: RGB565 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_61, // Inferred role: RGB10A2 unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_62, // Inferred role: RGB10A2 unsigned integer.
  GRL_SURFACE_FORMAT_UNKNOWN_63, // Inferred role: R11G11B10 float.
  GRL_SURFACE_FORMAT_UNKNOWN_64, // Inferred role: RGB9E5 float, shared exponent.
  GRL_SURFACE_FORMAT_UNKNOWN_65, // Inferred role: RGB DXT1.
  GRL_SURFACE_FORMAT_UNKNOWN_66, // Inferred role: RGBA DXT1.
  GRL_SURFACE_FORMAT_UNKNOWN_67, // Inferred role: RGBA DXT3.
  GRL_SURFACE_FORMAT_UNKNOWN_68, // Inferred role: RGBA DXT5.
  GRL_SURFACE_FORMAT_UNKNOWN_69, // Inferred role: RGB DXT1 sRGB.
  GRL_SURFACE_FORMAT_UNKNOWN_70, // Inferred role: RGBA DXT1 sRGB.
  GRL_SURFACE_FORMAT_UNKNOWN_71, // Inferred role: RGBA DXT3 sRGB.
  GRL_SURFACE_FORMAT_UNKNOWN_72, // Inferred role: RGBA DXT5 sRGB.
  GRL_SURFACE_FORMAT_UNKNOWN_73, // Inferred role: RGTC1 (BC4) unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_74, // Inferred role: RGTC1 (BC4) signed normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_75, // Inferred role: RGTC2 (BC5) unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_76, // Inferred role: RGTC2 (BC5) signed normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_77, // Inferred role: BPTC (BC7) unsigned normalized.
  GRL_SURFACE_FORMAT_UNKNOWN_78, // Inferred role: BPTC (BC7) sRGB.
  GRL_SURFACE_FORMAT_UNKNOWN_79, // Inferred role: BPTC (BC6H) signed float.
  GRL_SURFACE_FORMAT_UNKNOWN_80, // Inferred role: BPTC (BC6H) unsigned float.
};

enum GrlDepthFormat {
  GRL_DEPTH_FORMAT_UNKNOWN_0 = 0x32,
  GRL_DEPTH_FORMAT_UNKNOWN_1,
  GRL_DEPTH_FORMAT_UNKNOWN_2,
  GRL_DEPTH_FORMAT_UNKNOWN_3,
  GRL_DEPTH_FORMAT_UNKNOWN_4,
};

struct NVNtexture;

namespace grlib {

class CGLibTextureBuffer {
public:
  // The original enumerator names are unknown.
  enum Flag {
    FLAG_UNKNOWN_0 = 1 << 0, // Inferred role: initialized.
    FLAG_UNKNOWN_1 = 1 << 1, // Inferred role: owns its buffer.
    FLAG_UNKNOWN_2 = 1 << 2, // Inferred role: display texture.
    FLAG_UNKNOWN_3 = 1 << 3, // Inferred role: depth view of a depth stencil texture.
    FLAG_UNKNOWN_4 = 1 << 4, // Inferred role: stencil view of a depth stencil texture.
    FLAG_UNKNOWN_5 = 1 << 5, // Inferred role: linear texture.
  };

  void delayRelease();
  u16 getWidth() const;
  u16 getHeight() const;
  GrlSurfaceFormat getFormat() const;
  u16 getMipmap() const;
  u16 getDepth() const;
  u32 get1PixelImageSize() const;
  u32 getImageSize() const;
  CGLibTextureBuffer();
  ~CGLibTextureBuffer();
  void release();
  u16 getSlice() const;
  bool isTexture1D() const;
  bool isTexture2D() const;
  bool isTexture3D() const;
  void setTexturePass(CGLibTextureBuffer &texture);
  void invalidate();
  bool isInitialized() const;
  f32 get1PixelTextureInfo();
  void writeDDS(const char *path, bool isMipmap);

  GrlSurfaceFormat m_format;
  u16 m_width;
  u16 m_height;
  u16 m_depth;
  u16 m_slice;
  u16 m_mipmap;
  u16 unknown0e; // Inferred role: dimension; original member name unknown.
  u32 unknown10; // Inferred role: flags; original member name unknown.
  u8 _14[0x18 - 0x14];
  NVNtexture *unknown18; // Inferred role: nvn texture; original member name unknown.
  u64 unknown20;         // Inferred role: gpu address; original member name unknown.
  void *m_buffer;
  u32 unknown30;             // Inferred role: buffer size; original member name unknown.
  int unknown34;             // Inferred role: texture id; original member name unknown.
  int unknown38;             // Inferred role: sampler id; original member name unknown.
  CGLibVtlMemPool unknown40; // Inferred role: mem pool; original member name unknown.
};

static_assert(offsetof(CGLibTextureBuffer, unknown10) == 0x10, "");
static_assert(offsetof(CGLibTextureBuffer, unknown18) == 0x18, "");
static_assert(offsetof(CGLibTextureBuffer, m_buffer) == 0x28, "");
static_assert(offsetof(CGLibTextureBuffer, unknown30) == 0x30, "");
static_assert(offsetof(CGLibTextureBuffer, unknown34) == 0x34, "");
static_assert(offsetof(CGLibTextureBuffer, unknown40) == 0x40, "");

} // namespace grlib
