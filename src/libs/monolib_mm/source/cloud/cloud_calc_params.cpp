#include "cloud/cloud_calc_params.h"

#include "cloud/cloud_man.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_reduction.h"
#include "cloud/cloud_uniform.h"
#include "dr/dr_draw_work_info.h"
#include "dr/dr_pixl_render_target.h"
#include "grlib/cglib_color_ctl.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_gpu_cache.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_state.h"
#include "grlib/shd_util.h"
#include "ml/dev_perf.h"

namespace cloud {

CloudCalcParams::CloudCalcParams() {
  auto initPlane = [](unknown002 &plane) {
    plane.unknown24 = 1.0f;
    plane.m_planeCol[0].r = 0.72f;
    plane.m_planeCol[0].g = 0.77f;
    plane.m_planeCol[0].b = 0.86f;
    plane.m_planeCol[1].r = 0.05f;
    plane.m_planeCol[1].g = 0.09f;
    plane.m_planeCol[1].b = 0.13f;
    plane.unknown98 = 3;
    plane.unknown18 = 1.5f;
    plane.unknown1c = 3.0f;
    plane.unknown20 = 45.0f;
    plane.unknown28[1] = 0.128f;
    plane.unknown28[0] = 6.25f;
    plane.unknown28[2] = 4.2f;
    plane.unknown28[3] = -0.2f;
    plane.unknown28[4] = 0.2f;
    plane.unknown28[5] = 2.5f;
    plane.unknown28[6] = 0.6f;
    plane.unknown28[7] = 0.7f;
    plane.unknown28[8] = 1.0f;
    plane.unknown28[9] = 0.8f;
    plane.unknown28[10] = 2.0f;
    plane.unknown28[11] = 8.0f;
    plane.unknown28[12] = 0.3f;
    plane.unknown28[13] = 4.0f;
    plane.unknown28[14] = 130.0f;
    plane.unknown28[16] = 0.7f;
    plane.unknown28[15] = 0.13f;
    plane.unknown28[17] = 1.6f;
    plane.unknown28[18] = 0.6f;
    plane.unknown28[19] = 0.6f;
    plane.unknown78[0] = 0.0f;
    plane.unknown78[1] = 0.0f;
    plane.unknown78[2] = 0.0f;
    plane.unknown78[3] = 0.1f;
    plane.unknown78[4] = 0.1f;
    plane.unknown78[5] = 0.1f;
    plane.unknown78[6] = 100.0f;
    plane.unknown78[7] = 100.0f;
  };
  initPlane(unknown1b8);
  initPlane(unknown254);
  unknown2f0[0] = 50.0f;
  unknown2f0[1] = -50.0f;
  unknown2f0[2] = 4000.0f;

  unknown180.x = 0.0f;
  unknown180.y = 0.0f;
  unknown180.z = 0.0f;
  unknown190 = 1.0f;
  unknown194 = -10.3f;
  unknown198 = 500.0f;
  unknown35c = 2;
  unknown358 = 128;
  unknown19c = 0;
  unknown1a0 = false;
  unknown1a4 = 1.0f;
  unknown1a8 = 1.0f;
  unknown3ac = 0.0f;
  unknown3b0 = 3.0f;
  unknown3a0 = 1.0f;
  unknown388[0] = 1.0f;
  unknown388[1] = 1.0f;
  unknown388[2] = 1.0f;
  unknown394[0] = 0.0f;
  unknown394[1] = 0.0f;
  unknown394[2] = 0.0f;
  unknown170 = 0.0f;

  unknown320 = 0.01f;
  unknown324 = 0.01f;
  unknown328 = 0.01f;
  unknown32c = 2.389f;
  unknown330 = -0.343f;
  unknown334 = 7.314f;
  unknown318 = 143.0f;
  unknown31c = 3.0f;
  unknown2fc = 0.5916f;
  unknown300 = 0.623746f;
  unknown304 = 0.68f;
  unknown308 = 0.121f;
  unknown30c = 0.15466f;
  unknown310 = 0.22f;
  unknown338 = 0.75f;
  unknown33c = 0.299f;
  unknown314 = 45.0f;
  unknown340 = 0.21f;
  unknown344 = 0.135f;
  unknown348 = 3.224f;
  unknown34c = -0.03f;

  unknown360 = 0.72f;
  unknown364 = 0.77f;
  unknown368 = 0.86f;
  unknown36c = 0.05f;
  unknown370 = 0.08f;
  unknown374 = 0.13f;
  unknown378 = 0.15f;
  unknown37c = 0.1f;
  unknown380 = 4000.0f;
  unknown384 = 4.0f;
  unknown418 = 1.0f;
  unknown41c = 1.0f;
  unknown410 = 0.25f;
  unknown414 = 0.5f;

  unknown460.release();
  unknown460.setup(CloudUniform::s_nUniformBlockSize[CLOUD_UNIFORM_TYPE_UNKNOWN_2]);
  unknown1b4 = 0;
  unknown498 = 0;
  for (auto &buffer : unknown49c) {
    for (auto &tile : buffer) {
      tile.unknown00 = 64;
      tile.unknown04 = 64;
      tile.unknown08 = false;
    }
  }
}

CloudCalcParams::~CloudCalcParams() { unknown460.release(); }

void CloudCalcParams::apply(const ml::IDrDrawWorkInfo *workInfo) {
  unknown00 = workInfo;
  unknown10 = workInfo->unknownd0;
  unknown50 = workInfo->unknown110;
  unknown150[0] = workInfo->unknownb0.x;
  unknown150[1] = workInfo->unknownb0.y;
  unknown150[2] = workInfo->unknownb0.z;
  unknown160 = workInfo->unknownc0;
  unknown90 = unknown50;
  unknown90.rows[3][0] = 0.0f;
  unknown90.rows[3][1] = 0.0f;
  unknown90.rows[3][2] = 0.0f;
  unknown420 = workInfo->unknown00;
  unknown428 = workInfo->unknown08;
  unknown430 = workInfo->unknown88;
  unknown438 = workInfo->unknown10;
  unknown440 = workInfo->unknown20;
  unknown458 = workInfo->unknown40;
  unknown448 = workInfo->unknown60;
  unknown450 = workInfo->unknown18;
  unknown3b4 = unknown420->unknownbc;
  unknown3b8 = unknown420->unknownc0;
  unknown3bc = workInfo->unknown550;
  unknown3c0 = workInfo->unknown554;
  unknown3c4 = static_cast<f32>(unknown3bc) / unknown3c0;
  unknown3c8 = workInfo->unknown538;
  unknown3cc = workInfo->unknown53c;
  unknown3d0 = workInfo->unknown540;
  unknown3e0 = workInfo->unknown244;
  unknown3ec = workInfo->unknown250;
  unknown400 = workInfo->unknown260;
  unknown170 = workInfo->unknown4ec;
  unknown1b4 = workInfo->unknown1d0;
  unknownd0.unknown022(unknown3c8, unknown3c4, unknown3cc, unknown3d0);
  unknown110.unknown014(unknownd0);
  CloudObjMan *objMan = CloudMan::get()->unknown50;
  objMan->unknown67 = unknown150[1] <= unknown194 + unknown3cc + 0.2f;
  unknown498 = ml::DevPerf::getOperationMode() == 0;
}

// Same stores as CloudUniform::createFogUniform; the game keeps both functions as separate symbols.
void CloudCalcParams::parmUpdate() {
  CloudCalcParams *params = CloudMan::get()->unknown50->unknown38;
  const f32 *fog = params->unknown00->m_fogTbl;
  f32 *buff = static_cast<f32 *>(unknown460.getBuff());
  grlib::ShdF32SetF32Array(buff, fog, 0x18);
  buff[0x18] = params->unknown194;
  buff[0x19] = 1.0f / params->unknown380;
  buff[0x1a] = params->unknown384;
  buff[0x1b] = 0.0f;
  unknown460.updateData();
}

const f32 *CloudCalcParams::getFogTbl() const { return unknown00->m_fogTbl; }

f32 CloudCalcParams::getShadowOfs(u32 index) const { return unknown00->m_shadowOfs[index]; }

void *CloudCalcParams::getShadowTex(u32 index) { return unknown00->m_shadowTex[index]; }

const mm::Mat44 &CloudCalcParams::getShadowMatrix(u32 index) const { return unknown00->m_shadowMatrix[index]; }

void CloudCalcParams::setMainRenderTarget() { unknown420->setRenderTarget(*unknown438); }

void CloudCalcParams::end() { setMainRenderTarget(); }

void CloudCalcParams::setMainRenderTargetAndDepth(bool isDepth, bool isSecondDepth) {
  if (isSecondDepth) {
    unknown420->setRenderTarget(*unknown438);
  } else if (isDepth) {
    unknown420->setRenderTarget(*unknown438, *unknown440, *unknown458);
  } else {
    unknown420->setRenderTarget(*unknown438, *unknown440);
  }
}

void CloudCalcParams::setPlnReductionTarget(bool isDepth) {
  CloudObjReduction *reduction = CloudMan::get()->unknown50->unknown40;
  if (isDepth) {
    reduction->unknown70.setRenderTarget(*reduction->unknown1ae8.unknown120, reduction->unknown438, reduction->unknownbc8);
  } else {
    reduction->unknown70.setRenderTarget(reduction->unknown438, reduction->unknownbc8);
  }
}

void CloudCalcParams::setMdlReductionTarget() {
  CloudObjReduction *reduction = CloudMan::get()->unknown50->unknown40;
  grlib::CGLibRenderTarget &target = reduction->unknown1358;
  grlib::LibMainStateViewPort viewPort(0.0f, 0.0f, static_cast<f32>(target.unknownbc), static_cast<f32>(target.unknownc0), 0.0f, 1.0f);
  grlib::CGLibState::setViewport(viewPort);
  grlib::CGLibState::beginRegisterRenderTarget();
  grlib::CGLibState::setRegisterRenderTarget(target, grlib::GRL_MRT_TYPE_UNKNOWN_0);
  grlib::CGLibState::setRegisterDepthTarget(*reduction->unknown22e8.unknown120);
  grlib::CGLibState::endRegisterRenderTarget();
}

void CloudCalcParams::setSkyReductionTarget() {
  CloudObjReduction *reduction = CloudMan::get()->unknown50->unknown40;
  reduction->unknownf90.setRenderTarget(*reduction->unknown1ae8.unknown120);
}

void CloudCalcParams::setMdlZBuffReductionTarget(bool isSky) {
  CloudObjReduction *reduction = CloudMan::get()->unknown50->unknown40;
  if (isSky) {
    reduction->unknown1ae8.setRenderTarget();
  } else {
    reduction->unknown22e8.setRenderTarget();
  }
}

void CloudCalcParams::beginTile(CldTileType type) {
  unknown001 &state = unknown49c[unknown498][type];
  if (state.unknown08) {
    grlib::CGLibGPUCache::setTiledCacheSize(state.unknown00, state.unknown04);
    grlib::CGLibGPUCache::setTiledCacheAction(GRL_TILED_CACHE_ACTION_UNKNOWN_1);
  }
}

void CloudCalcParams::endTile(CldTileType type) {
  unknown001 &state = unknown49c[unknown498][type];
  if (state.unknown08) {
    grlib::CGLibGPUCache::setTiledCacheAction(GRL_TILED_CACHE_ACTION_UNKNOWN_3);
    grlib::CGLibGPUCache::setTiledCacheAction(GRL_TILED_CACHE_ACTION_UNKNOWN_2);
  }
}

} // namespace cloud
