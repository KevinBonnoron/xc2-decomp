#include "dr/dr_res_mdo_sampler.h"

#include "dr/dr_man.h"
#include "dr/dr_pixl_mdl_sampler.h"
#include "grlib/cglib_sampler.h"
#include "mtl/mem_manager.h"

namespace ml {

DrResMdoSampler::DrResMdoSampler(const u8 *data) : unknown00(nullptr), unknown08(nullptr), unknown10(data), unknown18(1), unknown20(nullptr), unknown28(0) { setupSampler(data); }

DrResMdoSampler::~DrResMdoSampler() { samplerRelease(); }

void DrResMdoSampler::setup() {
  DrPixlMdlSampler *config = DrMan::get()->m_drPixlMdlSampler;
  for (int i = 0; i < unknown28; i++) {
    if (!unknown30[i].unknown00.m_magFilter || unknown30[i].unknown00.m_minFilter < GRL_TEX_MIN_FILTER_UNKNOWN_2) {
      continue;
    }
    // Min filters by sampler setting index (1.0.0: bytes at 0x7100f65bb8); the original name is unknown.
    static const u8 minFilters[4] = {2, 3, 4, 5};
    // Nested ifs: the game keeps both tests as branches (0x710088ec6c, 67 instructions); `!flag && lod != 0.0f` folds into a cset (66).
    bool isLodChanged = false;
    if (!config->unknown08) {
      if (unknown30[i].unknown00.unknown14 != 0.0f) {
        isLodChanged = true;
      }
    }
    u8 minFilter = minFilters[config->unknown04];
    if (minFilter != unknown30[i].unknown00.m_minFilter || config->unknown00 != unknown30[i].unknown00.m_anisoRatio || isLodChanged) {
      unknown30[i].setFilter(GRL_TEX_MAG_FILTER_LINEAR, static_cast<GrlTexMinFilterType>(minFilter), static_cast<GrlTexTexAnisoRatio>(config->unknown00));
      if (!config->unknown08) {
        unknown30[i].setLOD(0.0f);
      }
      unknown30[i].updateData();
    }
  }
}

void DrResMdoSampler::samplerRelease() {
  if (unknown20 != nullptr) {
    for (int i = 0; i < unknown28; i++) {
      unknown30[i].~CGLibSampler();
    }
    if (unknown20 != nullptr) {
      mtl::MemManager::deallocate(unknown20, 0, false);
      unknown20 = nullptr;
    }
  }
}

} // namespace ml
