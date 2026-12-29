#include "framework/sound/sound_ssd_drv.h"

#include <math.h>
#include <new>
#include <string.h>

#include "csvb/csvb_data.h"
#include "framework/memory/framework_memory.h"
#include "framework/sound/sound_driver.h"
#include "framework/sound/sound_pack.h"
#include "fw/fw_update_info.h"
#include "ml/critical_section.h"
#include "ml/dev_file_th.h"
#include "ml/micro_thread.h"
#include "ml/path_util.h"
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/algorithm.h"
#include "mm_mtl/allocator.h"
#include "mm_mtl/fixed_list.h" // IWYU pragma: keep
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/hash.h"
#include "mm_mtl/internal/object_allocator.h"
#include "mm_mtl/map.h"      // IWYU pragma: keep
#include "mm_mtl/str_util.h" // IWYU pragma: keep
#include "mtl/mem_manager.h"
#include "nn/diag.h"
#include "ssd/ssd_debug.h"
#include "ssd/ssd_delegate.h"
#include "ssd/ssd_sound_core.h"
#include "ssd/ssd_sound_listener.h"
#include "ssd/ssd_text.h"
#include "ssd/ssd_wave_info.h"
#include "ssd/ssd_wave_source.h"

namespace ssd {
enum Result : long;
} // namespace ssd

namespace fw {
enum SoundCategory : int;

void *SoundSsdDriver::SoundAllocator::AllocInstance(size_t size) { return unknown08->allocate(size, 16); }

void SoundSsdDriver::SoundAllocator::FreeInstance(void *pointer) {
  if (pointer != nullptr) {
    unknown08->deallocate(pointer);
  }
}

void *SoundSsdDriver::SoundAllocator::AllocBuffer(size_t size, size_t alignment) { return unknown08->allocate(size, alignment); }

void SoundSsdDriver::SoundAllocator::FreeBuffer(void *pointer) {
  if (pointer != nullptr) {
    unknown08->deallocate(pointer);
  }
}

void *SoundSsdDriver::SoundAllocator::AllocStream(size_t size, size_t alignment) { return unknown08->allocate(size, alignment); }

void SoundSsdDriver::SoundAllocator::FreeStream(void *pointer) {
  if (pointer != nullptr) {
    unknown08->deallocate(pointer);
  }
}

int SoundReferenceObject::release() {
  // __LINE__ of the game: it is the line argument of the assert.
#line 274
  MM_ASSERT(m_RefCount > 0);
  int count = --m_RefCount;
  if (count == 0) {
    this->~SoundReferenceObject();
    mtl::MemManager::deallocate(this, 0, false);
  }

  return count;
}

unknown126 *SoundSsdDriver::findCategory(SoundCategory category) {
  unknown126 *found = &unknowne8[static_cast<u32>(category)];
  if (found->m_soundCategory.unknown08.unknown00 != static_cast<int>(category)) {
    found = &unknowne8[CATEGORY_UNKNOWN_18];
  }

  return found;
}

const unknown126 *SoundSsdDriver::findCategory(SoundCategory category) const {
  const unknown126 *found = &unknowne8[static_cast<u32>(category)];
  if (found->m_soundCategory.unknown08.unknown00 != static_cast<int>(category)) {
    found = &unknowne8[CATEGORY_UNKNOWN_18];
  }

  return found;
}

void SoundSsdDriver::addCategory(SoundCategory category, f32 volume, const char *name) {
  unknown126 &data = unknowne8[static_cast<u32>(category)];
  data.unknown10 = volume;
  data.unknown48 = 1;
  data.unknown4c = name;
  data.unknown40 = 0;
  data.m_soundCategory.unknown08.unknown00 = category;
  data.unknown44 = 1.0f;
  data.m_soundCategory.unknown08.unknown04 = volume;
  unknown10->SetCategory(data.m_soundCategory);
}

void SoundSsdDriver::removeCategory(SoundCategory category) {
  unknown126 *found = findCategory(category);
  if (found != &unknowne8[CATEGORY_UNKNOWN_18]) {
    unknown126 &data = unknowne8[static_cast<u32>(category)];
    data.m_soundCategory.unknown08.unknown00 = 0;
    data.m_soundCategory.unknown08.unknown04 = 1.0f;
    data.unknown48 = 0;
    unknown10->ResetCategory(category);
  }
}

// 0x71001a7ad0: the product reads the fade first (fmul s0, s2, s1 with s1 = unknown3c * unknown10; the load of the mute fade comes last, 0x71001a7b50).
// Written as `unknown3c * unknown10 * fade * mute` (the order of setCategoryMute) the loads rank the other way and both fmul have the operands swapped.
void SoundSsdDriver::setCategoryVolume(SoundCategory category, f32 volume, f32 time) {
  if (unknown10 != nullptr) {
    unknown126 *found = findCategory(category);
    if (found != &unknowne8[CATEGORY_UNKNOWN_18]) {
      if (found->unknown48 != 0) {
        found->unknown48 = 1;
        found->unknown14.start(volume, time);
        found->setVolume(found->unknown14.m_masterVolumeOrg * (found->unknown3c * found->unknown10) * found->unknown28.m_masterVolumeOrg);
      }
      unknown10->SetCategory(found->m_soundCategory);
    }
  }
}

void SoundSsdDriver::setCategoryMute(SoundCategory category, bool isMute, f32 time) {
  if (unknown10 != nullptr) {
    unknown126 *found = findCategory(category);
    if (found != &unknowne8[CATEGORY_UNKNOWN_18] && (isMute || found->unknown40 != 0)) {
      if (found->unknown48 != 0) {
        if (isMute) {
          if (found->unknown40 == 0) {
            found->unknown28.start(0.0f, time);
          }
          found->unknown40++;
        } else {
          found->unknown40--;
          if (found->unknown40 == 0) {
            found->unknown28.start(1.0f, time);
          }
        }
      }
      found->setVolume(found->unknown3c * found->unknown10 * found->unknown14.m_masterVolumeOrg * found->unknown28.m_masterVolumeOrg);
      unknown10->SetCategory(found->m_soundCategory);
    }
  }
}

void SoundSsdDriver::setOutputMode(SoundOutputType type) {
  if (unknown10 != nullptr) {
    // 0x71001a7708: the types 1 to 3 pass through, 0 stays 0 and everything else becomes 2. A switch over the four
    // values folds to `type < 4 ? type : 2` (9 instructions); `mode = type == 0 ? 0 : 2; if (type - 1 < 3) mode = type;`
    // has the 12 instructions in another order (the vtable load after the select). The range test first and the zero
    // test in the else arm give the game's order.
    int mode;
    if (type >= 1 && type <= 3) {
      mode = type;
    } else if (type == 0) {
      mode = 0;
    } else {
      mode = 2;
    }
    unknown10->SetOutputMode(static_cast<ssd::OutputMode::Type>(mode));
  }
}

u32 SoundSsdDriver::registPlayer(SoundSsdPlayer *player, SoundType type) { return m_pointerMap.regist(player) | (static_cast<u32>(type) << 24); }

f32 SoundSsdDriver::getCategoryVolume(SoundCategory category) const {
  f32 volume = 0.0f;
  if (unknown10 != nullptr) {
    const unknown126 *found = findCategory(category);
    if (found != &unknowne8[CATEGORY_UNKNOWN_18]) {
      volume = found->unknown14.m_masterVolumeOrg;
    }
  }

  return volume;
}

void SoundSsdBank::addEntry(ssd::SoundEntry *entry) {
  if (entry != nullptr) {
    m_soundBank.AddSoundEntry(entry);
  }
}

void SoundSsdBank::addSource(SoundSsdSource *source) {
  source->addRef();
  unknown270.push_back(source);
}

// Inferred role: path of a stream below the dvd root (without the root); original name unknown.
// Out of line in the game (0x71001a350c) because SoundSsdSource::createStream and SoundSsdDriver::playStream call it; the root string it assigns is never read.
static void unknown008(mm::mtl::FixStr<256> &path, const char *name) {
  mm::mtl::FixStr<256> normalized;
  ml::DevFileTh::getMediaType(name);
  mm::mtl::FixStr<256> root;
  root = ml::DevFileTh::getDvdRoot();
  ml::DevFileTh::normalizeDvdFileName(normalized, name);
  path = normalized;
}

SoundSsdSource *SoundSsdSource::createStream(const SetupInfo &info) {
  // __LINE__ must be 445, 461 and 469 as in the original file: they are the line arguments of operator new.
#line 445
  SoundSsdSource *source = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) SoundSsdSource(info);
  if (source != nullptr) {
    source->unknown23c = info.m_soundParam.unknown48;
    source->unknown240 |= FLAG_UNKNOWN_0;
    mm::mtl::FixStr<256> path;
    unknown008(path, info.unknowna0);
    mm::mtl::FixStr<256> root;
    root = ml::DevFileTh::getDvdRoot();
    // The scope ends the lifetime of the copy: the game uses its stack slot (sp + 8) again for the TextRef of InitWithFile (0x71001a33fc); without it the frame is 32 bytes larger.
    {
      mm::mtl::FixStr<256> fullPath(root);
      fullPath += path.c_str();
      path = fullPath;
    }

#line 461
    ssd::WaveSource *wave = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) ssd::WaveSource;
    source->unknown10 = wave;
    wave->InitWithFile(ssd::TextRef(path.c_str()));
#line 469
    ssd::SoundEntry *entry = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) ssd::SoundEntry;
    source->unknown18 = entry;
    entry->m_waveSource = source->unknown10;
    entry->m_soundParam = info.m_soundParam;
    source->m_soundSsdBank->addEntry(source->unknown18);
    source->m_soundSsdBank->addSource(source);
  }

  return source;
}

