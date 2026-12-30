#include "cloud/cloud_calc_params.h"

#include "cloud/cloud_man.h"
#include "cloud/cloud_obj_man.h"
#include "cloud/cloud_obj_reduction.h"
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
