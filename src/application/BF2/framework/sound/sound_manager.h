#pragma once
#include <stddef.h>

#include "framework/manager_object.h"
#include "framework/sound/sound_driver.h"
#include "framework/sound/sound_res_source_manager.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/list.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace mm {
struct Mat44;
struct Vec3;

namespace mtl {
class IAllocator;
} // namespace mtl
} // namespace mm

namespace fw {

class ResourceObject;
class SoundPack;
class SoundSsdBank;
struct UpdateInfo;
enum SoundCategory : int;
enum SoundOutputType : int;

// Inferred role: sound volume fade; original type name unknown.
struct unknown129 {
  unknown129() : m_masterVolumeOrg(1.0f), unknown04(1.0f), unknown08(1.0f), unknown0c(0.0f), unknown10(0.0f) {}

  void start(f32 target, f32 fadeTime) {
    if (fadeTime > 0.0f) {
      unknown08 = m_masterVolumeOrg;
    } else {
      fadeTime = 0.0f;
      m_masterVolumeOrg = target;
      unknown08 = target;
    }

    unknown04 = target;
    unknown0c = fadeTime;
    unknown10 = 0.0f;
  }

  // SoundSsdDriver::update (1.0.0: 0x71001a6c8c) loads the duration before the store of the elapsed time of its second fade (ldr s3, [0x188]; ldr s2, [0x184]; fadd; str)
  // and the target before the start value (ldr s3, [0x17c]; ldr s4, [0x180]). The duration read at its use and `start + (target - start) * ratio` load them after the
  // store and in the other order, which only differs in the registers of the two fades (9 differing lines); SoundManager::update (68 instructions) matches with both forms.
  void update(f32 deltaTime) {
    f32 duration = unknown0c;
    unknown10 += deltaTime;
    if (unknown10 >= duration) {
      unknown10 = duration;
      m_masterVolumeOrg = unknown04;
    } else {
      m_masterVolumeOrg = (unknown04 - unknown08) * (unknown10 / duration) + unknown08;
    }
  }

  f32 m_masterVolumeOrg; // Inferred role: volume; named after the game accessor fw::SoundManager::getMasterVolumeOrg.
  f32 unknown04;         // Inferred role: target volume; original member name unknown.
  f32 unknown08;         // Inferred role: start volume; original member name unknown.
  f32 unknown0c;         // Inferred role: duration; original member name unknown.
  f32 unknown10;         // Inferred role: time; original member name unknown.
};

class SoundManager : public ManagerObject, public mm::mtl::PtrSingleton<SoundManager> {
public:
  // Inferred role: unique id; original type name unknown.
  struct unknown130 {
    // Inferred role: advance to the next id, wrapping into [min, max]; original name unknown.
    u32 unknown001() {
      unknown00++;
      if (unknown00 > unknown08) {
        unknown00 = unknown04;
      } else if (unknown00 < unknown04) {
        unknown00 = unknown04;
      }

      return unknown00;
    }

    u32 unknown00; // Inferred role: current; original member name unknown.
    u32 unknown04; // Inferred role: min; original member name unknown.
    u32 unknown08; // Inferred role: max; original member name unknown.
  };

  static const u32 BATTLE_RESOURCE_UNKNOWN_3 = 3; // Inferred role: maximum number of battle resources; original name unknown.

  static unknown130 m_uniqueID;