SoundSsdSource *SoundSsdSource::createWave(const SetupWaveInfo &info) {
  // __LINE__ must be 487, 493 and 503 as in the original file: they are the line arguments of operator new.
#line 487
  SoundSsdSource *source = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) SoundSsdSource(info);
  if (source != nullptr) {
    source->unknown23c = info.m_soundParam.unknown48;
#line 493
    source->unknown10 = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) ssd::WaveSource;
    source->unknown10->Init(info.unknownb0, info.unknownb8);
#line 503
    ssd::SoundEntry *entry = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) ssd::SoundEntry;
    source->unknown18 = entry;
    entry->m_waveSource = source->unknown10;
    entry->m_soundParam = info.m_soundParam;
    source->m_soundSsdBank->addEntry(source->unknown18);
    source->m_soundSsdBank->addSource(source);
    if (info.m_soundParam.m_state.unknown01) {
      source->unknown240 |= FLAG_UNKNOWN_1;
    }
  }

  return source;
}

SoundSsdSource::SoundSsdSource(const SetupInfo &info)
    : unknown10(nullptr), unknown18(nullptr), unknown28(info.unknown9c), unknown2c(info.unknowna0), unknown238(0), unknown23c(0), unknown240(0), unknown244(6) {
  unknown130 = mm::mtl::hashStrCrc(unknown2c.c_str());
  unknown134 = ml::PathUtil::getFilePtrFromPath(info.unknowna0);
  unknown238 = mm::mtl::hashStrCrc(unknown134.c_str());
  m_soundSsdBank = SoundSsdDriver::get()->findBank(unknown28);
}

SoundSsdSource::SoundSsdSource(const SetupWaveInfo &info)
    : unknown10(nullptr), unknown18(nullptr), unknown28(info.unknown9c), unknown2c(info.unknowna0), unknown238(0), unknown23c(0), unknown240(0), unknown244(6) {
  unknown130 = mm::mtl::hashStrCrc(unknown2c.c_str());
  const char *name = info.unknowna8;
  if (name != nullptr && name[0] != '\0') {
    unknown134 = name;
    unknown238 = mm::mtl::hashStrCrc(unknown134.c_str());
  }

  m_soundSsdBank = SoundSsdDriver::get()->findBank(unknown28);
}

mm::mtl::List<SoundSsdSource *>::iterator SoundSsdBank::findSource(const char *name) {
  for (mm::mtl::List<SoundSsdSource *>::iterator it = unknown270.begin(); it != unknown270.end(); ++it) {
    if (strcmp((*it)->unknown134.c_str(), name) == 0) {
      return it;
    }
  }

  return unknown270.end();
}

mm::mtl::IntrusivePtr<SoundSsdSource> SoundSsdBank::addWave(const WaveInfo &info) {
  mm::mtl::List<SoundSsdSource *>::iterator it = findSource(info.unknown08);
  if (it != unknown270.end()) {
    return *it;
  }

  SoundSsdSource::SetupWaveInfo setup;
  setup.unknown98 = info.unknown1c;
  setup.unknown9c = unknown25c;
  setup.unknowna0 = info.unknown00;
  setup.unknowna8 = info.unknown08;
  setup.unknownb0 = info.unknown10;
  setup.unknownb8 = info.unknown18;
  ssd::SoundParam &param = setup.m_soundParam;
  param.Init();
  param.m_base.unknown01 = m_soundGroup.unknown18;
  param.m_base.unknown02 = info.unknown1c;
  param.m_base.unknown18 = static_cast<f32>(info.unknown20);
  param.unknown48 = SoundManager::getUniqueID(info.unknown1c);
  param.m_name = ssd::TextRef(info.unknown08);
  if (info.unknown44 != 0) {
    param.m_base.unknown0c = 0.0f;
  }

  if (info.unknown38 != 0) {
    param.m_base.unknown04 = static_cast<f32>(info.unknown38) * 0.01f;
  }

  if (info.unknown3c != 0) {
    param.m_base.unknown08 = static_cast<f32>(info.unknown3c) * 0.01f;
  }

  if (info.unknown40 > 0.000001f) {
    param.m_base.unknown10 = info.unknown40;
  }

  if (info.unknown24) {
    param.m_state.unknown01 = true;
    param.m_state.unknown02 = true;
    param.m_state.unknown03 = false;
    param.m_state.unknown06 = false;
  } else {
    param.m_state.unknown01 = false;
    param.m_state.unknown02 = false;
    param.m_base.unknown0c = info.unknown2c;
    if (param.m_base.unknown0c == 0.0f) {
      param.m_base.unknown0c = 1.0f;
    }
  }

  param.m_state.unknown07 = info.unknown44 != 0;
  param.m_surround.unknown00 = info.unknown28;
  param.m_surround.unknown04 = info.unknown2c;
  param.m_surround.unknown08 = info.unknown30;
  param.m_surround.unknown0c = info.unknown34;
  return SoundSsdSource::createWave(setup);
}

mm::mtl::IntrusivePtr<SoundSsdSource> SoundSsdBank::addStream(const char *name, SoundCategory category, SoundPriority priority) {
  mm::mtl::List<SoundSsdSource *>::iterator it = findSource(name);
  if (it != unknown270.end()) {
    return *it;
  }

  SoundSsdSource::SetupInfo setup;
  setup.unknown98 = category;
  setup.unknown9c = unknown25c;
  setup.unknowna0 = name;
  ssd::SoundParam &param = setup.m_soundParam;
  param.Init();
  param.m_base.unknown00 = true;
  param.m_base.unknown02 = category;
  param.m_base.unknown18 = static_cast<f32>(priority);
  param.unknown48 = SoundManager::getUniqueID(category);
  param.m_base.unknown01 = m_soundGroup.unknown18;
  param.m_base.unknown0c = SoundSsdDriver::get()->getBgmVolume(name);
  return SoundSsdSource::createStream(setup);
}

void SoundSsdBank::update() {
  for (mm::mtl::List<SoundSsdSource *>::iterator it = unknown270.begin(); it != unknown270.end();) {
    SoundSsdSource *source = *it;
    if (source->m_RefCount == 1 && source->getSourceRefCount() == 0) {
      it = unknown270.erase(it);
      source->release();
    } else {
      ++it;
    }
  }
}

void SoundSsdBank::removeSource(SoundSsdSource *source) {
  mm::mtl::List<SoundSsdSource *>::iterator end = unknown270.end();
  for (mm::mtl::List<SoundSsdSource *>::iterator it = unknown270.begin(); it != end;) {
    mm::mtl::List<SoundSsdSource *>::iterator cur = it;
    ++it;
    if (*cur == source) {
      unknown270.erase(cur);
    }
  }
}

void SoundSsdDriver::update(const UpdateInfo &info) {
  if (!unknown1b60 || unknown1b64 == 5) {
    return;
  }

  while (true) {
    ssd::SoundHandle *handle;
    {
      ml::CSNC lock(m_criticalSectionNC);
      if (unknown878.size() == 0) {
        break;
      }
      mm::mtl::List<ssd::SoundHandle *>::iterator it = unknown878.begin();
      handle = *it;
      unknown878.erase(it);
    }
    ml::CS lock(unknown70);
    releaseHandle(handle);
  }

  for (u32 i = 1; i < CATEGORY_UNKNOWN_18; i++) {
    unknown126 &category = unknowne8[i];
    if (category.unknown48 != 0) {
      // One load of the delta time for both fades (0x71001a6d9c); the member parameter would be read again after the stores of the first fade.
      f32 deltaTime = info.unknown04;
      category.unknown14.update(deltaTime);
      category.unknown28.update(deltaTime);
      // The previous volume is read before the product is stored (ldr s2, [x8, #0x15c], 0x71001a6e40).
      f32 previous = category.m_soundCategory.unknown08.unknown04;
      category.setVolume(category.unknown14.m_masterVolumeOrg * (category.unknown3c * category.unknown10) * category.unknown28.m_masterVolumeOrg);
      if (fabsf(category.m_soundCategory.unknown08.unknown04 - previous) > 1.0e-6f) {
        unknown10->SetCategory(category.m_soundCategory);
      }
    }
  }

  updateBank();
  updatePoolMemory();
  unknown10->UpdateGameFrame(info.unknown08);
}

