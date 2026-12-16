#include "gf/game/gf_game_search_obj.h"

#include <math.h>
#include <new>

#include "fw/fw_transform.h"
#include "gf/game/gf_game_obj.h"
#include "gf/game/gf_game_visible.h"
#include "gf/gf_allocator.h"
#include "gf/gf_info.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_util.h"
#include "ml/fixed_size_alloc.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/fixed_list.h" // IWYU pragma: keep

namespace gf {
class GfObj;

GfGameSearchObj::GfGameSearchObj(const GfSetupParam &) : unknown90978(0), unknown9097c(true) {}

void GfGameSearchObj::initialize(const GfSetupParam &) { unknown9097c = true; }

GfGameSearchObj::~GfGameSearchObj() {}

void GfGameSearchObj::build(const GfSetupParam &param) { new (getAllocator(ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) GfGameSearchObj(param); }

void GfGameSearchObj::destroy() {
  GfGameSearchObj *search = get();
  search->finalize();
  delete search;
}

void GfGameSearchObj::finalize() {
  for (u32 index = 0; index < 64; index++) {
    if (unknown08.unknown010(index)) {
      destroyList(unknown08.unknown007[index].unknown78);
      if (unknown08.unknown007[index].unknown78 != nullptr) {
        delete unknown08.unknown007[index].unknown78;
        unknown08.unknown007[index].unknown78 = nullptr;
      }
    }
  }
  unknown2438.clear();
  unknown9097c = false;
}

void GfGameSearchObj::destroyList(mm::mtl::FixedList<GfSearchInfo *, 256> *list) {
  if (list != nullptr) {
    for (mm::mtl::FixedList<GfSearchInfo *, 256>::iterator it = list->begin(); it != list->end(); ++it) {
      unknown2898.unknown004(*it);
    }
    list->clear();
  }
}

bool GfGameSearchObj::isInitialized() {
  GfGameSearchObj *search = get();
  if (search != nullptr) {
    return search->unknown9097c;
  }
  return false;
}

GfGameSearchObj::GFSEARCH_INFO *GfGameSearchObj::getInfo(GF_SEARCH_OBJ *searchObj) {
  GfGameSearchObj *search = get();
  if (searchObj != unknown012 && search != nullptr) {
    return &search->unknown08.unknown007[reinterpret_cast<u64>(searchObj) & 0x3f];
  }
  return nullptr;
}

mm::mtl::FixedList<GfSearchInfo *, 256> *GfGameSearchObj::getObj(GF_SEARCH_OBJ *searchObj) {
  GFSEARCH_INFO *infos = get()->unknown08.unknown007;
  return infos[reinterpret_cast<u64>(searchObj) & 0x3f].unknown78;
}

void GfGameSearchObj::setEnable(GF_SEARCH_OBJ *searchObj, bool isEnable) {
  GfGameSearchObj *search = get();
  if (searchObj != unknown012 && search != nullptr) {
    if (isEnable) {
      search->unknown08.unknown007[reinterpret_cast<u64>(searchObj) & 0x3f].unknown80 &= ~1;
    } else {
      search->unknown08.unknown007[reinterpret_cast<u64>(searchObj) & 0x3f].unknown80 |= 1;
    }
  }
}

bool GfGameSearchObj::isEnable(GF_SEARCH_OBJ *searchObj) {
  GfGameSearchObj *search = get();
  if (searchObj != unknown012 && search != nullptr) {
    return (search->unknown08.unknown007[reinterpret_cast<u64>(searchObj) & 0x3f].unknown80 & 1) == 0;
  }
  return false;
}

u64 GfGameSearchObj::createHandle(u32 index) {
  u32 serial = unknown90978;
  unknown90978 = serial + 1;
  if (serial >= 0x3ffffff) {
    serial++;
    unknown90978 = serial + 1;
  }
  return (index & 0x3f) | (serial << 6);
}

GF_SEARCH_OBJ *GfGameSearchObj::createObj(const GfSearchParam &param) {
  GfGameSearchObj *search = get();
  GF_SEARCH_OBJ *searchObj = unknown012;
  if (search != nullptr) {
    u32 index = 0;
    GFSEARCH_INFO *info = new (search->unknown08.unknown003(&index)) GFSEARCH_INFO;
    searchObj = reinterpret_cast<GF_SEARCH_OBJ *>(search->createHandle(index));
    info->m_GF_SEARCH_OBJ = searchObj;
    info->m_searchParam = param;
    info->unknown78 = new (getAllocator(ALLOCATOR_UNKNOWN_0), __FILE__, __LINE__, 8) mm::mtl::FixedList<GfSearchInfo *, 256>;
    search->unknown2438.push_back(searchObj);
  }
  return searchObj;
}

void GfGameSearchObj::destroyObj(GF_SEARCH_OBJ *searchObj) {
  GfGameSearchObj *search = get();
  if (search != nullptr) {
    u32 index = reinterpret_cast<u64>(searchObj) & 0x3f;
    GFSEARCH_INFO *info = &search->unknown08.unknown007[index];
    search->destroyList(info->unknown78);
    if (info->unknown78 != nullptr) {
      delete info->unknown78;
      info->unknown78 = nullptr;
    }
    info->~GFSEARCH_INFO();
    search->unknown08.unknown011(index);
    mm::mtl::FixedList<GF_SEARCH_OBJ *, 64>::iterator it = mm::mtl::find(search->unknown2438.begin(), search->unknown2438.end(), searchObj);
    if (it != search->unknown2438.end()) {
      search->unknown2438.erase(it);
    }
  }
}

void GfGameSearchObj::updateObj(GF_SEARCH_OBJ *searchObj) {
  GfGameObj *gameObj = GfGameObj::get();
  mm::mtl::FixedList<f32, 256> distances;
  GFSEARCH_INFO *info = &unknown08.unknown007[reinterpret_cast<u64>(searchObj) & 0x3f];
  destroyList(info->unknown78);
  if (info->unknown80 & 1) {
    return;
  }
  GfSearchParam &param = info->m_searchParam;
  if (param.unknown48.get() != nullptr) {
    param.unknown10 = param.unknown48->unknown40.unknown00;
    param.unknown20 = param.unknown48->unknown40.unknown10;
  }
  GfSearchCache::POS eye;
  eye.m_GF_OBJ_HANDLE = param.unknown40;
  eye.unknown10 = param.unknown3c;
  if (param.unknown40 == unknown020) {
    eye.unknown00 = &param.unknown10;
    eye.unknown08 = &param.unknown20;
  } else {
    GfObj *obj = GfObjUtil::getObj(param.unknown40);
    if (obj == nullptr) {
      return;
    }
    GfObjAcc acc(obj);
    eye.unknown00 = &acc.getWorldTransformNoSync().unknown00;
    eye.unknown08 = &acc.getWorldTransformNoSync().unknown10;
  }
  for (u32 type = 3; type != 10; type++) {
    if (!((1 << type) & param.unknown04)) {
      continue;
    }
    mm::mtl::FixedList<GF_OBJ_HANDLE *, GAME_UNKNOWN_1024> *list = gameObj->getListType(type, unknown020);
    if (list->size() == 0) {
      continue;
    }
    int count = m_searchCache.unknown82000[type - 3];
    if (count < 0) {
      u32 n = 0;
      for (mm::mtl::FixedList<GF_OBJ_HANDLE *, GAME_UNKNOWN_1024>::iterator it = list->begin(); it != list->end(); ++it) {
        if (param.unknown60 != *it) {
          GfObjAcc acc(*it);
          GfSearchCache::POS &pos = m_searchCache.unknown00[type - 3][n];
          pos.unknown00 = &acc.getWorldTransform().unknown00;
          pos.unknown08 = &acc.getWorldTransform().unknown10;
          pos.unknown10 = param.unknown3c;
          pos.m_GF_OBJ_HANDLE = *it;
          pos.unknown20 = getForwardAng(*pos.unknown00);
          n++;
        }
      }
      m_searchCache.unknown82000[type - 3] = n;
      count = n;
    }
    GfSearchCache::POS *entry = m_searchCache.unknown00[type - 3];
    for (u32 i = 0; i < count; i++, entry++) {
      GfSearchCache::POS &pos = *entry;
      SearchResult result;
      if (calcVisible(result, info, pos, eye) && info->unknown78->size() < 256) {
        GfSearchInfo *found = unknown2898.unknown003();
        found->m_GF_OBJ_HANDLE = pos.m_GF_OBJ_HANDLE;
        found->unknown10 = result.unknown10;
        found->unknown20 = sqrtf(result.unknown10.x * result.unknown10.x + result.unknown10.y * result.unknown10.y + result.unknown10.z * result.unknown10.z);
        found->unknown28 = pos.unknown20;
        if (result.unknown05) {
          found->unknown2c_0 = 1;
        } else {
          found->unknown2c_0 = 0;
        }
        if (result.unknown08 == result.unknown00) {
          result.unknown08 = getForwardAng(*pos.unknown00, *eye.unknown00, *eye.unknown08);
        }
        found->unknown24 = result.unknown08;
        mm::mtl::FixedList<GfSearchInfo *, 256>::iterator it = info->unknown78->begin();
        mm::mtl::FixedList<f32, 256>::iterator dit = distances.begin();
        bool isInserted = false;
        for (; it != info->unknown78->end(); ++it, ++dit) {
          if (found->unknown20 < *dit) {
            info->unknown78->insert(it, found);
            distances.insert(dit, found->unknown20);
            isInserted = true;
            break;
          }
        }
        if (!isInserted) {
          info->unknown78->push_back(found);
          distances.push_back(found->unknown20);
        }
      }
    }
  }
}

bool GfGameSearchObj::calcVisible(SearchResult &result, const GFSEARCH_INFO *info, const GfSearchCache::POS &pos, const GfSearchCache::POS &eye) {
  const GfSearchParam &param = info->m_searchParam;
  // The two positions are read through references: written through pos.unknown00 and eye.unknown00 at each component the function has 102 instructions, and
  // `result.unknown10 = *pos.unknown00 - *eye.unknown00` has 95 (measured; the game has 98).
  const mm::Vec3 &position = *pos.unknown00;
  const mm::Vec3 &eyePosition = *eye.unknown00;
  result.unknown10.x = position.x - eyePosition.x;
  result.unknown10.y = position.y - eyePosition.y;
  result.unknown10.z = position.z - eyePosition.z;
  bool isVisible = GfGameVisible::isVisible(pos.m_GF_OBJ_HANDLE);
  result.unknown05 = isVisible;
  // The four condition blocks (visibility, horizontal radius, height range, forward angle) repeat the same decision, as the game's code does (ruling 8): a failed
  // condition returns false when every condition must hold (unknown50), a passed one returns true when one is enough. Measured against the game's 98 instructions:
  // `if (condition != unknown50) { return condition; }` for each test gives 85, and a helper returning false, true or "go on" gives 103.
  if (param.unknown00 & 8) {
    if (!isVisible) {
      if (param.unknown50) {
        return false;
      }
    } else if (!param.unknown50) {
      return true;
    }
  }
  if (param.unknown00 & 1) {
    // The squared radius is computed before the horizontal distance: written inside the compare the first difference is at 0x710033cd14 (the load of
    // the radius goes to s0 instead of s1).
    f32 radiusSquared = param.unknown3c * param.unknown3c;
    if (result.unknown10.x * result.unknown10.x + result.unknown10.z * result.unknown10.z >= radiusSquared) {
      if (param.unknown50) {
        return false;
      }
    } else if (!param.unknown50) {
      return true;
    }
  }
  if (param.unknown00 & 2) {
    if (result.unknown10.y > param.unknown30 || result.unknown10.y < -param.unknown34) {
      if (param.unknown50) {
        return false;
      }
    } else if (!param.unknown50) {
      return true;
    }
  }
  if (param.unknown00 & 4) {
    result.unknown08 = getForwardAng(*pos.unknown00, *eye.unknown00, *eye.unknown08);
    if (fabsf(result.unknown08) > param.unknown38) {
      if (param.unknown50) {
        return false;
      }
    } else if (!param.unknown50) {
      return true;
    }
  }
  if (param.unknown00 & 8) {
    return GfGameVisible::isVisible(pos.m_GF_OBJ_HANDLE);
  }
  return param.unknown50;
}

f32 GfGameSearchObj::getForwardAng(const mm::Vec3 &position, const mm::Vec3 &eye, const mm::Quat &rotation) {
  mm::Quat inverse = mm::Quat::unknown002(rotation);
  mm::Vec3 local = inverse.rotate(position - eye);
  if (fabsf(local.x) <= 0.000001f && fabsf(local.z) <= 0.000001f) {
    return 0.0f;
  }
  mm::Vec3 direction(local.x, 0.0f, local.z);
  direction.unknown001();
  f32 cosine = direction.unknown005(mm::Vec3::unitZ);
  mm::clampRef(cosine, -1.0f, 1.0f);
  f32 angle = mm::acos(cosine) * mm::RAD_TO_DEG;
  f32 negated = -angle;
  return direction.x < 0.0f ? negated : angle;
}

f32 GfGameSearchObj::getForwardAng(const mm::Vec3 &position) {
  const mm::Mat44 &view = GfInfo::m_viewMat;
  f32 x = position.x * view.rows[0][0] + position.y * view.rows[1][0] + position.z * view.rows[2][0] + view.rows[3][0];
  f32 z = position.x * view.rows[0][2] + position.y * view.rows[1][2] + position.z * view.rows[2][2] + view.rows[3][2];
  if (fabsf(x) <= 0.000001f && fabsf(z) <= 0.000001f) {
    return 0.0f;
  }
  mm::Vec3 direction(x, 0.0f, z);
  direction.unknown001();
  // The angle is measured against the backward axis: the game multiplies each component of the direction by the negated unitZ (fnmul for y, then fmul and fsub for x
  // and z, 0x710033d1d4..). Written as `-direction.y * unitZ.y - direction.x * unitZ.x - direction.z * unitZ.z` the same instructions come out with the three phi
  // registers of the direction in the other order (17 differing lines); the dot product with the negated axis as one temporary vector is the game's form.
  f32 cosine = direction.unknown005(mm::Vec3(-mm::Vec3::unitZ.x, -mm::Vec3::unitZ.y, -mm::Vec3::unitZ.z));
  mm::clampRef(cosine, -1.0f, 1.0f);
  f32 angle = mm::acos(cosine) * mm::RAD_TO_DEG;
  f32 negated = -angle;
  return direction.x > 0.0f ? negated : angle;
}

void GfGameSearchObj::update(const fw::UpdateInfo &) {
  GfGameSearchObj *search = get();
  search->m_searchCache.unknown001();
  for (mm::mtl::FixedList<GF_SEARCH_OBJ *, 64>::iterator it = search->unknown2438.begin(); it != search->unknown2438.end(); ++it) {
    search->updateObj(*it);
  }
}

} // namespace gf

template class ml::fixed_size_alloc_inside<gf::GfGameSearchObj::GFSEARCH_INFO, 64>;
template class ml::fixed_size_alloc_inside<gf::GfSearchInfo, 1024>;
template mm::mtl::PtrSingleton<gf::GfGameSearchObj>::~PtrSingleton();
template mm::mtl::FixedList<gf::GF_SEARCH_OBJ *, 64>::iterator mm::mtl::FixedList<gf::GF_SEARCH_OBJ *, 64>::erase(mm::mtl::FixedList<gf::GF_SEARCH_OBJ *, 64>::iterator);
