#pragma once
#include <stddef.h>

#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/singleton.h"

namespace ml {

enum LangType : int {
  DEV_LANG_UNKNOWN_0 = 0,   // Inferred role: language of the IETF tag "ja"; original name unknown.
  DEV_LANG_UNKNOWN_1 = 1,   // Inferred role: language of the IETF tag "en-US"; original name unknown.
  DEV_LANG_UNKNOWN_2 = 2,   // Inferred role: language of the IETF tag "fr"; original name unknown.
  DEV_LANG_UNKNOWN_3 = 3,   // Inferred role: language of the IETF tag "de"; original name unknown.
  DEV_LANG_UNKNOWN_4 = 4,   // Inferred role: language of the IETF tag "it"; original name unknown.
  DEV_LANG_UNKNOWN_5 = 5,   // Inferred role: language of the IETF tag "es"; original name unknown.
  DEV_LANG_UNKNOWN_6 = 6,   // Inferred role: language of the IETF tag "zh-CN"; original name unknown.
  DEV_LANG_UNKNOWN_7 = 7,   // Inferred role: language of the IETF tag "ko"; original name unknown.
  DEV_LANG_UNKNOWN_8 = 8,   // Inferred role: language of the IETF tag "nl"; original name unknown.
  DEV_LANG_UNKNOWN_9 = 9,   // Inferred role: language of the IETF tag "pt"; original name unknown.
  DEV_LANG_UNKNOWN_10 = 10, // Inferred role: language of the IETF tag "ru"; original name unknown.
  DEV_LANG_UNKNOWN_11 = 11, // Inferred role: language of the IETF tag "zh-TW"; original name unknown.
  DEV_LANG_UNKNOWN_12 = 12, // Inferred role: language of the IETF tag "en-GB"; original name unknown.
  DEV_LANG_UNKNOWN_13 = 13, // Inferred role: language of the IETF tag "fr-CA"; original name unknown.
  DEV_LANG_UNKNOWN_14 = 14, // Inferred role: language of the IETF tag "es-419"; original name unknown.
  DEV_LANG_INVALID = 15,    // Name from the assertion string "getLang() is DEV_LANG_INVALID!!".
  DEV_LANG_UNKNOWN_15 = 15, // Inferred role: number of languages; same value as DEV_LANG_INVALID; original name unknown.
};

enum SleepExtendType : int {
  SLEEP_EXTEND_TYPE_UNKNOWN_0, // Inferred role: none; original name unknown.
  SLEEP_EXTEND_TYPE_UNKNOWN_1, // Inferred role: extended; original name unknown.
  SLEEP_EXTEND_TYPE_UNKNOWN_2, // Inferred role: extended unsafe; original name unknown.
};

namespace setting_detail {

LangType convertLangType(const char *code);
const char *convertIETF(LangType lang);

} // namespace setting_detail

class DevSettingUtil {
public:
  static LangType convertLangType(const char *code);
  static const char *convertIETF(LangType lang);
};

// Inferred role: device interface setting; original type name unknown.
class unknown075 {
public:
  virtual ~unknown075() {}
  virtual void initialize() = 0;
  virtual void finalize() = 0;
  virtual LangType getLang() const = 0;
  virtual mm::mtl::FixedVector<LangType, DEV_LANG_UNKNOWN_15> &getLangList(mm::mtl::FixedVector<LangType, DEV_LANG_UNKNOWN_15> &list) const = 0;
  virtual void setAutoSleepExtended(SleepExtendType type) = 0;
  virtual bool isAutoSleepExtended() const = 0;
};

class DevSetting : public mm::mtl::PtrSingleton<DevSetting> {
public:
  DevSetting();
  ~DevSetting() override;
  static void initialize();
  static void finalize();
  static LangType getLang();
  static void setLangDefault(LangType lang);
  static mm::mtl::FixedVector<LangType, DEV_LANG_UNKNOWN_15> &getLangList(mm::mtl::FixedVector<LangType, DEV_LANG_UNKNOWN_15> &list);
  static void setAutoSleepExtended(SleepExtendType type);
  static bool isAutoSleepExtended();

  static LangType m_defaultLang;

  unknown075 *unknown08; // Inferred role: impl; original member name unknown.
};

static_assert(offsetof(DevSetting, unknown08) == 0x08, "");

} // namespace ml
