#include "framework/effect/effect_manager.h"

#include <math.h>
#include <string.h>

#include "dr/dr_creator.h"
#include "dr/dr_light_man.h"
#include "dr/dr_light_obj.h"
#include "dr/dr_man.h"
#include "dr/dr_mdl_base.h"
#include "dr/dr_mdl_obj.h"
#include "dr/dr_mdo_grp_obj.h"
#include "eflib/effect_send_param.h"
#include "eflib/effect_system_manager.h"
#include "framework/effect/effect_caster.h"
#include "framework/effect/effect_data.h"
#include "framework/effect/effect_lod_manager.h"
#include "framework/effect/effect_pack.h"
#include "framework/effect/effect_point.h"
#include "framework/effect/volume_fade_params.h"
#include "framework/framework.h"
#include "framework/memory/framework_memory.h"
#include "fw/fw_render_resource.h"
#include "grlib/cglib_tex_swizzle.h"
#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "ml/dev_file_th.h"
#include "ml/dev_graph.h"
#include "ml/ml_mem.h"
#include "ml/scn.h"
#include "mm_math/mm_col3.h"
#include "mm_math/mm_col4.h"
#include "mm_math/mm_mat44.h"
#include "mm_math/mm_vec3.h"
#include "mm_math/mm_vec3_na.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/reference_object.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "scn/scn_obj_acc.h"
#include "scn/scn_render_dr_sys.h"

namespace ml {
class IDrDrawWorkInfo;
} // namespace ml

namespace ptlib {
struct DrDrawWorkInfoEF;
} // namespace ptlib

namespace fw {

namespace {

// Inferred role: color parameter handed over by the effect system; original name unknown.
struct unknown001 {
  mm::Col3 unknown00; // Inferred role: ace color; original member name unknown.
  f32 unknown0c;      // Inferred role: ace value 0; original member name unknown.
  f32 unknown10;      // Inferred role: ace value 1; original member name unknown.
  f32 unknown14;      // Inferred role: ace value 2; original member name unknown.
  f32 unknown18;      // Inferred role: view num; original member name unknown.
  f32 unknown1c;      // Inferred role: display threshold; original member name unknown.
};

// Inferred role: light parameter handed over by the effect system; original name unknown.
struct unknown007 {
  f32 unknown00;      // Inferred role: color intensity, ignored when -1.0 or less; original member name unknown.
  f32 unknown04;      // Inferred role: size, ignored when -1.0 or less; original member name unknown.
  mm::Col3 unknown08; // Inferred role: color; original member name unknown.
  f32 unknown14;      // Inferred role: spot angle; original member name unknown.
  f32 unknown18;      // Inferred role: spot value; original member name unknown.
  f32 unknown1c;      // Inferred role: spot value; original member name unknown.
  f32 unknown20;      // Inferred role: subtract threshold; original member name unknown.
};

static_assert(offsetof(unknown007, unknown08) == 0x08, "");
static_assert(offsetof(unknown007, unknown14) == 0x14, "");
static_assert(offsetof(unknown007, unknown20) == 0x20, "");

} // namespace

void EffectManager::addForce(const AddForceParam *param) {
  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->unknown10.push_back(*param);
  }
}

bool EffectManager::s_bDispCost = false;
bool EffectManager::s_bEFP = false;

EffectManager::EffectManager(mm::mtl::IAllocator *allocator, u32 count, ml::Scn *scn)
    : unknown38(allocator), unknown40(scn), unknown348(nullptr), unknown350(nullptr), unknown358(1.0f), unknown35c(false), unknown75c(0), unknown27c0(0), unknown2fd0(0), unknown2fd4(false),
      unknown2fd8(0), unknown2fd9(0) {
  s_bEFP = false;
  s_bDispCost = false;
  unknown2fd6 = false;
  unknown2fd7 = true;
  mtl::ALLOC_HANDLE product = ml::MlMem::getProductMem();
  unknown28 = mtl::MemManager::create(product, 0x6002000, "EffTopMEM", false, mtl::ALLOCATOR_TYPE_UNKNOWN_1, 0x1000);
  unknown2c = mtl::MemManager::create(unknown28, 0x1ffe000, "EffSysMEM", true, mtl::ALLOCATOR_TYPE_UNKNOWN_1, 0x1000);
  unknown30 = mtl::MemManager::create(unknown28, 0x4000000, "EffResMEM", true, mtl::ALLOCATOR_TYPE_UNKNOWN_2, 0x1000);
  ml::DevGraph::setMemPoolMemHandle(unknown30);
  unknown40->unknown38->setCallBack(this);
  unknown348 = new (unknown2c) PackMap(PackMap::allocator_type(unknown2c));
  unknown350 = new (unknown2c) DataMap(DataMap::allocator_type(unknown2c));
  unknown348->reserve(count);
  unknown350->reserve(count);
  unknown27c0 = 0;
  memcpy(unknown760, &mm::Mat44::identity, sizeof(unknown760));
  ml::Scn::get()->addRenderCB(this, ml::SCNPRIO_CB_UNKNOWN_13, false, false);
  for (u32 i = 0; i < LAYER_MAX; i++) {
    m_volumeFadeParam[i] = nullptr;
  }
  for (u32 i = 0; i < unknown002; i++) {
    unknown353e0[i].unknown459 = 0;
    unknown353e0[i].unknown10 = mm::Vec3::zero;
    unknown353e0[i].unknown20 = mm::Vec3::zero;
  }
  for (u32 i = 0; i < unknown002; i++) {
    unknown37958[i] = 1.0f;
  }
  // __LINE__ must be 119 as in the original file: it is the line argument of operator new.
#line 119
  new (allocator, 16, __FILE__, __LINE__) EffectLodManager;
}

