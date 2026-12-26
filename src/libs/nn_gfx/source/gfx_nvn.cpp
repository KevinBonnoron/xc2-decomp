#include <algorithm>

#include "nn/diag.h"
#include "nn/gfx.h"
#include "nn/time_span.h"
#include "nvn/nvn.h"
#include "types.h"

// The original file name is unknown.

namespace nn {
namespace gfx {
template <class Type, class Version> struct ApiVariation;
template <int Type> struct ApiType;
template <int Version> struct ApiVersion;

namespace detail {
template <class Variation> class MemoryPoolImpl;

namespace {

// Inferred role: one line of the format lookup tables; original name unknown.
template <class Format> struct unknown001 {
  Format unknown00;    // Inferred role: the gfx format; original member name unknown.
  NVNformat unknown04; // Inferred role: the NVN format; original member name unknown.

  bool operator<(Format value) const { return unknown00 < value; }
};

// Inferred role: the gfx format and the properties of an NVN format; original name unknown.
struct unknown002 {
  ImageFormat unknown00; // Inferred role: the gfx format; original member name unknown.
  u32 unknown04;         // Inferred role: the property flags; original member name unknown.
};

// Indexed by NVNformat (0x7100f88ea8).
const unknown002 g_unknown003[] = {
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_NONE
    {ImageFormat_R8_Unorm, 3},              // NVN_FORMAT_R8
    {ImageFormat_R8_Snorm, 3},              // NVN_FORMAT_R8SN
    {ImageFormat_R8_Uint, 3},               // NVN_FORMAT_R8UI
    {ImageFormat_R8_Sint, 3},               // NVN_FORMAT_R8I
    {ImageFormat_R16_Float, 3},             // NVN_FORMAT_R16F
    {ImageFormat_R16_Unorm, 3},             // NVN_FORMAT_R16
    {ImageFormat_R16_Snorm, 3},             // NVN_FORMAT_R16SN
    {ImageFormat_R16_Uint, 3},              // NVN_FORMAT_R16UI
    {ImageFormat_R16_Sint, 3},              // NVN_FORMAT_R16I
    {ImageFormat_R32_Float, 3},             // NVN_FORMAT_R32F
    {ImageFormat_R32_Uint, 3},              // NVN_FORMAT_R32UI
    {ImageFormat_R32_Sint, 3},              // NVN_FORMAT_R32I
    {ImageFormat_R8_G8_Unorm, 3},           // NVN_FORMAT_RG8
    {ImageFormat_R8_G8_Snorm, 3},           // NVN_FORMAT_RG8SN
    {ImageFormat_R8_G8_Uint, 3},            // NVN_FORMAT_RG8UI
    {ImageFormat_R8_G8_Sint, 3},            // NVN_FORMAT_RG8I
    {ImageFormat_R16_G16_Float, 3},         // NVN_FORMAT_RG16F
    {ImageFormat_R16_G16_Unorm, 3},         // NVN_FORMAT_RG16
    {ImageFormat_R16_G16_Snorm, 3},         // NVN_FORMAT_RG16SN
    {ImageFormat_R16_G16_Uint, 3},          // NVN_FORMAT_RG16UI
    {ImageFormat_R16_G16_Sint, 3},          // NVN_FORMAT_RG16I
    {ImageFormat_R32_G32_Float, 3},         // NVN_FORMAT_RG32F
    {ImageFormat_R32_G32_Uint, 3},          // NVN_FORMAT_RG32UI
    {ImageFormat_R32_G32_Sint, 3},          // NVN_FORMAT_RG32I
    {ImageFormat_Undefined, 0},             // 0x19
    {ImageFormat_Undefined, 0},             // 0x1A
    {ImageFormat_Undefined, 0},             // 0x1B
    {ImageFormat_Undefined, 0},             // 0x1C
    {ImageFormat_Undefined, 0},             // 0x1D
    {ImageFormat_Undefined, 0},             // 0x1E
    {ImageFormat_Undefined, 0},             // 0x1F
    {ImageFormat_Undefined, 0},             // 0x20
    {ImageFormat_Undefined, 0},             // 0x21
    {ImageFormat_R32_G32_B32_Float, 1},     // NVN_FORMAT_RGB32F
    {ImageFormat_R32_G32_B32_Uint, 1},      // NVN_FORMAT_RGB32UI
    {ImageFormat_R32_G32_B32_Sint, 1},      // NVN_FORMAT_RGB32I
    {ImageFormat_R8_G8_B8_A8_Unorm, 3},     // NVN_FORMAT_RGBA8
    {ImageFormat_R8_G8_B8_A8_Snorm, 3},     // NVN_FORMAT_RGBA8SN
    {ImageFormat_R8_G8_B8_A8_Uint, 3},      // NVN_FORMAT_RGBA8UI
    {ImageFormat_R8_G8_B8_A8_Sint, 3},      // NVN_FORMAT_RGBA8I
    {ImageFormat_R16_G16_B16_A16_Float, 3}, // NVN_FORMAT_RGBA16F
    {ImageFormat_R16_G16_B16_A16_Unorm, 3}, // NVN_FORMAT_RGBA16
    {ImageFormat_R16_G16_B16_A16_Snorm, 3}, // NVN_FORMAT_RGBA16SN
    {ImageFormat_R16_G16_B16_A16_Uint, 3},  // NVN_FORMAT_RGBA16UI
    {ImageFormat_R16_G16_B16_A16_Sint, 3},  // NVN_FORMAT_RGBA16I
    {ImageFormat_R32_G32_B32_A32_Float, 3}, // NVN_FORMAT_RGBA32F
    {ImageFormat_R32_G32_B32_A32_Uint, 3},  // NVN_FORMAT_RGBA32UI
    {ImageFormat_R32_G32_B32_A32_Sint, 3},  // NVN_FORMAT_RGBA32I
    {ImageFormat_Undefined, 3},             // 0x31
    {ImageFormat_D16_Unorm, 3},             // NVN_FORMAT_DEPTH16
    {ImageFormat_Undefined, 3},             // 0x33
    {ImageFormat_D32_Float, 3},             // NVN_FORMAT_DEPTH32F
    {ImageFormat_D24_Unorm_S8_Uint, 3},     // NVN_FORMAT_DEPTH24_STENCIL8
    {ImageFormat_D32_Float_S8_Uint_X24, 3}, // NVN_FORMAT_DEPTH32F_STENCIL8
    {ImageFormat_Undefined, 3},             // 0x37
    {ImageFormat_R8_G8_B8_A8_UnormSrgb, 3}, // NVN_FORMAT_RGBA8_SRGB
    {ImageFormat_R4_G4_B4_A4_Unorm, 1},     // NVN_FORMAT_RGBA4
    {ImageFormat_Undefined, 1},             // 0x3A
    {ImageFormat_R5_G5_B5_A1_Unorm, 1},     // NVN_FORMAT_RGB5A1
    {ImageFormat_R5_G6_B5_Unorm, 1},        // NVN_FORMAT_RGB565
    {ImageFormat_R10_G10_B10_A2_Unorm, 3},  // NVN_FORMAT_RGB10A2
    {ImageFormat_R10_G10_B10_A2_Uint, 3},   // NVN_FORMAT_RGB10A2UI
    {ImageFormat_R11_G11_B10_Float, 3},     // NVN_FORMAT_R11G11B10F
    {ImageFormat_R9_G9_B9_E5_SharedExp, 1}, // NVN_FORMAT_RGB9E5F
    {ImageFormat_Undefined, 1},             // 0x41
    {ImageFormat_Bc1_Unorm, 1},             // NVN_FORMAT_RGBA_DXT1
    {ImageFormat_Bc2_Unorm, 1},             // NVN_FORMAT_RGBA_DXT3
    {ImageFormat_Bc3_Unorm, 1},             // NVN_FORMAT_RGBA_DXT5
    {ImageFormat_Undefined, 1},             // 0x45
    {ImageFormat_Bc1_UnormSrgb, 1},         // NVN_FORMAT_RGBA_DXT1_SRGB
    {ImageFormat_Bc2_UnormSrgb, 1},         // NVN_FORMAT_RGBA_DXT3_SRGB
    {ImageFormat_Bc3_UnormSrgb, 1},         // NVN_FORMAT_RGBA_DXT5_SRGB
    {ImageFormat_Bc4_Unorm, 1},             // NVN_FORMAT_RGTC1_UNORM
    {ImageFormat_Bc4_Snorm, 1},             // NVN_FORMAT_RGTC1_SNORM
    {ImageFormat_Bc5_Unorm, 1},             // NVN_FORMAT_RGTC2_UNORM
    {ImageFormat_Bc5_Snorm, 1},             // NVN_FORMAT_RGTC2_SNORM
    {ImageFormat_Bc7_Unorm, 1},             // NVN_FORMAT_BPTC_UNORM
    {ImageFormat_Bc7_UnormSrgb, 1},         // NVN_FORMAT_BPTC_UNORM_SRGB
    {ImageFormat_Bc6_Float, 1},             // NVN_FORMAT_BPTC_SFLOAT
    {ImageFormat_Bc6_Ufloat, 1},            // NVN_FORMAT_BPTC_UFLOAT
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_R8_UI2F
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_R8_I2F
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_R16_UI2F
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_R16_I2F
    {ImageFormat_Undefined, 0},             // 0x55
    {ImageFormat_Undefined, 0},             // 0x56
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_RG8_UI2F
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_RG8_I2F
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_RG16_UI2F
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_RG16_I2F
    {ImageFormat_Undefined, 0},             // 0x5B
    {ImageFormat_Undefined, 0},             // 0x5C
    {ImageFormat_Undefined, 0},             // 0x5D
    {ImageFormat_Undefined, 0},             // 0x5E
    {ImageFormat_Undefined, 0},             // 0x5F
    {ImageFormat_Undefined, 0},             // 0x60
    {ImageFormat_Undefined, 0},             // 0x61
    {ImageFormat_Undefined, 0},             // 0x62
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_RGBA8_UI2F
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_RGBA8_I2F
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_RGBA16_UI2F
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_RGBA16_I2F
    {ImageFormat_Undefined, 0},             // 0x67
    {ImageFormat_Undefined, 0},             // 0x68
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_RGB10A2SN
    {ImageFormat_Undefined, 0},             // NVN_FORMAT_RGB10A2I
    {ImageFormat_Undefined, 0},             // 0x6B
    {ImageFormat_Undefined, 0},             // 0x6C
    {ImageFormat_Undefined, 3},             // 0x6D
    {ImageFormat_Undefined, 3},             // 0x6E
    {ImageFormat_Undefined, 3},             // 0x6F
    {ImageFormat_Undefined, 3},             // 0x70
    {ImageFormat_Undefined, 3},             // 0x71
    {ImageFormat_Undefined, 3},             // 0x72
    {ImageFormat_Undefined, 3},             // 0x73
    {ImageFormat_Undefined, 3},             // 0x74
    {ImageFormat_Undefined, 3},             // 0x75
    {ImageFormat_Undefined, 3},             // 0x76
    {ImageFormat_Undefined, 3},             // 0x77
    {ImageFormat_Undefined, 3},             // 0x78
    {ImageFormat_Astc_4x4_Unorm, 1},        // NVN_FORMAT_RGBA_ASTC_4x4
    {ImageFormat_Astc_5x4_Unorm, 1},        // NVN_FORMAT_RGBA_ASTC_5x4
    {ImageFormat_Astc_5x5_Unorm, 1},        // NVN_FORMAT_RGBA_ASTC_5x5
    {ImageFormat_Astc_6x5_Unorm, 1},        // NVN_FORMAT_RGBA_ASTC_6x5
    {ImageFormat_Astc_6x6_Unorm, 1},        // NVN_FORMAT_RGBA_ASTC_6x6
    {ImageFormat_Astc_8x5_Unorm, 1},        // NVN_FORMAT_RGBA_ASTC_8x5
    {ImageFormat_Astc_8x6_Unorm, 1},        // NVN_FORMAT_RGBA_ASTC_8x6
    {ImageFormat_Astc_8x8_Unorm, 1},        // NVN_FORMAT_RGBA_ASTC_8x8
    {ImageFormat_Astc_10x5_Unorm, 1},       // NVN_FORMAT_RGBA_ASTC_10x5
    {ImageFormat_Astc_10x6_Unorm, 1},       // NVN_FORMAT_RGBA_ASTC_10x6
    {ImageFormat_Astc_10x8_Unorm, 1},       // NVN_FORMAT_RGBA_ASTC_10x8
    {ImageFormat_Astc_10x10_Unorm, 1},      // NVN_FORMAT_RGBA_ASTC_10x10
    {ImageFormat_Astc_12x10_Unorm, 1},      // NVN_FORMAT_RGBA_ASTC_12x10
    {ImageFormat_Astc_12x12_Unorm, 1},      // NVN_FORMAT_RGBA_ASTC_12x12
    {ImageFormat_Astc_4x4_UnormSrgb, 1},    // NVN_FORMAT_RGBA_ASTC_4x4_SRGB
    {ImageFormat_Astc_5x4_UnormSrgb, 1},    // NVN_FORMAT_RGBA_ASTC_5x4_SRGB
    {ImageFormat_Astc_5x5_UnormSrgb, 1},    // NVN_FORMAT_RGBA_ASTC_5x5_SRGB
    {ImageFormat_Astc_6x5_UnormSrgb, 1},    // NVN_FORMAT_RGBA_ASTC_6x5_SRGB
    {ImageFormat_Astc_6x6_UnormSrgb, 1},    // NVN_FORMAT_RGBA_ASTC_6x6_SRGB
    {ImageFormat_Astc_8x5_UnormSrgb, 1},    // NVN_FORMAT_RGBA_ASTC_8x5_SRGB
    {ImageFormat_Astc_8x6_UnormSrgb, 1},    // NVN_FORMAT_RGBA_ASTC_8x6_SRGB
    {ImageFormat_Astc_8x8_UnormSrgb, 1},    // NVN_FORMAT_RGBA_ASTC_8x8_SRGB
    {ImageFormat_Astc_10x5_UnormSrgb, 1},   // NVN_FORMAT_RGBA_ASTC_10x5_SRGB
    {ImageFormat_Astc_10x6_UnormSrgb, 1},   // NVN_FORMAT_RGBA_ASTC_10x6_SRGB
    {ImageFormat_Astc_10x8_UnormSrgb, 1},   // NVN_FORMAT_RGBA_ASTC_10x8_SRGB
    {ImageFormat_Astc_10x10_UnormSrgb, 1},  // NVN_FORMAT_RGBA_ASTC_10x10_SRGB
    {ImageFormat_Astc_12x10_UnormSrgb, 1},  // NVN_FORMAT_RGBA_ASTC_12x10_SRGB
    {ImageFormat_Astc_12x12_UnormSrgb, 1},  // NVN_FORMAT_RGBA_ASTC_12x12_SRGB
    {ImageFormat_B5_G6_R5_Unorm, 3},        // NVN_FORMAT_BGR565
    {ImageFormat_Undefined, 3},             // 0x96
    {ImageFormat_B5_G5_R5_A1_Unorm, 3},     // NVN_FORMAT_BGR5A1
    {ImageFormat_A1_B5_G5_R5_Unorm, 1},     // NVN_FORMAT_A1BGR5
    {ImageFormat_Undefined, 3},             // 0x99
    {ImageFormat_B8_G8_R8_A8_Unorm, 3},     // NVN_FORMAT_BGRA8
    {ImageFormat_Undefined, 3},             // 0x9B
    {ImageFormat_B8_G8_R8_A8_UnormSrgb, 3}, // NVN_FORMAT_BGRA8_SRGB
};

// Inferred role: the NVN format of a sorted table's line, or NVN_FORMAT_NONE; original name unknown.
template <class Format, int Count> NVNformat unknown004(unknown001<Format> (&table)[Count], Format format) {
  unknown001<Format> *it = std::lower_bound(table, table + Count, format);
  if (it != table + Count && !(format < it->unknown00)) {
    return it->unknown04;
  }
  return NVN_FORMAT_NONE;
}

} // namespace

NVNformat Nvn::GetImageFormat(ImageFormat format) {
  static unknown001<ImageFormat> s_List[] = {
      {ImageFormat_R8_Unorm, NVN_FORMAT_R8},
      {ImageFormat_R8_Snorm, NVN_FORMAT_R8SN},
      {ImageFormat_R8_Uint, NVN_FORMAT_R8UI},
      {ImageFormat_R8_Sint, NVN_FORMAT_R8I},
      {ImageFormat_R4_G4_B4_A4_Unorm, NVN_FORMAT_RGBA4},
      {ImageFormat_R5_G5_B5_A1_Unorm, NVN_FORMAT_RGB5A1},
      {ImageFormat_A1_B5_G5_R5_Unorm, NVN_FORMAT_A1BGR5},
      {ImageFormat_R5_G6_B5_Unorm, NVN_FORMAT_RGB565},
      {ImageFormat_B5_G6_R5_Unorm, NVN_FORMAT_BGR565},
      {ImageFormat_R8_G8_Unorm, NVN_FORMAT_RG8},
      {ImageFormat_R8_G8_Snorm, NVN_FORMAT_RG8SN},
      {ImageFormat_R8_G8_Uint, NVN_FORMAT_RG8UI},
      {ImageFormat_R8_G8_Sint, NVN_FORMAT_RG8I},
      {ImageFormat_R16_Unorm, NVN_FORMAT_R16},
      {ImageFormat_R16_Snorm, NVN_FORMAT_R16SN},
      {ImageFormat_R16_Uint, NVN_FORMAT_R16UI},
      {ImageFormat_R16_Sint, NVN_FORMAT_R16I},
      {ImageFormat_R16_Float, NVN_FORMAT_R16F},
      {ImageFormat_D16_Unorm, NVN_FORMAT_DEPTH16},
      {ImageFormat_R8_G8_B8_A8_Unorm, NVN_FORMAT_RGBA8},
      {ImageFormat_R8_G8_B8_A8_Snorm, NVN_FORMAT_RGBA8SN},
      {ImageFormat_R8_G8_B8_A8_Uint, NVN_FORMAT_RGBA8UI},
      {ImageFormat_R8_G8_B8_A8_Sint, NVN_FORMAT_RGBA8I},
      {ImageFormat_R8_G8_B8_A8_UnormSrgb, NVN_FORMAT_RGBA8_SRGB},
      {ImageFormat_B8_G8_R8_A8_Unorm, NVN_FORMAT_BGRA8},
      {ImageFormat_B8_G8_R8_A8_UnormSrgb, NVN_FORMAT_BGRA8_SRGB},
      {ImageFormat_R9_G9_B9_E5_SharedExp, NVN_FORMAT_RGB9E5F},
      {ImageFormat_R10_G10_B10_A2_Unorm, NVN_FORMAT_RGB10A2},
      {ImageFormat_R10_G10_B10_A2_Uint, NVN_FORMAT_RGB10A2UI},
      {ImageFormat_R11_G11_B10_Float, NVN_FORMAT_R11G11B10F},
      {ImageFormat_R16_G16_Unorm, NVN_FORMAT_RG16},
      {ImageFormat_R16_G16_Snorm, NVN_FORMAT_RG16SN},
      {ImageFormat_R16_G16_Uint, NVN_FORMAT_RG16UI},
      {ImageFormat_R16_G16_Sint, NVN_FORMAT_RG16I},
      {ImageFormat_R16_G16_Float, NVN_FORMAT_RG16F},
      {ImageFormat_D24_Unorm_S8_Uint, NVN_FORMAT_DEPTH24_STENCIL8},
      {ImageFormat_R32_Uint, NVN_FORMAT_R32UI},
      {ImageFormat_R32_Sint, NVN_FORMAT_R32I},
      {ImageFormat_R32_Float, NVN_FORMAT_R32F},
      {ImageFormat_D32_Float, NVN_FORMAT_DEPTH32F},
      {ImageFormat_R16_G16_B16_A16_Unorm, NVN_FORMAT_RGBA16},
      {ImageFormat_R16_G16_B16_A16_Snorm, NVN_FORMAT_RGBA16SN},
      {ImageFormat_R16_G16_B16_A16_Uint, NVN_FORMAT_RGBA16UI},
      {ImageFormat_R16_G16_B16_A16_Sint, NVN_FORMAT_RGBA16I},
      {ImageFormat_R16_G16_B16_A16_Float, NVN_FORMAT_RGBA16F},
      {ImageFormat_D32_Float_S8_Uint_X24, NVN_FORMAT_DEPTH32F_STENCIL8},
      {ImageFormat_R32_G32_Uint, NVN_FORMAT_RG32UI},
      {ImageFormat_R32_G32_Sint, NVN_FORMAT_RG32I},
      {ImageFormat_R32_G32_Float, NVN_FORMAT_RG32F},
      {ImageFormat_R32_G32_B32_Uint, NVN_FORMAT_RGB32UI},
      {ImageFormat_R32_G32_B32_Sint, NVN_FORMAT_RGB32I},
      {ImageFormat_R32_G32_B32_Float, NVN_FORMAT_RGB32F},
      {ImageFormat_R32_G32_B32_A32_Uint, NVN_FORMAT_RGBA32UI},
      {ImageFormat_R32_G32_B32_A32_Sint, NVN_FORMAT_RGBA32I},
      {ImageFormat_R32_G32_B32_A32_Float, NVN_FORMAT_RGBA32F},
      {ImageFormat_Bc1_Unorm, NVN_FORMAT_RGBA_DXT1},
      {ImageFormat_Bc1_UnormSrgb, NVN_FORMAT_RGBA_DXT1_SRGB},
      {ImageFormat_Bc2_Unorm, NVN_FORMAT_RGBA_DXT3},
      {ImageFormat_Bc2_UnormSrgb, NVN_FORMAT_RGBA_DXT3_SRGB},
      {ImageFormat_Bc3_Unorm, NVN_FORMAT_RGBA_DXT5},
      {ImageFormat_Bc3_UnormSrgb, NVN_FORMAT_RGBA_DXT5_SRGB},
      {ImageFormat_Bc4_Unorm, NVN_FORMAT_RGTC1_UNORM},
      {ImageFormat_Bc4_Snorm, NVN_FORMAT_RGTC1_SNORM},
      {ImageFormat_Bc5_Unorm, NVN_FORMAT_RGTC2_UNORM},
      {ImageFormat_Bc5_Snorm, NVN_FORMAT_RGTC2_SNORM},
      {ImageFormat_Bc6_Float, NVN_FORMAT_BPTC_SFLOAT},
      {ImageFormat_Bc6_Ufloat, NVN_FORMAT_BPTC_UFLOAT},
      {ImageFormat_Bc7_Unorm, NVN_FORMAT_BPTC_UNORM},
      {ImageFormat_Bc7_UnormSrgb, NVN_FORMAT_BPTC_UNORM_SRGB},
      {ImageFormat_Astc_4x4_Unorm, NVN_FORMAT_RGBA_ASTC_4x4},
      {ImageFormat_Astc_4x4_UnormSrgb, NVN_FORMAT_RGBA_ASTC_4x4_SRGB},
      {ImageFormat_Astc_5x4_Unorm, NVN_FORMAT_RGBA_ASTC_5x4},
      {ImageFormat_Astc_5x4_UnormSrgb, NVN_FORMAT_RGBA_ASTC_5x4_SRGB},
      {ImageFormat_Astc_5x5_Unorm, NVN_FORMAT_RGBA_ASTC_5x5},
      {ImageFormat_Astc_5x5_UnormSrgb, NVN_FORMAT_RGBA_ASTC_5x5_SRGB},
      {ImageFormat_Astc_6x5_Unorm, NVN_FORMAT_RGBA_ASTC_6x5},
      {ImageFormat_Astc_6x5_UnormSrgb, NVN_FORMAT_RGBA_ASTC_6x5_SRGB},
      {ImageFormat_Astc_6x6_Unorm, NVN_FORMAT_RGBA_ASTC_6x6},
      {ImageFormat_Astc_6x6_UnormSrgb, NVN_FORMAT_RGBA_ASTC_6x6_SRGB},
      {ImageFormat_Astc_8x5_Unorm, NVN_FORMAT_RGBA_ASTC_8x5},
      {ImageFormat_Astc_8x5_UnormSrgb, NVN_FORMAT_RGBA_ASTC_8x5_SRGB},
      {ImageFormat_Astc_8x6_Unorm, NVN_FORMAT_RGBA_ASTC_8x6},
      {ImageFormat_Astc_8x6_UnormSrgb, NVN_FORMAT_RGBA_ASTC_8x6_SRGB},
      {ImageFormat_Astc_8x8_Unorm, NVN_FORMAT_RGBA_ASTC_8x8},
      {ImageFormat_Astc_8x8_UnormSrgb, NVN_FORMAT_RGBA_ASTC_8x8_SRGB},
      {ImageFormat_Astc_10x5_Unorm, NVN_FORMAT_RGBA_ASTC_10x5},
      {ImageFormat_Astc_10x5_UnormSrgb, NVN_FORMAT_RGBA_ASTC_10x5_SRGB},
      {ImageFormat_Astc_10x6_Unorm, NVN_FORMAT_RGBA_ASTC_10x6},
      {ImageFormat_Astc_10x6_UnormSrgb, NVN_FORMAT_RGBA_ASTC_10x6_SRGB},
      {ImageFormat_Astc_10x8_Unorm, NVN_FORMAT_RGBA_ASTC_10x8},
      {ImageFormat_Astc_10x8_UnormSrgb, NVN_FORMAT_RGBA_ASTC_10x8_SRGB},
      {ImageFormat_Astc_10x10_Unorm, NVN_FORMAT_RGBA_ASTC_10x10},
      {ImageFormat_Astc_10x10_UnormSrgb, NVN_FORMAT_RGBA_ASTC_10x10_SRGB},
      {ImageFormat_Astc_12x10_Unorm, NVN_FORMAT_RGBA_ASTC_12x10},
      {ImageFormat_Astc_12x10_UnormSrgb, NVN_FORMAT_RGBA_ASTC_12x10_SRGB},
      {ImageFormat_Astc_12x12_Unorm, NVN_FORMAT_RGBA_ASTC_12x12},
      {ImageFormat_Astc_12x12_UnormSrgb, NVN_FORMAT_RGBA_ASTC_12x12_SRGB},
      {ImageFormat_B5_G5_R5_A1_Unorm, NVN_FORMAT_BGR5A1},
  };
  return unknown004(s_List, format);
}

NVNformat Nvn::GetAttributeFormat(AttributeFormat format) {
  static unknown001<AttributeFormat> s_List[] = {
      {AttributeFormat_4_4_Unorm, NVN_FORMAT_NONE},
      {AttributeFormat_8_Unorm, NVN_FORMAT_R8},
      {AttributeFormat_8_Snorm, NVN_FORMAT_R8SN},
      {AttributeFormat_8_Uint, NVN_FORMAT_R8UI},
      {AttributeFormat_8_Sint, NVN_FORMAT_R8I},
      {AttributeFormat_8_UintToFloat, NVN_FORMAT_R8_UI2F},
      {AttributeFormat_8_SintToFloat, NVN_FORMAT_R8_I2F},
      {AttributeFormat_8_8_Unorm, NVN_FORMAT_RG8},
      {AttributeFormat_8_8_Snorm, NVN_FORMAT_RG8SN},
      {AttributeFormat_8_8_Uint, NVN_FORMAT_RG8UI},
      {AttributeFormat_8_8_Sint, NVN_FORMAT_RG8I},
      {AttributeFormat_8_8_UintToFloat, NVN_FORMAT_RG8_UI2F},
      {AttributeFormat_8_8_SintToFloat, NVN_FORMAT_RG8_I2F},
      {AttributeFormat_16_Unorm, NVN_FORMAT_R16},
      {AttributeFormat_16_Snorm, NVN_FORMAT_R16SN},
      {AttributeFormat_16_Uint, NVN_FORMAT_R16UI},
      {AttributeFormat_16_Sint, NVN_FORMAT_R16I},
      {AttributeFormat_16_Float, NVN_FORMAT_R16F},
      {AttributeFormat_16_UintToFloat, NVN_FORMAT_R16_UI2F},
      {AttributeFormat_16_SintToFloat, NVN_FORMAT_R16_I2F},
      {AttributeFormat_8_8_8_8_Unorm, NVN_FORMAT_RGBA8},
      {AttributeFormat_8_8_8_8_Snorm, NVN_FORMAT_RGBA8SN},
      {AttributeFormat_8_8_8_8_Uint, NVN_FORMAT_RGBA8UI},
      {AttributeFormat_8_8_8_8_Sint, NVN_FORMAT_RGBA8I},
      {AttributeFormat_8_8_8_8_UintToFloat, NVN_FORMAT_RGBA8_UI2F},
      {AttributeFormat_8_8_8_8_SintToFloat, NVN_FORMAT_RGBA8_I2F},
      {AttributeFormat_10_10_10_2_Unorm, NVN_FORMAT_RGB10A2},
      {AttributeFormat_10_10_10_2_Snorm, NVN_FORMAT_RGB10A2SN},
      {AttributeFormat_10_10_10_2_Uint, NVN_FORMAT_RGB10A2UI},
      {AttributeFormat_10_10_10_2_Sint, NVN_FORMAT_RGB10A2I},
      {AttributeFormat_16_16_Unorm, NVN_FORMAT_RG16},
      {AttributeFormat_16_16_Snorm, NVN_FORMAT_RG16SN},
      {AttributeFormat_16_16_Uint, NVN_FORMAT_RG16UI},
      {AttributeFormat_16_16_Sint, NVN_FORMAT_RG16I},
      {AttributeFormat_16_16_Float, NVN_FORMAT_RG16F},
      {AttributeFormat_16_16_UintToFloat, NVN_FORMAT_RG16_UI2F},
      {AttributeFormat_16_16_SintToFloat, NVN_FORMAT_RG16_I2F},
      {AttributeFormat_32_Uint, NVN_FORMAT_R32UI},
      {AttributeFormat_32_Sint, NVN_FORMAT_R32I},
      {AttributeFormat_32_Float, NVN_FORMAT_R32F},
      {AttributeFormat_16_16_16_16_Unorm, NVN_FORMAT_RGBA16},
      {AttributeFormat_16_16_16_16_Snorm, NVN_FORMAT_RGBA16SN},
      {AttributeFormat_16_16_16_16_Uint, NVN_FORMAT_RGBA16UI},
      {AttributeFormat_16_16_16_16_Sint, NVN_FORMAT_RGBA16I},
      {AttributeFormat_16_16_16_16_Float, NVN_FORMAT_RGBA16F},
      {AttributeFormat_16_16_16_16_UintToFloat, NVN_FORMAT_RGBA16_UI2F},
      {AttributeFormat_16_16_16_16_SintToFloat, NVN_FORMAT_RGBA16_I2F},
      {AttributeFormat_32_32_Uint, NVN_FORMAT_RG32UI},
      {AttributeFormat_32_32_Sint, NVN_FORMAT_RG32I},
      {AttributeFormat_32_32_Float, NVN_FORMAT_RG32F},
      {AttributeFormat_32_32_32_Uint, NVN_FORMAT_RGB32UI},
      {AttributeFormat_32_32_32_Sint, NVN_FORMAT_RGB32I},
      {AttributeFormat_32_32_32_Float, NVN_FORMAT_RGB32F},
      {AttributeFormat_32_32_32_32_Uint, NVN_FORMAT_RGBA32UI},
      {AttributeFormat_32_32_32_32_Sint, NVN_FORMAT_RGBA32I},
      {AttributeFormat_32_32_32_32_Float, NVN_FORMAT_RGBA32F},
  };
  return unknown004(s_List, format);
}

NVNtextureTarget Nvn::GetImageTarget(ImageDimension dimension) {
  // The game's table has a tenth line, which no ImageDimension reaches.
  static const NVNtextureTarget s_List[] = {
      NVN_TEXTURE_TARGET_1D,
      NVN_TEXTURE_TARGET_2D,
      NVN_TEXTURE_TARGET_3D,
      NVN_TEXTURE_TARGET_CUBEMAP,
      NVN_TEXTURE_TARGET_1D_ARRAY,
      NVN_TEXTURE_TARGET_2D_ARRAY,
      NVN_TEXTURE_TARGET_2D_MULTISAMPLE,
      NVN_TEXTURE_TARGET_2D_MULTISAMPLE_ARRAY,
      NVN_TEXTURE_TARGET_CUBEMAP_ARRAY,
      NVN_TEXTURE_TARGET_RECTANGLE,
  };
  return s_List[dimension];
}

NVNdepthFunc Nvn::GetDepthFunction(ComparisonFunction function) {
  static const NVNdepthFunc s_List[] = {
      NVN_DEPTH_FUNC_NEVER,
      NVN_DEPTH_FUNC_LESS,
      NVN_DEPTH_FUNC_EQUAL,
      NVN_DEPTH_FUNC_LEQUAL,
      NVN_DEPTH_FUNC_GREATER,
      NVN_DEPTH_FUNC_NOTEQUAL,
      NVN_DEPTH_FUNC_GEQUAL,
      NVN_DEPTH_FUNC_ALWAYS,
  };
  return s_List[function];
}

NVNstencilOp Nvn::GetStencilOperation(StencilOperation operation) {
  static const NVNstencilOp s_List[] = {
      NVN_STENCIL_OP_KEEP,
      NVN_STENCIL_OP_ZERO,
      NVN_STENCIL_OP_REPLACE,
      NVN_STENCIL_OP_INCR,
      NVN_STENCIL_OP_DECR,
      NVN_STENCIL_OP_INVERT,
      NVN_STENCIL_OP_INCR_WRAP,
      NVN_STENCIL_OP_DECR_WRAP,
  };
  return s_List[operation];
}

NVNstencilFunc Nvn::GetStencilFunction(ComparisonFunction function) {
  static const NVNstencilFunc s_List[] = {
      NVN_STENCIL_FUNC_NEVER,
      NVN_STENCIL_FUNC_LESS,
      NVN_STENCIL_FUNC_EQUAL,
      NVN_STENCIL_FUNC_LEQUAL,
      NVN_STENCIL_FUNC_GREATER,
      NVN_STENCIL_FUNC_NOTEQUAL,
      NVN_STENCIL_FUNC_GEQUAL,
      NVN_STENCIL_FUNC_ALWAYS,
  };
  return s_List[function];
}

NVNblendEquation Nvn::GetBlendEquation(BlendFunction function) {
  static const NVNblendEquation s_List[] = {
      NVN_BLEND_EQUATION_ADD,
      NVN_BLEND_EQUATION_SUB,
      NVN_BLEND_EQUATION_REVERSE_SUB,
      NVN_BLEND_EQUATION_MIN,
      NVN_BLEND_EQUATION_MAX,
  };
  return s_List[function];
}

NVNblendFunc Nvn::GetBlendFunction(BlendFactor factor) {
  static const NVNblendFunc s_List[] = {
      NVN_BLEND_FUNC_ZERO,
      NVN_BLEND_FUNC_ONE,
      NVN_BLEND_FUNC_SRC_COLOR,
      NVN_BLEND_FUNC_ONE_MINUS_SRC_COLOR,
      NVN_BLEND_FUNC_DST_COLOR,
      NVN_BLEND_FUNC_ONE_MINUS_DST_COLOR,
      NVN_BLEND_FUNC_SRC_ALPHA,
      NVN_BLEND_FUNC_ONE_MINUS_SRC_ALPHA,
      NVN_BLEND_FUNC_DST_ALPHA,
      NVN_BLEND_FUNC_ONE_MINUS_DST_ALPHA,
      NVN_BLEND_FUNC_CONSTANT_COLOR,
      NVN_BLEND_FUNC_ONE_MINUS_CONSTANT_COLOR,
      NVN_BLEND_FUNC_CONSTANT_ALPHA,
      NVN_BLEND_FUNC_ONE_MINUS_CONSTANT_ALPHA,
      NVN_BLEND_FUNC_SRC_ALPHA_SATURATE,
      NVN_BLEND_FUNC_SRC1_COLOR,
      NVN_BLEND_FUNC_ONE_MINUS_SRC1_COLOR,
      NVN_BLEND_FUNC_SRC1_ALPHA,
      NVN_BLEND_FUNC_ONE_MINUS_SRC1_ALPHA,
  };
  return s_List[factor];
}

NVNlogicOp Nvn::GetLogicOperation(LogicOperation operation) {
  static const NVNlogicOp s_List[] = {
      NVN_LOGIC_OP_CLEAR,
      NVN_LOGIC_OP_AND,
      NVN_LOGIC_OP_AND_REVERSE,
      NVN_LOGIC_OP_COPY,
      NVN_LOGIC_OP_AND_INVERTED,
      NVN_LOGIC_OP_NOOP,
      NVN_LOGIC_OP_XOR,
      NVN_LOGIC_OP_OR,
      NVN_LOGIC_OP_NOR,
      NVN_LOGIC_OP_EQUIV,
      NVN_LOGIC_OP_INVERT,
      NVN_LOGIC_OP_OR_REVERSE,
      NVN_LOGIC_OP_COPY_INVERTED,
      NVN_LOGIC_OP_OR_INVERTED,
      NVN_LOGIC_OP_NAND,
      NVN_LOGIC_OP_SET,
  };
  return s_List[operation];
}

NVNfrontFace Nvn::GetFrontFace(FrontFace face) {
  static const NVNfrontFace s_List[] = {NVN_FRONT_FACE_CCW, NVN_FRONT_FACE_CW};
  return s_List[face];
}

NVNpolygonMode Nvn::GetFillMode(FillMode mode) {
  static const NVNpolygonMode s_List[] = {NVN_POLYGON_MODE_POINT, NVN_POLYGON_MODE_LINE, NVN_POLYGON_MODE_FILL};
  return s_List[mode];
}

NVNdrawPrimitive Nvn::GetDrawPrimitive(PrimitiveTopology topology) {
  static const NVNdrawPrimitive s_List[] = {
      NVN_DRAW_PRIMITIVE_POINTS,
      NVN_DRAW_PRIMITIVE_LINES,
      NVN_DRAW_PRIMITIVE_LINE_STRIP,
      NVN_DRAW_PRIMITIVE_TRIANGLES,
      NVN_DRAW_PRIMITIVE_TRIANGLE_STRIP,
      NVN_DRAW_PRIMITIVE_LINES_ADJACENCY,
      NVN_DRAW_PRIMITIVE_LINE_STRIP_ADJACENCY,
      NVN_DRAW_PRIMITIVE_TRIANGLES_ADJACENCY,
      NVN_DRAW_PRIMITIVE_TRIANGLE_STRIP_ADJACENCY,
      NVN_DRAW_PRIMITIVE_PATCHES,
  };
  return s_List[topology];
}

NVNminFilter Nvn::GetMinFilter(FilterMode mode) {
  switch ((mode & FilterModeBit_MinFilterMask) >> FilterModeBit_MinFilterShift) {
  case FilterModeBit_Point:
    switch ((mode & FilterModeBit_MipFilterMask) >> FilterModeBit_MipFilterShift) {
    case FilterModeBit_Point:
      return NVN_MIN_FILTER_NEAREST_MIPMAP_NEAREST;
    case FilterModeBit_Linear:
      return NVN_MIN_FILTER_NEAREST_MIPMAP_LINEAR;
    default:
      return NVN_MIN_FILTER_NEAREST;
    }
  case FilterModeBit_Linear:
    switch ((mode & FilterModeBit_MipFilterMask) >> FilterModeBit_MipFilterShift) {
    case FilterModeBit_Point:
      return NVN_MIN_FILTER_LINEAR_MIPMAP_NEAREST;
    case FilterModeBit_Linear:
      return NVN_MIN_FILTER_LINEAR_MIPMAP_LINEAR;
    default:
      return NVN_MIN_FILTER_LINEAR;
    }
  default:
    nn::detail::UnexpectedDefaultImpl("", "", 0);
  }
}

NVNmagFilter Nvn::GetMagFilter(FilterMode mode) {
  switch ((mode & FilterModeBit_MagFilterMask) >> FilterModeBit_MagFilterShift) {
  case FilterModeBit_Point:
    return NVN_MAG_FILTER_NEAREST;
  case FilterModeBit_Linear:
    return NVN_MAG_FILTER_LINEAR;
  default:
    nn::detail::UnexpectedDefaultImpl("", "", 0);
  }
}

NVNwrapMode Nvn::GetWrapMode(TextureAddressMode mode) {
  static const NVNwrapMode s_List[] = {
      NVN_WRAP_MODE_REPEAT,
      NVN_WRAP_MODE_MIRRORED_REPEAT,
      NVN_WRAP_MODE_CLAMP_TO_EDGE,
      NVN_WRAP_MODE_CLAMP_TO_BORDER,
      NVN_WRAP_MODE_MIRROR_CLAMP_TO_EDGE,
  };
  return s_List[mode];
}

NVNshaderStage Nvn::GetShaderStage(ShaderStage stage) {
  static const NVNshaderStage s_List[] = {
      NVN_SHADER_STAGE_VERTEX,
      NVN_SHADER_STAGE_TESS_CONTROL,
      NVN_SHADER_STAGE_TESS_EVALUATION,
      NVN_SHADER_STAGE_GEOMETRY,
      NVN_SHADER_STAGE_FRAGMENT,
      NVN_SHADER_STAGE_COMPUTE,
  };
  return s_List[stage];
}

int Nvn::GetShaderStageBits(int stageBits) {
  static const int s_List[][2] = {
      {ShaderStageBit_Vertex, NVN_SHADER_STAGE_VERTEX_BIT},
      {ShaderStageBit_Hull, NVN_SHADER_STAGE_TESS_CONTROL_BIT},
      {ShaderStageBit_Domain, NVN_SHADER_STAGE_TESS_EVALUATION_BIT},
      {ShaderStageBit_Geometry, NVN_SHADER_STAGE_GEOMETRY_BIT},
      {ShaderStageBit_Pixel, NVN_SHADER_STAGE_FRAGMENT_BIT},
      {ShaderStageBit_Compute, NVN_SHADER_STAGE_COMPUTE_BIT},
  };
  int result = 0;
  for (int i = 0; i < 6; ++i) {
    if (stageBits & s_List[i][0]) {
      result |= s_List[i][1];
    }
  }
  return result;
}

NVNcompareFunc Nvn::GetRComparisonFunction(ComparisonFunction function) {
  static const NVNcompareFunc s_List[] = {
      NVN_COMPARE_FUNC_NEVER,
      NVN_COMPARE_FUNC_LESS,
      NVN_COMPARE_FUNC_EQUAL,
      NVN_COMPARE_FUNC_LEQUAL,
      NVN_COMPARE_FUNC_GREATER,
      NVN_COMPARE_FUNC_NOTEQUAL,
      NVN_COMPARE_FUNC_GEQUAL,
      NVN_COMPARE_FUNC_ALWAYS,
  };
  return s_List[function];
}

NVNindexType Nvn::GetIndexFormat(IndexFormat format) {
  static const NVNindexType s_List[] = {NVN_INDEX_TYPE_UNSIGNED_BYTE, NVN_INDEX_TYPE_UNSIGNED_SHORT, NVN_INDEX_TYPE_UNSIGNED_INT};
  return s_List[format];
}

NVNface Nvn::GetCullMode(CullMode mode) {
  static const NVNface s_List[] = {NVN_FACE_NONE, NVN_FACE_FRONT, NVN_FACE_BACK};
  return s_List[mode];
}

int Nvn::GetMemoryPoolFlags(int flags) { return flags; }

NVNbufferAddress Nvn::GetBufferAddress(GpuAddress address) { return address.value; }

void Nvn::SetupScanBufferTextureInfo(TextureInfo *textureInfo, const SwapChainInfo &swapChainInfo) {
  textureInfo->imageStorageDimension = ImageStorageDimension_2d;
  textureInfo->tileMode = TileMode_Optimal;
  textureInfo->swizzle = 0;
  textureInfo->mipCount = 1;
  textureInfo->multisampleCount = 1;
  textureInfo->imageFormat = swapChainInfo.format;
  textureInfo->gpuAccessFlags = GpuAccess_ScanBuffer | GpuAccess_ColorBuffer;
  textureInfo->width = swapChainInfo.width;
  textureInfo->height = swapChainInfo.height;
  textureInfo->depth = 1;
  textureInfo->arrayLength = 1;
}

NVNcounterType Nvn::GetCounterType(QueryTarget target) {
  static const NVNcounterType s_List[] = {
      NVN_COUNTER_TYPE_TIMESTAMP,
      NVN_COUNTER_TYPE_SAMPLES_PASSED,
      NVN_COUNTER_TYPE_INPUT_VERTICES,
      NVN_COUNTER_TYPE_INPUT_PRIMITIVES,
      NVN_COUNTER_TYPE_VERTEX_SHADER_INVOCATIONS,
      NVN_COUNTER_TYPE_GEOMETRY_SHADER_INVOCATIONS,
      NVN_COUNTER_TYPE_GEOMETRY_SHADER_PRIMITIVES,
      NVN_COUNTER_TYPE_CLIPPER_INPUT_PRIMITIVES,
      NVN_COUNTER_TYPE_CLIPPER_OUTPUT_PRIMITIVES,
      NVN_COUNTER_TYPE_FRAGMENT_SHADER_INVOCATIONS,
      NVN_COUNTER_TYPE_TESS_CONTROL_SHADER_INVOCATIONS,
      NVN_COUNTER_TYPE_TESS_EVALUATION_SHADER_INVOCATIONS,
      static_cast<NVNcounterType>(-1),
  };
  return s_List[target];
}

namespace {

// Inferred role: sets or clears one bit of a mask by what the device reports; original name unknown.
void unknown005(int *mask, const NVNdevice *device, NVNdeviceInfo info, int bit) {
  int value;
  nvnDeviceGetInteger(device, info, &value);
  *mask = value != 0 ? *mask | bit : *mask & ~bit;
}

} // namespace

int Nvn::GetDeviceFeature(const NVNdevice *device) {
  int feature = 0;
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_MIN_MAX_FILTERING, 1 << 0);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_STENCIL8_FORMAT, 1 << 1);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_ASTC_FORMATS, 1 << 2);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_CONSERVATIVE_RASTER, 1 << 3);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_ZERO_FROM_UNMAPPED_VIRTUAL_POOL_PAGES, 1 << 4);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_PASSTHROUGH_GEOMETRY_SHADERS, 1 << 5);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_VIEWPORT_SWIZZLE, 1 << 6);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_SPARSE_TILED_PACKAGED_TEXTURES, 1 << 7);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_ADVANCED_BLEND_MODES, 1 << 8);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_DRAW_TEXTURE, 1 << 9);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_TARGET_INDEPENDENT_RASTERIZATION, 1 << 10);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_FRAGMENT_COVERAGE_TO_COLOR, 1 << 11);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_POST_DEPTH_COVERAGE, 1 << 12);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_IMAGES_USING_TEXTURE_HANDLES, 1 << 13);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_SAMPLE_LOCATIONS, 1 << 14);
  unknown005(&feature, device, NVN_DEVICE_INFO_SUPPORTS_FRAGMENT_SHADER_INTERLOCK, 1 << 15);
  return feature;
}

