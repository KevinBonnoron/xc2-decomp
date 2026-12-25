#include "dr/dr_man.h"
#include "dr/dr_res_bit_tbl.h"

#include <math.h>
#include <sched.h>
#include <string.h>

#include "cloud/cloud_man.h"
#include "dr/dr_ap_cache.h"
#include "dr/dr_ap_cache_nx.h"
#include "dr/dr_ap_gx_type.h"
#include "dr/dr_calc_gpu_cost.h"
#include "dr/dr_calc_man.h"
#include "dr/dr_calc_tex_stream_man.h"
#include "dr/dr_draw_callback.h"
#include "dr/dr_environment_man.h"
#include "dr/dr_fog_man.h"
#include "dr/dr_global_ibl_man.h"
#include "dr/dr_gpu_check_obj.h"
#include "dr/dr_gpu_check_render.h"
#include "dr/dr_ibl_man.h"
#include "dr/dr_ini_sys.h"
#include "dr/dr_irr_vol_man.h"
#include "dr/dr_light_man.h"
#include "dr/dr_mdl_base.h"
#include "dr/dr_mdl_man.h"
#include "dr/dr_mdl_obj.h"
#include "dr/dr_mdo_ctl_cld_mdl.h"
#include "dr/dr_mdo_ctl_dammy.h"
#include "dr/dr_mdo_ctl_mpf.h"
#include "dr/dr_mdo_ctl_nom.h"
#include "dr/dr_mdo_ctl_pos.h"
#include "dr/dr_mdo_ctl_seam_all.h"
#include "dr/dr_mdo_grp_obj.h"
#include "dr/dr_mdo_mpf_man.h"
#include "dr/dr_mdo_sampler_man.h"
#include "dr/dr_mdo_sml_shadow_man.h"
#include "dr/dr_mdo_tex_simple_man.h"
#include "dr/dr_mdo_texture_man.h"
#include "dr/dr_mdo_vertex_man.h"
#include "dr/dr_mdo_zsort.h"
#include "dr/dr_pixl_deferred.h"
#include "dr/dr_pixl_man.h"
#include "dr/dr_pixl_mdl_sampler.h"
#include "dr/dr_pixl_mem_man.h"
#include "dr/dr_pixl_post_man.h"
#include "dr/dr_pixl_post_parm.h"
#include "dr/dr_pixl_shadow_obj.h"
#include "dr/dr_pixl_tile_parm.h"
#include "dr/dr_res_chank_list.h"
#include "dr/dr_res_etc_uniform_obj.h"
#include "dr/dr_res_filter_data.h"
#include "dr/dr_res_occ_uniform_obj.h"
#include "dr/dr_shd_data_list.h"
#include "dr/dr_shd_lgt_global_ibl.h"
#include "dr/dr_shd_lgt_man.h"
#include "dr/dr_shd_man.h"
#include "dr/dr_stm_read_obj.h"
#include "grlib/cglib_ctl_shader.h"
#include "grlib/cglib_debug.h"
#include "grlib/cglib_manager.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_state.h"
#include "ml/critical_section.h"
#include "ml/dev_perf.h"
#include "ml/ml_mem.h"
#include "ml/work_cpu.h"
#include "mtl/mem_manager.h"

// The game builds DrIniSys in this unit, before this file (0x71007c4958 to 0x71007c8450): DrMan::setSRGBMode (0x71007c750c) sits inside its block.
#include "dr_ini_sys.cpp"