// 1.0.0: 0x710016c574. The five resource lists (unknown1fb8, unknown27c8, unknownfa8, unknown7a0, unknown17b0) are released by the same loop here, in finalize and,
// for unknown1fb8, in es_clearall (ruling 8). Measured: a file-local helper taking the list is not inlined, with or without `inline` (cost 610 against the threshold
// of 275, or 325 with `inline`), and the destructor then has 244 instructions against the game's 715 (first difference at the frame size, 0x710016c574), so the
// loop is written out. The explicit null tests around the two maps matter: with a plain `delete unknown348; unknown348 = nullptr;` the function has the game's 715
// instructions but the first difference is at 0x710016cdac (a branch target one instruction off).
EffectManager::~EffectManager() {
  for (size_t i = 0; i < unknown37760.size(); i++) {
    if (*unknown37760.at(i) != nullptr) {
      delete *unknown37760.at(i);
    }
  }
  unknown37760.clear();
  for (u32 i = 0; i < unknown1fb8.size(); i++) {
    if (unknown1fb8[i].unknown08 != nullptr) {
      unknown1fb8[i].unknown08->release();
      unknown1fb8[i].unknown08 = nullptr;
    }
    if (unknown1fb8[i].unknown00 != nullptr) {
      unknown1fb8[i].unknown00->release();
      unknown1fb8[i].unknown00 = nullptr;
    }
  }
  unknown1fb8.clear();
  for (u32 i = 0; i < unknown27c8.size(); i++) {
    if (unknown27c8[i].unknown08 != nullptr) {
      unknown27c8[i].unknown08->release();
      unknown27c8[i].unknown08 = nullptr;
    }
    if (unknown27c8[i].unknown00 != nullptr) {
      unknown27c8[i].unknown00->release();
      unknown27c8[i].unknown00 = nullptr;
    }
  }
  unknown27c8.clear();
  for (u32 i = 0; i < unknownfa8.size(); i++) {
    if (unknownfa8[i].unknown08 != nullptr) {
      unknownfa8[i].unknown08->release();
      unknownfa8[i].unknown08 = nullptr;
    }
    if (unknownfa8[i].unknown00 != nullptr) {
      unknownfa8[i].unknown00->release();
      unknownfa8[i].unknown00 = nullptr;
    }
  }
  unknownfa8.clear();
  for (u32 i = 0; i < unknown7a0.size(); i++) {
    if (unknown7a0[i].unknown08 != nullptr) {
      unknown7a0[i].unknown08->release();
      unknown7a0[i].unknown08 = nullptr;
    }
    if (unknown7a0[i].unknown00 != nullptr) {
      unknown7a0[i].unknown00->release();
      unknown7a0[i].unknown00 = nullptr;
    }
  }
  unknown7a0.clear();
  for (u32 i = 0; i < unknown17b0.size(); i++) {
    if (unknown17b0[i].unknown08 != nullptr) {
      unknown17b0[i].unknown08->release();
      unknown17b0[i].unknown08 = nullptr;
    }
    if (unknown17b0[i].unknown00 != nullptr) {
      unknown17b0[i].unknown00->release();
      unknown17b0[i].unknown00 = nullptr;
    }
  }
  unknown17b0.clear();
  if (unknown348 != nullptr) {
    delete unknown348;
    unknown348 = nullptr;
  }
  if (unknown350 != nullptr) {
    delete unknown350;
    unknown350 = nullptr;
  }
  delete EffectLodManager::get();
  unknown40->unknown38->releaseCallBack(this);
  if (unknown30.isValid()) {
    ml::DevGraph::releaseMemPoolMemHandle(unknown30);
  }
  if (unknown30.isValid()) {
    mtl::MemManager::erase(unknown30);
    unknown30 = mtl::ALLOC_HANDLE();
  }
  if (unknown2c.isValid()) {
    mtl::MemManager::erase(unknown2c);
    unknown2c = mtl::ALLOC_HANDLE();
  }
  if (unknown28.isValid()) {
    mtl::MemManager::erase(unknown28);
    unknown28 = mtl::ALLOC_HANDLE();
  }
  ml::Scn::removeRenderCB(this);
  for (u32 i = 0; i < unknown002; i++) {
    unknown353e0[i].unknown459 = 0;
    unknown353e0[i].unknown10 = mm::Vec3::zero;
    unknown353e0[i].unknown20 = mm::Vec3::zero;
    unknown353e0[i].term();
  }
  for (u32 i = 0; i < unknown005; i++) {
    m_volumeFadeParam[i] = nullptr;
  }
}

bool EffectManager::initialize() { return true; }

// 1.0.0: 0x710016e34c. Releases the lists with the loops of the destructor (ruling 8, see there); the caster lists are emptied first, deleting each
// caster before clear() unlinks the nodes, as the game does.
bool EffectManager::finalize() {
  unknown2fd6 = true;
  u32 emitterNum = 0;
  u32 particleNum = 0;
  u32 drawNum = 0;
  if (effect::SystemManager::isValid()) {
    effect::SystemManager::getPtr()->getNum(emitterNum, particleNum, drawNum);
  }
  if (unknown2fd9 == 0) {
    for (u32 layer = 0; layer < LAYER_MAX; layer++) {
      mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[layer].unknown00;
      for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
        delete it.operator->();
      }
      casters.clear();
    }
    get()->es_clearall(true);
  }
  unknown2fd9++;
  if (unknown2fd9 > 2 && emitterNum == 0 && particleNum == 0) {
    if (!unknown2fd7) {
      return true;
    }
    unknown2fd7 = false;
    for (size_t i = 0; i < unknown37760.size(); i++) {
      if (*unknown37760.at(i) != nullptr) {
        delete *unknown37760.at(i);
      }
    }
    unknown37760.clear();
    for (u32 i = 0; i < unknown1fb8.size(); i++) {
      if (unknown1fb8[i].unknown08 != nullptr) {
        unknown1fb8[i].unknown08->release();
        unknown1fb8[i].unknown08 = nullptr;
      }
      if (unknown1fb8[i].unknown00 != nullptr) {
        unknown1fb8[i].unknown00->release();
        unknown1fb8[i].unknown00 = nullptr;
      }
    }
    unknown1fb8.clear();
    for (u32 i = 0; i < unknown27c8.size(); i++) {
      if (unknown27c8[i].unknown08 != nullptr) {
        unknown27c8[i].unknown08->release();
        unknown27c8[i].unknown08 = nullptr;
      }
      if (unknown27c8[i].unknown00 != nullptr) {
        unknown27c8[i].unknown00->release();
        unknown27c8[i].unknown00 = nullptr;
      }
    }
    unknown27c8.clear();
    for (u32 i = 0; i < unknownfa8.size(); i++) {
      if (unknownfa8[i].unknown08 != nullptr) {
        unknownfa8[i].unknown08->release();
        unknownfa8[i].unknown08 = nullptr;
      }
      if (unknownfa8[i].unknown00 != nullptr) {
        unknownfa8[i].unknown00->release();
        unknownfa8[i].unknown00 = nullptr;
      }
    }
    unknownfa8.clear();
    for (u32 i = 0; i < unknown7a0.size(); i++) {
      if (unknown7a0[i].unknown08 != nullptr) {
        unknown7a0[i].unknown08->release();
        unknown7a0[i].unknown08 = nullptr;
      }
      if (unknown7a0[i].unknown00 != nullptr) {
        unknown7a0[i].unknown00->release();
        unknown7a0[i].unknown00 = nullptr;
      }
    }
    unknown7a0.clear();
    for (u32 i = 0; i < unknown17b0.size(); i++) {
      if (unknown17b0[i].unknown08 != nullptr) {
        unknown17b0[i].unknown08->release();
        unknown17b0[i].unknown08 = nullptr;
      }
      if (unknown17b0[i].unknown00 != nullptr) {
        unknown17b0[i].unknown00->release();
        unknown17b0[i].unknown00 = nullptr;
      }
    }
    unknown17b0.clear();
  }
  return false;
}