void SoundSsdDriver::releaseHandle(ssd::SoundHandle *handle) {
  if (handle != nullptr) {
    typedef ssd::Delegate::Object<SoundSsdDriver, ssd::SoundHandle *, ssd::SoundHandle::Notify::Type> HandleDelegate;
    HandleDelegate key;
    key.object = this;
    key.function = &SoundSsdDriver::SoundHandleDelegate;
    ssd::Delegate::Handle *delegate = handle->m_multiCast.FindDelegate(&key);
    if (delegate != nullptr) {
      handle->RemoveDelegateInternal(delegate);
      ssd::SoundMemory::unknown001(delegate);
    }
    mm::mtl::Map<ssd::SoundHandle *, SoundSsdPlayer *>::iterator it = unknown1b10.find(handle);
    if (it != unknown1b10.end()) {
      SoundSsdPlayer *player = it->second;
      m_pointerMap.remove(player->m_handle);
      unknown1b10.erase(handle);
      if (player != nullptr) {
        SsdObjectAllocator::deleteObject(player);
      }
    }
    unknown1b28.deallocate(handle);
  }
}

unsigned long long SoundSsdDriver::SoundHandleDelegate(ssd::Delegate::Handle *delegate, ssd::SoundHandle *handle, ssd::SoundHandle::Notify::Type type) {
  if (static_cast<int>(type) == 1) {
    typedef ssd::Delegate::Object<SoundSsdDriver, ssd::SoundHandle *, ssd::SoundHandle::Notify::Type> HandleDelegate;
    {
      HandleDelegate key;
      key.object = this;
      key.function = &SoundSsdDriver::SoundHandleDelegate;
      ssd::Delegate::Handle *found = handle->m_multiCast.FindDelegate(&key);
      if (found != nullptr) {
        handle->RemoveDelegateInternal(found);
        ssd::SoundMemory::unknown001(found);
      }
    }
    ml::CSNC lock(m_criticalSectionNC);
    mm::mtl::List<ssd::SoundHandle *>::iterator it = mm::mtl::find(unknown878.begin(), unknown878.end(), handle);
    if (it == unknown878.end()) {
      unknown878.insert(unknown878.end(), handle);
    }
  }
  return 0;
}

void SoundSsdDriver::updateBank() {
  ml::CS lock(unknown70);
  for (mm::mtl::List<SoundSsdBank *>::iterator it = unknown838.begin(); it != unknown838.end();) {
    SoundSsdBank *bank = *it;
    bank->update();
    if (bank->m_RefCount == 1 && bank->m_soundBank.GetReferenceCounter() == 0 && bank->m_soundBank.NumSoundEntry() == 0) {
      it = unknown838.erase(it);
      if (bank != nullptr) {
        bank->release();
      }
    } else {
      ++it;
    }
  }
}

SoundSsdBank *SoundSsdDriver::findBank(u32 id) {
  for (mm::mtl::List<SoundSsdBank *>::iterator it = unknown838.begin(); it != unknown838.end(); ++it) {
    if ((*it)->unknown25c == id) {
      return *it;
    }
  }

  return nullptr;
}

SoundSsdBank *SoundSsdDriver::findBank(const char *name) {
  u32 hash = mm::mtl::hashStrCrc(name);
  for (mm::mtl::List<SoundSsdBank *>::iterator it = unknown838.begin(); it != unknown838.end(); ++it) {
    SoundSsdBank *bank = *it;
    if (bank->unknown258 == hash && strcmp(bank->unknown154.c_str(), name) == 0) {
      return bank;
    }
  }

  return nullptr;
}

SoundSsdBank *SoundSsdDriver::findBank(const char *name) const {
  u32 hash = mm::mtl::hashStrCrc(name);
  for (mm::mtl::List<SoundSsdBank *>::const_iterator it = unknown838.begin(); it != unknown838.end(); ++it) {
    SoundSsdBank *bank = *it;
    if (bank->unknown258 == hash && strcmp(bank->unknown154.c_str(), name) == 0) {
      return bank;
    }
  }

  return nullptr;
}

SoundSsdBank *SoundSsdDriver::findBank(u32 id) const {
  for (mm::mtl::List<SoundSsdBank *>::const_iterator it = unknown838.begin(); it != unknown838.end(); ++it) {
    if ((*it)->unknown25c == id) {
      return *it;
    }
  }

  return nullptr;
}

SoundSsdPlayer *SoundSsdDriver::getPlayer(u32 id) {
  if (!m_pointerMap.isValid(id)) {
    return nullptr;
  }

  return static_cast<SoundSsdPlayer *>(m_pointerMap.getPtr(id));
}

SoundSsdPlayer *SoundSsdDriver::getPlayer(u32 id) const {
  if (!m_pointerMap.isValid(id)) {
    return nullptr;
  }

  return static_cast<SoundSsdPlayer *>(m_pointerMap.getPtr(id));
}

u32 SoundSsdBank::getActivityRatio() const {
  int count = m_soundBank.NumSoundEntry();
  return static_cast<u32>(count * 100) / static_cast<u32>(unknown260);
}

void SoundSsdBank::removeEntry(ssd::SoundEntry *entry) {
  if (entry != nullptr) {
    m_soundBank.RemoveSoundEntry(entry);
  }
}

void SoundSsdDriver::applyCategoryVolume(SoundCategory category, f32 volume) {}

bool SoundSsdDriver::isValid() const { return unknown10 != nullptr; }

// Inferred role: message method of the sound core; the game passes the address 0x71001a5e94, which returns 0 (no message output); original name unknown.
static ssd::Result unknown009(ssd::LogMessage::Type type, const char16_t *text) { return static_cast<ssd::Result>(0); }

SoundSsdDriver::SoundSsdDriver(mm::mtl::IAllocator *allocator, u32 capacity) : unknown10(nullptr), m_soundAllocator(allocator), unknown28(nullptr), unknown1b60(false) {
  unknown10 = ssd::SoundCore::NewInstance(&m_soundAllocator);
  m_listeningPoint = mm::Mat44::identity;
  ssd::SoundCore::InitParam param;
  param.unknown00.unknown00 = 2;
  param.unknown18.unknown00 = 2;
  param.unknown30 = 0x40;
  param.unknown38 = unknown009;
  param.unknown40 = ssd::LogTimeStamp::TYPE_UNKNOWN_1;
  unknown10->Init(param);
#line 1502
  unknown28 = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) ssd::SoundListener;
  unknown28->Init();
  // The game copies a default category over each of the 18 (0x71001a5b88 to 0x71001a5c48: vtable, the constants of the constructor of unknown126, the byte at 0x60 never set) and reuses the stack slot
  // of that copy (sp+0x30) for the identity matrix handed to setListeningPoint (0x71001a5dc8): without this scope the two locals have slots of their own (frame 384 bytes against the game's 320).
  {
    unknown126 category;
    for (u32 i = 0; i < CATEGORY_UNKNOWN_18; i++) {
      unknowne8[i] = category;
    }
  }
  unknown838.setAllocator(allocator);
  unknown838.reserve(0x200);
  unknown878.setAllocator(allocator);
  unknown878.reserve(capacity);
  unknown1b10.setAllocator(allocator);
  mm::Mat44 matrix = mm::Mat44::identity;
  // The game copies the identity matrix to the stack (0x71001a5dc8, memcpy of 0x40 bytes) and passes the copy to the virtual call.
  setListeningPoint(matrix);
  unknown1b28.reserve(allocator, capacity);
  m_pointerMap.reserve(allocator, capacity);
  m_pointerMap.setRange(1, 0xffffff, 0xffffff);
#line 1530
  unknown1b70 = new (FrameworkMemory::getAllocator(5), 16, __FILE__, __LINE__) csvb::CCsvbData;
  unknown1b70->Load(allocator, "sound/bgm_vol.csvb");
  unknown1b64 = 1;
  unknown1b60 = true;
}

SoundSsdDriver::~SoundSsdDriver() {
  finalize();
  if (unknown1b70 != nullptr) {
    delete unknown1b70;
    unknown1b70 = nullptr;
  }
}

