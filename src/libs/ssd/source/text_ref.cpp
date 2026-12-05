#include "ssd/ssd_allocator.h"
#include "ssd/ssd_debug.h"
#include "ssd/ssd_hash.h"
#include "ssd/ssd_text.h"

namespace ssd {
enum Result : long;

TextRef::TextRef(const TextRef &text) {
  this->unknown10 = text.unknown10;
  unknown18 = text.unknown18;
  m_hash = text.m_hash;
}

TextRef::TextRef(const char *text) { InitImpl(text); }

TextRef::TextRef(const char16_t *text) { InitImpl(text); }

void TextRef::Clear() {
  m_hash = Hash();
  unknown10 = nullptr;
  unknown18 = TEXT_ENCODE_NONE;
}

void TextRef::InitImpl(const char *text) {
  this->unknown10 = text;
  unknown18 = TEXT_ENCODE_UTF8;
  m_hash = Hash();
  m_hash.CalcTextHash(text);
}

void TextRef::InitImpl(const char16_t *text) {
  this->unknown10 = text;
  unknown18 = TEXT_ENCODE_UTF16;
  m_hash = Hash();
  m_hash.CalcTextHash(text);
}

void TextRef::Set(const TextRef &text) { log_error(static_cast<Result>(-1), Debug::LogFlag::All, u"TextRef::Set は使用できません。", EmptyText); }

void TextRef::Set(const char *text) { log_error(static_cast<Result>(-1), Debug::LogFlag::All, u"TextRef::Set は使用できません。", EmptyText); }

void TextRef::Set(const char16_t *text) { log_error(static_cast<Result>(-1), Debug::LogFlag::All, u"TextRef::Set は使用できません。", EmptyText); }

void TextRef::GetText(void *buffer, unsigned long size, TextEncodeType type) const {
  if (unknown18 != type) {
    if (unknown18 == TEXT_ENCODE_UTF8) {
      Utf8ToUTF16(unknown10_utf8, static_cast<char16_t *>(buffer), size);
    } else {
      Utf16ToUTF8(unknown10_utf16, static_cast<char *>(buffer), size);
    }
  } else if (unknown18 == TEXT_ENCODE_UTF8) {
    unknown003(static_cast<char *>(buffer), unknown10_utf8, size);
  } else {
    unknown003(static_cast<char16_t *>(buffer), unknown10_utf16, size);
  }
}

// 0x7100998064. The text is measured in bytes whatever its encoding (the byte loop at 0x7100998090), the block holds the copy and the byte length. `isUtf8` is
// the zero extension of `type` (`and w8, w2, #0xff` at 0x71009980a8, before the `add x21, x22, #1` of the size): with the comparison written in the `if` the
// instruction comes after the add (measured, 86 instructions, 5 differing rows).
void TextRef::GetText(MemoryBlock *block, TextEncodeType type) const {
  if (unknown18 == type) {
    unsigned long length = unknown002(unknown10_utf8);
    bool isUtf8 = type == TEXT_ENCODE_UTF8;
    unsigned long size = length + 1;
    void *data;
    if (isUtf8) {
      Allocator::Block *buffer = SoundMemory::allocator_->NewBufferImpl(size, 1, 16);
      data = buffer != nullptr ? buffer->unknown08 : nullptr;
      unknown003(static_cast<char *>(data), unknown10_utf8, size);
    } else {
      Allocator::Block *buffer = SoundMemory::allocator_->NewBufferImpl(size, 2, 16);
      data = buffer != nullptr ? buffer->unknown08 : nullptr;
      unknown003(static_cast<char16_t *>(data), unknown10_utf16, size * 2);
    }
    block->unknown00 = data;
    block->unknown08 = length;
  } else if (unknown18 == TEXT_ENCODE_UTF8) {
    Utf8ToUTF16(unknown10_utf8, block);
  } else {
    Utf16ToUTF8(unknown10_utf16, block);
  }
}

void TextFixedBase::Set(const char *text) {
  Utf8ToUTF16(text, unknown001(), unknown20);
  m_hash = Hash();
  m_hash.CalcTextHash(static_cast<const char16_t *>(unknown10));
}

void TextFixedBase::Set(const char16_t *text) {
  unknown003(unknown001(), text, unknown20);
  m_hash = Hash();
  m_hash.CalcTextHash(static_cast<const char16_t *>(unknown10));
}

void TextFixedBase::Set(const TextRef &text) {
  if (text.unknown18 == TEXT_ENCODE_UTF8) {
    Utf8ToUTF16(static_cast<const char *>(text.unknown10), unknown001(), unknown20);
  } else {
    unknown003(unknown001(), static_cast<const char16_t *>(text.unknown10), unknown20);
  }
  m_hash = Hash();
  m_hash.CalcTextHash(static_cast<const char16_t *>(unknown10));
}

} // namespace ssd