  explicit SoundManager(mm::mtl::IAllocator *allocator);
  ~SoundManager();
  bool initialize() override;
  bool finalize() override;
  const char *getName() const override;
  virtual void update(const UpdateInfo &info);
  virtual void tail(const UpdateInfo &info);
  void attachPoolMemory(void *memory, u32 size);
  void addCategory(SoundCategory category, f32 volume, const char *name);
  void pauseAll(bool isPause, f32 time);
  f32 getMasterVolume() const;
  void disp3DPoint(const mm::mtl::FixedVector<SoundHandleDebugInfo, 128> &handles) const;
  static mm::mtl::IAllocator *getProcAllocator();
  static u32 getUniqueID(SoundCategory category);
  void setListeningPoint(const mm::Mat44 &matrix);
  const mm::Mat44 &getListeningPoint() const;
  void setOutputMode(SoundOutputType type);
  void removeCategory(SoundCategory category);
  void setCategoryVolume(SoundCategory category, f32 volume, f32 time);
  f32 getCategoryVolume(SoundCategory category) const;
  void setCategoryMute(SoundCategory category, bool isMute, f32 time);
  void setCategoryPitch(SoundCategory category, f32 pitch, f32 time);
  bool isSoundEbable() const;
  u32 playBgm(const char *name, f32 volume, bool ignorePause, int loopCount, SoundCategory category);
  bool isPauseAll() const;
  bool startBgm(u32 handle);
  void stopBgm(u32 handle, f32 time);
  u32 playVoice(const char *name, f32 volume, bool ignorePause, SoundCategory category);
  bool startVoice(u32 handle);
  void stopVoice(u32 handle, f32 time);
  SoundPack *getCommonPack();
  SoundPack *findPack(const char *name, mm::mtl::IAllocator *allocator);
  u32 playSe(const char *name, SoundPack *pack, f32 volume, SoundCategory category);
  u32 playSe(u32 id, SoundPack *pack, f32 volume, SoundCategory category);
  u32 playSeEx(const SoundPlayInfo &info, SoundResult &result);
  void stopSe(u32 handle, f32 time);
  u32 findSe(const char *name) const;
  u32 getSoundType(u32 handle) const;
  bool isValid(u32 handle) const;
  bool isPlaying(u32 handle) const;
  bool isPause(u32 handle) const;
  bool isPreparing(u32 handle) const;
  bool isPrepared(u32 handle) const;
  void setCategory(u32 handle, SoundCategory category);
  void setVolume(u32 handle, f32 volume, f32 time);
  f32 getVolume(u32 handle, SoundVolumeType type);
  void setPitch(u32 handle, f32 pitch, f32 time);
  void setPan(u32 handle, f32 pan, f32 time);
  void setPos(u32 handle, const mm::Vec3 &position);
  bool setPlayTime(u32 handle, f32 time);
  bool getPlayTime(u32 handle, f32 &time);
  bool getTotalTime(u32 handle, f32 &time);
  bool isLoop(u32 handle);
  bool isLoop(u32 id, SoundPack *pack);
  bool setRemainLoopCount(u32 handle, int count);
  bool getRemainLoopCount(u32 handle, int &count);
  void pause(u32 handle, bool isPause, f32 time);
  void pauseCategory(SoundCategory category, bool isPause, f32 time);
  void stopAll();
  void stopVoiceAll();
  void stopBgmAll();
  void stopSeAll();
  void registPack(SoundPack *pack);
  void removePack(SoundPack *pack);
  void loadCommonSe();
  void loadBattleSe();
  bool isRegistPack(SoundPack *pack) const;
  bool isCommonLoaded() const;
  SoundPack *getBattlePack();
  bool isBattleLoaded() const;
  void detachPoolMemory(void *memory, u32 size);
  void setMasterVolume(f32 volume, f32 time);
  f32 getMasterVolumeOrg() const;
  void setMasterMute(bool isMute, f32 time);

  ISoundDriver *m_iSoundDriver;                      // Inferred role: driver; original member name unknown.
  mm::mtl::FixedVector<SoundSsdBank *, 8> unknown20; // Inferred role: system banks; original member name unknown.
  u32 unknown68;                                     // Inferred role: debug display flags; original member name unknown.
  unknown129 m_masterVolumeOrg;
  unknown129 unknown80; // Inferred role: mute fade; original member name unknown.
  int unknown94;        // Inferred role: pause count; original member name unknown.
  bool unknown98;       // Inferred role: sound enable; original member name unknown.
  u8 _99[0xa0 - 0x99];
  mm::mtl::List<SoundPack *> unknowna0;                         // Inferred role: packs; original member name unknown.
  ResourceObject *unknowne0;                                    // Inferred role: common resource; original member name unknown.
  ResourceObject *unknowne8[BATTLE_RESOURCE_UNKNOWN_3];         // Inferred role: battle resources; original member name unknown.
  mm::mtl::FixedVector<SoundHandleDebugInfo, 128> unknown100;   // Inferred role: handle debug infos; original member name unknown.
  mm::mtl::FixedVector<SoundCategoryDebugInfo, 18> unknown4110; // Inferred role: category debug infos; original member name unknown.
  SoundResSourceManager m_soundResSourceManager;                // Inferred role: resource sources; original member name unknown.
};

static_assert(offsetof(SoundManager, m_iSoundDriver) == 0x18, "");
static_assert(offsetof(SoundManager, unknown20) == 0x20, "");
static_assert(offsetof(SoundManager, unknown68) == 0x68, "");
static_assert(offsetof(SoundManager, m_masterVolumeOrg) == 0x6c, "");
static_assert(offsetof(SoundManager, unknown80) == 0x80, "");
static_assert(offsetof(SoundManager, unknown94) == 0x94, "");
static_assert(offsetof(SoundManager, unknown98) == 0x98, "");
static_assert(offsetof(SoundManager, unknowna0) == 0xa0, "");
static_assert(offsetof(SoundManager, unknowne0) == 0xe0, "");
static_assert(offsetof(SoundManager, unknown100) == 0x100, "");
static_assert(offsetof(SoundManager, unknown4110) == 0x4110, "");
static_assert(offsetof(SoundManager, m_soundResSourceManager) == 0x4478, "");
static_assert(sizeof(SoundManager) == 0x44d0, "");

} // namespace fw