bool SoundSsdDriver::isDeviceEnable() const {
  if (unknown10 != nullptr) {
    return !unknown10->unknown11;
  }

  return false;
}

const mm::Mat44 &SoundSsdDriver::getListeningPoint() const { return m_listeningPoint; }

SoundPoolMemory *SoundSsdDriver::findPoolMemory(void *pointer, u32 size) const {
  for (mm::mtl::FixedList<SoundPoolMemory *, 256>::const_iterator it = unknown8f0.begin(); it != unknown8f0.end(); ++it) {
    SoundPoolMemory *memory = *it;
    if (memory->unknown00 == pointer && memory->unknown10 == size) {
      return memory;
    }
  }

  return nullptr;
}

void SoundSsdDriver::setListeningPoint(const mm::Mat44 &matrix) {
  if (unknown10 != nullptr && unknown28 != nullptr) {
    unknown28->SetPosition(ssd::Vec3(matrix.rows[3][0], matrix.rows[3][1], matrix.rows[3][2]));
    mm::Vec3 forward(matrix.rows[0][0] * 0.0f + matrix.rows[1][0] * 0.0f - matrix.rows[2][0],
                     matrix.rows[0][1] * 0.0f + matrix.rows[1][1] * 0.0f - matrix.rows[2][1],
                     matrix.rows[0][2] * 0.0f + matrix.rows[1][2] * 0.0f - matrix.rows[2][2]);
    forward.unknown001();
    unknown28->SetOrientation(ssd::Vec3(forward.x, forward.y, forward.z), ssd::Vec3(0.0f, 1.0f, 0.0f));
    m_listeningPoint = matrix;
  }
}

u32 SoundSsdDriver::playBgm(const char *name, f32 volume, bool ignorePause, int loopCount, SoundCategory category) {
  ml::CS lock(unknown70);
  return playStream(name, volume, ignorePause, category, SOUND_PRIORITY_UNKNOWN_255, findBank("SystemBgmBank"), SOUND_TYPE_UNKNOWN_1);
}

u32 SoundSsdDriver::playVoice(const char *name, f32 volume, bool ignorePause, SoundCategory category) {
  ml::CS lock(unknown70);
  return playStream(name, volume, ignorePause, category, SOUND_PRIORITY_UNKNOWN_254, findBank("SystemVoiceBank"), SOUND_TYPE_UNKNOWN_2);
}

u32 SoundSsdDriver::playStream(const char *name, f32 volume, bool ignorePause, SoundCategory category, SoundPriority priority, SoundSsdBank *bank, SoundType type) {
  if (bank == nullptr) {
    return 0;
  }

  mm::mtl::FixStr<256> path;
  unknown008(path, name);
  mm::mtl::replacestr(path, ".wav", ".nop");
  if (!ml::DevFileTh::checkValidFileBlock(path.c_str())) {
    return 0;
  }

  mm::mtl::IntrusivePtr<SoundSsdSource> source = bank->addStream(path.c_str(), category, priority);
  if (source->unknown18 != nullptr) {
    ssd::SoundHandle *handle = unknown1b28.allocate();
    if (handle != nullptr) {
      handle->Init();
      SoundPlayerSetupParam param;
      param.unknown00 = FrameworkMemory::getAllocator(5);
      param.unknown08 = source;
      param.unknown10.unknown00 = handle;
      param.unknown10.unknown14 = volume;
      param.unknown10.unknown24 = bank->unknown25c;
      param.unknown10.unknown10 = category;
      param.unknown10.unknown28 = type;
      // __LINE__ must be 2507 as in the original file: it is the line argument of operator new.
#line 2507
      SoundSsdPlayer *player = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) SoundSsdPlayer(param);
      if (player != nullptr) {
        // The statements up to AddDelegateInternal are those of playSeLocal, written out: as a helper of both (inlined, 167 and 237 instructions like the game) the MapPair of the insert
        // takes the first stack slot and every offset of the frame differs from the game's (first difference at 0x71001a8370 here, 0x71001a904c in playSeLocal).
        u32 result = registPlayer(player, type);
        unknown1b10.insert(mm::mtl::MapPair<ssd::SoundHandle *, SoundSsdPlayer *>(handle, player));
        player->setHandle(result);
        typedef ssd::Delegate::Object<SoundSsdDriver, ssd::SoundHandle *, ssd::SoundHandle::Notify::Type> HandleDelegate;
        ssd::Allocator::Block *block = ssd::SoundMemory::allocator_->NewInstanceImpl(sizeof(HandleDelegate), 1, 16);
        HandleDelegate *delegate = nullptr;
        if (block != nullptr) {
          delegate = new (block->unknown08) HandleDelegate;
        }

        delegate->object = this;
        delegate->function = &SoundSsdDriver::SoundHandleDelegate;
        handle->AddDelegateInternal(delegate);
        if (ignorePause) {
          if (player->prepare()) {
            return result;
          }
        } else {
          if (player->play()) {
            return result;
          }
        }

        handle->Stop(0.0f);
      }

      releaseHandle(handle);
    }
  }

  return 0;
}

// The returns inside the scope of the parameter block give the game's single destructor of the parameter and the flag (cbnz w20) of its cleanup; a result variable assigned on the failure paths
// and returned at the end gives a select or a second epilogue (165 to 173 instructions against 167). With the function defined here the by-value source of playSe and playSeEx is released
// through the register, which is the reason those two match (clang infers nocapture readonly for the parameter).
u32 SoundSsdDriver::playSeLocal(mm::mtl::IntrusivePtr<SoundSsdSource> source, SoundPack *pack, f32 volume, SoundCategory category) {
  if (source.get() != nullptr && source->unknown18 != nullptr) {
    ssd::SoundHandle *handle = unknown1b28.allocate();
    if (handle != nullptr) {
      handle->Init();
      SoundPlayerSetupParam param;
      param.unknown00 = FrameworkMemory::getAllocator(5);
      param.unknown08 = source;
      param.unknown10.unknown00 = handle;
      param.unknown10.unknown14 = volume;
      param.unknown10.unknown24 = source->unknown28;
      param.unknown10.unknown28 = SOUND_TYPE_UNKNOWN_3;
      if (category == 0) {
        category = pack->unknown0c;
      }

      param.unknown10.unknown10 = category;
      // __LINE__ must be 2691 as in the original file: it is the line argument of operator new.
#line 2691
      SoundSsdPlayer *player = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) SoundSsdPlayer(param);
      if (player != nullptr) {
        u32 result = registPlayer(player, SOUND_TYPE_UNKNOWN_3);
        unknown1b10.insert(mm::mtl::MapPair<ssd::SoundHandle *, SoundSsdPlayer *>(handle, player));
        player->setHandle(result);
        // The delegate is built from the allocator block as written: the game (0x71001a9144-0x71001a917c) keeps the null test of the block, default-initialises the object (vtable and links only) and
        // then stores the object and the function through a pointer that is null when the block is. ssd::Allocator::unknown002<T>(1) value-initialises and, with the unconditional stores below,
        // makes clang drop the null path and zero the members (161 instructions against 167).
        typedef ssd::Delegate::Object<SoundSsdDriver, ssd::SoundHandle *, ssd::SoundHandle::Notify::Type> HandleDelegate;
        ssd::Allocator::Block *block = ssd::SoundMemory::allocator_->NewInstanceImpl(sizeof(HandleDelegate), 1, 16);
        HandleDelegate *delegate = nullptr;
        if (block != nullptr) {
          delegate = new (block->unknown08) HandleDelegate;
        }

        delegate->object = this;
        delegate->function = &SoundSsdDriver::SoundHandleDelegate;
        handle->AddDelegateInternal(delegate);
        if (player->play()) {
          return result;
        }

        handle->Stop(0.0f);
      }

      releaseHandle(handle);
    }
  }

  return 0;
}

u32 SoundSsdDriver::playSe(const char *name, SoundPack *pack, f32 volume, SoundCategory category) {
  u32 handle = 0;
  if (pack != nullptr) {
    ml::CS lock(unknown70);
    mm::mtl::IntrusivePtr<SoundSsdSource> source = pack->findSource(name);
    if (source.get() != nullptr) {
      handle = playSeLocal(source, pack, volume, category);
    }
  }

  return handle;
}

u32 SoundSsdDriver::playSe(u32 id, SoundPack *pack, f32 volume, SoundCategory category) {
  u32 handle = 0;
  if (pack != nullptr) {
    ml::CS lock(unknown70);
    mm::mtl::IntrusivePtr<SoundSsdSource> source = pack->findSourceFromID(id);
    if (source.get() != nullptr) {
      handle = playSeLocal(source, pack, volume, category);
    }
  }

  return handle;
}