void Nvn::GetImageFormatProperty(ImageFormatProperty *property, NVNformat format) { property->propertyFlags = g_unknown003[format].unknown04; }

ImageFormat Nvn::GetGfxImageFormat(NVNformat format) { return g_unknown003[format].unknown00; }

void Nvn::DebugCallback(NVNdebugCallbackSource, NVNdebugCallbackType type, int, NVNdebugCallbackSeverity, const char *, void *) {
  switch (type) {
  case NVN_DEBUG_CALLBACK_TYPE_API_ERROR:
  case NVN_DEBUG_CALLBACK_TYPE_API_WARNING:
    break;
  default:
    nn::detail::UnexpectedDefaultImpl("", "", 0);
  }
}

GlslcDll &GlslcDll::GetInstance() {
  static GlslcDll instance;
  if (!instance.IsInitialized()) {
    instance.Initialize();
  }
  return instance;
}

GlslcDll::GlslcDll()
    : unknown00(nullptr), unknown08(nullptr), unknown10(nullptr), unknown18(nullptr), unknown20(nullptr), unknown28(nullptr), unknown30(nullptr), unknown38(nullptr), unknown40(nullptr) {}

GlslcDll::~GlslcDll() { Finalize(); }

int Nvn::GetFirstScanBufferIndex() { return 0; }

void Nvn::SetPackagedTextureDataImpl(NVNtextureBuilder *, const TextureInfo &, MemoryPoolImpl<ApiVariation<ApiType<4>, ApiVersion<8>>> *, long, unsigned long) {}

nn::TimeSpan Nvn::ToTimeSpan(long ticks) { return nn::TimeSpan::FromNanoSeconds(ticks * 13 >> 3); }

} // namespace detail
} // namespace gfx
} // namespace nn
