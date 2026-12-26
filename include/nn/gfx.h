#pragma once
#include "nn/time_span.h"
#include "nvn/nvn.h"
#include "types.h"

// The graphics library of the SDK (nn::gfx), as far as it is compiled into the game. The classes and signatures come
// from the game symbols (nn::gfx::detail, 0x71009ad11c-0x71009ad914). The enumerators (only those the code and tables
// use) and the names of the members the code reads or writes are the public ones declared in the open-ead nnheaders
// project (https://github.com/open-ead/nnheaders, include/nn/gfx). The layouts come from the game's code.

// The GLSLC entry points the game imports (names of the public GLSLC API). Their signatures are not reconstructed:
// only their addresses are taken (0x71009ad8c0-0x71009ad914).
extern "C" {
void glslcCompilePreSpecialized();
void glslcCompileSpecialized();
void glslcInitialize();
void glslcFinalize();
void glslcCompile();
void glslcGetVersion();
void glslcSetAllocator();
void glslcGetDefaultOptions();
}

namespace nn {
namespace gfx {

enum ImageFormat {
  ImageFormat_Undefined,
  ImageFormat_R8_Unorm = 513,
  ImageFormat_R8_Snorm,
  ImageFormat_R8_Uint,
  ImageFormat_R8_Sint,
  ImageFormat_R4_G4_B4_A4_Unorm = 769,
  ImageFormat_R5_G5_B5_A1_Unorm = 1281,
  ImageFormat_A1_B5_G5_R5_Unorm = 1537,
  ImageFormat_R5_G6_B5_Unorm = 1793,
  ImageFormat_B5_G6_R5_Unorm = 2049,
  ImageFormat_R8_G8_Unorm = 2305,
  ImageFormat_R8_G8_Snorm,
  ImageFormat_R8_G8_Uint,
  ImageFormat_R8_G8_Sint,
  ImageFormat_R16_Unorm = 2561,
  ImageFormat_R16_Snorm,
  ImageFormat_R16_Uint,
  ImageFormat_R16_Sint,
  ImageFormat_R16_Float,
  ImageFormat_D16_Unorm = 2567,
  ImageFormat_R8_G8_B8_A8_Unorm = 2817,
  ImageFormat_R8_G8_B8_A8_Snorm,
  ImageFormat_R8_G8_B8_A8_Uint,
  ImageFormat_R8_G8_B8_A8_Sint,
  ImageFormat_R8_G8_B8_A8_UnormSrgb = 2822,
  ImageFormat_B8_G8_R8_A8_Unorm = 3073,
  ImageFormat_B8_G8_R8_A8_UnormSrgb = 3078,
  ImageFormat_R9_G9_B9_E5_SharedExp = 3333,
  ImageFormat_R10_G10_B10_A2_Unorm = 3585,
  ImageFormat_R10_G10_B10_A2_Uint = 3587,
  ImageFormat_R11_G11_B10_Float = 3845,
  ImageFormat_R16_G16_Unorm = 4609,
  ImageFormat_R16_G16_Snorm,
  ImageFormat_R16_G16_Uint,
  ImageFormat_R16_G16_Sint,
  ImageFormat_R16_G16_Float,
  ImageFormat_D24_Unorm_S8_Uint = 4871,
  ImageFormat_R32_Uint = 5123,
  ImageFormat_R32_Sint,
  ImageFormat_R32_Float,
  ImageFormat_D32_Float = 5127,
  ImageFormat_R16_G16_B16_A16_Unorm = 5377,
  ImageFormat_R16_G16_B16_A16_Snorm,
  ImageFormat_R16_G16_B16_A16_Uint,
  ImageFormat_R16_G16_B16_A16_Sint,
  ImageFormat_R16_G16_B16_A16_Float,
  ImageFormat_D32_Float_S8_Uint_X24 = 5639,
  ImageFormat_R32_G32_Uint = 5891,
  ImageFormat_R32_G32_Sint,
  ImageFormat_R32_G32_Float,
  ImageFormat_R32_G32_B32_Uint = 6147,
  ImageFormat_R32_G32_B32_Sint,
  ImageFormat_R32_G32_B32_Float,
  ImageFormat_R32_G32_B32_A32_Uint = 6403,
  ImageFormat_R32_G32_B32_A32_Sint,
  ImageFormat_R32_G32_B32_A32_Float,
  ImageFormat_Bc1_Unorm = 6657,
  ImageFormat_Bc1_UnormSrgb = 6662,
  ImageFormat_Bc2_Unorm = 6913,
  ImageFormat_Bc2_UnormSrgb = 6918,
  ImageFormat_Bc3_Unorm = 7169,
  ImageFormat_Bc3_UnormSrgb = 7174,
  ImageFormat_Bc4_Unorm = 7425,
  ImageFormat_Bc4_Snorm,
  ImageFormat_Bc5_Unorm = 7681,
  ImageFormat_Bc5_Snorm,
  ImageFormat_Bc6_Float = 7941,
  ImageFormat_Bc6_Ufloat = 7946,
  ImageFormat_Bc7_Unorm = 8193,
  ImageFormat_Bc7_UnormSrgb = 8198,
  ImageFormat_Astc_4x4_Unorm = 11521,
  ImageFormat_Astc_4x4_UnormSrgb = 11526,
  ImageFormat_Astc_5x4_Unorm = 11777,
  ImageFormat_Astc_5x4_UnormSrgb = 11782,
  ImageFormat_Astc_5x5_Unorm = 12033,
  ImageFormat_Astc_5x5_UnormSrgb = 12038,
  ImageFormat_Astc_6x5_Unorm = 12289,
  ImageFormat_Astc_6x5_UnormSrgb = 12294,
  ImageFormat_Astc_6x6_Unorm = 12545,
  ImageFormat_Astc_6x6_UnormSrgb = 12550,
  ImageFormat_Astc_8x5_Unorm = 12801,
  ImageFormat_Astc_8x5_UnormSrgb = 12806,
  ImageFormat_Astc_8x6_Unorm = 13057,
  ImageFormat_Astc_8x6_UnormSrgb = 13062,
  ImageFormat_Astc_8x8_Unorm = 13313,
  ImageFormat_Astc_8x8_UnormSrgb = 13318,
  ImageFormat_Astc_10x5_Unorm = 13569,
  ImageFormat_Astc_10x5_UnormSrgb = 13574,
  ImageFormat_Astc_10x6_Unorm = 13825,
  ImageFormat_Astc_10x6_UnormSrgb = 13830,
  ImageFormat_Astc_10x8_Unorm = 14081,
  ImageFormat_Astc_10x8_UnormSrgb = 14086,
  ImageFormat_Astc_10x10_Unorm = 14337,
  ImageFormat_Astc_10x10_UnormSrgb = 14342,
  ImageFormat_Astc_12x10_Unorm = 14593,
  ImageFormat_Astc_12x10_UnormSrgb = 14598,
  ImageFormat_Astc_12x12_Unorm = 14849,
  ImageFormat_Astc_12x12_UnormSrgb = 14854,
  ImageFormat_B5_G5_R5_A1_Unorm = 15105,
};

enum AttributeFormat {
  AttributeFormat_4_4_Unorm = 257,
  AttributeFormat_8_Unorm = 513,
  AttributeFormat_8_Snorm,
  AttributeFormat_8_Uint,
  AttributeFormat_8_Sint,
  AttributeFormat_8_UintToFloat = 520,
  AttributeFormat_8_SintToFloat,
  AttributeFormat_8_8_Unorm = 2305,
  AttributeFormat_8_8_Snorm,
  AttributeFormat_8_8_Uint,
  AttributeFormat_8_8_Sint,
  AttributeFormat_8_8_UintToFloat = 2312,
  AttributeFormat_8_8_SintToFloat,
  AttributeFormat_16_Unorm = 2561,
  AttributeFormat_16_Snorm,
  AttributeFormat_16_Uint,
  AttributeFormat_16_Sint,
  AttributeFormat_16_Float,
  AttributeFormat_16_UintToFloat = 2568,
  AttributeFormat_16_SintToFloat,
  AttributeFormat_8_8_8_8_Unorm = 2817,
  AttributeFormat_8_8_8_8_Snorm,
  AttributeFormat_8_8_8_8_Uint,
  AttributeFormat_8_8_8_8_Sint,
  AttributeFormat_8_8_8_8_UintToFloat = 2824,
  AttributeFormat_8_8_8_8_SintToFloat,
  AttributeFormat_10_10_10_2_Unorm = 3585,
  AttributeFormat_10_10_10_2_Snorm,
  AttributeFormat_10_10_10_2_Uint,
  AttributeFormat_10_10_10_2_Sint,
  AttributeFormat_16_16_Unorm = 4609,
  AttributeFormat_16_16_Snorm,
  AttributeFormat_16_16_Uint,
  AttributeFormat_16_16_Sint,
  AttributeFormat_16_16_Float,
  AttributeFormat_16_16_UintToFloat = 4616,
  AttributeFormat_16_16_SintToFloat,
  AttributeFormat_32_Uint = 5123,
  AttributeFormat_32_Sint,
  AttributeFormat_32_Float,
  AttributeFormat_16_16_16_16_Unorm = 5377,
  AttributeFormat_16_16_16_16_Snorm,
  AttributeFormat_16_16_16_16_Uint,
  AttributeFormat_16_16_16_16_Sint,
  AttributeFormat_16_16_16_16_Float,
  AttributeFormat_16_16_16_16_UintToFloat = 5384,
  AttributeFormat_16_16_16_16_SintToFloat,
  AttributeFormat_32_32_Uint = 5891,
  AttributeFormat_32_32_Sint,
  AttributeFormat_32_32_Float,
  AttributeFormat_32_32_32_Uint = 6147,
  AttributeFormat_32_32_32_Sint,
  AttributeFormat_32_32_32_Float,
  AttributeFormat_32_32_32_32_Uint = 6403,
  AttributeFormat_32_32_32_32_Sint,
  AttributeFormat_32_32_32_32_Float,
};

enum ImageStorageDimension {
  ImageStorageDimension_2d = 2,
};

enum ImageDimension {};

enum TextureAddressMode {};

enum FilterMode {};

enum ComparisonFunction {};

enum StencilOperation {};

enum BlendFunction {};

enum BlendFactor {};

enum LogicOperation {};

enum FrontFace {};

enum FillMode {};

enum CullMode {};

enum IndexFormat {};

enum PrimitiveTopology {};

enum ShaderStage {};

enum ShaderStageBit {
  ShaderStageBit_Vertex = 0x1,
  ShaderStageBit_Hull = 0x2,
  ShaderStageBit_Domain = 0x4,
  ShaderStageBit_Geometry = 0x8,
  ShaderStageBit_Pixel = 0x10,
  ShaderStageBit_Compute = 0x20,
};

enum GpuAccess {
  GpuAccess_ColorBuffer = 0x80,
  GpuAccess_ScanBuffer = 0x400,
};

enum TileMode {
  TileMode_Optimal,
};

enum QueryTarget {};

template <int Type> struct ApiType;
template <int Version> struct ApiVersion;
template <class Type, class Version> struct ApiVariation;

// Only the member GetBufferAddress reads (0x71009ad3e8); the full size is unknown.
struct GpuAddress {
  u64 value;
};

struct ImageFormatProperty {
  u32 propertyFlags;
};

// The offsets are the ones SetupScanBufferTextureInfo writes (0x71009ad3ec); the full size is unknown.
struct TextureInfo {
  u8 unknown00; // Inferred role: none seen; original member name unknown.
  u8 imageStorageDimension;
  u16 tileMode;
  u16 swizzle;
  u16 mipCount;
  u16 multisampleCount;
  u32 imageFormat;
  u32 gpuAccessFlags;
  u32 width;
  u32 height;
  u32 depth;
  u32 arrayLength;
};

// Only what SetupScanBufferTextureInfo reads (0x71009ad3ec); the full size is unknown.
struct SwapChainInfo {
  u8 unknown00[4]; // Inferred role: none seen; original member name unknown.
  u32 format;
  u32 width;
  u32 height;
};

namespace detail {

enum FilterModeBit {
  FilterModeBit_Point = 1,
  FilterModeBit_Linear = 2,
  FilterModeBit_MinFilterShift = 4,
  FilterModeBit_MagFilterShift = 2,
  FilterModeBit_MipFilterShift = 0,
  FilterModeBit_MinFilterMask = 3 << FilterModeBit_MinFilterShift,
  FilterModeBit_MagFilterMask = 3 << FilterModeBit_MagFilterShift,
  FilterModeBit_MipFilterMask = 3 << FilterModeBit_MipFilterShift,
};

template <class Variation> class MemoryPoolImpl;

class Nvn {
public:
  static NVNformat GetImageFormat(ImageFormat format);
  static NVNformat GetAttributeFormat(AttributeFormat format);
  static NVNtextureTarget GetImageTarget(ImageDimension dimension);
  static NVNdepthFunc GetDepthFunction(ComparisonFunction function);
  static NVNstencilOp GetStencilOperation(StencilOperation operation);
  static NVNstencilFunc GetStencilFunction(ComparisonFunction function);
  static NVNblendEquation GetBlendEquation(BlendFunction function);
  static NVNblendFunc GetBlendFunction(BlendFactor factor);
  static NVNlogicOp GetLogicOperation(LogicOperation operation);
  static NVNfrontFace GetFrontFace(FrontFace face);
  static NVNpolygonMode GetFillMode(FillMode mode);
  static NVNdrawPrimitive GetDrawPrimitive(PrimitiveTopology topology);
  static NVNminFilter GetMinFilter(FilterMode mode);
  static NVNmagFilter GetMagFilter(FilterMode mode);
  static NVNwrapMode GetWrapMode(TextureAddressMode mode);
  static NVNshaderStage GetShaderStage(ShaderStage stage);
  static int GetShaderStageBits(int stageBits);
  static NVNcompareFunc GetRComparisonFunction(ComparisonFunction function);
  static NVNindexType GetIndexFormat(IndexFormat format);
  static NVNface GetCullMode(CullMode mode);
  static int GetMemoryPoolFlags(int flags);
  static NVNbufferAddress GetBufferAddress(GpuAddress address);
  static void SetupScanBufferTextureInfo(TextureInfo *textureInfo, const SwapChainInfo &swapChainInfo);
  static NVNcounterType GetCounterType(QueryTarget target);
  static int GetDeviceFeature(const NVNdevice *device);
  static void GetImageFormatProperty(ImageFormatProperty *property, NVNformat format);
  static ImageFormat GetGfxImageFormat(NVNformat format);
  static void DebugCallback(NVNdebugCallbackSource source, NVNdebugCallbackType type, int id, NVNdebugCallbackSeverity severity, const char *message, void *user);
  static int GetFirstScanBufferIndex();
  static void SetPackagedTextureDataImpl(NVNtextureBuilder *builder, const TextureInfo &info, MemoryPoolImpl<ApiVariation<ApiType<4>, ApiVersion<8>>> *memoryPool, long memoryPoolOffset,
                                         unsigned long memoryPoolSize);
  static nn::TimeSpan ToTimeSpan(long ticks);
};

// 0x48 bytes (the constructor clears them, 0x71009ad7bc). The eight entry points Initialize stores (0x71009ad7f8);
// no function of the game uses the last word.
class GlslcDll {
public:
  GlslcDll();
  ~GlslcDll();