u32 SoundSsdDriver::playSeEx(const SoundPlayInfo &info, SoundResult &result) {
  result.unknown00 = 0;
  result.unknown04 = 3;
  if (info.m_soundPack != nullptr) {
    ml::CS lock(unknown70);
    mm::mtl::IntrusivePtr<SoundSsdSource> source = info.m_soundPack->findSourceFromID(info.unknown08);
    if (source.get() != nullptr) {
      result.unknown00 = playSeLocal(source, info.m_soundPack, info.unknown0c, info.unknown10);
      result.unknown04 = result.unknown00 != 0 ? 0 : 3;
      if (info.unknown14) {
        setPos(result.unknown00, info.unknown20);
      }
    }

    return result.unknown00;
  }

  return 0;
}

void SoundSsdDriver::removeBank(const char *name) {
  u32 hash = mm::mtl::hashStrCrc(name);
  for (mm::mtl::List<SoundSsdBank *>::iterator it = unknown838.begin(); it != unknown838.end(); ++it) {
    SoundSsdBank *bank = *it;
    if (bank->unknown258 == hash && strcmp(bank->unknown154.c_str(), name) == 0) {
      unknown838.erase(it);
      if (bank != nullptr) {
        bank->release();
      }

      return;
    }
  }
}

// Inferred role: typed call of GetPlatformDataImpl; the game loads the name before the virtual call, a direct call does not match; original name unknown.
static inline nn::audio::AudioRendererConfig *unknown007(ssd::SoundCore *core, const char *name) { return static_cast<nn::audio::AudioRendererConfig *>(core->GetPlatformDataImpl(name)); }

inline nn::audio::AudioRendererConfig *SoundSsdDriver::unknown004() {
  nn::audio::AudioRendererConfig *config = nullptr;
  if (get() != nullptr) {
    ssd::SoundCore *core = get()->unknown10;
    if (core != nullptr) {
      config = unknown007(core, ssd::SoundCore::audioRendererConfigName_);
    }
  }

  return config;
}

void SoundSsdDriver::attachPoolMemory(void *memory, u32 size) {
  ml::CS lock(unknownc0);
  if (findPoolMemory(memory, size) == nullptr) {
    // __LINE__ must be 1570 as in the original file: it is the line argument of operator new.
#line 1570
    SoundPoolMemory *pool = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) SoundPoolMemory(memory, size);
    NN_ABORT_UNLESS(nn::audio::AcquireMemoryPool(unknown004(), &pool->unknown08, memory, size));
    NN_ABORT_UNLESS(nn::audio::RequestAttachMemoryPool(&pool->unknown08));
    unknown8f0.push_back(pool);
  }
}

inline void SoundSsdDriver::unknown005(SoundPoolMemory *pool) {
  if (pool->unknown14 == SoundPoolMemory::STATE_UNKNOWN_1) {
    MM_VERIFY(unknown004());
    nn::audio::RequestDetachMemoryPool(&pool->unknown08);
    pool->unknown14 = SoundPoolMemory::STATE_UNKNOWN_2;
  } else if (pool->unknown00 == nullptr) {
    pool->unknown14 = SoundPoolMemory::STATE_UNKNOWN_3;
  }
}

// The game has no symbol for this destructor: it is inlined into SsdObjectAllocator::deleteObject<SoundPoolMemory> (1.0.0: 0x71001a6a04).
inline SoundPoolMemory::~SoundPoolMemory() {
  SoundSsdDriver::unknown005(this);
  if (unknown14 == STATE_UNKNOWN_2) {
    if (nn::audio::GetMemoryPoolState(&unknown08) == nn::audio::MemoryPoolState_UNKNOWN_3) {
      nn::audio::ReleaseMemoryPool(SoundSsdDriver::unknown004(), &unknown08);
      unknown006();
    }
  }

  unknown14 = STATE_UNKNOWN_3;
}

template <typename T> void SsdObjectAllocator::deleteObject(T *object) {
  object->~T();
  mtl::MemManager::deallocate(object, 0, false);
}

void SoundSsdDriver::detachPoolMemory(void *memory, u32 size) {
  ml::CS lock(unknownc0);
  SoundPoolMemory *pool = findPoolMemory(memory, size);
  if (pool != nullptr) {
    unknown005(pool);
  }
}

bool SoundSsdDriver::finalize() {
  if (unknown10 == nullptr) {
    return unknown1b64 == 5;
  }

  u32 state = unknown1b64;
  switch (state) {
  case 1:
    pauseAll(false, 0.0f);
    stopAll();
    state = 2;
    unknown1b64 = state;
    break;
  case 2:
    if (unknown10->GetNumPlaySound() != 0) {
      return false;
    }

    for (mm::mtl::FixedList<SoundPoolMemory *, 256>::iterator it = unknown8f0.begin(); it != unknown8f0.end(); ++it) {
      unknown005(*it);
    }

    unknown1b64 = 3;
    unknown1b68 = 15;
    state = 3;
    break;
  case 3:
    if (--unknown1b68 > 0) {
      return false;
    }

    updatePoolMemory();
    if (unknown8f0.size() != 0) {
      return false;
    }

    unknown1b60 = false;
    destroyResourceAll();
    state = 4;
    unknown1b64 = state;
    break;
  case 4: {
    unknown1b28.destroy();
    ssd::SoundListener *listener = unknown28;
    if (listener != nullptr) {
      listener->~SoundListener();
      mtl::MemManager::deallocate(listener, 0, false);
      unknown28 = nullptr;
    }

    unknown10->Quit(false);
    ssd::SoundCore::DeleteInstance();
    unknown10 = nullptr;
    state = 5;
    unknown1b64 = state;
    break;
  }
  }

  return state == 5;
}

void SoundSsdDriver::updatePoolMemory() {
  ml::CS lock(unknownc0);
  for (mm::mtl::FixedList<SoundPoolMemory *, 256>::iterator it = unknown8f0.begin(); it != unknown8f0.end(); ++it) {
    SoundPoolMemory *pool = *it;
    if (pool->unknown14 == SoundPoolMemory::STATE_UNKNOWN_2) {
      if (nn::audio::GetMemoryPoolState(&pool->unknown08) == nn::audio::MemoryPoolState_UNKNOWN_3) {
        nn::audio::ReleaseMemoryPool(unknown004(), &pool->unknown08);
        pool->unknown006();
      }

      pool->unknown14 = SoundPoolMemory::STATE_UNKNOWN_3;
      it = unknown8f0.erase(it);
      if (pool != nullptr) {
        SsdObjectAllocator::deleteObject(pool);
      }
    }
  }
}

void SoundSsdDriver::setMasterVolume(f32 volume) {
  if (unknown10 != nullptr) {
    for (u32 i = 1; i < CATEGORY_UNKNOWN_18; i++) {
      unknowne8[i].unknown3c = volume;
      unknown10->SetCategory(unknowne8[i].m_soundCategory);
    }
  }
}

u32 SoundSsdDriver::getSoundHandleForFw(ssd::SoundHandle *handle) {
  mm::mtl::Map<ssd::SoundHandle *, SoundSsdPlayer *>::iterator it = unknown1b10.find(handle);
  if (it != unknown1b10.end() && it->second != nullptr) {
    return it->second->m_handle;
  }

  return 0;
}

SoundSsdSource::~SoundSsdSource() {
  if (m_soundSsdBank != nullptr) {
    m_soundSsdBank->removeEntry(unknown18);
  }

  ssd::SoundEntry *entry = unknown18;
  if (entry != nullptr) {
    entry->~SoundEntry();
    mtl::MemManager::deallocate(entry, 0, false);
    unknown18 = nullptr;
  }

  ssd::WaveSource *wave = unknown10;
  if (wave != nullptr) {
    wave->~WaveSource();
    mtl::MemManager::deallocate(wave, 0, false);
    unknown10 = nullptr;
  }

  m_soundSsdBank->removeSource(this);
}

bool SoundSsdSource::isLoop() const {
  if (unknown10 != nullptr) {
    return unknown10->unknown44.unknown0c;
  }

  return false;
}

int SoundSsdSource::getSourceRefCount() const {
  if (unknown10 != nullptr) {
    return unknown10->unknown6c;
  }

  return 0;
}

const ssd::SoundParam &SoundSsdSource::getSoundParam() const {
  if (unknown18 != nullptr) {
    return unknown18->m_soundParam;
  }

  static ssd::SoundParam param;
  static bool isInit = false;
  if (!isInit) {
    isInit = true;
    param.Init();
  }
  return param;
}