namespace ml {
class DrPixlShadowCacheObj;
class DrGpuCheckBase;

DrMan *DrMan::getIns() { return s_pTop; }

DrMan *DrMan::get() { return s_pTop; }

DrMan::DrMan(Scn *scn)
    : unknown24(0), unknown68(scn), m_drIniSys(nullptr), m_drPixlMan(nullptr), m_drShdMan(nullptr), m_drMdlMan(nullptr), m_drIrrVolMan(nullptr), m_drResFilterData(nullptr),
      m_drCalcTexStreamMan(nullptr), m_drAPCache(nullptr), m_drCalcGpuCost(nullptr), m_drPixlMemMan(nullptr), unknown658(0) {
  unknown1c60 = 1;
  m_seamMapAddPosMode = false;
  m_glbSpd = 1.0f;
  m_mdlSpd = 1.0f;
  unknown1c8c = 1.0f;
  unknown1c94 = 1;
  m_gamma = 2.2f;
  unknown1c98 = 0;
  unknown1c9c = 0;
  unknown1ca0 = 0;
  unknown1cc0 = false;
  m_autoResetScene = false;
  unknown1cc3 = 0;
  m_mdlHeightTexSkip = false;
  m_heightTexSkip = false;
  m_seamHeightTexSkip = false;
  m_seamMapOpenMode = true;
  m_screenDispOff = false;
  m_writeZBuffer = false;
  unknown1d10 = 0.998f;
  unknown1d18 = nullptr;
  m_renderSpecMode = static_cast<RenderSpecMode>(0);
  unknown1d50 = 64.0f;
  unknown1d54 = 0.0f;
  unknown1d58 = 0.0f;
  unknown1d5c = 1.0f;
  m_dispChara = false;
  unknown1d61 = false;
  unknown1d62 = false;
  unknown1d63 = false;
  unknown1d64 = false;
  unknown1d65 = false;
  unknown1d66 = false;
  unknown1d67 = false;
  unknown1d68 = false;
  unknown1d69 = false;
  unknown1d6a = false;
  unknown1d6b = false;
  unknown1d6c = false;
  unknown1d6d = 0;
  unknown1d6e = false;
  unknown1d6f = false;
  unknown1d70 = false;
  m_fogSkip = false;
  unknown1d72 = 0;
  unknown1d73 = false;
  unknown1d74 = 0;
  unknown1d75 = false;
  unknown1d76 = true;
  unknown1d77 = false;
  unknown1d78 = false;
  unknown1d79 = 0;
  unknown1d7a = false;
  m_mdlDblPause = false;
  unknown1d7c = false;
  unknown1d7d = false;
  unknown1d7e = false;
  unknown1d7f = 0;
  m_clip = false;
  for (int i = 0; i < 5; i++) {
    unknown1d81[i] = 0;
  }
  unknown1d86 = false;
  unknown1d87 = 1;
  unknown1d88 = 1;
  unknown1d89 = 1;
  unknown1d8a[0] = 0;
  unknown1d8a[1] = 0;
  unknown1d8c = false;
  unknown1d8d = false;
  unknown1d8e = false;
  unknown1d8f[0] = 0;
  unknown1d8f[1] = 0;
  m_cameraLight = false;
  unknown1da4 = 1;
  unknown1da8 = 0;
  unknown1dbc = 0;
  unknown1dc0 = 0;
  unknown1dc4 = 0;
  unknown1dd7 = 0;
  unknown1dd8 = 320;
  unknown1ddc = 2;
  unknown1de0 = true;
  unknown1de4 = 4;
  unknown1de8 = true;
  m_toonDirLightScale = false;
  unknown1e0c = 0;
  unknown1e10 = true;
  unknown1e11 = true;
  unknown1c60 = DevPerf::getOperationMode() != 0;
  unknown1cb8[1] = 1.0f;
  unknown1cb8[0] = 1.0f;
  unknown1cb0[1] = 1.0f;
  unknown1cb0[0] = 1.0f;
  unknown1ca4[0] = 0.5f;
  unknown1ca4[1] = 0.5f;
  m_timerVal = 0.5f;
  unknown350[0] = 0;
  unknown350[1] = 0;
  unknown378[0] = 0;
  unknown378[1] = 0;
  unknown3b0 = 0;
  memset(&unknowna0, 0, sizeof(unknowna0));
  memset(&unknownc0, 0, sizeof(unknownc0));
  memset(&unknowne0, 0, sizeof(unknowne0));
  memset(&unknown100, 0, sizeof(unknown100));
  for (int i = 0; i < 4; i++) {
    unknown140[i] = nullptr;
    unknown160[i] = nullptr;
  }
  unknown438[0] = 0;
  unknown438[1] = 0;
  memset(unknown440, 0, sizeof(unknown057) * 4);
  unknown5b8 = &unknown440[0];
  s_pTop = this;
  s_nDblIdx = 0;
  s_nDblMemIdx = 0;
  s_nDblNowIdx = 0;
  s_nTriNowIdx = 0;
  s_nDblStockIdx = 1;
  memset(unknown1dc8, 0, sizeof(unknown1dc8));
  {
    int width;
    int height;
    DrAPGxType::getMainScreenSize(width, height);
    unknown5b8->unknown18 = width;
    unknown5b8->unknown1c = height;
  }
  unknown5b8->unknown30 = unknown5b8->unknown18 * unknown5b8->unknown1c;
  unknown5b8->unknown20 = unknown5b8->unknown18;
  unknown5b8->unknown24 = unknown5b8->unknown1c;
  unknown5b8->unknown28 = unknown5b8->unknown18;
  unknown5b8->unknown2c = unknown5b8->unknown1c;
  unknown5b8->unknown34 = 0;
  unknown5b8->unknown38 = 1;
  unknown1cfc = 5;
  unknown1cc2 = true;
  unknown1ccc = 0;
  unknown1cd0[0] = 90.0f;
  unknown1cd8[0] = 800.0f;
  unknown1ce0[0] = 1600;
  unknown1ce8[0] = 0;
  unknown1cd0[1] = 44.0f;
  unknown1cd8[1] = 800.0f;
  unknown1ce0[1] = 1600;
  unknown1ce8[1] = 0;
  unknown1cf0 = 10000.0f;
  unknown1d00 = 2300.0f;
  unknown1d04 = 1100.0f;
  unknown1d08 = 4000.0f;
  unknown1d0c = 5000.0f;
  unknown1dec = 13;
  unknown1df0 = 13;
  unknown1cf4 = 0;
  unknown1df4 = 0;
  unknown1c83 = false;
  unknown1c81[1] = 0;
  unknown1c81[0] = 0;
  m_globalWind[1] = mm::Vec3::zero;
  m_globalWind[0] = mm::Vec3::zero;
  unknown1cf8 = 64;
  unknown1df8 = 0;
  unknown1dfc = true;
  unknown08 = mtl::ALLOC_HANDLE();
  unknown0c = mtl::ALLOC_HANDLE();
  unknown10 = mtl::ALLOC_HANDLE();
  unknown14 = mtl::ALLOC_HANDLE();
  unknown18 = mtl::ALLOC_HANDLE();
  unknown1c = mtl::ALLOC_HANDLE();
  unknown20 = mtl::ALLOC_HANDLE();
  unknown08 = mtl::MemManager::create(MlMem::getProductMem(), 0x1f74000, "DrTop", false);
  unknown0c = mtl::MemManager::create(unknown08, 0xc0000, "DrSys", true);
  unknown10 = mtl::MemManager::create(unknown08, 0x400000, "DrClass", true);
  unknown14 = mtl::MemManager::create(unknown08, 0xd00000, "DrWork", true);
  unknown18 = mtl::MemManager::create(unknown08, 0x180000, "DrTstm", true);
  unknown1c = mtl::MemManager::create(unknown08, 0xc00000, "DrData", true, mtl::ALLOCATOR_TYPE_UNKNOWN_1, 0x1000);
  unknown20 = mtl::MemManager::create(unknown08, 0x32000, "DrGxWork", true);
  unknown58.m_ALLOC_HANDLE = unknown20;
  unknown28.m_ALLOC_HANDLE = unknown0c;
  unknown38.m_ALLOC_HANDLE = unknown10;
  unknown48.m_ALLOC_HANDLE = unknown14;
  m_gblIdx = static_cast<u32 *>(mtl::MemManager::allocate(unknown1c, 0x400, 0x20, false, "no name", 0));
  memset(m_gblIdx, 0, 0x400);
  for (int i = 0; i < 4; i++) {
    unknown120[i] = new (unknown0c) DrPixlPostParm();
  }
  unknown120[0]->setInst();
  m_drPixlTileParm = new (unknown0c) DrPixlTileParm();
  m_drPixlMdlSampler = new (unknown0c) DrPixlMdlSampler();
  m_drPixlMemMan = new (unknown0c) DrPixlMemMan();
  grlib::CGLibState::setPixelResidentArea(true, DrPixlMemMan::s_nResidentArea);
  m_drAPCache = new (unknown0c) DrAPCacheNx();
  m_drShdMan = new (unknown0c) DrShdMan(this);
  m_drResFilterData = new (unknown0c) DrResFilterData(this);
  m_drMdlMan = new (unknown0c) DrMdlMan(this);
  m_drPixlMan = new (unknown0c) DrPixlMan(this);
  m_drIrrVolMan = new (unknown0c) DrIrrVolMan(this);
  unknowna0[0] = new (unknown0c) DrCalcMan(this, 0);
  m_drCalcMan = unknowna0[0];
  unknownc0[0] = new (unknown0c) DrLightMan(this);
  unknown588 = unknownc0[0];
  unknowne0[0] = new (unknown0c) DrFogMan(this);
  m_drFogMan = unknowne0[0];
  unknown100[0] = new (unknown0c) DrEnvironmentMan(this, unknown588, m_drFogMan, 0);
  m_drEnvironmentMan = unknown100[0];
  unknown140[0] = new (unknown0c) DrIBLMan(this, 0);
  m_drIBLMan = unknown140[0];
  unknown160[0] = new (unknown0c) DrGlobalIBLMan(this, 0);
  m_drGlobalIBLMan = unknown160[0];
  m_drCalcGpuCost = new (unknown0c) DrCalcGpuCost();
  m_drIniSys = new (unknown0c) DrIniSys(this);
  m_drIniSys->setupIni();
  m_allMiddelTexStmChk[0] = false;
  m_allMiddelTexStmChk[1] = false;
  m_seamMapStmOk[0] = false;
  m_seamMapStmOk[1] = false;
  m_seamMapPriMdl = static_cast<FILE_PRIO>(11);
  m_seamMapPriColi = static_cast<FILE_PRIO>(1);
  memset(m_iDrDrawWorkInfo, 0, sizeof(m_iDrDrawWorkInfo));
  memset(unknown1dac, 0, sizeof(unknown1dac));
  unknown1e00 = new (unknown0c) cloud::CloudMan(scn, MlMem::getProductMem(), 0x420000);
  m_drCalcTexStreamMan = new (unknown0c) DrCalcTexStreamMan();
  m_drCalcTexStreamMan->setupMem(0x1c00, 0x17c00000, 0x1000000);
  WorkCpu::addBackgroundListener(this);
}

DrMan::~DrMan() {
  WorkCpu::removeBackgroundListener(this);
  m_drPixlMan->pixelEndMode();
  if (unknown1d18 != nullptr) {
    mtl::MemManager::deallocate(unknown1d18, 0, false);
    unknown1d18 = nullptr;
  }
  if (m_gblIdx != nullptr) {
    mtl::MemManager::deallocate(m_gblIdx, 0, false);
    m_gblIdx = nullptr;
  }
  if (m_drMdlMan != nullptr) {
    delete m_drMdlMan;
    m_drMdlMan = nullptr;
  }
  if (unknown1e00 != nullptr) {
    delete unknown1e00;
    unknown1e00 = nullptr;
  }
  for (int i = 0; i < 4; i++) {
    if (unknown100[i] != nullptr) {
      delete unknown100[i];
      unknown100[i] = nullptr;
    }
    if (unknown140[i] != nullptr) {
      delete unknown140[i];
      unknown140[i] = nullptr;
    }
    if (unknown160[i] != nullptr) {
      delete unknown160[i];
      unknown160[i] = nullptr;
    }
    if (unknownc0[i] != nullptr) {
      delete unknownc0[i];
      unknownc0[i] = nullptr;
    }
    if (unknowne0[i] != nullptr) {
      delete unknowne0[i];
      unknowne0[i] = nullptr;
    }
  }
  if (m_drPixlMan != nullptr) {
    delete m_drPixlMan;
    m_drPixlMan = nullptr;
  }
  if (m_drIrrVolMan != nullptr) {
    delete m_drIrrVolMan;
    m_drIrrVolMan = nullptr;
  }
  for (int i = 0; i < 4; i++) {
    if (unknown120[i] != nullptr) {
      delete unknown120[i];
      unknown120[i] = nullptr;
    }
  }
  if (m_drPixlTileParm != nullptr) {
    delete m_drPixlTileParm;
    m_drPixlTileParm = nullptr;
  }
  if (m_drPixlMdlSampler != nullptr) {
    delete m_drPixlMdlSampler;
    m_drPixlMdlSampler = nullptr;
  }
  for (int i = 0; i < 4; i++) {
    if (unknowna0[i] != nullptr) {
      delete unknowna0[i];
      unknowna0[i] = nullptr;
    }
  }
  if (m_drShdMan != nullptr) {
    delete m_drShdMan;
    m_drShdMan = nullptr;
  }
  if (m_drResFilterData != nullptr) {
    delete m_drResFilterData;
    m_drResFilterData = nullptr;
  }
  if (m_drCalcTexStreamMan != nullptr) {
    delete m_drCalcTexStreamMan;
    m_drCalcTexStreamMan = nullptr;
  }
  if (m_drCalcGpuCost != nullptr) {
    delete m_drCalcGpuCost;
    m_drCalcGpuCost = nullptr;
  }
  if (m_drIniSys != nullptr) {
    delete m_drIniSys;
    m_drIniSys = nullptr;
  }
  if (m_drPixlMemMan != nullptr) {
    delete m_drPixlMemMan;
    m_drPixlMemMan = nullptr;
  }
  if (m_drAPCache != nullptr) {
    delete m_drAPCache;
    m_drAPCache = nullptr;
  }
  if (unknown0c.isValid()) {
    mtl::MemManager::erase(unknown0c);
    unknown0c = mtl::ALLOC_HANDLE();
  }
  if (unknown10.isValid()) {
    mtl::MemManager::erase(unknown10);
    unknown10 = mtl::ALLOC_HANDLE();
  }
  if (unknown14.isValid()) {
    mtl::MemManager::erase(unknown14);
    unknown14 = mtl::ALLOC_HANDLE();
  }
  if (unknown18.isValid()) {
    mtl::MemManager::erase(unknown18);
    unknown18 = mtl::ALLOC_HANDLE();
  }
  if (unknown1c.isValid()) {
    mtl::MemManager::erase(unknown1c);
    unknown1c = mtl::ALLOC_HANDLE();
  }
  if (unknown20.isValid()) {
    mtl::MemManager::erase(unknown20);
    unknown20 = mtl::ALLOC_HANDLE();
  }
  if (unknown08.isValid()) {
    mtl::MemManager::erase(unknown08);
    unknown08 = mtl::ALLOC_HANDLE();
  }
  s_pTop = nullptr;
  grlib::CGLibState::setPixelResidentArea(false, 0);
}

CriticalSection &DrMan::getCriticalSection() {
  static CriticalSection sect;
  return sect;
}

int DrMan::loopCnt() { return 1; }

void DrMan::apply(int loop) {
  applyBegin(loop);
  // The view test is written in place, as in render: through unknown059 a for loop indexes unknown440 with the widened counter (add x8, x19, x20, lsl #6), where the game sign extends the
  // 32-bit counter (lsl x8, x20, #32; add x8, x19, x8, asr #26 at 1.0.0: 0x71007cb384).
  for (int view = 0; view < 4; view++) {
    if ((unknown440[view].unknown38 & 1) == 0) {
      m_drMdlMan->applyDispOff(view);
    } else {
      applyView(view);
    }
  }
  unknown072(0);
  m_drGlobalIBLMan = unknown160[0];
  m_drPixlMan->setupCate(0);
  m_drMdlMan->setupCate(0);
  m_drShdMan->setupCate(0);
  m_drMdlMan->endApply();
  m_drPixlMan->lastUpdate();
  m_drCalcTexStreamMan->entryJob();
}

void DrMan::applyBegin(int loop) {
  unknown1c8c = m_glbSpd * m_mdlSpd;
  m_drMdlMan->beginApply();
}

void DrMan::applyEnd(int loop) {}

void DrMan::setSRGBMode(bool isSRGBMode) { s_bSRGBMode = isSRGBMode; }

void DrMan::createAddRenderSystem(DR_VIEW_PARAM *param) {
  CS lock(getCriticalSection());
  s32 index = s_nDblStockIdx;
  memcpy(&unknown190[index][unknown350[index]], param, sizeof(DR_VIEW_PARAM));
  unknown350[index]++;
}

void DrMan::deleteAddRenderSystem(u32 id) {
  CS lock(getCriticalSection());
  s32 index = s_nDblStockIdx;
  unknown358[index][unknown378[index]] = id;
  unknown378[index]++;
}

void DrMan::startCapture(DR_CAPTURE_PARAM *param) {
  CS lock(getCriticalSection());
  s32 index = s_nDblStockIdx;
  m_DR_CAPTURE_PARAM[index] = *param;
  unknown3b0 |= 1 << index;
}

void DrMan::captureRender(bool isDouble) {
  u32 flags = unknown3b0;
  u32 mask = 1 << s_nDblIdx;
  if ((mask & flags) && isDouble == m_DR_CAPTURE_PARAM[s_nDblIdx].unknown10) {
    unknown3b0 = flags & ~mask;
    m_drPixlMan->captureMainFrameBuffer(m_DR_CAPTURE_PARAM[s_nDblIdx].unknown00, m_DR_CAPTURE_PARAM[s_nDblIdx].unknown08, m_DR_CAPTURE_PARAM[s_nDblIdx].unknown0c);
  }
}

void DrMan::setModelTexture(DR_MODEL_TEXTURE *texture, u32 index) {
  CS lock(getCriticalSection());
  s32 stockIndex = s_nDblStockIdx;
  unknown3b8[stockIndex][index] = *texture;
  unknown438[stockIndex] |= 1 << index;
}

void DrMan::resetModelTexture(u32 index) {
  CS lock(getCriticalSection());
  s32 stockIndex = s_nDblStockIdx;
  unknown3b8[stockIndex][index].unknown00 = nullptr;
  unknown3b8[stockIndex][index].unknown08 = false;
  unknown438[stockIndex] |= 1 << index;
}

void DrMan::renderView(int view) {
  unknown1c98 = view;
  unknown5b8 = &unknown440[view];
  m_iDrDrawWorkInfo[view].unknown560 = view;
  s32 index = view;
  if (unknown440[view].unknown38 & 2) {
    index = 0;
  }
  m_drResFilterData->unknown100 = index;
  unknown072(view);
  m_drPixlMan->setupCate(view);
  m_drMdlMan->setupCate(view);
  m_drShdMan->setupCate(view);
  renderViewBegin();
  if (view != 0 && !m_drMdlMan->unknown230->unknown0c) {
    return;
  }
  GBuffRender();
  if (!unknown058()) {
    m_drPixlMan->clearAccumBuffer();
    if (!unknown1d7d && !unknown1d7e) {
      if (unknown1dc0 == 1) {
        unknown1dc0 = 0;
      }
      m_drPixlMan->fastDeferredRender();
      m_drPixlMan->lastDeferredRender();
      if (m_drPixlMan->unknown7f0->m_drPixlPostMan->unknown108 < 0.05f) {
        m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_4);
        m_drMdlMan->occRender(false);
        m_drMdlMan->DepthCheckRender(false);
        m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_4);
        m_drPixlMan->setMainRenderTarget();
      }
      if (unknown1dc0 == 2) {
        unknown1dc0 = 0;
      }
    }
  }
  if ((!unknown1d7d || unknown1d7e) && !unknown058()) {
    m_drPixlMan->renderSkyDome();
    m_drAPCache->begin();
    m_drPixlMan->alphaRenderTarget();
    m_drMdlMan->lightPrePassRender();
    bool isRefractionMap = m_drMdlMan->unknown230->unknown08;
    bool isHalfMap;
    if (m_drPixlMan->unknown7f0->m_drPixlPostMan->unknown108 > 0.0f) {
      isHalfMap = !unknown120[unknown1c98]->getSSRWithTrans();
    } else {
      isHalfMap = false;
    }
    if (isRefractionMap || isHalfMap) {
      m_drPixlMan->renderRefractionMap(isRefractionMap, isHalfMap);
    }
    m_drPixlMan->setupGodRay();
    setSkyGodRayRenderTarget();
    m_drPixlMan->renderSkyGodRay();
    setAlphaRenderTarget();
    m_drMdlMan->alphaRender();
    for (int i = 0; i < unknown658; i++) {
      unknown5d8[i]->alphaRender(&m_iDrDrawWorkInfo[unknown1c98]);
    }
  }
  if (!unknown058() && !unknown1d7d) {
    for (int i = 0; i < unknown658; i++) {
      unknown5d8[i]->lastRender(&m_iDrDrawWorkInfo[unknown1c98]);
    }
    bool isRefractionMap = m_drMdlMan->unknown230->unknown09;
    bool isHalfMap;
    if (m_drPixlMan->unknown7f0->m_drPixlPostMan->unknown108 > 0.0f) {
      isHalfMap = unknown120[unknown1c98]->getSSRWithTrans();
    } else {
      isHalfMap = false;
    }
    if (isRefractionMap || isHalfMap) {
      m_drPixlMan->renderRefractionMap(isRefractionMap, isHalfMap);
    }
    setAlphaRenderTarget();
    m_drPixlMan->setMainViewPort();
    m_drMdlMan->spAlphaRender();
  }
  m_drPixlMan->lastRender();
  if (view == 0) {
    captureRender(false);
    if (unknown1e00 != nullptr) {
      unknown1e00->finalRender(&m_iDrDrawWorkInfo[unknown1c98]);
    }
  }
  for (int i = 0; i < unknown658; i++) {
    unknown5d8[i]->finalRender(&m_iDrDrawWorkInfo[unknown1c98]);
  }
  m_drPixlMan->lastCapRender();
  if (!unknown058() && view == 0) {
    captureRender(true);
  }
  renderViewEnd();
}