  static GlslcDll &GetInstance();
  bool Initialize();
  void Finalize();
  bool IsInitialized() const;

private:
  decltype(&glslcCompilePreSpecialized) unknown00; // Inferred role: entry point; original member name unknown.
  decltype(&glslcCompileSpecialized) unknown08;    // Inferred role: entry point; original member name unknown.
  decltype(&glslcInitialize) unknown10;            // Inferred role: entry point; original member name unknown.
  decltype(&glslcFinalize) unknown18;              // Inferred role: entry point; original member name unknown.
  decltype(&glslcCompile) unknown20;               // Inferred role: entry point; original member name unknown.
  decltype(&glslcGetVersion) unknown28;            // Inferred role: entry point; original member name unknown.
  decltype(&glslcSetAllocator) unknown30;          // Inferred role: entry point; original member name unknown.
  decltype(&glslcGetDefaultOptions) unknown38;     // Inferred role: entry point; original member name unknown.
  void *unknown40;                                 // Inferred role: none seen; original member name unknown.
};
static_assert(sizeof(GlslcDll) == 0x48, "");

bool IsThinBinaryAvailable();
decltype(&glslcCompilePreSpecialized) GetGlslcCompilePreSpecializedFunction();
decltype(&glslcCompileSpecialized) GetGlslcCompileSpecializedFunction();
decltype(&glslcInitialize) GetGlslcInitializeFunction();
decltype(&glslcFinalize) GetGlslcFinalizeFunction();
decltype(&glslcCompile) GetGlslcCompileFunction();
decltype(&glslcGetVersion) GetGlslcGetVersionFunction();
decltype(&glslcSetAllocator) GetGlslcSetAllocatorFunction();
decltype(&glslcGetDefaultOptions) GetGlslcGetDefaultOptionsFunction();

} // namespace detail
} // namespace gfx
} // namespace nn