bool EffectManager::isCommonLoaded() { return commonLoaded(); }

void EffectManager::getNum(u32 &emitterNum, u32 &particleNum, u32 &drawNum) {
  if (effect::SystemManager::isValid()) {
    effect::SystemManager::getPtr()->getNum(emitterNum, particleNum, drawNum);
  }
}

void EffectManager::es_clearall(bool isForce) {
  if (isForce) {
    for (u32 i = 0; i < unknown1fb8.size(); i++) {
      if (unknown1fb8[i].unknown08 != nullptr) {
        unknown1fb8[i].unknown08->release();
        unknown1fb8[i].unknown08 = nullptr;
      }
      if (unknown1fb8[i].unknown00 != nullptr) {
        unknown1fb8[i].unknown00->release();
        unknown1fb8[i].unknown00 = nullptr;
      }
    }
    unknown1fb8.clear();
    PackMap::iterator it = unknown348->begin();
    while (it != unknown348->end()) {
      if (it->second != nullptr) {
        it->second->release();
      }
      it = unknown348->erase(it);
    }
  } else {
    PackMap::iterator it = unknown348->begin();
    while (it != unknown348->end()) {
      EffectPack *pack = it->second;
      if (!pack->unknown54) {
        if (pack != nullptr) {
          pack->release();
        }
        it = unknown348->erase(it);
      } else {
        ++it;
      }
    }
  }
  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->es_clearall(isForce);
  }
  if (isForce) {
    unknown27c0 = 0;
  }
}

void EffectManager::updateLayerPost(const UpdateInfo &info, u32 layers) {
  for (u32 i = 0; i < LAYER_MAX; i++) {
    if (layers & (1 << i)) {
      mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[i].unknown00;
      for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
        EffectCasterBase *caster = it.get()->m_caster;
        if (caster != nullptr && !caster->_40) {
          caster->unknown002(info);
        }
      }
    }
  }
}

void EffectManager::updateLayer(const UpdateInfo &info, u32 layer) {
  for (u32 i = 0; i < LAYER_MAX; i++) {
    if (layer & (1 << i)) {
      mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[i].unknown00;
      for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
        EffectCasterSend *send = it.get();
        EffectCasterBase *caster = send->m_caster;
        if (caster != nullptr && !caster->_40) {
          if (send->unknown70 != nullptr) {
            send->unknown70->update(info);
          }
          if (send->m_caster != nullptr) {
            send->m_caster->unknown001(info);
          }
          if (send->unknown70 != nullptr) {
            for (int j = 0; j < send->unknown70->getPointCount(); j++) {
              send->unknown70->setDirty(j, true);
            }
          }
        }
      }
    }
  }
}

void EffectManager::tail(const UpdateInfo &info, bool flag) {
  if (unknown2fd9) {
    efSystemEnd();
  }
  for (u32 i = 0; i < LAYER_MAX; i++) {
    mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[i].unknown00;
    for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
      it.get()->tailCopy();
    }
  }
  unknown2fd8 = ~unknown2fd8 & 1;
  EffectCasterBase::tail();
  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->tail(flag);
  }
}

void EffectManager::efSystemEnd() {
  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::destroy();
    effect::SystemManager::setUserFuncClear();
  }
}

void EffectManager::addPack(EffectPack *pack) { (*unknown348)[std::string(pack->unknown58.c_str())] = pack; }

void EffectManager::removePack(EffectPack *pack) {
  PackMap::iterator it = unknown348->find(std::string(pack->unknown58.c_str()));
  if (it != unknown348->end()) {
    unknown348->erase(it);
  }
}

EffectPack *EffectManager::findPack(const char *name) {
  PackMap::iterator it = unknown348->find(name);
  return it != unknown348->end() ? it->second : nullptr;
}

void EffectManager::addData(EffectData *data) { (*unknown350)[std::string(data->getName())] = data; }

void EffectManager::removeData(EffectData *data) {
  DataMap::iterator it = unknown350->find(std::string(data->getName()));
  if (it != unknown350->end()) {
    unknown350->erase(it);
  }
}

EffectData *EffectManager::findData(const char *name) {
  DataMap::iterator it = unknown350->find(name);
  return it != unknown350->end() ? it->second : nullptr;
}

void EffectManager::setMasterPause(bool isPause) {
  if (m_masterPause == isPause) {
    return;
  }

  if (effect::SystemManager::getPtr() == nullptr) {
    return;
  }

  m_masterPause = isPause;
  effect::SystemManager::getPtr()->es_pause(m_masterPause);
}

bool EffectManager::isMasterPause() const { return m_masterPause; }

// The search of getCaster is written out again (ruling 8, 2026-11-13): every call form (`if (getCaster(caster) != nullptr) return;`,
// `== nullptr` around the creation, a plain truth test) compiles to 48 instructions against the game's 46 (an extra b/cbnz after the
// inlined loop, 1.0.0: 0x71001712b8); testing with EffectCasterSend::checkCaster (another unit, so a call) gives 51.
void EffectManager::addCaster(EffectCasterBase *caster) {
  for (u32 i = 0; i < LAYER_MAX; i++) {
    mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[i].unknown00;
    for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
      if (it.get()->m_caster == caster) {
        return;
      }
    }
  }
  EffectCasterSend *send = EffectCasterSend::create(caster, caster->unknown30, caster->unknown38);
  if (send != nullptr) {
    send->unknown70 = caster->unknown10;
    unknown48[caster->unknown3c].unknown00.push_back(send);
  }
}

void EffectManager::removeCaster(EffectCasterBase *caster) {
  mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[caster->unknown3c].unknown00;
  for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
    if (it.get()->m_caster == caster) {
      remove(caster);
      casters.erase(it);
      delete it.get();
      return;
    }
  }
}

EffectCasterSend *EffectManager::getCaster(EffectCasterBase *caster) {
  for (u32 i = 0; i < LAYER_MAX; i++) {
    mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[i].unknown00;
    for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
      if (it.get()->m_caster == caster) {
        return it.get();
      }
    }
  }

  return nullptr;
}

void EffectManager::remove(EffectCasterBase *caster) { effect::SystemManager::getPtr()->es_remove_cas(getCaster(caster)); }

void EffectManager::changeLayerCaster(EffectCasterBase *caster, u32 layer, u32 newLayer) {
  mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[layer].unknown00;
  for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
    if (it.get()->m_caster == caster) {
      EffectCasterSend *send = it.get();
      casters.erase(it);
      unknown48[newLayer].unknown00.push_back(send);
      return;
    }
  }
}