void DrMan::renderEnd(int loop) {
  m_drPixlMan->setMainRenderTarget();
  m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_0);
}

void DrMan::renderViewBegin() {
  m_drAPCache->begin();
  m_drPixlMan->renderBegin(unknown1c98);
}

void DrMan::GBuffRender() {
  if (unknown1d7e) {
    return;
  }
  if (!unknown058()) {
    m_drPixlMan->fastRender();
    m_drPixlMan->setMainViewPort();
    m_drAPCache->begin();
    m_drPixlMan->selectGBuffRenderTarget();
    m_drMdlMan->setupRender();
    m_drAPCache->beginZRender();
    m_drPixlMan->selectZprepassRenderTarget();
    m_drMdlMan->ZPrePassRender();
    m_drAPCache->endZRender();
    m_drPixlMan->thicknessFirstBegin();
    m_drAPCache->beginThicknessRenderFirst();
    m_drMdlMan->ThicknessRenderFirst();
    m_drAPCache->endThicknessRenderFirst();
    m_drPixlMan->thicknessFirstEnd();
    m_drAPCache->beginThicknessRenderSecond();
    m_drMdlMan->ThicknessRenderSecond();
    m_drAPCache->endThicknessRenderSecond();
    m_drPixlMan->selectGBuffRenderTarget();
    m_drAPCache->begin();
    m_drMdlMan->render();
    if (m_drPixlMan->unknown7f0->m_drPixlPostMan->unknown108 >= 0.05f) {
      bool isDepthDown = m_drPixlMan->unknown7f0->m_drPixlPostMan->isDepthDown();
      m_drPixlMan->unknown7f0->m_drPixlPostMan->setDownDepth();
      m_drPixlMan->unknown7f0->m_drPixlPostMan->renderDownDepth(false, false, false);
      m_drPixlMan->renderDownBaseColor();
      if (isDepthDown) {
        m_drPixlMan->unknown7f0->m_drPixlPostMan->setDownDepth();
      }
    }
    if (m_drPixlMan->unknown7f0->m_drPixlPostMan->unknown108 >= 0.05f) {
      m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_4);
      m_drMdlMan->occRender(true);
      m_drMdlMan->DepthCheckRender(true);
      m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_4);
      m_drPixlMan->setMainViewPort();
      m_drPixlMan->resetRenderTarget();
    }
    if (m_drPixlMan->renderRefractionBegin()) {
      m_drMdlMan->refractionRender();
      m_drPixlMan->renderRefractionEnd();
    }
    m_drAPCache->endRefractionRender();
    m_drAPCache->begin();
    m_drPixlMan->resetRenderTarget();
    m_drPixlMan->selectGBuffRenderTarget();
    m_drPixlMan->refractionGBuffInvalidate();
    m_drMdlMan->GBuffRender();
    m_drAPCache->endGBuffRender();
    m_drPixlMan->endGBuffRenderTarget();
  }
  for (int i = 0; i < unknown658; i++) {
    unknown5d8[i]->opacityRender(&m_iDrDrawWorkInfo[unknown1c98]);
  }
  m_drAPCache->begin();
}

void DrMan::renderViewEnd() {
  m_drCalcMan->renderEnd();
  m_drPixlMan->renderEnd(unknown1c98);
}

void DrMan::setSkyGodRayRenderTarget() {
  m_drAPCache->begin();
  m_drPixlMan->resetRenderTarget();
  m_drPixlMan->skyGodRayRenderTarget();
}

void DrMan::setAlphaRenderTarget() {
  m_drAPCache->begin();
  m_drPixlMan->resetRenderTarget();
  m_drPixlMan->alphaRenderTarget();
}

