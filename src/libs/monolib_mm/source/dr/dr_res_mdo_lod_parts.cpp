#include "dr/dr_res_mdo_lod_parts.h"

#include <math.h>

#include "dr/dr_man.h"
#include "mm_math/mm_mat44.h"

namespace ml {

f32 DrResMdoLodParts::PIXEL_RATIO[4] = {0.04f, 0.007f, 0.003f, 0.001f};

DrResMdoLodParts::DrResMdoLodParts() : unknown00(0.0f, 0.0f, 0.0f), unknown10(1.0f), unknown14(0), m_mdsMdlLodData(nullptr) {}

bool DrResMdoLodParts::update(int &count, DrResMdlLodArg &arg) {
  u32 flags = unknown14;
  bool result = false;
  bool isFadeIn;
  if (flags & 2) {
    isFadeIn = (flags & 4) != 0;
  } else if (flags & 0x20) {
    isFadeIn = true;
    if (!(flags & 1)) {
      unknown14 = flags | 6;
      result = true;
    }
  } else {
    isFadeIn = false;
    if (flags & 1) {
      unknown14 = flags | 0xa;
      result = true;
    }
  }
  if (isFadeIn) {
    if (arg.unknown10) {
      unknown10 = 1.0f;
    } else {
      unknown10 += DrMan::get()->unknown1c8c * 0.1f;
      if (unknown10 > 1.0f) {
        unknown10 = 1.0f;
      }
    }
  } else if (arg.unknown10) {
    unknown10 = 0.0f;
  } else {
    unknown10 += DrMan::get()->unknown1c8c * -0.1f;
    if (unknown10 < 0.0f) {
      unknown10 = 0.0f;
    }
  }
  flags = unknown14;
  if (arg.unknown10 || ((flags & 2) && (unknown10 <= 0.0f || unknown10 >= 1.0f))) {
    unknown14 = flags & ~0xe;
    result = true;
    flags = unknown14;
  } else if (flags & 2) {
    count++;
    flags = unknown14;
  }
  unknown14 = unknown10 > 0.0f ? (flags & ~1u) | 1 : (flags & ~1u);
  return result;
}

void DrResMdoLodParts::setup(const MdsMdlLodData *lodData) { m_mdsMdlLodData = lodData; }

void DrResMdoLodParts::calcPixel(const DrResMdlLodArg &arg, bool &isDisp) {
  u32 flags = unknown14;
  unknown14 &= ~0x30;
  if ((flags & 2) != 0 && !arg.unknown10) {
    if ((flags & 4) != 0) {
      isDisp = true;
      unknown14 |= 0x20;
    }
    return;
  }
  if (arg.unknown10) {
    if ((unknown14 & 2) != 0) {
      if ((unknown14 & 4) != 0) {
        unknown10 = 1.0f;
      } else {
        unknown10 = 0.0f;
      }
    }
    unknown14 &= ~0xe;
  }
  if (!isDisp && arg.unknown18 >= m_mdsMdlLodData->unknown10) {
    isDisp = true;
    unknown14 |= 0x20;
  }
}

void DrResMdoLodParts::calcAutoPixel(const DrResMdlLodArg &arg, bool &isDisp) {
  u32 flags = unknown14;
  unknown14 &= ~0x30;
  if ((flags & 2) != 0 && !arg.unknown10) {
    if ((flags & 4) != 0) {
      isDisp = true;
      unknown14 |= 0x20;
    }
    return;
  }
  if (arg.unknown10) {
    if ((unknown14 & 2) != 0) {
      if ((unknown14 & 4) != 0) {
        unknown10 = 1.0f;
      } else {
        unknown10 = 0.0f;
      }
    }
    unknown14 &= ~0xe;
  }
  if (!isDisp && arg.unknown18 >= PIXEL_RATIO[m_mdsMdlLodData->unknown15]) {
    isDisp = true;
    unknown14 |= 0x20;
  }
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a
// symbol. Role: the flag logic that calcPixel and calcAutoPixel hold written out (with the second test on the flag word read at the head, not on the member again): the
// early return of a locked lod, the ratio reset when the arg requests one. User: DrResMdoLodParts::calcPos (0x710086e66c). The same block written out in calcPos gives the
// same 85 instructions, but a repeat is accepted only when the helper provably does not match (P4, ruling 8), so the helper stays. The helper form was measured on the two
// siblings too (31 and 34 instructions, one branch target differs): they keep their own block.
static bool updateLodFlags(u32 flags, u32 &state, f32 &ratio, const DrResMdlLodArg &arg, bool &isDisp) {
  if ((flags & 2) != 0 && !arg.unknown10) {
    if ((flags & 4) != 0) {
      isDisp = true;
      state |= 0x20;
    }
    return true;
  }
  if (arg.unknown10) {
    if ((flags & 2) != 0) {
      if ((flags & 4) != 0) {
        ratio = 1.0f;
      } else {
        ratio = 0.0f;
      }
    }
    state &= ~0xe;
  }
  return false;
}

// 0x710086e66c. calcPixel's flag logic, with the lod position moved by the arg matrix first and a distance test instead of the pixel size.
// The position is stored z, y, x: written x, y, z (or as one Vec3 copy) the game's `str x; ...; stp y, z` becomes `stp x, y; str z` (3 rows).
void DrResMdoLodParts::calcPos(const DrResMdlLodArg &arg, bool &isDisp) {
  u32 flags = unknown14;
  unknown14 &= ~0x30;
  mm::Vec3 pos = arg.unknown08->unknown023(m_mdsMdlLodData->position);
  unknown00.z = pos.z;
  unknown00.y = pos.y;
  unknown00.x = pos.x;
  if (updateLodFlags(flags, unknown14, unknown10, arg, isDisp)) {
    return;
  }
  if (!isDisp) {
    mm::Vec3 diff = unknown00 - *arg.unknown00;
    if (sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) <= m_mdsMdlLodData->unknown10) {
      isDisp = true;
      unknown14 |= 0x20;
    }
  }
}

} // namespace ml