void EffectManager::sendCaster(EffectCasterBase *caster, mm::Mat44 &matrix, const char *name, int index) {
  for (u32 i = 0; i < LAYER_MAX; i++) {
    mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[i].unknown00;
    for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
      if (it.get()->m_caster == caster) {
        it.get()->sendData(matrix, name, index);
        return;
      }
    }
  }
}

void EffectManager::sendCaster(EffectCasterBase *caster, f32 scale) {
  for (u32 i = 0; i < LAYER_MAX; i++) {
    mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[i].unknown00;
    for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
      if (it.get()->m_caster == caster) {
        EffectCasterSend *send = it.get();
        if (send->m_caster != nullptr && effect::SystemManager::getPtr() != nullptr) {
          send->m_mdlScl[effect::SystemManager::getPtr()->unknown7824d != 0] = scale;
        }
        return;
      }
    }
  }
}

void EffectManager::sendCasterFrame(EffectCasterBase *caster, f32 frame) {
  for (u32 i = 0; i < LAYER_MAX; i++) {
    mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[i].unknown00;
    for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
      if (it.get()->m_caster == caster) {
        EffectCasterSend *send = it.get();
        if (send->m_caster != nullptr && effect::SystemManager::getPtr() != nullptr) {
          send->m_mdlFrame[effect::SystemManager::getPtr()->unknown7824d != 0] = frame;
        }
        return;
      }
    }
  }
}

void EffectManager::sendCasterStateName(EffectCasterBase *caster, const char *name) {
  for (u32 i = 0; i < LAYER_MAX; i++) {
    mm::mtl::IntrusiveList<EffectCasterSend> &casters = unknown48[i].unknown00;
    for (mm::mtl::IntrusiveList<EffectCasterSend>::iterator it = casters.begin(); it != casters.end(); ++it) {
      if (it.get()->m_caster == caster) {
        it.get()->sendDataStateName(name);
        return;
      }
    }
  }
}

EffectCasterSend *EffectManager::getCasterCB(EffectCasterBase *caster) { return getCaster(caster); }

bool EffectManager::getVolumeFadeParam(u32 index, ml::VolumeFadeParams &params) {
  if (index < unknown005) {
    const VolumeFadeParams *source = m_volumeFadeParam[index];
    if (source != nullptr) {
      for (u32 i = 0; i < 5; i++) {
        params.unknown00[i] = source->unknown00[i];
        params.unknown60[i] = source->unknown54[i];
        params.unknown74[i] = source->unknown68[i];
        params.unknown88[i] = source->unknown7c[i];
      }
      params.unknown40 = mm::Vec3(source->unknown3c.x, source->unknown3c.y, source->unknown3c.z);
      params.unknown50 = mm::Vec3(source->unknown48.x, source->unknown48.y, source->unknown48.z);
      params.unknown9c = source->unknown90;
      params.unknowna0 = source->unknown94;
      params.unknowna4 = source->unknown98;
      return true;
    }
  }
  return false;
}

void EffectManager::setIBLSaturation(f32 saturation) { effect::SystemManager::getPtr()->setIBLSaturation(saturation); }

void EffectManager::setDirScale(f32 scale) { effect::SystemManager::getPtr()->setDirScale(scale); }

void EffectManager::setSpecScale(f32 scale) { effect::SystemManager::getPtr()->setSpecScale(scale); }

void EffectManager::setResponsiveAA(f32 responsiveAA) { effect::SystemManager::getPtr()->setResponsiveAA(responsiveAA); }

void EffectManager::setAllDisp(bool isDisp) { effect::SystemManager::getPtr()->setAllDisp(isDisp); }

void EffectManager::setDisableCollision(bool isDisable) { effect::SystemManager::getPtr()->setDisableCollision(isDisable); }

u32 EffectManager::create(const char *name, EffectPack *pack, bool isLoop) {
  void *data = search(name, pack);
  if (data == nullptr) {
    return 0;
  }

  return create(data, isLoop);
}

void *EffectManager::search(const char *name, EffectPack *pack) {
  if (pack != nullptr) {
    void *data = pack->searchEfb(name);
    if (data != nullptr) {
      return data;
    }
  }

  return seachAssetEffectHandle(name);
}

u32 EffectManager::create(const char *name, EffectPack *pack, const effect::SendParam *param, bool isLoop) {
  void *data = search(name, pack);
  if (data == nullptr) {
    return 0;
  }

  return create(data, param, isLoop);
}

u32 EffectManager::create(void *data, bool isLoop) {
  if (effect::SystemManager::getPtr() == nullptr) {
    return 0;
  }

  return effect::SystemManager::getPtr()->es_create(data, isLoop);
}

u32 EffectManager::create(void *data, const effect::SendParam *param, bool isLoop) { return effect::SystemManager::getPtr()->es_create(data, param, isLoop); }

u32 EffectManager::create(void *data, const mm::Mat44 &matrix, const mm::Vec3 &scale, bool isLoop) {
  effect::SendParam param;
  param.unknown00 = matrix;
  param.unknown60 = scale;
  return effect::SystemManager::getPtr()->es_create(data, &param, isLoop);
}

EffectManager::KizunaWork::KizunaWork() : unknown00(0.005f) {
  unknown440 = mm::Vec3(0.0f, 0.5f, 0.5f);
  unknown45b = false;
  unknown459 = 0;
  unknown468 = nullptr;
  for (u32 i = 0; i < unknown002; i++) {
    unknown3f0[i] = 0;
  }
}

EffectManager::KizunaWork::~KizunaWork() { term(); }

void EffectManager::KizunaWork::term() {
  if (unknown468 != nullptr) {
    unknown468->setDisp(false);
    unknown468->setDeleteCall(ml::DrMan::s_nDblStockIdx);
    unknown468 = nullptr;
  }
  for (u32 i = 0; i < unknown002; i++) {
    u32 handle = unknown3f0[i];
    if (handle != 0) {
      effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, -1);
      unknown3f0[i] = 0;
    }
  }
}

void EffectManager::create(void *data, EffectCasterBase *caster, int category, f32 scale, bool isLoop) {
  effect::SendParam param;
  param.unknown60 = mm::Vec3(scale, scale, scale);
  effect::SystemManager::getPtr()->es_create(data, &param, getCaster(caster), 0, category, isLoop);
}

void EffectManager::create(void *data, const effect::SendParam *param, EffectCasterBase *caster, int category, bool isLoop) {
  effect::SystemManager::getPtr()->es_create(data, param, getCaster(caster), 0, category, isLoop);
}

void EffectManager::kill(u32 handle) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, 1);
  }
}