void DrMan::blurCallBackRender() {
  for (int i = 0; i < unknown658; i++) {
    unknown5d8[i]->blurRender(&m_iDrDrawWorkInfo[unknown1c98]);
  }
}

void DrMan::applyViewBegin() {
  m_drAPCache->begin();
  m_drPixlMan->updateShadowDisplayList();
}

void DrMan::renderBegin(int loop) { m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_0); }

void DrMan::setMainRenderTarget() { m_drPixlMan->setMainRenderTarget(); }

bool DrMan::isIBLHalfRes() const { return true; }

bool DrMan::isIBLSkip() const {
  if (unknown1d75) {
    return true;
  }
  return !m_drShdMan->m_drShdLgtMan->m_drShdLgtGlobalIBL->isEnable();
}

bool DrMan::isTemporalUPSToGlobalIBL() const {
  if (unknown1d75) {
    return false;
  }
  return m_drShdMan->m_drShdLgtMan->m_drShdLgtGlobalIBL->isEnable();
}

DrMdlMan::DrMdlMan(DrMan *drMan)
    : m_drMan(drMan), m_drMdoVertexMan(nullptr), m_drMdoTextureMan(nullptr), m_drMdoSamplerMan(nullptr), m_drMdoMpfMan(nullptr), m_drMdoTexSimpleMan(nullptr), m_drMdoSmlShadowMan(nullptr),
      unknown0a8{}, unknown0e8{}, unknown108{}, unknown148{}, unknown188{}, unknown1a8{}, unknown1e8{}, unknown1f8{} {
  m_drGpuCheckRender = nullptr;
  unknown238 = 0;
  unknown23c = 0xffffffff;
  unknown240 = 0;
  unknown050[0] = nullptr;
  unknown050[1] = nullptr;
  unknown050[2] = nullptr;
  unknown050[3] = nullptr;
  unknown220 = unknown0a8;
  unknown228 = unknown148;
  memset(unknown070, 0, sizeof(unknown070));
  unknown230 = unknown070;
  memset(unknown220, 0, sizeof(unknown0a8) + sizeof(unknown0e8) + sizeof(unknown108) + sizeof(unknown148) + sizeof(unknown188) + sizeof(unknown1a8) + sizeof(unknown1e8) + sizeof(unknown1f8));
  m_drMdoVertexMan = new (m_drMan->unknown10) DrMdoVertexMan();
  m_drMdoTextureMan = new (m_drMan->unknown10) DrMdoTextureMan(m_drMan);
  m_drMdoSamplerMan = new (m_drMan->unknown10) DrMdoSamplerMan(m_drMan);
  unknown050[0] = new (m_drMan->unknown0c) DrMdoZSortMan(m_drMan);
  unknown218 = unknown050[0];
  m_drMdoTexSimpleMan = new (m_drMan->unknown0c) DrMdoTexSimpleMan(m_drMan);
  m_drMdoSmlShadowMan = new (m_drMan->unknown0c) DrMdoSmlShadowMan(m_drMan);
  m_drResOccUniformObj = new (m_drMan->unknown0c) DrResOccUniformObj(m_drMan, 0xff);
  m_drResEtcUniformObj = new (m_drMan->unknown0c) DrResEtcUniformObj(m_drMan, 0x200, 0x80000, 0x200);
  m_drGpuCheckRender = new (m_drMan->unknown0c) DrGpuCheckRender();
}

DrMdlMan::~DrMdlMan() {
  deleteAll();
  if (m_drResOccUniformObj != nullptr) {
    delete m_drResOccUniformObj;
    m_drResOccUniformObj = nullptr;
  }
  if (m_drResEtcUniformObj != nullptr) {
    delete m_drResEtcUniformObj;
    m_drResEtcUniformObj = nullptr;
  }
  if (m_drGpuCheckRender != nullptr) {
    delete m_drGpuCheckRender;
    m_drGpuCheckRender = nullptr;
  }
  if (m_drMdoTexSimpleMan != nullptr) {
    delete m_drMdoTexSimpleMan;
    m_drMdoTexSimpleMan = nullptr;
  }
  if (m_drMdoSmlShadowMan != nullptr) {
    delete m_drMdoSmlShadowMan;
    m_drMdoSmlShadowMan = nullptr;
  }
  if (m_drMdoVertexMan != nullptr) {
    delete m_drMdoVertexMan;
    m_drMdoVertexMan = nullptr;
  }
  if (m_drMdoTextureMan != nullptr) {
    delete m_drMdoTextureMan;
    m_drMdoTextureMan = nullptr;
  }
  if (m_drMdoSamplerMan != nullptr) {
    delete m_drMdoSamplerMan;
    m_drMdoSamplerMan = nullptr;
  }
  for (int i = 0; i < 4; i++) {
    if (unknown050[i] != nullptr) {
      delete unknown050[i];
      unknown050[i] = nullptr;
    }
  }
  if (m_drMdoMpfMan != nullptr) {
    delete m_drMdoMpfMan;
    m_drMdoMpfMan = nullptr;
  }
}

void DrMdlMan::deleteAll(int cate) {
  unknown0a8[cate].unknown005();
  unknown148[cate].unknown005();
}

void DrMdlMan::deleteAll() {
  for (int i = 0; i < 2; i++) {
    unknown1f8[i].unknown005();
  }
  unknown1e8.unknown005();
  for (int i = 0; i < 4; i++) {
    deleteAll(i);
  }
  for (int i = 0; i < 2; i++) {
    unknown0e8[i].unknown005();
  }
  for (int i = 0; i < 2; i++) {
    unknown188[i].unknown005();
  }
  for (int i = 0; i < 4; i++) {
    unknown108[i].unknown005();
    unknown1a8[i].unknown005();
  }
}

void DrMdlMan::addDelList(int cate) {
  unknown108[cate].unknown005();
  unknown1a8[cate].unknown005();
  DrMdlBase *mdl = unknown0e8[DrMan::s_nDblIdx].unknown00;
  while (mdl != nullptr) {
    DrMdlBase *next;
    if (mdl->unknown1a == cate) {
      mdl->resourceInit();
      next = mdl->unknown10;
      unknown0e8[DrMan::s_nDblIdx].unknown001(mdl);
      unknown0a8[cate].unknown004(mdl);
    } else {
      next = mdl->unknown10;
    }
    mdl = next;
  }
  DrGpuCheckObj *check = unknown188[DrMan::s_nDblIdx].unknown00;
  while (check != nullptr) {
    // The game loads the type (0x71007cad08) before the next pointer (0x71007cad0c).
    s32 type = check->unknown18;
    DrGpuCheckObj *next = check->unknown10;
    if (type == cate) {
      unknown188[DrMan::s_nDblIdx].unknown001(check);
      unknown148[cate].unknown004(check);
    }
    check = next;
  }
  m_drMdoSmlShadowMan->addObjList(cate);
}

// 1.0.0: 0x71007cadb0, 159 instructions. `next` is read in each arm as in addDelList: written once before the test, SimplifyCFG hoists the loads of
// both arms to the loop head (158 instructions, the model in x21 with a copy at the loop head); the game loads it in the unlink of the delete arm
// (0x71007caea4), in the change arm before the test (0x71007caec0) and in the arm that changes nothing. `newCate` is read before the flag clear: the game
// loads it after the store of the clear (0x71007caed4 behind 0x71007caed0), but with the clear first the flags and the category share w8 and the first
// test of the loop comes out in w9/w8 swapped (7 differing lines). The flag shifts are locals: with `DrMan::s_nDblIdx` read in the loop 50 lines differ.
void DrMdlMan::updateList(int cate) {
  DrMdlBase *mdl = unknown220->unknown00;
  if (mdl != nullptr) {
    // The game reads DrMan::s_nDblIdx once before the loop (0x71007cade8) and shifts both flags there (0x71007cae08, 0x71007cae0c).
    s32 index = DrMan::s_nDblIdx;
    u32 deleteFlag = DrMdlBase::unknown038_3 << index;
    u32 changeFlag = DrMdlBase::unknown038_7 << index;
    do {
      DrMdlBase *next;
      if (!(mdl->m_disp & deleteFlag)) {
        if (mdl->m_disp & changeFlag) {
          next = mdl->unknown10;
          u32 newCate = mdl->unknown1d;
          mdl->m_disp &= ~(DrMdlBase::unknown038_7 | DrMdlBase::unknown038_8);
          if (newCate != mdl->unknown1a) {
            unknown0a8[cate].unknown001(mdl);
            unknown0a8[newCate].unknown004(mdl);
            mdl->m_disp &= ~(DrMdlBase::unknown038_5 | DrMdlBase::unknown038_6);
            mdl->unknown1a = newCate;
            mdl->chageShadowObject(m_drMdoSmlShadowMan);
          }
        } else {
          next = mdl->unknown10;
        }
      } else {
        next = mdl->unknown10;
        unknown0a8[cate].unknown001(mdl);
        unknown108[cate].unknown004(mdl);
      }
      mdl = next;
    } while (mdl != nullptr);
  }
  DrGpuCheckObj *check = unknown228->unknown00;
  if (check != nullptr) {
    do {
      u32 isDelete = check->isDeleteCall();
      DrGpuCheckObj *next = check->unknown10;
      if (isDelete) {
        unknown148[cate].unknown001(check);
        unknown1a8[cate].unknown004(check);
      }
      check = next;
    } while (check != nullptr);
  }
  m_drMdoSmlShadowMan->updateList();
}

int DrMdlMan::headerChek(const void *data) {
  const unknown003 *header = static_cast<const unknown003 *>(data);
  switch (header->unknown00) {
  case 0x4d584d44:
    return header->unknown04 == 0x2780 ? 1 : 0;
  case 0x4d454d44:
    return header->unknown04 == 0x2780 ? 3 : 0;
  case 0x4d534d44:
    return header->unknown04 == 0x2780 ? 4 : 0;
  case 0x53494d44:
    return header->unknown04 == 0x2780 ? 2 : 0;
  case 0x444c4d43:
    return header->unknown04 == 0x2712 ? 5 : 0;
  }
  return 0;
}

