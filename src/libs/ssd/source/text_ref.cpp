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

// 0x7100998064. The text is measured in bytes whatever its encoding (the byte loop at 0x7100998090), the block holds the copy and the byte length. `type` is
// tested directly and `length + 1` is written at both call sites: a cached `size` needs the `isUtf8` local as well, and the plain form is the one that matches
// (measured, 86 instructions).
void TextRef::GetText(MemoryBlock *block, TextEncodeType type) const {
  if (unknown18 == type) {
    unsigned long length = unknown002(unknown10_utf8);
    void *data;
    if (type == TEXT_ENCODE_UTF8) {
      Allocator::Block *buffer = SoundMemory::allocator_->NewBufferImpl(length + 1, sizeof(char), 16);
      data = buffer != nullptr ? buffer->unknown08 : nullptr;
      unknown003(static_cast<char *>(data), unknown10_utf8, length + 1);
    } else {
      Allocator::Block *buffer = SoundMemory::allocator_->NewBufferImpl(length + 1, sizeof(char16_t), 16);
      data = buffer != nullptr ? buffer->unknown08 : nullptr;
      unknown003(static_cast<char16_t *>(data), unknown10_utf16, (length + 1) * sizeof(char16_t));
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