void EffectManager::remove(u32 handle) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, -1);
  }
}

void EffectManager::dead(u32 handle) { effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, 0); }

void EffectManager::fadeOutDead(u32 handle) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, 1);
  }
}

void EffectManager::fadeOutDead(u32 handle, u32 frame) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, frame);
  }
}

void EffectManager::setDisp(u32 handle, bool isDisp) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_disp(handle, isDisp);
  }
}

void EffectManager::setAlpha(u32 handle, f32 alpha) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_alpha(handle, alpha);
  }
}

void EffectManager::setSpeed(u32 handle, f32 speed) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_speed(handle, speed);
  }
}

void EffectManager::setCategory(u32 handle, EF_CATEGORY category) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_category(handle, category);
  }
}

void EffectManager::setViewnum(u32 handle, u32 viewnum) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_viewnum(handle, viewnum);
  }
}

void EffectManager::setParamPosOnly(u32 handle, const effect::SendParam *param) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_param_pos_only(handle, param);
  }
}

void EffectManager::setParamPosOnly2(u32 handle, const effect::SendParam *param) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_param_pos_only2(handle, param);
  }
}

void EffectManager::setParam(u32 handle, const effect::SendParam *param) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_param(handle, param);
  }
}

void EffectManager::setParam(u32 handle, const mm::Mat44 &matrix, const mm::Vec3 &scale, u8 unknown) {
  effect::SendParam param;
  param.unknown00 = matrix;
  param.unknown60 = scale;
  param.unknown40 = mm::Col4(1.0f, 1.0f, 1.0f, 1.0f);
  param.unknowna5 = unknown;
  effect::SystemManager::getPtr()->es_set_param(handle, &param);
}

void EffectManager::setParam(u32 handle, const mm::Vec3 &position, const mm::Vec3 &scale) {
  effect::SendParam param;
  param.unknown00.unknown007(position);
  param.unknown60 = scale;
  param.unknown40 = mm::Col4(1.0f, 1.0f, 1.0f, 1.0f);
  effect::SystemManager::getPtr()->es_set_param(handle, &param);
}

// The rotation matrix is written out as in mm::Mat44::setRotXYZ because no call reproduces the game (1.0.0:
// 0x710017242c): setRotXYZ reloads each component of the rotation after every sinf/cosf call (115 instructions against
// 116) and unknown011 takes a Vec3 by value and loads x and y with one ldp (117). The game loads each component once,
// right before its sinf/cosf pair, and stores rows[3][3] together with the z of the translation (stp at 0x710017259c).
void EffectManager::setParam(u32 handle, const mm::Vec3 &position, const mm::Vec3 &rotation, const mm::Vec3 &scale) {
  effect::SendParam param;
  mm::Mat44 &matrix = param.unknown00;
  f32 rotX = rotation.x;
  f32 sinX = sinf(rotX);
  f32 cosX = cosf(rotX);
  f32 rotY = rotation.y;
  f32 sinY = sinf(rotY);
  f32 cosY = cosf(rotY);
  f32 rotZ = rotation.z;
  f32 sinZ = sinf(rotZ);
  f32 cosZ = cosf(rotZ);
  matrix.rows[0][0] = cosY * cosZ;
  matrix.rows[0][1] = cosY * sinZ;
  matrix.rows[0][2] = -sinY;
  matrix.rows[1][0] = sinX * sinY * cosZ - cosX * sinZ;
  matrix.rows[1][1] = sinX * sinY * sinZ + cosX * cosZ;
  matrix.rows[1][2] = sinX * cosY;
  matrix.rows[2][0] = cosX * sinY * cosZ + sinX * sinZ;
  matrix.rows[2][1] = cosX * sinY * sinZ - sinX * cosZ;
  matrix.rows[2][2] = cosX * cosY;
  matrix.rows[0][3] = 0.0f;
  matrix.rows[1][3] = 0.0f;
  matrix.rows[2][3] = 0.0f;
  matrix.setTrans(position);
  matrix.rows[3][3] = 1.0f;
  param.unknown60 = scale;
  param.unknown40 = mm::Col4(1.0f, 1.0f, 1.0f, 1.0f);
  effect::SystemManager::getPtr()->es_set_param(handle, &param);
}

void EffectManager::setParam(u32 handle, const mm::Vec3 &position, f32 scale) {
  effect::SendParam param;
  param.unknown00.unknown007(position);
  param.unknown84 = scale;
  param.unknown40 = mm::Col4(1.0f, 1.0f, 1.0f, 1.0f);
  effect::SystemManager::getPtr()->es_set_param(handle, &param);
}

void EffectManager::setParam(u32 handle, EffectCasterBase *caster, int category, f32 scale) {
  effect::SendParam param;
  param.unknown60 = mm::Vec3(scale, scale, scale);
  param.unknown40 = mm::Col4(1.0f, 1.0f, 1.0f, 1.0f);
  effect::SystemManager::getPtr()->es_set_param(handle, &param, getCaster(caster), 0, category);
}

void EffectManager::setParam(u32 handle, EffectCasterBase *caster, f32 scale) {
  if (handle == 0) {
    return;
  }

  effect::SystemManager *manager = effect::SystemManager::getPtr();
  if (caster == nullptr) {
    manager->es_set_param_cas(handle, nullptr, "", 2, scale, 0);
  } else {
    manager->es_set_param_cas(handle, getCaster(caster), "", 2, scale, 0);
  }
}

void EffectManager::setParam(u32 handle, EffectCasterBase *caster, const mm::Mat44 &matrix) {
  if (handle != 0) {
    effect::SendParam param;
    param.unknown00 = matrix;
    effect::SystemManager *manager = effect::SystemManager::getPtr();
    if (caster == nullptr) {
      manager->es_set_param_cas(handle, nullptr, &param);
    } else {
      manager->es_set_param_cas(handle, getCaster(caster), &param);
    }
  }
}

void EffectManager::setParam(u32 handle, EffectCasterBase *caster, const mm::Vec3 &position) {
  if (handle != 0) {
    effect::SendParam param;
    param.unknown00.unknown007(position);
    effect::SystemManager *manager = effect::SystemManager::getPtr();
    if (caster == nullptr) {
      manager->es_set_param_cas(handle, nullptr, &param);
    } else {
      manager->es_set_param_cas(handle, getCaster(caster), &param);
    }
  }
}

void EffectManager::setMatrix(u32 handle, const mm::Mat44 &matrix) {
  if (handle != 0) {
    effect::SendParam param;
    param.unknown00 = matrix;
    effect::SystemManager::getPtr()->es_set_param_pos_only(handle, &param);
  }
}

