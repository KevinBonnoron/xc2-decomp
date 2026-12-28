#pragma once
#include <stddef.h>

#include "mm_math/mm_col4.h"
#include "types.h"

// The original enumerator names are unknown.
enum GrlTexClamp {
  GRL_TEX_CLAMP_UNKNOWN_0, // Inferred role: repeat.
  GRL_TEX_CLAMP_UNKNOWN_1, // Inferred role: mirrored repeat.
  GRL_TEX_CLAMP_UNKNOWN_2, // Inferred role: clamp.
  GRL_TEX_CLAMP_UNKNOWN_3, // Inferred role: clamp to edge.
  GRL_TEX_CLAMP_UNKNOWN_4, // Inferred role: mirror clamp.
  GRL_TEX_CLAMP_UNKNOWN_5, // Inferred role: mirror clamp to edge.
  GRL_TEX_CLAMP_UNKNOWN_6, // Inferred role: clamp to border.
  GRL_TEX_CLAMP_UNKNOWN_7, // Inferred role: mirror clamp to border.
};

// The original enumerator names are unknown.
enum GrlTexMagFilterType {
  GRL_TEX_MAG_FILTER_UNKNOWN_0, // Inferred role: nearest.
  GRL_TEX_MAG_FILTER_UNKNOWN_1, // Inferred role: linear.
};

// The original enumerator names are unknown.
enum GrlTexMinFilterType {
  GRL_TEX_MIN_FILTER_UNKNOWN_0, // Inferred role: nearest.
  GRL_TEX_MIN_FILTER_UNKNOWN_1, // Inferred role: linear.
  GRL_TEX_MIN_FILTER_UNKNOWN_2 = 2,
  GRL_TEX_MIN_FILTER_UNKNOWN_5 = 5,
};

enum GrlTexTexAnisoRatio {
  GRL_TEX_ANISO_RATIO_UNKNOWN_0 = 0,
};

enum GrlTexCompare {};

// The original enumerator names are unknown.
enum GrlTexBorderType {
  GRL_TEX_BORDER_UNKNOWN_0, // Inferred role: transparent black.
  GRL_TEX_BORDER_UNKNOWN_1, // Inferred role: opaque black.
  GRL_TEX_BORDER_UNKNOWN_2, // Inferred role: opaque white.
};

namespace grlib {

class CGLibBuffResSamObj;

struct CGLibWkrSamplerParams {
  CGLibWkrSamplerParams() { unknown001(); }

  // Inferred role: reset the params to their defaults; original name unknown.
  void unknown001() {
    m_value = 0;
    unknown04.r = unknown04.g = unknown04.b = unknown04.a = 1.0f;
    unknown14 = 0.0f;
  }

  union {
    struct {
      u32 m_clampS : 4;
      u32 m_clampT : 4;
      u32 m_clampR : 4;
      u32 m_compare : 4;
      u32 m_magFilter : 1;
      u32 m_minFilter : 5;
      u32 m_anisoRatio : 4;
      u32 m_isBorder : 1;
    };
    u32 m_value;
  };
  mm::Col4 unknown04; // Inferred role: border color; original member name unknown.
  f32 unknown14;      // Inferred role: lod; original member name unknown.
};

static_assert(offsetof(CGLibWkrSamplerParams, unknown04) == 0x04, "");
static_assert(offsetof(CGLibWkrSamplerParams, unknown14) == 0x14, "");

class CGLibSampler {
public:
  static const f32 SAMPLER_LOD_MAX;
  static const f32 SAMPLER_LOD_MIN;

  CGLibSampler();
  ~CGLibSampler();
  void release();
  void initSampler(GrlTexClamp clamp, GrlTexMagFilterType filter);
  void setClamp(GrlTexClamp clampS, GrlTexClamp clampT, GrlTexClamp clampR);
  void setFilter(GrlTexMagFilterType magFilter, GrlTexMinFilterType minFilter, GrlTexTexAnisoRatio anisoRatio);
  void setLOD(f32 lod);
  void setDepthCompare(GrlTexCompare compare);
  void setBorderType(GrlTexBorderType type);
  void setBorderColor(const mm::Col4 &color);
  void updateData();

  CGLibWkrSamplerParams unknown00; // Inferred role: params; original member name unknown.
  CGLibBuffResSamObj *unknown18;   // Inferred role: resource; original member name unknown.
};

static_assert(offsetof(CGLibSampler, unknown18) == 0x18, "");
static_assert(sizeof(CGLibSampler) == 0x20, "");

} // namespace grlib
