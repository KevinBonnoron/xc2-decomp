#pragma once
#include <stddef.h>

#include "grlib/cglib_dec_shader.h"
#include "grlib/cglib_sampler.h"
#include "grlib/cglib_shader.h"
#include "grlib/cglib_shd_list.h"
#include "grlib/cglib_vtx_fetch.h"
#include "types.h"

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib

namespace cloud {

enum CloudShaderType {
  CLOUD_SHADER_TYPE_UNKNOWN_0 = 0,   // Inferred role: plane shader; original enumerator name unknown.
  CLOUD_SHADER_TYPE_UNKNOWN_6 = 6,   // Inferred role: sky shader; original enumerator name unknown.
  CLOUD_SHADER_TYPE_UNKNOWN_7 = 7,   // Inferred role: shader type 7; original enumerator name unknown.
  CLOUD_SHADER_TYPE_UNKNOWN_8 = 8,   // Inferred role: shader type 8; original enumerator name unknown.
  CLOUD_SHADER_TYPE_UNKNOWN_9 = 9,   // Inferred role: shader type 9; original enumerator name unknown.
  CLOUD_SHADER_TYPE_UNKNOWN_10 = 10, // Inferred role: shader type 10; original enumerator name unknown.
  CLOUD_SHADER_TYPE_UNKNOWN_11 = 11, // Inferred role: shader type 11; original enumerator name unknown.
  CLOUD_SHADER_TYPE_UNKNOWN_12 = 12, // Inferred role: plane blur shader; original enumerator name unknown.
  CLOUD_SHADER_TYPE_UNKNOWN_13 = 13, // Inferred role: shader type 13; original enumerator name unknown.
  CLOUD_SHADER_TYPE_UNKNOWN_14 = 14, // Inferred role: shader type 14; original enumerator name unknown.
  CLOUD_SHADER_TYPE_UNKNOWN_15 = 15, // Inferred role: shader type 15; original enumerator name unknown.
};
enum CloudSamplerType {
  CLOUD_SAMPLER_TYPE_UNKNOWN_0 = 0, // Inferred role: sampler type 0; original enumerator name unknown.
  CLOUD_SAMPLER_TYPE_UNKNOWN_1 = 1, // Inferred role: sampler type 1; original enumerator name unknown.
  CLOUD_SAMPLER_TYPE_UNKNOWN_2 = 2, // Inferred role: sampler type 2; original enumerator name unknown.
  CLOUD_SAMPLER_TYPE_UNKNOWN_3 = 3, // Inferred role: sampler type 3; original enumerator name unknown.
  CLOUD_SAMPLER_TYPE_UNKNOWN_5 = 5, // Inferred role: shadow texture sampler; original enumerator name unknown.
};

class CloudShaderMan {
public:
  // Inferred role: member function pointer of the select functions; original type name unknown.
  typedef grlib::CGLibDecShader *(CloudShaderMan::*unknown001)(CloudShaderType type, u32 a, u32 b, u32 c);

  CloudShaderMan();
  ~CloudShaderMan();
  void createShader();
  void update();
  void releaseShader();
  void setTexture(u32 index, const grlib::CGLibTextureBuffer &texture, CloudSamplerType sampler);
  grlib::CGLibDecShader *setShader(CloudShaderType type, u32 a, u32 b, u32 c);

  // Inferred role: uniform offsets shared by the sky and plane shaders; original name unknown.
  static void unknown002(grlib::CGLibDecShader *shader, u32 &col, u32 &mdl, u32 &fog, u32 &count) {
    col = shader->unknown005()->getUniformBlockOfs("U_COL");
    mdl = shader->unknown005()->getUniformBlockOfs("U_MDL");
    fog = shader->unknown005()->getUniformBlockOfs("U_FOG");
    count = shader->unknown005()->getUniformBlockOfs("U_COUNT");
  }

  // Inferred role: uniform offsets shared by the depth and model shaders; original name unknown.
  static void unknown003(grlib::CGLibDecShader *shader, u32 &mdl, u32 &col, u32 &count) {
    mdl = shader->unknown005()->getUniformBlockOfs("U_MDL");
    col = shader->unknown005()->getUniformBlockOfs("U_COL");
    count = shader->unknown005()->getUniformBlockOfs("U_COUNT");
  }

  // The select functions bind one decoded shader to a vertex fetch or, for selectParticles, to the
  // compute shader, and set the shader declarations whose indices come from the caller.
  grlib::CGLibDecShader *selectRenderPlane(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectDebug(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectColor(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectParticles(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectShadow(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectRenderSky(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectMdlSphere(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectDetailMap(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectGlbFog(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectOutput(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectDownDepth(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectBlur(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectCounter(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectPlnDepth(CloudShaderType type, u32 a, u32 b, u32 c);
  grlib::CGLibDecShader *selectUpScale(CloudShaderType type, u32 a, u32 b, u32 c);

  static unknown001 s_CallSelect[16];
  static u32 s_reShdFtxTbl[16];

  void *unknown00;                   // Inferred role: shader buffer freed by the destructor; original member name unknown.
  grlib::CGLibShdListData unknown08; // Inferred role: decoded shader list; original member name unknown.
  bool unknown60;                    // Inferred role: is created; original member name unknown.
  u8 _61[0x68 - 0x61];
  grlib::CGLibVtxFetch unknown68[4]; // Inferred role: vertex fetches indexed by s_reShdFtxTbl; original member name unknown.
  grlib::CGLibSampler unknowna8[8];  // Inferred role: samplers indexed by CloudSamplerType; original member name unknown.
};

static_assert(offsetof(CloudShaderMan, unknown08) == 0x08, "");
static_assert(offsetof(CloudShaderMan, unknown60) == 0x60, "");
static_assert(offsetof(CloudShaderMan, unknown68) == 0x68, "");
static_assert(offsetof(CloudShaderMan, unknowna8) == 0xa8, "");
static_assert(sizeof(CloudShaderMan) == 0x1a8, "");

} // namespace cloud
