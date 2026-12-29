#include "framework/sound/sound_pack.h"

#include <stddef.h>
#include <string.h>

#include "framework/memory/framework_memory.h"
#include "framework/sound/sound_manager.h"
#include "framework/sound/sound_ssd_drv.h"
#include "ml/path_util.h"
#include "mm_mtl/hash.h"

namespace fw {

SoundPack *SoundPack::createFromStream(mm::mtl::IAllocator *allocator, const SetupInfo &info) {
  SoundPack *pack = SoundManager::get()->findPack(info.unknown00.c_str(), allocator);
  if (pack != nullptr) {
    pack->addRef();
    return pack;
  }

  // __LINE__ must be 171 as in the original file: it is the line argument of operator new.
#line 171
  pack = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) SoundPack(info.unknown84, allocator, info.unknown00.c_str(), info.unknown88);
  pack->addRef();
  mm::mtl::FixStr<256> bankName;
  bankName.format("%s_%p", info.unknown00.c_str(), allocator);
  pack->m_soundSsdBank = SoundSsdBank::create(bankName.c_str(), info.unknown84, info.unknowna4);
  pack->m_soundSsdBank->setMaxSound(info.unknowna4);
  pack->registSource(info.unknown98, info.unknowna0);
  SoundManager::get()->registPack(pack);
  return pack;
}

SoundPack *SoundPack::create(const SetupInfo &info) {
  SoundPack *pack = SoundManager::get()->findPack(info.unknown00.c_str(), nullptr);
  if (pack != nullptr) {
    pack->addRef();
    return pack;
  }

  // __LINE__ must be 210 as in the original file: it is the line argument of operator new.
#line 210
  pack = new (FrameworkMemory::getAllocator(5), 8, __FILE__, __LINE__) SoundPack(info.unknown84, nullptr, info.unknown00.c_str(), info.unknown88);
  pack->addRef();
  mm::mtl::FixStr<256> bankName;
  bankName.format("%s_%p", info.unknown00.c_str(), nullptr);
  pack->m_soundSsdBank = SoundSsdBank::create(bankName.c_str(), info.unknown84, info.unknowna4);
  pack->m_soundSsdBank->setMaxSound(info.unknowna4);
  pack->registSource(info.unknown98, info.unknowna0);
  SoundManager::get()->registPack(pack);
  return pack;
}

SoundPack::SoundPack(SoundCategory category, mm::mtl::IAllocator *allocator, const char *name, SoundPriority priority) : unknown0c(category), unknown10(allocator), unknown170(priority) {
  unknown24 = name;
  unknown128 = mm::mtl::hashStrCrc(name);
  unknown12c = ml::PathUtil::getNoPathExtName(name);
}

// SoundPack::registSource (1.0.0: 0x71001a28b8) reads the version, count and table offset at 0x08, 0x0c and 0x10.
// Inferred role: header of the sound pack file; original type name unknown.
struct unknown138 {
  u8 _00[0x08 - 0x00];
  u32 unknown08; // Inferred role: version; original member name unknown.
  u32 unknown0c; // Inferred role: sound count; original member name unknown.
  u32 unknown10; // Inferred role: offset of the entries; original member name unknown.
};

static_assert(offsetof(unknown138, unknown10) == 0x10, "");

// Inferred role: sound entry of the sound pack file; original type name unknown.
struct unknown139 {
  u32 unknown00;      // Inferred role: wave offset; original member name unknown.
  u32 unknown04;      // Inferred role: wave size; original member name unknown.
  u32 unknown08;      // Inferred role: name hash; original member name unknown.
  char unknown0c[32]; // Inferred role: name; original member name unknown.
  f32 unknown2c;      // Inferred role: minimum distance; original member name unknown.
  f32 unknown30;      // Inferred role: volume; original member name unknown.
  f32 unknown34;      // Inferred role: maximum distance; original member name unknown.
  int unknown38;      // Inferred role: surround parameter; original member name unknown.
  s16 unknown3c;      // Inferred role: priority offset; original member name unknown.
  u16 unknown3e;      // Inferred role: id; original member name unknown.
  int unknown40;      // Inferred role: percentage; original member name unknown.
  int unknown44;      // Inferred role: percentage; original member name unknown.
  f32 unknown48;      // Inferred role: base parameter; original member name unknown.
  u16 unknown4c;      // Inferred role: loop flag; original member name unknown.
  u8 _4e[0x60 - 0x4e];
};

// registSource copies 0x60 bytes per entry since version 0x200, otherwise 0x40 and clears the next 14 bytes.
static_assert(offsetof(unknown139, unknown40) == 0x40, "");
static_assert(offsetof(unknown139, _4e) == 0x4e, "");
static_assert(sizeof(unknown139) == 0x60, "");