// The game (0x71001a3e10) copies the state with a 44 byte memcpy after the reference count of the source and stores the handle, the -1.0f and the flags after it, so the state is assigned and
// the three members are set in the body: initialisers in the list copy 0x30 bytes (see unknown127). The flag bit 0 of the source (0x240) is the stream flag of the player, bit 3 the listener.
SoundSsdPlayer::SoundSsdPlayer(const SoundPlayerSetupParam &param) : unknown78(param.unknown00), unknown80(param.unknown08) {
  unknown88 = param.unknown10;
  m_handle = 0;
  _bc = -1.0f;
  unknownc4 = 0;
  unknownc8 = 0;
  m_soundActor3D.Init();
  m_soundActor3D.SetVolume(1.0f, 0.0f);
  m_soundActor3D.SetListener(param.unknown10.unknown08);
  m_soundActor3D.SetPosition(ssd::Vec3(0.0f, 0.0f, 0.0f));
  m_soundActor3D.SetVelocity(ssd::Vec3(0.0f, 0.0f, 0.0f));
  m_soundActor3D.SetCategoryId(param.unknown10.unknown10);
  if ((param.unknown08->unknown240 & SoundSsdSource::FLAG_UNKNOWN_0) != 0) {
    unknownc4 |= FLAG_UNKNOWN_2;
  }

  if (param.unknown10.unknown08 != nullptr) {
    unknownc4 |= FLAG_UNKNOWN_3;
  } else {
    unknownc4 &= ~FLAG_UNKNOWN_3;
  }
}

// The game calls SoundActor::Quit (1.0.0: 0x710098df8c), not the SoundActor3D override.
SoundSsdPlayer::~SoundSsdPlayer() { m_soundActor3D.SoundActor::Quit(); }

bool SoundSsdPlayer::getTotalTime(f32 &time) const {
  time = 0.0f;
  if ((unknownc4 & FLAG_UNKNOWN_2) != 0 && isValid()) {
    return unknown88.unknown00->GetDataTime(&time) >= 0;
  }

  return false;
}

bool SoundSsdPlayer::isValid() const { return unknown88.unknown00 != nullptr && unknown88.unknown00->IsValidHandle(); }

bool SoundSsdPlayer::setPlayTime(f32 time) {
  if ((unknownc4 & FLAG_UNKNOWN_2) != 0 && isValid()) {
    return unknown88.unknown00->SetPlayTime(time) >= 0;
  }

  return false;
}

bool SoundSsdPlayer::getPlayTime(f32 &time) const {
  time = 0.0f;
  if ((unknownc4 & FLAG_UNKNOWN_2) != 0 && isValid()) {
    return unknown88.unknown00->GetPlayTime(&time) >= 0;
  }

  return false;
}

bool SoundSsdPlayer::is3DSource() const {
  if (isValid()) {
    return (unknown80->unknown240 & SoundSsdSource::FLAG_UNKNOWN_1) != 0;
  }

  return false;
}

bool SoundSsdPlayer::is3D() const {
  if (!isValid()) {
    return false;
  }

  bool isSource3D = is3DSource();
  bool hasListener = (unknownc4 & FLAG_UNKNOWN_3) != 0;
  return isSource3D && hasListener;
}

bool SoundSsdPlayer::isLoop() const {
  if (isValid()) {
    ssd::WaveSource *source = unknown80->unknown10;
    if (source != nullptr) {
      return source->unknown44.unknown0c;
    }
  }

  return false;
}

bool SoundSsdPlayer::setRemainLoopCount(int count) {
  if ((unknownc4 & FLAG_UNKNOWN_2) != 0 && isValid()) {
    return unknown88.unknown00->SetRemainLoopCount(count) >= 0;
  }

  return false;
}

bool SoundSsdPlayer::getRemainLoopCount(int &count) const {
  count = 0;
  if ((unknownc4 & FLAG_UNKNOWN_2) != 0 && isValid()) {
    return unknown88.unknown00->GetRemainLoopCount(&count) >= 0;
  }

  return false;
}

void SoundSsdPlayer::pause(bool isPause, f32 time) {
  if (!isValid()) {
    return;
  }

  if (isPause) {
    if (unknownc8 == 0) {
      unknown88.unknown00->Pause(true, time);
    }

    unknownc8++;
  } else if (unknownc8 > 0) {
    unknownc8--;
    if (unknownc8 == 0) {
      unknown88.unknown00->Pause(false, time);
    }
  }
}

bool SoundSsdPlayer::isPause() const { return unknownc8 > 0; }

void SoundSsdPlayer::setCategory(SoundCategory category) {
  this->unknown88.unknown10 = category;
  if (isValid()) {
    unknown88.unknown00->SetCategoryId(this->unknown88.unknown10);
  }
}

void SoundSsdPlayer::setListener(ssd::SoundListener *listener) {
  if (listener != nullptr && unknown88.unknown00 != nullptr && !is3DSource()) {
    return;
  }

  if (listener != nullptr) {
    unknownc4 |= FLAG_UNKNOWN_3;
  } else {
    unknownc4 &= ~FLAG_UNKNOWN_3;
  }

  this->unknown88.unknown08 = listener;
  m_soundActor3D.SetListener(listener);
}

bool SoundSsdPlayer::play() {
  long result = m_soundActor3D.Play(unknown88.unknown00, unknown80->unknown18, unknown88.unknown14, 0.0f);
  if (isValid()) {
    unknown88.unknown00->SetCategoryId(unknown88.unknown10);
  }

  return result >= 0;
}

bool SoundSsdPlayer::prepare() {
  if (unknown80->unknown18 == nullptr) {
    return false;
  }

  long result = unknown88.unknown00->Prepare(unknown80->unknown18);
  unknown88.unknown00->SetCategoryId(unknown88.unknown10);
  return result >= 0;
}

bool SoundSsdPlayer::start() {
  if (unknown88.unknown00->GetState() == 8) {
    return unknown88.unknown00->Start(&m_soundActor3D, unknown88.unknown14, unknown88.unknown18) >= 0;
  }

  return false;
}

void SoundSsdPlayer::setVolume(f32 volume, f32 time) {
  if (isValid()) {
    this->unknown88.unknown14 = volume;
    unknown88.unknown00->SetCategoryId(unknown88.unknown10);
    unknown88.unknown00->SetVolume(volume, time);
  }
}

f32 SoundSsdPlayer::getVolume(SoundVolumeType type) const {
  f32 result = 0.0f;
  if (isValid()) {
    switch (type) {
    case SOUND_VOLUME_TYPE_UNKNOWN_0:
      result = unknown88.unknown00->unknown84.unknown00;
      break;
    case SOUND_VOLUME_TYPE_UNKNOWN_1:
      result = unknown88.unknown00->GetDistanceVolume();
      break;
    case SOUND_VOLUME_TYPE_UNKNOWN_2:
      result = unknown88.unknown00->unknownb8;
      break;
    }
  }

  return result;
}

void SoundSsdPlayer::setPitch(f32 pitch, f32 time) {
  if (isValid()) {
    this->unknown88.unknown1c = pitch;
    unknown88.unknown00->SetPitch(pitch, time);
  }
}

void SoundSsdPlayer::setPan(f32 pan, f32 time) {
  if (isValid()) {
    this->unknown88.unknown20 = pan;
    unknown88.unknown00->SetPan(pan, time);
  }
}

void SoundSsdPlayer::setPos(const mm::Vec3 &position) { setPos(position.x, position.y, position.z); }

void SoundSsdPlayer::setPos(f32 x, f32 y, f32 z) {
  ssd::Vec3 actorPosition(x, y, z);
  m_soundActor3D.SetPosition(actorPosition);
}

void SoundSsdPlayer::getPos(mm::Vec3 &position) const {
  position.x = m_soundActor3D.unknown44.x;
  position.y = m_soundActor3D.unknown44.y;
  position.z = m_soundActor3D.unknown44.z;
}

int SoundSsdPlayer::getState() const {
  if (unknown88.unknown00 != nullptr) {
    return unknown88.unknown00->GetState();
  }

  return -1;
}

bool SoundSsdPlayer::isReady() const { return unknown88.unknown00 != nullptr && unknown88.unknown00->GetState() == 8; }

bool SoundSsdPlayer::isPreparing() const {
  if (unknown88.unknown00 == nullptr) {
    return false;
  }

  int state = unknown88.unknown00->GetState();
  return state == 6 || state == 7 || state == 5;
}

bool SoundSsdPlayer::isPlaying() const { return unknown88.unknown00 != nullptr && unknown88.unknown00->IsPlay(); }

void SoundSsdPlayer::progress(f32 deltaTime) {}

bool SoundSsdPlayer::canDestroy() const {
  if ((unknownc4 & FLAG_UNKNOWN_1) != 0) {
    return true;
  }

  if (unknown88.unknown00 == nullptr) {
    return false;
  }

  int state = unknown88.unknown00->GetState();
  return state == 0 || state == 4;
}