bool DrMdlMan::getTextureStreamInfo(u32 &size, u32 &count, const void *data, bool isMiddle) {
  size = 0;
  count = 0;
  const unknown005 *header = static_cast<const unknown005 *>(data);
  if (header->unknown00 != 0x4d584d44 || header->unknown1c == 0) {
    return false;
  }
  const unknown006 *info = reinterpret_cast<const unknown006 *>(static_cast<const u8 *>(data) + header->unknown24);
  if (isMiddle) {
    if (info->unknown24 == 0) {
      return false;
    }
    size = info->unknown24;
    count = info->unknown1c;
    return true;
  }
  size = info->unknown20;
  count = 0;
  return true;
}

void DrMdlMan::addViewInfo(int cate) {
  unknown050[cate] = new (m_drMan->unknown0c) DrMdoZSortMan(m_drMan);
  for (DrMdlBase *mdl = unknown0a8[cate].unknown00; mdl != nullptr; mdl = mdl->unknown10) {
    mdl->m_disp &= ~(DrMdlBase::unknown038_5 | DrMdlBase::unknown038_6);
  }
}

void DrMdlMan::delViewInfo(int cate) {
  if (unknown050[cate] != nullptr) {
    delete unknown050[cate];
    unknown050[cate] = nullptr;
  }
  for (DrMdlBase *mdl = unknown0a8[cate].unknown00; mdl != nullptr; mdl = mdl->unknown10) {
    mdl->m_disp &= ~(DrMdlBase::unknown038_5 | DrMdlBase::unknown038_6);
  }
}

void DrMdlMan::setupEnd() {
  s32 index = DrMan::s_nDblIdx;
  unknown0e8[index].unknown00 = nullptr;
  unknown0e8[index].unknown08 = nullptr;
  unknown188[index].unknown00 = nullptr;
  unknown188[index].unknown08 = nullptr;
  m_drMdoSmlShadowMan->delObjList();
  m_drMdoTexSimpleMan->update();
  m_drMdoTextureMan->update();
  m_drMdoVertexMan->update();
  index = DrMan::s_nDblIdx;
  for (DrStmReadObj *read = unknown1f8[index].unknown00; read != nullptr;) {
    DrStmReadObj *next = read->unknown10;
    unknown1f8[index].unknown001(read);
    unknown1e8.unknown004(read);
    read = next;
  }
  unknown1f8[index] = DrResChankList<DrStmReadObj>();
  for (DrStmReadObj *read = unknown1e8.unknown00; read != nullptr;) {
    bool isEnd = read->update();
    DrStmReadObj *next = read->unknown10;
    if (isEnd) {
      unknown1e8.unknown001(read);
      delete read;
    }
    read = next;
  }
}

DrMdlObj *DrMdlMan::createMdl(const void *data, const char *name, int index) {
  CS lock(DrMan::getCriticalSection());
  DrMdlObj *mdl;
  int type = headerChek(data);
  switch (type) {
  case 1:
    mdl = new (m_drMan->unknown10) DrMdoCtlNom(data, name, m_drMan, index);
    break;
  case 2:
    mdl = new (m_drMan->unknown10) DrMdoCtlPos(data, name, m_drMan, index);
    break;
  case 3:
    mdl = new (m_drMan->unknown10) DrMdoCtlMpf(data, name, m_drMan, index);
    break;
  case 4:
    mdl = new (m_drMan->unknown10) DrMdoCtlSeamAll(data, name, m_drMan, index);
    break;
  default:
    if (type == 5) {
      mdl = new (m_drMan->unknown10) DrMdoCtlCldMdl(data, m_drMan, index);
    } else {
      mdl = new (m_drMan->unknown10) DrMdoCtlDammy(data, m_drMan, index);
    }
    break;
  }
  unknown0e8[DrMan::s_nDblStockIdx].unknown004(mdl);
  return mdl;
}

DrMdlObj *DrMdlMan::createInstantMdl(const void *data, const char *name, int index) {
  CS lock(DrMan::getCriticalSection());
  DrMdlObj *mdl;
  int type = headerChek(data);
  switch (type) {
  case 1:
    mdl = new (m_drMan->unknown10) DrMdoCtlNom(data, name, m_drMan, index);
    break;
  case 2:
    mdl = new (m_drMan->unknown10) DrMdoCtlPos(data, name, m_drMan, index);
    break;
  case 3:
    mdl = new (m_drMan->unknown10) DrMdoCtlMpf(data, name, m_drMan, index);
    break;
  case 4:
    mdl = new (m_drMan->unknown10) DrMdoCtlSeamAll(data, name, m_drMan, index);
    break;
  default:
    if (type == 5) {
      mdl = new (m_drMan->unknown10) DrMdoCtlCldMdl(data, m_drMan, index);
    } else {
      mdl = new (m_drMan->unknown10) DrMdoCtlDammy(data, m_drMan, index);
    }
    break;
  }
  mdl->resourceInit();
  mdl->setDblBuffAlpha(false);
  mdl->setClipBoxMode(false);
  unknown0a8[index].unknown004(mdl);
  return mdl;
}

DrMdoGrpObj *DrMdlMan::createGrp(int num, u32 flags) {
  CS lock(DrMan::getCriticalSection());
  DrMdoGrpObj *grp = new (m_drMan->unknown10) DrMdoGrpObj(num, flags);
  unknown0e8[DrMan::s_nDblStockIdx].unknown004(grp);
  return grp;
}

DrMdoGrpObj *DrMdlMan::createInstantGrp(int num, u32 flags) {
  CS lock(DrMan::getCriticalSection());
  DrMdoGrpObj *grp = new (m_drMan->unknown10) DrMdoGrpObj(num, flags);
  grp->resourceInit();
  unknown0a8[num].unknown004(grp);
  return grp;
}

DrGpuCheckBase *DrMdlMan::createGpuCheckObj(int type) {
  CS lock(DrMan::getCriticalSection());
  DrGpuCheckObj *check = new (m_drMan->unknown10) DrGpuCheckObj(type, false);
  unknown188[DrMan::s_nDblStockIdx].unknown004(check);
  return check;
}

DrGpuCheckBase *DrMdlMan::createEffGpuCheckObj(int type) {
  CS lock(DrMan::getCriticalSection());
  DrGpuCheckObj *check = new (m_drMan->unknown10) DrGpuCheckObj(type, true);
  unknown148[type].unknown004(check);
  return check;
}

DrStmReadObj *DrMdlMan::createStmLoadObj(const char *path) {
  CS lock(DrMan::getCriticalSection());
  DrStmReadCheck *read = new (m_drMan->unknown10) DrStmReadCheck(path);
  unknown1f8[DrMan::s_nDblStockIdx].unknown004(read);
  return read;
}

DrStmReadObj *DrMdlMan::createStmSizeObj(u32 size) {
  CS lock(DrMan::getCriticalSection());
  DrStmReadCheck *read = new (m_drMan->unknown10) DrStmReadCheck(size);
  unknown1f8[DrMan::s_nDblStockIdx].unknown004(read);
  return read;
}

void DrMdlMan::addMpfObj() {
  if (m_drMdoMpfMan != nullptr) {
    m_drMdoMpfMan->addMpfObj();
    return;
  }
  m_drMdoMpfMan = new (m_drMan->unknown0c) DrMdoMpfMan(m_drMan);
}

void DrMdlMan::delMpfObj() {
  if (m_drMdoMpfMan != nullptr && m_drMdoMpfMan->delMpfObj()) {
    if (m_drMdoMpfMan != nullptr) {
      delete m_drMdoMpfMan;
      m_drMdoMpfMan = nullptr;
    }
  }
}

void DrMdlMan::simpleShadowRender() { m_drMdoSmlShadowMan->shadowRender(); }

void DrMdlMan::lightPrePassRender() {
  if (m_drMan->unknown1d64) {
    return;
  }
  if (unknown001()) {
    return;
  }
  unknown218->viewLightPrePassRender();
}

void DrMdlMan::alphaRender() {
  if (m_drMan->unknown1d66) {
    return;
  }
  if (unknown001()) {
    return;
  }
  unknown218->viewAlphaRender();
}

void DrMdlMan::spAlphaRender() {
  if (m_drMan->unknown1d67) {
    return;
  }
  if (unknown001()) {
    return;
  }
  unknown218->viewSpAlphaRender();
}

void DrMdlMan::GBuffRender() {
  if (m_drMan->unknown1d64) {
    return;
  }
  if (unknown001()) {
    return;
  }
  grlib::CGLibCtlShader::setMemoryBarrierBit(2);
  unknown218->viewGBuffRender();
}

void DrMdlMan::setupRender() {
  if (unknown001()) {
    return;
  }
  unknown218->viewSetupRender();
}

void DrMdlMan::ZPrePassRender() {
  if (unknown001()) {
    return;
  }
  unknown218->viewZPrepassRender();
}

void DrMdlMan::ThicknessRenderFirst() {
  if (unknown001()) {
    return;
  }
  unknown218->viewThicknessRenderFirst();
}

void DrMdlMan::ThicknessRenderSecond() {
  if (unknown001()) {
    return;
  }
  unknown218->viewThicknessRenderSecond();
}

void DrMdlMan::refractionRender() {
  if (m_drMan->unknown1d64 || m_drMan->unknown1d65) {
    return;
  }
  if (unknown001()) {
    return;
  }
  unknown218->viewRefractionRender();
}

void DrMdlMan::renderBegin() {}

void DrMdlMan::render() {
  if (m_drMan->unknown1d63) {
    return;
  }
  if (unknown001()) {
    return;
  }
  unknown218->viewRender();
  for (DrMdlBase *mdl = unknown220->unknown00; mdl != nullptr; mdl = mdl->unknown10) {
    if (unknown23c & (1 << mdl->m_groups)) {
      mdl->shadowCacheOnlyRender();
    }
  }
}