u32 EffectManager::createKizunaLine() {
  for (u32 i = 1; i < unknown002; i++) {
    if (unknown353e0[i].unknown459 == 0) {
      unknown353e0[i].unknown459 = 1;
      unknown353e0[i].init();
      return i;
    }
  }
  return 0;
}

void EffectManager::destroyKizunaLine(u32 handle) {
  if (handle != 0 && handle < unknown002) {
    unknown353e0[handle].unknown459 = 0;
    unknown353e0[handle].unknown10 = mm::Vec3::zero;
    unknown353e0[handle].unknown20 = mm::Vec3::zero;
    if (unknown353e0[handle].unknown468 != nullptr) {
      unknown353e0[handle].unknown468->setDisp(false);
    }
    for (u32 i = 0; i < KizunaWork::unknown002; i++) {
      u32 effectHandle = unknown353e0[handle].unknown3f0[i];
      if (effectHandle != 0) {
        effect::SystemManager::getPtr()->es_fade_core(nullptr, effectHandle, -1);
        unknown353e0[handle].unknown3f0[i] = 0;
      }
    }
  }
}

void EffectManager::setDispAllKizunaLine(bool isDisp) {
  for (u32 i = 1; i < unknown002; i++) {
    if (unknown353e0[i].unknown459 != 0) {
      unknown353e0[i].unknown45a = isDisp;
    }
  }
}

void EffectManager::updateKizunaLine(u32 handle, const mm::Vec3 &start, const mm::Vec3 &end, u32 level) {
  if (handle != 0 && handle < unknown002) {
    unknown353e0[handle].unknown10 = start;
    if (level == 0) {
      level = 1;
    }
    if (level > 6) {
      level = 6;
    }
    unknown353e0[handle].unknown20 = end;
    unknown353e0[handle].unknown04 = level;
  }
}

void EffectManager::setSignal(u32 handle) {
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, 1);
  }
}

bool EffectManager::isExist(u32 handle) { return effect::SystemManager::getPtr()->es_isalive(handle) > 0; }

int EffectManager::getDeadFlag(u32 handle) { return effect::SystemManager::getPtr()->es_getDeadFlag(handle); }

bool EffectManager::isLoop(void *data) const { return effect::SystemManager::getPtr()->es_is_loop(data); }

bool EffectManager::isLoop(const char *name, EffectPack *pack) const { return isLoop(get()->search(name, pack)); }

bool EffectManager::containsCamAxis(void *data) const { return effect::SystemManager::getPtr()->es_contais_cam_axis(data); }

bool EffectManager::containsCamAxis(const char *name, EffectPack *pack) const { return containsCamAxis(get()->search(name, pack)); }

EffectData *EffectManager::searchData(const char *name) {
  DataMap::iterator found = unknown350->find(name);
  if (found != unknown350->end()) {
    return found->second;
  }

  unknown008 *end = unknown1fb8.end();
  for (unknown008 *it = unknown1fb8.begin(); it != end; ++it) {
    if (it->unknown08 != nullptr) {
      EffectData *data = it->unknown08->searchData(name);
      if (data != nullptr) {
        return data;
      }
    }
  }

  return nullptr;
}

void *EffectManager::seachAssetEffectHandle(const char *name) {
  unknown008 *end = unknown1fb8.end();
  for (unknown008 *it = unknown1fb8.begin(); it != end; ++it) {
    if (it->unknown08 != nullptr) {
      void *data = it->unknown08->searchEfb(name);
      if (data != nullptr) {
        return data;
      }
    }
  }

  return nullptr;
}

void EffectManager::efSystemStart(const ml::IDrDrawWorkInfo *info) {
  if (!unknown2fd9 && effect::SystemManager::getPtr() == nullptr) {
    effect::SystemManager::setUserAllocFunc(effectAllocSys, effectFreeSys, effectAllocRes, effectFreeRes, effectSysHandle, effectResHandle);
    effect::SystemManager::setUserFileFunc(debugReadFile, debugReadFileEnd);
    effect::SystemManager::setUserOutputString(debugOutputString, warnOutputString);
    effect::SystemManager::setUserDrFunc(
        createMdl, deleteMdl, createLgt, deleteLgt, setMdlPos, setMdlMatrix, setMdlColor, setMdlAlpha, setMdlSpeed, setLgtPos, setLgtMatrix, setLgtParam, debugRenderer, createGroup, destroyGroup);
    effect::SystemManager::create(reinterpret_cast<const ptlib::DrDrawWorkInfoEF *>(info));
  }
}

void *EffectManager::effectAllocSys(void *user, u32 size, u32 alignment, const char *name, u32 line) { return mtl::MemManager::allocate(get()->unknown2c, size, alignment, false, "no name", 0); }

void EffectManager::effectFreeSys(void *user, void *pointer) { mtl::MemManager::deallocate(pointer, 0, false); }

void *EffectManager::effectAllocRes(void *user, u32 size, u32 alignment, const char *name, u32 line) { return mtl::MemManager::allocate(get()->unknown30, size, alignment, false, "no name", 0); }

void EffectManager::effectFreeRes(void *user, void *pointer) { mtl::MemManager::deallocate(pointer, 0, false); }

mtl::ALLOC_HANDLE EffectManager::effectSysHandle() { return get()->unknown2c; }

mtl::ALLOC_HANDLE EffectManager::effectResHandle() { return get()->unknown30; }

void EffectManager::debugReadFileEnd(void *data) {
  if (data != nullptr) {
    mtl::MemManager::deallocate(data, 0, false);
  }
}

void EffectManager::debugOutputString(const char *string) {}

void EffectManager::warnOutputString(const char *string) {}

void *EffectManager::createMdl(const void *data, const char *name, int index, const void *group, int groupIndex) {
  ml::DrMdlObj *model = nullptr;
  if (group != nullptr && Framework::get() != nullptr) {
    model = static_cast<ml::DrMdoGrpObj *>(const_cast<void *>(group))->createInstantMdl(data, name, groupIndex);
    model->setMatrix(mm::Mat44::identity);
    model->setDisp(true);
    model->setOcclusionQuery(false);
  }

  return model;
}

void EffectManager::deleteMdl(void *model) {
  if (model != nullptr && Framework::get() != nullptr) {
    ml::DrMdlObj *object = static_cast<ml::DrMdlObj *>(model);
    object->setDisp(false);
    object->setDeleteCall(ml::DrMan::s_nDblStockIdx);
  }
}

void EffectManager::deleteLgt(u32 type, void *light) {
  if (light == nullptr || Framework::get() == nullptr) {
    return;
  }

  ml::DrMan *drMan = ml::DrMan::getIns();
  if (drMan == nullptr) {
    return;
  }

  ml::DrLightMan *lightMan = drMan->unknown588;
  if (lightMan == nullptr) {
    return;
  }

  switch (type) {
  case 1:
    lightMan->releaseInstantPntLight(static_cast<ml::DrLightObjPnt *>(light));
    break;
  case 2:
    lightMan->releaseInstantSptLight(static_cast<ml::DrLightObjSpt *>(light));
    break;
  }
}

