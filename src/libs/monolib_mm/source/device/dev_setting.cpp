#include "ml/dev_setting.h"

#include <stddef.h>
#include <string.h>

#include "mm_mtl/fixed_vector.h"

namespace ml {

namespace setting_detail {

namespace {

// Inferred type: language with its IETF language tag; original type name unknown. The constructor makes the table dynamically initialised: the game's
// static initializer of the unit (0x710073da0c) stores each value and string pointer into the merged globals (0x2e8 and following), where a constant
// table would be in the data section.
struct unknown076 {
  unknown076(LangType lang, const char *tag) : unknown00(lang), unknown08(tag) {}

  LangType unknown00;    // Inferred role: language; original member name unknown.
  const char *unknown08; // Inferred role: IETF language tag; original member name unknown.
};

static_assert(offsetof(unknown076, unknown08) == 0x08, "");
static_assert(sizeof(unknown076) == 0x10, "");

// Inferred role: languages with their IETF tags, in the order of LangType; original name unknown.
unknown076 unknown123[DEV_LANG_UNKNOWN_15] = {
    unknown076(DEV_LANG_UNKNOWN_0, "ja"),
    unknown076(DEV_LANG_UNKNOWN_1, "en-US"),
    unknown076(DEV_LANG_UNKNOWN_2, "fr"),
    unknown076(DEV_LANG_UNKNOWN_3, "de"),
    unknown076(DEV_LANG_UNKNOWN_4, "it"),
    unknown076(DEV_LANG_UNKNOWN_5, "es"),
    unknown076(DEV_LANG_UNKNOWN_6, "zh-CN"),
    unknown076(DEV_LANG_UNKNOWN_7, "ko"),
    unknown076(DEV_LANG_UNKNOWN_8, "nl"),
    unknown076(DEV_LANG_UNKNOWN_9, "pt"),
    unknown076(DEV_LANG_UNKNOWN_10, "ru"),
    unknown076(DEV_LANG_UNKNOWN_11, "zh-TW"),
    unknown076(DEV_LANG_UNKNOWN_12, "en-GB"),
    unknown076(DEV_LANG_UNKNOWN_13, "fr-CA"),
    unknown076(DEV_LANG_UNKNOWN_14, "es-419"),
};

} // namespace

LangType convertLangType(const char *code) {
  // The game unrolls the search with a phi of element pointers (0x710071922c, 100 instructions): the index loop `for (int i...) table[i]` gives 87.
  for (const unknown076 *entry = unknown123; entry != unknown123 + DEV_LANG_UNKNOWN_15; entry++) {
    if (strcmp(code, entry->unknown08) == 0) {
      return entry->unknown00;
    }
  }
  return DEV_LANG_INVALID;
}

const char *convertIETF(LangType lang) {
  // Same pointer walk, also inlined into DevSettingUtil::convertIETF (0x71007193bc and 0x7100719790, 95 instructions): the index loop gives 69 there.
  for (const unknown076 *entry = unknown123; entry != unknown123 + DEV_LANG_UNKNOWN_15; entry++) {
    if (entry->unknown00 == lang) {
      return entry->unknown08;
    }
  }
  return "";
}

} // namespace setting_detail

LangType DevSetting::m_defaultLang;

DevSetting::DevSetting() : unknown08(nullptr) {}

DevSetting::~DevSetting() {
  if (unknown08 != nullptr) {
    delete unknown08;
    unknown08 = nullptr;
  }
}

void DevSetting::initialize() {
  if (get() != nullptr) {
    get()->unknown08->initialize();
  }
}

void DevSetting::finalize() {
  if (get() != nullptr) {
    get()->unknown08->finalize();
  }
}

LangType DevSetting::getLang() {
  if (get() != nullptr) {
    return get()->unknown08->getLang();
  }
  return m_defaultLang;
}

void DevSetting::setLangDefault(LangType lang) { m_defaultLang = lang; }

mm::mtl::FixedVector<LangType, DEV_LANG_UNKNOWN_15> &DevSetting::getLangList(mm::mtl::FixedVector<LangType, DEV_LANG_UNKNOWN_15> &list) {
  list.clear();
  if (get() != nullptr) {
    return get()->unknown08->getLangList(list);
  }
  return list;
}

void DevSetting::setAutoSleepExtended(SleepExtendType type) {
  if (get() != nullptr) {
    get()->unknown08->setAutoSleepExtended(type);
  }
}

bool DevSetting::isAutoSleepExtended() {
  if (get() != nullptr) {
    return get()->unknown08->isAutoSleepExtended();
  }
  return false;
}

LangType DevSettingUtil::convertLangType(const char *code) { return setting_detail::convertLangType(code); }

const char *DevSettingUtil::convertIETF(LangType lang) { return setting_detail::convertIETF(lang); }

} // namespace ml