// Inferred role: reader of the sound pack file; original type name unknown.
class unknown140 {
public:
  explicit unknown140(void *data) : unknown00(nullptr), unknown08(nullptr) {
    if (data != nullptr) {
      unknown00 = data;
      unknown08 = static_cast<u8 *>(data) + unknown001()->unknown10;
    }
  }

  // Inferred role: pack header; original name unknown.
  const unknown138 *unknown001() const { return static_cast<const unknown138 *>(unknown00); }

  // Inferred role: sound count; original name unknown.
  u32 unknown002() const { return unknown00 != nullptr ? unknown001()->unknown0c : 0; }

  void *unknown00;     // Inferred role: pack data; original member name unknown.
  const u8 *unknown08; // Inferred role: sound entries; original member name unknown.
};

void SoundPack::registSource(void *data, u32 size) {
  unknown18 = data;
  unknown20 = size;
  unknown140 reader(data);
  for (u32 i = 0; i < reader.unknown002(); i++) {
    unknown139 entry;
    // The game checks the count again before copying the entry (0x71001a2958, ruling 5).
    if (reader.unknown002() > i) {
      if (reader.unknown001()->unknown08 >= 0x200) {
        memcpy(&entry, reader.unknown08 + i * sizeof(unknown139), sizeof(unknown139));
      } else {
        memcpy(&entry, reader.unknown08 + i * offsetof(unknown139, unknown40), offsetof(unknown139, unknown40));
        memset(&entry.unknown40, 0, offsetof(unknown139, _4e) - offsetof(unknown139, unknown40));
      }
    }

    SoundSsdBank::WaveInfo info;
    info.unknown00 = unknown24.c_str();
    info.unknown08 = entry.unknown0c;
    info.unknown10 = static_cast<u8 *>(reader.unknown00) + entry.unknown00;
    info.unknown18 = entry.unknown04;
    info.unknown28 = entry.unknown2c;
    info.unknown2c = entry.unknown30;
    info.unknown30 = entry.unknown34;
    info.unknown34 = entry.unknown38;
    info.unknown1c = unknown0c;
    info.unknown20 = static_cast<SoundPriority>(unknown170 + entry.unknown3c);
    info.unknown38 = entry.unknown40;
    info.unknown3c = entry.unknown44;
    info.unknown40 = entry.unknown48;
    info.unknown44 = entry.unknown4c;
    info.unknown24 = info.unknown30 > 0.00001f;
    if (info.unknown18 != 0) {
      mm::mtl::IntrusivePtr<SoundSsdSource> source = m_soundSsdBank->addWave(info);
      m_source.push_back(source);
      unknown988.push_back({entry.unknown3e, entry.unknown08});
    }
  }
}

SoundPack::~SoundPack() {
  stopAll();
  m_source.clear();
  unknown988.clear();
  mm::mtl::safeRelease(m_soundSsdBank);
  SoundManager::get()->removePack(this);
}

void SoundPack::stopAll() {
  if (m_soundSsdBank != nullptr) {
    m_soundSsdBank->stopAll();
  }
}

bool SoundPack::canRelease() const {
  if (m_soundSsdBank != nullptr) {
    return m_soundSsdBank->canRelease();
  }

  return true;
}

mm::mtl::IntrusivePtr<SoundSsdSource> SoundPack::getSource(u32 index) const { return m_source[index]; }

mm::mtl::IntrusivePtr<SoundSsdSource> SoundPack::findSourceFromID(u32 id) const {
  for (u32 i = 0; i < unknown988.size(); i++) {
    if (unknown988[i].unknown00 == id) {
      return m_source[i];
    }
  }

  return nullptr;
}

mm::mtl::IntrusivePtr<SoundSsdSource> SoundPack::findSource(const char *name) const {
  u32 hash = mm::mtl::hashStrCrc(name);
  for (u32 i = 0; i < unknown988.size(); i++) {
    if (unknown988[i].unknown04 == hash) {
      if (strcmp(m_source[i]->unknown134.c_str(), name) == 0) {
        return m_source[i];
      }
    }
  }

  return nullptr;
}

bool SoundPack::isLoopSource(const char *name) const {
  mm::mtl::IntrusivePtr<SoundSsdSource> source = findSource(name);
  if (source.get() == nullptr) {
    return false;
  }

  return source->isLoop();
}

bool SoundPack::isLoopSource(u32 id) const {
  for (u32 i = 0; i < unknown988.size(); i++) {
    if (unknown988[i].unknown00 == id) {
      SoundSsdSource *source = m_source[i].get();
      if (source == nullptr) {
        return false;
      }

      mm::mtl::IntrusivePtr<SoundSsdSource> hold(source);
      return source->isLoop();
    }
  }

  return false;
}

} // namespace fw
