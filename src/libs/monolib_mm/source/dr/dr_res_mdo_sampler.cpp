#include "dr/dr_res_mdo_sampler.h"
#include "mtl/mem_release.h"

#include <new>

#include "dr/dr_man.h"
#include "dr/dr_pixl_mdl_sampler.h"
#include "grlib/cglib_sampler.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

namespace ml {

// Min filters by sampler setting index (1.0.0: bytes at 0x7100f65bb8); the original name is unknown.
static const u8 unknown977[4] = {2, 3, 4, 5};

DrResMdoSampler::DrResMdoSampler(const u8 *data) : unknown00(nullptr), unknown08(nullptr), unknown10(data), unknown18(1), unknown20(nullptr), unknown28(0) { setupSampler(data); }

DrResMdoSampler::~DrResMdoSampler() { samplerRelease(); }

void DrResMdoSampler::setupSampler(const u8 *data) {
  samplerRelease();
  const u32 *header = reinterpret_cast<const u32 *>(data);
  DrPixlMdlSampler *config = DrMan::get()->m_drPixlMdlSampler;
  u32 offset = header[1];
  unknown28 = header[0];
  unknown20 = mtl::MemManager::allocate(DrMan::getIns()->unknown10, unknown28 * sizeof(grlib::CGLibSampler), 4, false, "no name", 0);
  unknown30 = static_cast<grlib::CGLibSampler *>(unknown20);
  const unknown978 *entries = reinterpret_cast<const unknown978 *>(data + offset);
  for (int i = 0; i < unknown28; i++) {
    new (&unknown30[i]) grlib::CGLibSampler();
    u32 flags = entries[i].unknown00;
    if (flags & 0x80) {
      unknown30[i].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_1);
      unknown30[i].setClamp(GRL_TEX_CLAMP_UNKNOWN_0, GRL_TEX_CLAMP_UNKNOWN_0, GRL_TEX_CLAMP_UNKNOWN_0);
    } else if (flags & 0x20) {
      unknown30[i].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_1);
      unknown30[i].setClamp(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2);
    } else {
      unknown30[i].initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_1);
      GrlTexClamp clampS = GRL_TEX_CLAMP_UNKNOWN_0;
      if (!(entries[i].unknown00 & 1)) {
        clampS = (entries[i].unknown00 & 4) ? GRL_TEX_CLAMP_UNKNOWN_1 : GRL_TEX_CLAMP_UNKNOWN_2;
      }
      GrlTexClamp clampT = GRL_TEX_CLAMP_UNKNOWN_0;
      if (!(entries[i].unknown00 & 2)) {
        clampT = (entries[i].unknown00 & 8) ? GRL_TEX_CLAMP_UNKNOWN_1 : GRL_TEX_CLAMP_UNKNOWN_2;
      }
      unknown30[i].setClamp(clampS, clampT, GRL_TEX_CLAMP_UNKNOWN_2);
      if (!(entries[i].unknown00 & 0x40)) {
        if (entries[i].unknown00 & 0x10) {
          unknown30[i].setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_0, GRL_TEX_MIN_FILTER_UNKNOWN_2, GRL_TEX_ANISO_RATIO_UNKNOWN_0);
        } else {
          unknown30[i].setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_1, static_cast<GrlTexMinFilterType>(unknown977[config->unknown04]), static_cast<GrlTexTexAnisoRatio>(config->unknown00));
        }
        if (config->unknown08) {
          int level = static_cast<int>(entries[i].unknown04 * 2.001f);
          unknown30[i].setLOD(level * 0.5f);
        }
      } else {
        if (entries[i].unknown00 & 0x10) {
          unknown30[i].setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_0, GRL_TEX_MIN_FILTER_UNKNOWN_0, GRL_TEX_ANISO_RATIO_UNKNOWN_0);
        } else {
          unknown30[i].setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_1, GRL_TEX_MIN_FILTER_UNKNOWN_1, GRL_TEX_ANISO_RATIO_UNKNOWN_0);
        }
      }
    }
    unknown30[i].updateData();
  }
}

void DrResMdoSampler::setup() {
  DrPixlMdlSampler *config = DrMan::get()->m_drPixlMdlSampler;
  for (int i = 0; i < unknown28; i++) {
    if (!unknown30[i].unknown00.m_magFilter || unknown30[i].unknown00.m_minFilter < GRL_TEX_MIN_FILTER_UNKNOWN_2) {
      continue;
    }
    // Nested ifs: the game keeps both tests as branches (0x710088ec6c, 67 instructions); `!flag && lod != 0.0f` folds into a cset (66).
    bool isLodChanged = false;
    if (!config->unknown08) {
      if (unknown30[i].unknown00.unknown14 != 0.0f) {
        isLodChanged = true;
      }
    }
    u8 minFilter = unknown977[config->unknown04];
    if (minFilter != unknown30[i].unknown00.m_minFilter || config->unknown00 != unknown30[i].unknown00.m_anisoRatio || isLodChanged) {
      unknown30[i].setFilter(GRL_TEX_MAG_FILTER_UNKNOWN_1, static_cast<GrlTexMinFilterType>(minFilter), static_cast<GrlTexTexAnisoRatio>(config->unknown00));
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
    MTL_SAFE_FREE(unknown20);
  }
}

} // namespace ml
