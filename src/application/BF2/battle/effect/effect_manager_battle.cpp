#include "battle/effect/effect_manager_battle.h"

#include "fw/fw_update_info.h"
#include "gf/gf_allocator.h"
#include "mm_mtl/fixed_list.h" // IWYU pragma: keep

namespace btl {

EffectManager::EffectManager() : unknown11024(1) {}

void EffectManager::Create() {
  // __LINE__ must be 57 as in the original file: it is an argument of operator new.
#line 57
  EffectManager *manager = new (gf::getAllocator(gf::ALLOCATOR_UNKNOWN_1), __FILE__, __LINE__, 8) EffectManager();
  manager->Initialize();
}

void EffectManager::Initialize() {}

void EffectManager::Destroy() {
  EffectManager *manager = get();
  manager->Finalize();
  if (manager != nullptr) {
    delete manager;
  }
}

void EffectManager::Finalize() { DeleteAllEffect(); }

void EffectManager::NotifyMapChange() { DeleteAllEffect(); }

void EffectManager::DeleteAllEffect() {
  for (auto it = unknownf3d0.begin(); it != unknownf3d0.end();) {
    EFFECT_DATA &data = unknown10[(*it).unknown04];
    data.unknown261 = false;
    data.unknown00.Initialize(0);
    it = unknownf3d0.erase(it);
  }
}

void EffectManager::UpdateProc(const fw::UpdateInfo &updateInfo) {
  for (auto it = unknownf3d0.begin(); it != unknownf3d0.end();) {
    EFFECT_DATA &data = unknown10[(*it).unknown04];
    data.unknown00.Update(updateInfo);
    if (data.unknown00.IsEnd()) {
      data.unknown261 = false;
      data.unknown00.Initialize(0);
      it = unknownf3d0.erase(it);
    } else {
      ++it;
    }
  }

  for (auto it = unknown10f80.begin(); it != unknown10f80.end();) {
    REGISTER_DATA &data = unknownf900[(*it).unknown00];
    data.unknowna4 -= updateInfo.unknown04;
    while (data.unknownaf < data.unknownae && data.unknowna4 <= 0.0f) {
      for (int i = 0; i < data.unknownb0; i++) {
        u32 id = CreateEffect(EXCLUSION_TYPE_UNKNOWN_0);
        if (id == 0) {
          break;
        }
        EffectObject *effect = GetEffect(id);
        if (effect == nullptr) {
          break;
        }
        effect->SetObject(data.unknown00, data.unknown58.c_str(), data.unknown80, nullptr, &data.unknown90);
        effect->unknown48 = data.unknown48;
        effect->SetArtsData(data.unknownac, data.unknownad, data.unknownb1, data.unknowna8);
        effect->unknown50 = data.unknown50;
        effect->SetOneShotHitData(0.0f, true);
      }
      data.unknowna4 += data.unknowna0;
      data.unknownaf++;
    }
    if (data.unknownaf >= data.unknownae) {
      data.unknownb2 = false;
      it = unknown10f80.erase(it);
    } else {
      ++it;
    }
  }
}

u32 EffectManager::CreateEffect(EXCLUSION_TYPE type) {
  if (type != EXCLUSION_TYPE_UNKNOWN_0) {
    for (auto it = unknownf3d0.begin(); it != unknownf3d0.end();) {
      EFFECT_DATA &data = unknown10[(*it).unknown04];
      if (data.unknown260 == type) {
        data.unknown261 = false;
        data.unknown00.Initialize(0);
        it = unknownf3d0.erase(it);
      } else {
        ++it;
      }
    }
  }

  if (unknownf3d0.size() >= EFFECT_DATA_COUNT) {
    return 0;
  }

  int index = GetFreeDataIndex();
  u32 id = 0;
  if (index >= 0) {
    id = unknown11024;
    EFFECT_DATA &data = unknown10[index];
    data.unknown00.Initialize(id);
    data.unknown261 = true;
    data.unknown260 = type;
    PROC_DATA procData = {id, index};
    unknownf3d0.push_back(procData);
    if (id != static_cast<u32>(-1)) {
      unknown11024++;
    } else {
      unknown11024 = 1;
    }
  }

  return id;
}

EffectObject *EffectManager::GetEffect(u32 id) {
  for (auto it = unknownf3d0.begin(); it != unknownf3d0.end(); ++it) {
    if ((*it).unknown00 == id) {
      EFFECT_DATA &data = unknown10[(*it).unknown04];
      if (data.unknown00.unknown240 == id) {
        return &data.unknown00;
      }
    }
  }
  return nullptr;
}

bool EffectManager::IsExistChrHitEffect(gf::GF_OBJ_HANDLE *handle) const {
  for (auto it = unknownf3d0.begin(); it != unknownf3d0.end(); ++it) {
    const EFFECT_DATA &data = unknown10[(*it).unknown04];
    if (data.unknown261 && data.unknown00.unknown48 == handle && data.unknown00.unknown258 != 0) {
      return true;
    }
  }
  for (auto it = unknown10f80.begin(); it != unknown10f80.end(); ++it) {
    const REGISTER_DATA &data = unknownf900[(*it).unknown00];
    if (data.unknownb2 && data.unknown48 == handle) {
      return true;
    }
  }
  return false;
}

void EffectManager::PreUpdate(const fw::UpdateInfo &updateInfo) { get()->PreUpdateProc(updateInfo); }

void EffectManager::PreUpdateProc(const fw::UpdateInfo &) {}

int EffectManager::GetFreeDataIndex() const {
  for (int i = 0; i < EFFECT_DATA_COUNT; i++) {
    bool isUsed = unknown10[i].unknown261;
    if (!isUsed) {
      return i;
    }
  }
  return -1;
}

void EffectManager::Update(const fw::UpdateInfo &updateInfo) { get()->UpdateProc(updateInfo); }

} // namespace btl

template mm::mtl::FixedList<btl::EffectManager::REGISTER_PROC_DATA, 30>::iterator
    mm::mtl::FixedList<btl::EffectManager::REGISTER_PROC_DATA, 30>::erase(mm::mtl::FixedList<btl::EffectManager::REGISTER_PROC_DATA, 30>::iterator);
template mm::mtl::FixedList<btl::EffectManager::REGISTER_PROC_DATA, 30>::~FixedList();

template mm::mtl::PtrSingleton<btl::EffectManager>::~PtrSingleton();