bool DrMdlMan::shadowRender(DrPixlShadowObj *shadow) {
  if (!m_drMan->unknown1d7a && !m_drMan->unknown1d68) {
    DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
    pixlMan->setShadowObj(shadow);
    shadow->unknown50 &= ~1u;
    for (DrMdlBase *mdl = unknown220->unknown00; mdl != nullptr; mdl = mdl->unknown10) {
      if ((mdl->m_disp & DrMdlBase::unknown038_0) && (unknown23c & (1 << mdl->m_groups))) {
        mdl->shadowRender();
      }
    }
    if (shadow->renderEnd()) {
      pixlMan->resetRenderTarget();
      return true;
    }
  }
  return false;
}

void DrMdlMan::occRender(bool isFirst) {
  if (unknown001()) {
    return;
  }
  DrPixlMan *pixlMan = m_drMan->m_drPixlMan;
  pixlMan->occRenderBegin(isFirst);
  for (DrMdlBase *mdl = unknown220->unknown00; mdl != nullptr; mdl = mdl->unknown10) {
    if ((mdl->m_disp & DrMdlBase::unknown038_0) && (unknown23c & (1 << mdl->m_groups))) {
      mdl->occRender();
    }
  }
  pixlMan->occRenderEnd();
}

void DrMdlMan::DepthCheckRender(bool isDblDepth) {
  if (unknown001()) {
    return;
  }
  if ((unknown240 & (1 << unknown238)) == 0) {
    return;
  }
  m_drGpuCheckRender->beginRender(isDblDepth);
  for (DrGpuCheckObj *check = unknown228->unknown00; check != nullptr; check = check->unknown10) {
    check->render();
  }
  m_drGpuCheckRender->endRender();
}

bool DrMdlMan::shadowCacheRender(DrPixlShadowCacheObj &cache) {
  for (DrMdlBase *mdl = unknown220->unknown00; mdl != nullptr; mdl = mdl->unknown10) {
    if ((mdl->m_disp & DrMdlBase::unknown038_0) && (unknown23c & (1 << mdl->m_groups))) {
      if (!mdl->shadowCacheRender(cache)) {
        return false;
      }
    }
  }
  return true;
}

void DrMdlMan::shadowCacheAddRender(int index) {
  for (DrMdlBase *mdl = unknown220->unknown00; mdl != nullptr; mdl = mdl->unknown10) {
    if ((mdl->m_disp & DrMdlBase::unknown038_0) && (unknown23c & (1 << mdl->m_groups))) {
      mdl->shadowCacheAddRender(index);
    }
  }
}

void DrMdlMan::callShadowCacheUpdate(u64 flags) {
  for (DrMdlBase *mdl = unknown220->unknown00; mdl != nullptr; mdl = mdl->unknown10) {
    mdl->callShadowCacheUpdate(flags);
  }
}

void DrMan::fastRender() { m_drPixlMan->fastRender(); }

void DrMan::setCallBack(IDrDrawCallback *callback) {
  if (unknown658 < 16) {
    unknown5d8[unknown658] = callback;
    unknown658++;
  }
}

void DrMan::releaseCallBack(IDrDrawCallback *callback) {
  for (int i = 0; i < unknown658; i++) {
    if (unknown5d8[i] == callback) {
      for (; i < unknown658 - 1; i++) {
        unknown5d8[i] = unknown5d8[i + 1];
      }
      unknown658--;
      unknown5d8[unknown658] = nullptr;
      return;
    }
  }
}

void DrMan::setCacherClearMode(bool cacherClearMode) {
  m_drCalcTexStreamMan->m_cacherClearMode =
      !cacherClearMode ? m_drCalcTexStreamMan->m_cacherClearMode & ~DrCalcTexStreamMan::FLAG_UNKNOWN_4 : m_drCalcTexStreamMan->m_cacherClearMode | DrCalcTexStreamMan::FLAG_UNKNOWN_4;
}

void DrMan::openPixelDebugWindow(WinProc *window) {}

void DrMan::openHistgramDebugWindow(WinProc *window) {}

void DrMan::memcpyLcDMA(void *destination, const void *source, u32 size) { memcpy(destination, source, size); }

u32 DrMan::getMem1AlphaFree() { return DrPixlMemMan::get()->m_mem1AlphaFree; }

void DrMan::setGblIdx(s32 id) {
  if (!isGblIdx(id)) {
    m_drPixlMan->callShadowCacheVariance();
    ML_BIT_SET(m_gblIdx, id);
  }
}

void DrMan::offGblIdx(s32 id) {
  if (isGblIdx(id)) {
    m_drPixlMan->callShadowCacheVariance();
    ML_BIT_CLEAR(m_gblIdx, id);
  }
}

void DrMan::setTimeVal(f32 timeVal) {
  s32 index = s_nDblStockIdx;
  if (timeVal > 1.0f) {
    unknown1ca4[index] = 1.0f;
  } else if (timeVal < 0.0f) {
    unknown1ca4[index] = 0.0f;
  } else {
    unknown1ca4[index] = timeVal;
  }
}

void DrMan::setGroupsDisp(s32 group, bool disp) { m_drMdlMan->setGroupsDisp(group, disp); }

void DrMdlMan::setupCate(int cate) {
  unknown238 = cate;
  unknown230 = &unknown070[cate];
  unknown218 = unknown050[cate];
  unknown220 = &unknown0a8[cate];
  unknown228 = &unknown148[cate];
  m_drMdoSmlShadowMan->unknown04 = cate;
}

void DrMdlMan::applyDispOff(u32 view) {
  unknown230 = &unknown070[view];
  unknown238 = view;
  unknown220 = &unknown0a8[view];
  unknown228 = &unknown148[view];
  for (DrMdlBase *mdl = unknown220->unknown00; mdl != nullptr; mdl = mdl->unknown10) {
    mdl->noOffScreenUpdate();
  }
  for (DrGpuCheckObj *check = unknown228->unknown00; check != nullptr; check = check->unknown10) {
    check->update();
  }
}

void DrMdlMan::apply() {
  unknown230->unknown00 = false;
  unknown230->unknown01 = false;
  unknown230->unknown02 = false;
  unknown230->unknown03 = false;
  unknown230->unknown04 = false;
  unknown230->unknown05 = false;
  unknown230->unknown06 = false;
  unknown230->unknown07 = false;
  unknown230->unknown08 = false;
  unknown230->unknown09 = false;
  unknown230->unknown0a = false;
  unknown230->unknown0b = false;
  unknown230->unknown0c = false;
  unknown218->beginViewWorld();
  for (DrMdlBase *mdl = unknown220->unknown00; mdl != nullptr; mdl = mdl->unknown10) {
    if ((mdl->m_disp & DrMdlBase::unknown038_0) && (unknown23c & (1 << mdl->m_groups))) {
      mdl->update();
    } else {
      mdl->dispOffUpdate();
    }
  }
  unknown240 &= ~(1 << unknown238);
  m_drGpuCheckRender->beginUpdate();
  bool isRender = false;
  for (DrGpuCheckObj *check = unknown228->unknown00; check != nullptr; check = check->unknown10) {
    isRender |= check->update();
  }
  m_drGpuCheckRender->endUpdate();
  if (isRender) {
    unknown240 |= 1 << unknown238;
  }
  if (unknown238 == 0) {
    if (m_drMan->unknown1e00 != nullptr) {
      m_drMan->unknown1e00->apply(&m_drMan->m_iDrDrawWorkInfo[m_drMan->unknown1c98], unknown218);
    }
  }
  unknown218->endViewWorld();
  unknown230->unknown06 = m_drMdoSmlShadowMan->checkDisp();
}

void DrMdlMan::beginApply() {
  if (m_drMdoMpfMan != nullptr) {
    m_drMdoMpfMan->begin();
  }
  m_drMdoVertexMan->begin();
  m_drResOccUniformObj->begin();
  m_drResEtcUniformObj->begin();
  m_drMdoSamplerMan->begin();
}

void DrMdlMan::endApply() {
  if (m_drMdoMpfMan != nullptr) {
    m_drMdoMpfMan->update();
  }
  m_drMdoVertexMan->end();
  m_drResOccUniformObj->end();
  m_drResEtcUniformObj->end();
}

void DrMdlMan::setGroupsDisp(s32 group, bool disp) {
  if (disp) {
    unknown23c |= 1 << group;
  } else {
    unknown23c &= ~(1 << group);
  }
}

void DrMan::setReduction(bool isReduction, f32 scaleX, f32 scaleY) {
  DrPixlPostParm *postParm = unknown120[0];
  postParm->m_reduction = isReduction;
  postParm->m_reductionScX = scaleX;
  postParm->m_reductionScY = scaleY;
}

void DrMan::setAutoReduction(bool autoReduction) { m_drCalcGpuCost->m_autoReduction = autoReduction; }

void DrMan::setAA(bool isAA) { unknown120[0]->m_AAOn = isAA; }

void DrMan::setColorFilter(bool isColorFilter) { unknown120[0]->m_colTblOn = isColorFilter; }

void DrMan::setSSAO(bool isSSAO) { unknown120[0]->m_sSAO = isSSAO; }

void DrMan::setBloom(bool isBloom, bool isLensFlare) { unknown120[0]->m_bloomOn = isBloom; }

void DrMan::setToneMap(bool isToneMap) { unknown120[0]->m_toneMapOn = isToneMap; }

void DrMan::setMotionBlur(bool isMotionBlur) { unknown120[0]->unknown1ca = isMotionBlur; }

void DrMan::setMotionBlur(f32 strength, f32 sub) {}

void DrMan::setDepthOfField(bool isDepthOfField) { unknown120[0]->setDOF(isDepthOfField); }