// The game builds these files in one unit with this one, in this order (0x710086e64c to 0x710088f99c): DrResEtcParams::getParams (0x710086e558) sits before this file's block, its other functions
// after DrResMdoAlpTbl's. The seam work files (dr_res_mdo_seam_wrk_base.cpp and the files it includes) inline functions of the files before them: DrResMdoPos::release (0x7100872660),
// DrResMdoSeamParmRead::setStockTexList, DrResMdoPntAlphaMan::setup and DrResMdoAlpTbl::updateInstace.
// clang-format off
#include "dr_res_mdo_lod_grp.cpp"
#include "dr_res_mdo_lod_obj.cpp"
#include "dr_res_mdo_alp_tbl.cpp"
#include "dr_res_etc_params.cpp"
#include "dr_res_mdo_mat.cpp"
#include "dr_res_mdo_shd_obj.cpp"
#include "dr_res_mdo_morp_obj.cpp"
#include "dr_res_mdo_pnt_alpha.cpp"
#include "dr_res_mdo_pos.cpp"
#include "dr_res_mdo_inst_anm_obj.cpp"
#include "dr_res_mdo_inst_mdl.cpp"
#include "dr_res_mdo_seam_coli.cpp"
#include "dr_res_mdo_seam_mem_man.cpp"
#include "dr_res_mdo_seam_parm_read.cpp"
#include "dr_res_mdo_seam_read.cpp"
#include "dr_res_mdo_seam_res.cpp"
#include "dr_res_mdo_vtx_mesh_obj.cpp"
#include "dr_res_mdo_seam_wrk_base.cpp"
// The sorting objects (0x710088fa64 to 0x710088fdf4) and the use query objects (0x710088fe28 to 0x710088ff18) follow the seam work, and the deferred
// tail of the unit (DrResMdoInstPartsObj::~DrResMdoInstPartsObj and the other virtual wrappers, 0x710088ff2c and after) comes after them.
#include "dr_res_mdo_sort.cpp"
#include "dr_res_use_query_obj.cpp"
// clang-format on