void EffectManager::setMdlPos(void *model, void *position) {
  if (model != nullptr && position != nullptr) {
    static_cast<ml::DrMdlObj *>(model)->setOffsetPos(*static_cast<mm::Vec3 *>(position));
  }
}

void EffectManager::setMdlMatrix(void *model, void *matrix) {
  if (model != nullptr && matrix != nullptr) {
    static_cast<ml::DrMdlObj *>(model)->setMatrix(*static_cast<mm::Mat44 *>(matrix));
  }
}

void EffectManager::setMdlAlpha(void *model, f32 alpha) {
  if (model != nullptr) {
    static_cast<ml::DrMdlObj *>(model)->setAlpha(alpha);
  }
}

void EffectManager::setMdlColor(void *model, void *color) {
  if (model != nullptr && color != nullptr) {
    ml::DrMdlObj *object = static_cast<ml::DrMdlObj *>(model);
    const unknown001 *param = static_cast<const unknown001 *>(color);
    mm::Col3 aceColor(param->unknown00.r, param->unknown00.g, param->unknown00.b);
    object->setAceColor(0, aceColor);
    object->setAceVal(1, param->unknown10);
    object->setAceVal(2, param->unknown14);
    object->unknown1a = static_cast<s16>(static_cast<int>(param->unknown18));
    if (param->unknown1c > 0.01f) {
      object->setDisp(false);
    } else {
      object->setDisp(true);
    }
    object->setAceVal(0, param->unknown0c);
  }
}

void *EffectManager::debugReadFile(const char *path, int &size) {
  ml::DevFileParamTh param;
  param._08 = get()->unknown30;
  param._54 = 0x1000;
  param.unknown00 = path;
  return ml::DevFileTh::readFileBlock(param, &size, nullptr);
}

void EffectManager::setMdlSpeed(void *model, void *speed) {
  if (model != nullptr && speed != nullptr) {
    static_cast<ml::DrMdlObj *>(model)->setFrameSpd(*static_cast<f32 *>(speed));
  }
}

void EffectManager::setLgtPos(u32 type, void *light, void *position) {
  if (Framework::get() != nullptr && light != nullptr && position != nullptr) {
    ml::DrMan *drMan = ml::DrMan::getIns();
    if (drMan != nullptr && drMan->unknown588 != nullptr) {
      switch (type) {
      case 1:
        static_cast<ml::DrLightObjPnt *>(light)->setPos(*static_cast<mm::Vec3 *>(position));
        break;
      case 2:
        static_cast<ml::DrLightObjSpt *>(light)->setPos(*static_cast<mm::Vec3 *>(position));
        break;
      }
    }
  }
}

void EffectManager::setLgtMatrix(u32 type, void *light, void *matrix) {
  if (Framework::get() != nullptr && light != nullptr && matrix != nullptr) {
    ml::DrMan *drMan = ml::DrMan::getIns();
    if (drMan != nullptr && drMan->unknown588 != nullptr) {
      switch (type) {
      case 1:
        static_cast<ml::DrLightObjPnt *>(light)->setMat(*static_cast<mm::Mat44 *>(matrix));
        break;
      case 2:
        static_cast<ml::DrLightObjSpt *>(light)->setMat(*static_cast<mm::Mat44 *>(matrix));
        break;
      }
    }
  }
}

void EffectManager::setLgtParam(u32 type, void *light, void *param) {
  if (Framework::get() != nullptr && light != nullptr && param != nullptr) {
    ml::DrMan *drMan = ml::DrMan::getIns();
    if (drMan != nullptr && drMan->unknown588 != nullptr) {
      const unknown007 *lightParam = static_cast<const unknown007 *>(param);
      switch (type) {
      case 1: {
        ml::DrLightObjPnt *pointLight = static_cast<ml::DrLightObjPnt *>(light);
        if (lightParam->unknown00 > -1.0f) {
          pointLight->unknowna4 = lightParam->unknown00;
        }
        pointLight->unknown90 = mm::Col3(lightParam->unknown08.r, lightParam->unknown08.g, lightParam->unknown08.b);
        if (lightParam->unknown04 > -1.0f) {
          pointLight->m_size = lightParam->unknown04;
        }
        pointLight->unknownb4[0] = lightParam->unknown1c;
        break;
      }
      case 2: {
        ml::DrLightObjSpt *spotLight = static_cast<ml::DrLightObjSpt *>(light);
        if (lightParam->unknown00 > -1.0f) {
          spotLight->unknownc8 = lightParam->unknown00;
        }
        spotLight->unknownb0 = mm::Col3(lightParam->unknown08.r, lightParam->unknown08.g, lightParam->unknown08.b);
        if (lightParam->unknown04 > -1.0f) {
          spotLight->m_size = lightParam->unknown04;
        }
        spotLight->unknownbc = lightParam->unknown14;
        spotLight->unknowndc = lightParam->unknown1c;
        spotLight->unknowne0 = lightParam->unknown18;
        break;
      }
      default:
        return;
      }
      if (lightParam->unknown20 > 0.0f) {
        static_cast<ml::DrLightObj *>(light)->setSubtractOn(true);
      } else {
        static_cast<ml::DrLightObj *>(light)->setSubtractOn(false);
      }
    }
  }
}

void *EffectManager::createGroup(int num, int flags) {
  if (Framework::get() == nullptr) {
    return nullptr;
  }

  ml::DrCreator creator;
  return creator.createInstantGrp(num, flags);
}

void EffectManager::destroyGroup(void *group) {
  if (group != nullptr && Framework::get() != nullptr) {
    static_cast<ml::DrMdlBase *>(group)->setDeleteCall(ml::DrMan::s_nDblStockIdx);
  }
}

bool EffectManager::isEfSystemValid() { return effect::SystemManager::isValid(); }

u32 EffectManager::getEmitterForm(u32 handle) {
  if (effect::SystemManager::getPtr() == nullptr) {
    return 0;
  }

  return effect::SystemManager::getPtr()->getEmitterForm(handle);
}

void EffectManager::getNumDetail(u32 &emitterNum, u32 &particleNum, u32 &drawNum, u32 &workNum) {
  if (effect::SystemManager::isValid()) {
    effect::SystemManager::getPtr()->getNumDetail(emitterNum, particleNum, drawNum, workNum);
  }
}

bool *EffectManager::getDispPTex() {
  static bool dummy;
  if (effect::SystemManager::getPtr() == nullptr) {
    return &dummy;
  }

  return &effect::SystemManager::getPtr()->unknown7824a;
}