void DrMan::setDepthOfFieldParm(f32 distance, f32 range, f32 strength, f32 blend) {
  DrPixlPostParm *postParm = unknown120[0];
  postParm->setDoFDistance(distance);
  postParm->setDoFRange(range);
  postParm->setDoFPixlRatio(strength);
  postParm->setDoFLens(blend);
}

void DrMan::setGlobalWind(const mm::Vec3 &globalWind) { m_globalWind[s_nDblStockIdx] = globalWind; }

const mm::Vec3 &DrMan::getGlobalWind() const { return m_globalWind[s_nDblNowIdx]; }

// 1.0.0 0x71007c845c: the game zeroes the 13 bytes at 0x30 first (init list), then stores the other members in this order; other orders differ in the store order only.
DR_CAPCUBE_PARAM::DR_CAPCUBE_PARAM() : unknown30() {
  unknown00 = 0;
  unknown04 = 1;
  for (s32 i = 0; i < 5; i++) {
    unknown08[i] = 0;
  }
  for (s32 i = 0; i < 5; i++) {
    unknown48[i] = true;
  }
  unknown50 = mm::Col3::black;
  unknown5c = 0.0f;
  unknown40 = 0;
  unknown60 = -1;
  unknown64 = 0;
}

void DrMan::callCubeMapRender(const DR_CAPCUBE_PARAM &param) {}

bool DrMan::isSRGBMode() { return s_bSRGBMode; }

bool DrMan::isFogSRGB() { return s_bFogSRGB; }

bool DrMan::isSeamDebug() { return s_bSeamDebug; }

void DrMan::beginMetric(const char *name) { grlib::CGLibDebug::setPushDebugGroup(name); }

void DrMan::endMetric(const char *name) { grlib::CGLibDebug::setPopDebugGroup(); }

void DrMan::releaseFastLight(s32 index) {
  if (unknownc0[index] != nullptr) {
    unknownc0[index]->releaseFastLight();
  }
}

void DrMan::setAllMiddelTexStmChk(bool isCheck) { m_allMiddelTexStmChk[s_nDblIdx] |= isCheck; }

bool DrMan::isAllMiddelTexStmChk() const { return m_allMiddelTexStmChk[s_nDblStockIdx]; }

void DrMan::setSeamMapStmOk(bool isOk) { m_seamMapStmOk[s_nDblIdx] = isOk; }

bool DrMan::isSeamMapStmOk() const { return m_seamMapStmOk[s_nDblStockIdx]; }

void DrMan::setAvatarCapMode(s32 avatarCapMode) {}

void DrMan::tail() {
  m_drCalcTexStreamMan->jobWait();
  bool previous = s_nDblIdx != 0;
  s_nDblIdx = !previous;
  s_nDblStockIdx = previous;
  if (!m_mdlDblPause) {
    s_nDblMemIdx = s_nDblIdx;
  }
  s_nDblNowIdx = s_nDblIdx;
  if (s_nTriNowIdx >= 2) {
    s_nTriNowIdx = 0;
  } else {
    s_nTriNowIdx = s_nTriNowIdx + 1;
  }
  m_drIrrVolMan->tail();
  if (unknown1e00 != nullptr) {
    unknown1e00->tail();
  }
}

void DrMan::setDblNowIdx(int index) {
  s_nDblNowIdx = index;
  grlib::CGLibManager::s_nDblNowIdx = index;
}

void DrMan::bkgHomeMenu(bool isOpen) {
  if (isOpen) {
    unknown1cc0 = true;
  }
}

void DrMan::begin() {
  beginSetup();
  debugUpdate();
  m_drCalcTexStreamMan->apiUpdate();
  for (int i = 0; i < 4; i++) {
    selectView(i);
    m_drMdlMan->setupCate(i);
    m_drMdlMan->addDelList(i);
  }
  for (int i = 0; i < 4; i++) {
    selectView(i);
    m_drMdlMan->setupCate(i);
    m_drMdlMan->updateList(i);
  }
  m_drShdMan->beginUpdate();
  m_drMdlMan->setupEnd();
  m_drPixlTileParm->update();
  for (int i = 0; i < 4; i++) {
    if (unknown140[i] != nullptr) {
      unknown140[i]->update();
    }
  }
  if (unknown1e00 != nullptr) {
    unknown1e00->begin(unknown1c8c);
    // The game reloads unknown1e00 after the call (0x71007c9bdc) before it loads m_gblIdx (0x71007c9be0); written in one statement the member is loaded after it.
    cloud::CloudMan *cloudMan = unknown1e00;
    cloudMan->unknown28 = m_gblIdx;
  }
  for (int i = 0; i < unknown658; i++) {
    unknown5d8[i]->begin();
  }
}