void SoundSsdPlayer::setHandle(u32 handle) { m_handle = handle; }

void SoundSsdPlayer::stop(f32 time) {
  if (isValid()) {
    unknown88.unknown14 = 0.0f;
    unknownc8 = 0;
    unknown88.unknown00->Stop(time);
    m_soundActor3D.Stop(time);
  }
}

bool SoundSsdDriver::isValid(u32 handle) const {
  ml::CS lock(unknown70);
  return m_pointerMap.isValid(handle);
}

bool SoundSsdDriver::isPlaying(u32 handle) const {
  ml::CS lock(unknown70);
  const SoundSsdPlayer *player = getPlayer(handle);
  return player != nullptr && player->isPlaying();
}

bool SoundSsdDriver::isReady(u32 handle) const {
  ml::CS lock(unknown70);
  const SoundSsdPlayer *player = getPlayer(handle);
  return player != nullptr && player->isReady();
}

bool SoundSsdDriver::isPreparing(u32 handle) const {
  ml::CS lock(unknown70);
  const SoundSsdPlayer *player = getPlayer(handle);
  return player != nullptr && player->isPreparing();
}

bool SoundSsdDriver::isPause(u32 handle) const {
  ml::CS lock(unknown70);
  const SoundSsdPlayer *player = getPlayer(handle);
  return player != nullptr && player->isPause();
}

bool SoundSsdDriver::isLoop(u32 handle) {
  unknown001 access(*this, handle);
  return access.m_soundSsdPlayer != nullptr && access.m_soundSsdPlayer->isLoop();
}

void SoundSsdDriver::setCategory(u32 handle, SoundCategory category) {
  unknown001 access(*this, handle);
  if (access.m_soundSsdPlayer != nullptr) {
    access.m_soundSsdPlayer->setCategory(category);
  }
}

SoundCategory SoundSsdDriver::getCategory(u32 handle) {
  unknown001 access(*this, handle);
  SoundCategory category = static_cast<SoundCategory>(0);
  if (access.m_soundSsdPlayer != nullptr) {
    category = access.m_soundSsdPlayer->unknown88.unknown10;
  }

  return category;
}

void SoundSsdDriver::setVolume(u32 handle, f32 volume, f32 time) {
  unknown001 access(*this, handle);
  if (access.m_soundSsdPlayer != nullptr) {
    access.m_soundSsdPlayer->setVolume(volume, time);
  }
}

f32 SoundSsdDriver::getBgmVolume(const char *name) {
  f32 volume = 1.0f;
  if (name != nullptr) {
    for (const char *p = name; *p != '\0'; p++) {
      if (*p == '/' || *p == '\\') {
        name = p + 1;
      }
    }
    for (int i = 0; i < unknown1b70->GetRowCount(); i++) {
      // The table entry is the file name without its extension.
      const char *a = name;
      const char *b = unknown1b70->GetString(i, 0);
      while (true) {
        const char c = *a++;
        const char d = *b++;
        if ((c == '.' || c == '\0') && d == '\0') {
          return unknown1b70->GetFloat(i, 1);
        }
        if (c != d) {
          break;
        }
      }
    }
  }
  return volume;
}

f32 SoundSsdDriver::getVolume(u32 handle, SoundVolumeType type) {
  unknown001 access(*this, handle);
  f32 volume = 0.0f;
  if (access.m_soundSsdPlayer != nullptr) {
    volume = access.m_soundSsdPlayer->getVolume(type);
  }

  return volume;
}

void SoundSsdDriver::setPitch(u32 handle, f32 pitch, f32 time) {
  unknown001 access(*this, handle);
  if (access.m_soundSsdPlayer != nullptr) {
    access.m_soundSsdPlayer->setPitch(mm::clamp(pitch, 0.0f, 8.0f), time);
  }
}

void SoundSsdDriver::setPan(u32 handle, f32 pan, f32 time) {
  unknown001 access(*this, handle);
  if (access.m_soundSsdPlayer != nullptr) {
    access.m_soundSsdPlayer->setPan(mm::clamp(pan, -1.0f, 1.0f), time);
  }
}

void SoundSsdDriver::setPos(u32 handle, const mm::Vec3 &position) {
  unknown001 access(*this, handle);
  if (access.m_soundSsdPlayer != nullptr && access.m_soundSsdPlayer->is3DSource()) {
    access.m_soundSsdPlayer->setListener(unknown28);
    access.m_soundSsdPlayer->setPos(position);
  }
}

bool SoundSsdDriver::setPlayTime(u32 handle, f32 time) {
  unknown001 access(*this, handle);
  return access.m_soundSsdPlayer != nullptr && access.m_soundSsdPlayer->setPlayTime(time);
}

bool SoundSsdDriver::getPlayTime(u32 handle, f32 &time) {
  ml::CS lock(unknown70);
  time = 0.0f;
  SoundSsdPlayer *player = m_pointerMap.isValid(handle) ? getPlayer(handle) : nullptr;
  return player != nullptr && player->getPlayTime(time);
}

bool SoundSsdDriver::getTotalTime(u32 handle, f32 &time) {
  ml::CS lock(unknown70);
  time = 0.0f;
  SoundSsdPlayer *player = m_pointerMap.isValid(handle) ? getPlayer(handle) : nullptr;
  return player != nullptr && player->getTotalTime(time);
}

bool SoundSsdDriver::setRemainLoopCount(u32 handle, int count) {
  unknown001 access(*this, handle);
  return access.m_soundSsdPlayer != nullptr && access.m_soundSsdPlayer->setRemainLoopCount(count);
}

bool SoundSsdDriver::getRemainLoopCount(u32 handle, int &count) {
  ml::CS lock(unknown70);
  count = 0;
  SoundSsdPlayer *player = m_pointerMap.isValid(handle) ? getPlayer(handle) : nullptr;
  return player != nullptr && player->getRemainLoopCount(count);
}

void SoundSsdDriver::pause(u32 handle, bool isPause, f32 time) {
  unknown001 access(*this, handle);
  if (access.m_soundSsdPlayer != nullptr) {
    access.m_soundSsdPlayer->pause(isPause, time);
  }
}

bool SoundSsdDriver::startBgm(u32 handle) {
  ml::CS lock(unknown70);
  SoundSsdPlayer *player = static_cast<SoundSsdPlayer *>(m_pointerMap.getPtr(handle));
  return player != nullptr && player->isReady() && player->start();
}

bool SoundSsdDriver::startVoice(u32 handle) {
  ml::CS lock(unknown70);
  SoundSsdPlayer *player = static_cast<SoundSsdPlayer *>(m_pointerMap.getPtr(handle));
  return player != nullptr && player->isReady() && player->start();
}

bool SoundSsdDriver::stopSound(u32 handle, f32 time) {
  SoundSsdPlayer *player = getPlayer(handle);
  if (player == nullptr) {
    return false;
  }

  player->stop(time);
  return true;
}

void SoundSsdDriver::stopSoundAll(SoundType type, f32 time) {
  for (PtrMapIterator it = m_pointerMap.begin(); it != m_pointerMap.end(); ++it) {
    const SoundSsdPlayer *player = static_cast<const SoundSsdPlayer *>(*it);
    if (player != nullptr && (player->m_handle >> 24) == static_cast<u32>(type)) {
      stopSound(player->m_handle, time);
    }
  }
}

void SoundSsdDriver::pauseAll(bool isPause, f32 time) {
  ml::CS lock(unknown70);
  for (PtrMapIterator it = m_pointerMap.begin(); it != m_pointerMap.end(); ++it) {
    SoundSsdPlayer *player = static_cast<SoundSsdPlayer *>(*it);
    if (player != nullptr) {
      player->pause(isPause, time);
    }
  }
}

u32 SoundSsdDriver::findSe(const char *name) const {
  ml::CS lock(unknown70);
  for (PtrMapIterator it = m_pointerMap.begin(); it != m_pointerMap.end();) {
    const SoundSsdPlayer *player = static_cast<const SoundSsdPlayer *>(*it);
    ++it;
    if (player != nullptr && player->unknown88.unknown28 == SOUND_TYPE_UNKNOWN_3 && strcmp(player->unknown80->unknown134.c_str(), name) == 0) {
      return 1;
    }
  }

  return 0;
}

bool SoundSsdDriver::isLoop(u32 id, SoundPack *pack) {
  if (pack == nullptr) {
    return false;
  }

  ml::CS lock(unknown70);
  mm::mtl::IntrusivePtr<SoundSsdSource> source = pack->findSourceFromID(id);
  if (source.get() == nullptr) {
    return false;
  }

  return source->isLoop();
}