bool *EffectManager::getWorkTex() {
  static bool dummy;
  if (effect::SystemManager::getPtr() == nullptr) {
    return &dummy;
  }

  return &effect::SystemManager::getPtr()->unknown7824b;
}

bool EffectManager::getDispEmitter() {
  if (effect::SystemManager::getPtr() == nullptr) {
    return false;
  }

  return effect::SystemManager::getPtr()->unknown0b;
}

void EffectManager::setDispEmitter(bool isDisp) {
  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager *system = effect::SystemManager::getPtr();
    system->unknown0c = true;
    system->unknown0b = isDisp;
  }
}

bool EffectManager::isOldVersion() { return false; }

void EffectManager::setOldVersion(bool isOldVersion) {}

bool EffectManager::isDebugShader() { return false; }

void EffectManager::setDebugShader(bool isDebugShader) {}

bool EffectManager::isPerfMonitoring() { return false; }

void EffectManager::memoryDump() {
  mtl::MemManager::log(get()->unknown2c, true, nullptr);
  mtl::MemManager::log(get()->unknown30, true, nullptr);
  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->memoryDump();
  }
}

u32 EffectManager::createHateRing() { return create("cmn_000_000", nullptr, true); }

void EffectManager::destroyHateRing(u32 handle) { remove(handle); }

u32 EffectManager::createHateRingVec() { return create("cmn_000_001", nullptr, true); }

bool EffectManager::updateHateRingVec(u32 handle, const mm::Vec3 &position, const f32 &rotation, const f32 &scale, const mm::Col4 &color) {
  effect::SendParam param;
  param.unknown40 = color;
  param.unknown60.x = scale;
  mm::Mat44 matrix;
  matrix.setRotY(rotation);
  param.unknown00 = param.unknown00 * matrix;
  param.unknown00.setTrans(mm::Vec3(position));
  param.unknowna0 = 4;
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_param(handle, &param);
  }
  return true;
}

void EffectManager::destroyHateRingVec(u32 handle) { remove(handle); }

u32 EffectManager::createHateArrow() { return create("cmn_000_002", nullptr, true); }

bool EffectManager::updateHateArrow(u32 handle, const mm::Vec3 &position, const f32 &rotation, const f32 &scale, const mm::Col4 &color) {
  effect::SendParam param;
  param.unknown40 = color;
  param.unknown60.x = scale;
  mm::Mat44 matrix;
  matrix.setRotY(rotation);
  param.unknown00 = param.unknown00 * matrix;
  param.unknown00.setTrans(mm::Vec3(position));
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_param(handle, &param);
  }
  return true;
}

void EffectManager::destroyHateArrow(u32 handle) { remove(handle); }

bool EffectManager::updateComboBall(u32 handle, const mm::Vec3 &position, const f32 &scale) {
  effect::SendParam param;
  param.unknown60.x = scale;
  param.unknown00.unknown007(position);
  if (handle != 0) {
    effect::SystemManager::getPtr()->es_set_param(handle, &param);
  }

  return true;
}

u32 EffectManager::createComboBall(u32 level) {
  if (level == 0) {
    return 0;
  }

  mm::mtl::FixStr<32> name;
  name.format("cmn_010_%03d", level - 1);
  return create(name.c_str(), nullptr, true);
}

void EffectManager::destroyComboBall(u32 handle) { kill(handle); }

void EffectManager::setPerfLoggingCsv(bool isLogging) {}

void EffectManager::begin() {
  if (isFinalized()) {
    return;
  }

  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->begin();
  }
}

void EffectManager::end() {
  if (isFinalized()) {
    return;
  }

  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->end();
  }
}

void EffectManager::apply(const ml::IDrDrawWorkInfo *info) {
  efSystemStart(info);
  if (unknown2fd0 == 2) {
    unknown2fd0 = 3;
    for (u32 i = 0; i < unknown27c8.size(); i++) {
      unknown008 &texture = unknown27c8[i];
      if (texture.unknown00 != nullptr && texture.unknown00->getAssetSize() != 0) {
#line 2607
        grlib::CGLibTextureBuffer *buffer = new (Framework::getAllocator(), 16, __FILE__, __LINE__) grlib::CGLibTextureBuffer();
        grlib::CGLibTexSwizzle swizzle;
        swizzle = {1, 1, 1, 2};
        grlib::CGLibTexture::createTextureImagePtrs(*buffer, texture.unknown00->getAssetData(), texture.unknown00->getAssetSize(), false, &swizzle, false);
        unknown37760.push_back(buffer);
      }
    }
  }
  if (effect::SystemManager::getPtr() != nullptr) {
    for (u32 i = 0; i < 8; i++) {
      effect::SystemManager::getPtr()->setCategorySpd(i, unknown37958[i]);
    }
    effect::SystemManager::getPtr()->apply(reinterpret_cast<const ptlib::DrDrawWorkInfoEF *>(info));
  }
}

void EffectManager::opacityRender(const ml::IDrDrawWorkInfo *info) {
  if (isFinalized() || unknown2fd6) {
    return;
  }

  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->opacityRender(reinterpret_cast<const ptlib::DrDrawWorkInfoEF *>(info));
  }
}

void EffectManager::alphaRender(const ml::IDrDrawWorkInfo *info) {
  if (isFinalized() || unknown2fd6) {
    return;
  }

  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->alphaRender(reinterpret_cast<const ptlib::DrDrawWorkInfoEF *>(info));
  }
}

void EffectManager::lastRender(const ml::IDrDrawWorkInfo *info) {
  if (isFinalized() || unknown2fd6) {
    return;
  }

  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->lastRender(reinterpret_cast<const ptlib::DrDrawWorkInfoEF *>(info));
  }
}

void EffectManager::blurRender(const ml::IDrDrawWorkInfo *info) {
  if (isFinalized() || unknown2fd6) {
    return;
  }

  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->blurRender(reinterpret_cast<const ptlib::DrDrawWorkInfoEF *>(info));
  }
}

void EffectManager::finalRender(const ml::IDrDrawWorkInfo *info) {
  if (isFinalized() || unknown2fd6) {
    return;
  }

  if (effect::SystemManager::getPtr() != nullptr) {
    effect::SystemManager::getPtr()->finalRender(reinterpret_cast<const ptlib::DrDrawWorkInfoEF *>(info));
  }
}

} // namespace fw

template mm::mtl::PtrSingleton<fw::EffectManager>::~PtrSingleton();

// The game builds this file in the same unit: RimBloomCalc::calcEndFrame (0x710016f138) and getVal (0x7100175e90) sit inside this file's block (0x710016d0a0 to 0x710017779c).
#include "../render/rim_bloom_calc.cpp"