void DrMan::beginSetup() {
  s32 index = s_nDblIdx;
  m_allMiddelTexStmChk[index] = false;
  m_seamMapStmOk[index] = false;
  unknown1c8c = m_glbSpd * m_mdlSpd;
  f32 difference = unknown1ca4[index] - m_timerVal;
  m_timerVal = fabsf(difference) < 0.2f ? m_timerVal + difference * 0.1f : unknown1ca4[index];
  if (unknown1cc0) {
    m_drPixlMan->callFgShadowCacheUpdate();
    unknown1cc0 = false;
  }
  bool isHandheld = DevPerf::getOperationMode() == 0;
  unknown1c60 = !isHandheld;
  unknown1ccc = isHandheld;
  u8 &captureMode = unknown1c81[s_nDblIdx];
  if (captureMode != 0) {
    switch (captureMode) {
    case 1:
      unknown1c83 = true;
      break;
    case 2:
      unknown1c83 = false;
      break;
    }
    captureMode = 0;
  }
  m_drCalcGpuCost->update(unknown120[0]);
  if (unknown350[s_nDblIdx] != 0) {
    int count = unknown350[s_nDblIdx];
    for (int i = 0; i < count; i++) {
      const DR_VIEW_PARAM &param = unknown190[s_nDblIdx][i];
      unknown1c98 = param.unknown08;
      *unknown120[static_cast<s32>(param.unknown08)] = m_drIniSys->m_drPixlPostParm;
      unknown120[unknown1c98]->restartReduction(3);
      unknown5b8 = &unknown440[param.unknown08];
      if (param.unknown0d) {
        unknown5b8->unknown18 = unknown440[0].unknown28;
        unknown5b8->unknown1c = unknown440[0].unknown2c;
      } else {
        unknown5b8->unknown18 = param.unknown00;
        unknown5b8->unknown1c = param.unknown04;
      }
      s32 area = unknown5b8->unknown18 * unknown5b8->unknown1c;
      unknown5b8->unknown20 = unknown5b8->unknown18;
      unknown5b8->unknown24 = unknown5b8->unknown1c;
      unknown5b8->unknown28 = unknown5b8->unknown18;
      unknown5b8->unknown2c = unknown5b8->unknown1c;
      unknown5b8->unknown30 = area;
      unknown5b8->unknown00 = param.unknown10;
      unknown5b8->unknown34 = param.unknown08;
      unknown5b8->unknown08 = param.unknown20;
      unknown5b8->unknown10 = param.unknown28;
      if (param.unknown0d) {
        unknowna0[param.unknown08] = new (unknown0c) DrCalcMan(this, 0);
      } else {
        unknowna0[param.unknown08] = new (unknown0c) DrCalcMan(this, param.unknown08);
      }
      m_drCalcMan = unknowna0[param.unknown08];
      unknownc0[param.unknown08] = new (unknown0c) DrLightMan(this);
      unknown588 = unknownc0[param.unknown08];
      unknowne0[param.unknown08] = new (unknown0c) DrFogMan(this);
      unknowne0[param.unknown08]->unknownd1 = false;
      m_drFogMan = unknowne0[param.unknown08];
      unknown100[param.unknown08] = new (unknown0c) DrEnvironmentMan(this, unknownc0[param.unknown08], unknowne0[param.unknown08], param.unknown08);
      m_drEnvironmentMan = unknown100[param.unknown08];
      unknown140[param.unknown08] = new (unknown0c) DrIBLMan(this, param.unknown08);
      m_drIBLMan = unknown140[param.unknown08];
      unknown160[param.unknown08] = new (unknown0c) DrGlobalIBLMan(this, param.unknown08);
      m_drGlobalIBLMan = unknown160[param.unknown08];
      m_drPixlMan->addViewInfo(unknown5b8->unknown34, unknown5b8->unknown18, unknown5b8->unknown1c, param.unknown0c, param.unknown0d);
      m_drMdlMan->addViewInfo(unknown5b8->unknown34);
      m_drShdMan->addViewInfo(unknown5b8->unknown34);
      if (param.unknown0e) {
        unknown1dc4 = unknown1c98;
      }
      if (param.unknown30 != nullptr) {
        grlib::CGLibRenderTarget *target = m_drPixlMan->unknown070(param.unknown08).unknown1d0;
        if (target != nullptr) {
          *param.unknown30 = target->unknown70;
        } else {
          *param.unknown30 = nullptr;
        }
      }
      unknown5b8->unknown38 = 1;
      if (param.unknown0d) {
        unknown5b8->unknown38 |= 2;
      }
      if (param.unknown18 != nullptr) {
        *param.unknown18 = true;
      }
      m_drPixlMan->unknown070(param.unknown08).m_drPixlPostMan->resetColorBuff();
      m_drPixlMan->unknown070(param.unknown08).m_drPixlDeferred->resetColorBuff();
      m_drShdMan->resetColorBuff(param.unknown08);
      unknown120[unknown1c98]->unknownfe4 = 0;
      unknown1c94++;
    }
    unknown5b8 = unknown440;
    unknown350[s_nDblIdx] = 0;
  }
  if (unknown378[s_nDblIdx] != 0) {
    int count = unknown378[s_nDblIdx];
    for (int i = 0; i < count; i++) {
      int view = unknown358[s_nDblIdx][i];
      unknown5b8 = &unknown440[view];
      if (unknown440[view].unknown38 & 1) {
        m_drMdlMan->delViewInfo(view);
        if (unknown100[view] != nullptr) {
          delete unknown100[view];
          unknown100[view] = nullptr;
        }
        if (unknowne0[view] != nullptr) {
          delete unknowne0[view];
          unknowne0[view] = nullptr;
        }
        if (unknownc0[view] != nullptr) {
          delete unknownc0[view];
          unknownc0[view] = nullptr;
        }
        if (unknowna0[view] != nullptr) {
          delete unknowna0[view];
          unknowna0[view] = nullptr;
        }
        if (unknown140[view] != nullptr) {
          delete unknown140[view];
          unknown140[view] = nullptr;
        }
        if (unknown160[view] != nullptr) {
          delete unknown160[view];
          unknown160[view] = nullptr;
        }
        m_drPixlMan->delViewInfo(view);
        m_drShdMan->delViewInfo(view);
        unknown5b8->unknown38 = 0;
        unknown1c94--;
      }
    }
    unknown5b8 = unknown440;
    unknown378[s_nDblIdx] = 0;
  }
  if (unknown438[s_nDblIdx] != 0) {
    s32 buffer = s_nDblIdx;
    for (int i = 0; i < 4; i++) {
      if (unknown438[buffer] & (1 << i)) {
        m_drPixlMan->setMovieTexture(i, unknown3b8[buffer][i].unknown00, unknown3b8[buffer][i].unknown08);
      }
    }
    unknown438[buffer] = 0;
  }
  unknown1cb0[0] = 1.0f;
  unknown1cb0[1] = 1.0f;
  bool isScale = false;
  for (int i = 1; i < 4; i++) {
    if ((unknown440[i].unknown38 & 3) == 3) {
      unknown1cb0[0] = *unknown440[i].unknown08;
      unknown1cb0[1] = *unknown440[i].unknown10;
      isScale = true;
    }
  }
  if (isScale) {
    unknown440[0].unknown38 |= 4;
  } else {
    unknown440[0].unknown38 &= ~4;
  }
  m_drAPCache->begin();
  for (int i = 0; i < 4; i++) {
    if (!(unknown440[i].unknown38 & 1)) {
      continue;
    }
    unknown5b8 = &unknown440[i];
    unknown1c98 = i;
    unknown072(i);
    m_drGlobalIBLMan = unknown160[i];
    m_drPixlMan->setupCate(i);
    m_drMdlMan->setupCate(i);
    bool isReset = false;
    bool isOfsReset = false;
    if (unknown1c98 == 0) {
      if (unknown5b8->unknown38 & 4) {
        if (!(unknown5b8->unknown38 & 8) || unknown1cb0[0] != unknown1cb8[0] || unknown1cb0[1] != unknown1cb8[1]) {
          unknown5b8->unknown38 |= 8;
          isReset = true;
        }
        unknown1cb8[0] = unknown1cb0[0];
        unknown1cb8[1] = unknown1cb0[1];
        isOfsReset = isReset;
      } else {
        if (unknown5b8->unknown38 & 8) {
          unknown5b8->unknown38 &= ~8;
          isReset = true;
        }
        unknown1cb8[0] = 1.0f;
        unknown1cb8[1] = 1.0f;
      }
    }
    if (!(unknown5b8->unknown38 & 4)) {
      bool isChange = isReset | unknown120[unknown1c98]->isReductionBuffer(m_drCalcGpuCost, true, unknown5b8->unknown28, unknown5b8->unknown2c);
      if (isReset) {
        unknown120[unknown1c98]->restartReduction(3);
      }
      if (isChange) {
        unknown5b8->unknown20 = unknown5b8->unknown28;
        unknown5b8->unknown24 = unknown5b8->unknown2c;
        unknown5b8->unknown18 = unknown5b8->unknown28;
        unknown5b8->unknown1c = unknown5b8->unknown2c;
        unknown120[unknown1c98]->calcReductionBuffer(unknown5b8->unknown18, unknown5b8->unknown1c);
        unknown5b8->unknown30 = unknown5b8->unknown18 * unknown5b8->unknown1c;
        m_drPixlMan->resetColorBuff(isOfsReset);
        if (unknown120[unknown1c98]->unknownfe4 == 1 || unknown120[unknown1c98]->unknownfe4 == 3) {
          m_drShdMan->resetColorBuff(unknown1c98);
        }
      }
      if (isReset) {
        unknown120[unknown1c98]->unknownfe4 = 0;
      }
    } else {
      unknown120[unknown1c98]->calcOfsRenderCheck(unknown1cb8[0], unknown1cb8[1]);
      if (isReset) {
        f32 width = unknown5b8->unknown18;
        f32 height = unknown5b8->unknown1c * unknown1cb8[1];
        width *= unknown1cb8[0];
        unknown5b8->unknown18 = width;
        unknown5b8->unknown1c = height;
        unknown5b8->unknown20 = unknown5b8->unknown18;
        unknown5b8->unknown24 = unknown5b8->unknown1c;
        unknown5b8->unknown30 = unknown5b8->unknown18 * unknown5b8->unknown1c;
        unknown120[unknown1c98]->restartReduction(3);
        m_drPixlMan->resetColorBuff(isOfsReset);
        m_drShdMan->resetColorBuff(unknown1c98);
        unknown120[unknown1c98]->unknownfe4 = 0;
      }
    }
    m_drPixlMan->displayUpdate();
  }
}

void DrMan::debugUpdate() {
  int type = 0;
  while (!unknown1dac[type]) {
    type++;
    if (type == 14) {
      return;
    }
  }
  unknown1dbc++;
  if (unknown1dbc == 2) {
    switch (type) {
    case 0:
    case 3: {
      DrShdLgtMan *lgtMan = m_drShdMan->m_drShdLgtMan;
      DrShdDataList *dataList = m_drShdMan->m_drShdDataList;
      lgtMan->releaseLightShader();
      dataList->releaseShader();
      dataList->reloadShader(0);
      lgtMan->reloadShader(0);
      break;
    }
    case 6:
      m_drIniSys->reloadToonGradTexture();
      break;
    case 7:
      m_drIniSys->reloadToonRimTexture();
      break;
    case 8:
      m_drIniSys->reloadVolumeTexture();
      break;
    case 10:
      m_drIniSys->reloadIBLEnvTexture();
      break;
    case 11:
      m_drIniSys->reloadMirrorBallModel();
      break;
    case 12:
      m_drIniSys->reloadRainDropTexture();
      break;
    case 13:
      m_drIniSys->reloadFlagWaveTexture();
      break;
    }
  }
  if (unknown1dbc > 2) {
    unknown1dac[type] = false;
    unknown1dbc = 0;
  }
}

void DrMan::end() {
  if (unknown1e00 != nullptr) {
    unknown1e00->end();
  }
  for (int i = 0; i < unknown658; i++) {
    unknown5d8[i]->end();
  }
  endSetup();
}

void DrMan::endSetup() {
  unknown1d8d = unknown1d8c;
  unknown5b8 = unknown440;
  m_drCalcMan = unknowna0[0];
  unknown1c98 = 0;
  unknown588 = unknownc0[0];
  m_drFogMan = unknowne0[0];
  m_drEnvironmentMan = unknown100[0];
  m_drPixlMan->setupCate(0);
  m_drMdlMan->setupCate(0);
  m_drShdMan->setupCate(0);
}

void DrMan::applyView(int view) {
  unknown5b8 = &unknown440[view];
  unknown1c98 = view;
  m_iDrDrawWorkInfo[view].unknown560 = view;
  m_iDrDrawWorkInfo[view].unknown568 = unknown1d62;
  m_drResFilterData->unknown100 = view;
  unknown072(view);
  m_drGlobalIBLMan = unknown160[view];
  m_drMdlMan->setupCate(view);
  m_drShdMan->setupCate(view);
  m_drPixlMan->setupCate(view);
  m_drAPCache->begin();
  m_drPixlMan->updateShadowDisplayList();
  m_drCalcMan->begin();
  unknown588->stockBegin();
  unknown588->update();
  m_drFogMan->update();
  m_drEnvironmentMan->update();
  m_drResFilterData->update(view);
  m_drIBLMan->update();
  m_drGlobalIBLMan->update();
  m_drShdMan->beforeUpdateCate(view);
  m_drFogMan->calcTbl();
  m_drPixlMan->beforUpdate(view);
  for (int i = 0; i < unknown658; i++) {
    unknown5d8[i]->apply(&m_iDrDrawWorkInfo[unknown1c98]);
  }
  m_drMdlMan->apply();
  unknown588->stockEnd();
  m_drShdMan->updateCate(view);
  m_drPixlMan->afterUpdate(view);
  m_drCalcMan->end();
}

void DrMan::render(int loop) {
  if (unknown1dbc != 0) {
    return;
  }
  m_drPixlTileParm->begin(DrPixlTileParm::TILE_TYPE_UNKNOWN_0);
  for (int view = 3; view >= 0; view--) {
    if ((unknown440[view].unknown38 & 3) == 1) {
      renderView(view);
    }
  }
  for (int view = 3; view >= 0; view--) {
    if ((unknown440[view].unknown38 & 3) == 3) {
      renderView(view);
    }
  }
  unknown120[unknown1c98]->resetWeatherFrame();
  m_drPixlMan->setMainRenderTarget();
  m_drPixlTileParm->end(DrPixlTileParm::TILE_TYPE_UNKNOWN_0);
}

} // namespace ml

// The game compiles DrMdlObj::setDblBuffAlpha and DrMdlObj::setClipBoxMode in this unit (0x7ce29c and 0x7ce2b8 follow createInstantMdl, which inlines them).
#include "dr_mdl_obj.cpp"
// The game compiles DrMdoGrpObj in this unit too (0x7cf5e4 follows DrMdlObj::OnCloseAttriMenu): its create functions inline DrMan::getCriticalSection.
#include "dr_mdo_grp_obj.cpp"