void SoundSsdDriver::pauseCategory(SoundCategory category, bool isPause, f32 time) {
  ml::CS lock(unknown70);
  for (PtrMapIterator it = m_pointerMap.begin(); it != m_pointerMap.end(); ++it) {
    SoundSsdPlayer *player = static_cast<SoundSsdPlayer *>(*it);
    if (player != nullptr && player->unknown88.unknown10 == category) {
      player->pause(isPause, time);
    }
  }
}

void SoundSsdDriver::setCategoryPitch(SoundCategory category, f32 pitch, f32 time) {
  if (unknown10 != nullptr) {
    ml::CS lock(unknown70);
    for (PtrMapIterator it = m_pointerMap.begin(); it != m_pointerMap.end(); ++it) {
      SoundSsdPlayer *player = static_cast<SoundSsdPlayer *>(*it);
      if (player != nullptr && player->unknown88.unknown10 == category && player->isValid()) {
        player->unknown88.unknown1c = pitch;
        player->unknown88.unknown00->SetPitch(pitch, time);
      }
    }

    unknown126 *found = findCategory(category);
    if (found != &unknowne8[CATEGORY_UNKNOWN_18]) {
      found->unknown44 = pitch;
    }
  }
}

void SoundSsdDriver::updateDebugInfoLocal(mm::mtl::FixedVector<SoundHandleDebugInfo, 128> &handles) {}

void SoundSsdDriver::updateDebugInfoLocal(mm::mtl::FixedVector<SoundCategoryDebugInfo, 18> &categories) {}

void SoundSsdDriver::updateDebugInfo(mm::mtl::FixedVector<SoundHandleDebugInfo, 128> &handles, mm::mtl::FixedVector<SoundCategoryDebugInfo, 18> &categories) {}

void SoundSsdDriver::stopBgmAll() {
  ml::CS lock(unknown70);
  stopSoundAll(SOUND_TYPE_UNKNOWN_1, 0.0f);
}

void SoundSsdDriver::stopVoiceAll() {
  ml::CS lock(unknown70);
  stopSoundAll(SOUND_TYPE_UNKNOWN_2, 0.0f);
}

void SoundSsdDriver::stopSeAll() {
  ml::CS lock(unknown70);
  stopSoundAll(SOUND_TYPE_UNKNOWN_3, 0.0f);
}

void SoundSsdDriver::stopAll() {
  for (mm::mtl::List<SoundSsdBank *>::iterator it = unknown838.begin(); it != unknown838.end(); ++it) {
    (*it)->stopAll();
  }

  if (unknown10 != nullptr) {
    unknown10->StopSound(0.0f);
  }
}

void SoundSsdDriver::destroyResourceAll() {
  while (!unknown838.empty()) {
    SoundSsdBank *bank = *unknown838.begin();
    bank->destroy();
    if (bank != nullptr) {
      bank->release();
    }
    unknown838.erase(unknown838.begin());
  }
}

bool SoundSsdDriver::stopBgm(u32 handle, f32 time) {
  ml::CS lock(unknown70);
  return stopSound(handle, time);
}

bool SoundSsdDriver::stopVoice(u32 handle, f32 time) {
  ml::CS lock(unknown70);
  return stopSound(handle, time);
}

bool SoundSsdDriver::stopSe(u32 handle, f32 time) {
  ml::CS lock(unknown70);
  return stopSound(handle, time);
}

SoundSsdBank *SoundSsdBank::create(const char *name, SoundCategory category, u32 maxSound) {
  SoundSsdBank *bank = SoundSsdDriver::get()->findBank(name);
  if (bank != nullptr) {
    bank->addRef();
    return bank;
  }

  SoundBankSetup setup;
  setup.unknown00 = FrameworkMemory::getAllocator(5);
  setup.unknown08 = m_bankUniqueID.unknown001();
  setup.unknown10 = name;
  setup.unknown18 = category;
  setup.unknown1c = maxSound;
  // __LINE__ must be 1118 as in the original file: it is the line argument of operator new.
#line 1118
  bank = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) SoundSsdBank(setup);
  bank->addRef();
  SoundSsdDriver::get()->registBank(name, bank);
  return bank;
}

void SoundSsdDriver::registBank(const char *name, SoundSsdBank *bank) {
  for (mm::mtl::List<SoundSsdBank *>::iterator it = unknown838.begin(); it != unknown838.end(); ++it) {
    if (*it == bank) {
      return;
    }
  }

  unknown838.push_back(bank);
  bank->addRef();
}

SoundSsdBank::SoundSsdBank(const SoundBankSetup &setup) : unknown268(setup.unknown00) {
  unknown25c = setup.unknown08;
  unknown154 = setup.unknown10;
  unknown258 = mm::mtl::hashStrCrc(unknown154.c_str());
  unknown150 = setup.unknown18;
  // The game computes the capacity (0x71001a4bc8, csel) before it sets the allocator of the list (P2: places the
  // computation before the load of the allocator).
  u32 capacity = mm::max(setup.unknown1c, 256u);
  unknown270.setAllocator(unknown268);
  unknown270.reserve(capacity);
  m_soundBank.Init(unknown25c, unknown154.c_str());
  // The game stores the default group values again after Init, as one 64-bit store (0x71001a4bc8, str x8, [x19,
  // #0x148] right before the stores of setMaxSound): the same values as the SoundGroup constructor (P3: a store the
  // asm shows, repeated where the source repeats it).
  m_soundGroup.unknown18 = 0;
  m_soundGroup.unknown1c = 256;
  setMaxSound(setup.unknown1c);
  m_soundBank.AddSoundGroup(&m_soundGroup);
}

void SoundSsdBank::setMaxSound(int maxSound) {
  m_soundGroup.unknown18 = unknown25c;
  m_soundGroup.unknown1c = maxSound;
  this->unknown260 = maxSound;
}

bool SoundSsdBank::canRelease() const {
  if (m_soundBank.GetReferenceCounter() != 0) {
    return false;
  }

  return m_soundBank.NumSoundEntry() == 0;
}

void SoundSsdBank::stopAll() { m_soundBank.Stop(0.0f); }

void SoundSsdBank::destroy() {
  u32 waitCount = 0;
  while (!unknown270.empty()) {
    SoundSsdSource *source = *unknown270.begin();
    if (source->getSourceRefCount() == 0) {
      unknown270.erase(unknown270.begin());
      source->release();
      waitCount = 0;
    } else {
      ml::MicroThread::get()->sleep(1, true);
      if (++waitCount > 90) {
        unknown270.erase(unknown270.begin());
        source->release();
        waitCount = 0;
      }
    }
  }

  while (m_soundBank.GetReferenceCounter() > 0 && m_soundBank.NumSoundEntry() != 0) {
    ml::MicroThread::get()->sleep(1, true);
  }

  unknown270.unknown001();
  unknown270.clear();
  m_soundBank.Quit();
}

SoundSsdBank::~SoundSsdBank() {
  // The game evaluates canRelease and traverses the sources here without using the results (1.0.0: 0x71001a4e10);
  // the code that used them is unknown, perhaps compiled out.
  canRelease();
  for (mm::mtl::List<SoundSsdSource *>::iterator it = unknown270.begin(); it != unknown270.end(); ++it) {
  }
  unknown270.unknown001();
  unknown270.clear();
  m_soundBank.Quit();
}

} // namespace fw

template mm::mtl::FixedList<fw::SoundPoolMemory *, 256>::iterator mm::mtl::FixedList<fw::SoundPoolMemory *, 256>::erase(mm::mtl::FixedList<fw::SoundPoolMemory *, 256>::iterator);

// 1.0.0: the out-of-line copies at 0x71001a6a04 (SoundPoolMemory, destructor inlined, 64 instructions) and 0x71001a829c (SoundSsdPlayer, 36 instructions).
template void fw::SsdObjectAllocator::deleteObject<fw::SoundPoolMemory>(fw::SoundPoolMemory *);
template void fw::SsdObjectAllocator::deleteObject<fw::SoundSsdPlayer>(fw::SoundSsdPlayer *);

template mm::mtl::PtrSingleton<fw::SoundSsdDriver>::~PtrSingleton();

typedef mm::mtl::RedBlackTreeBase<mm::mtl::Map<ssd::SoundHandle *, fw::SoundSsdPlayer *>::MapTraits<ssd::SoundHandle *, fw::SoundSsdPlayer *>> unknown101;

template void unknown101::free_node(unknown101::node *, bool);
template void unknown101::rebalance(unknown101::node *);
template void unknown101::erase(unknown101::node *);
template void unknown101::rebalance_after_erase(unknown101::node *);
