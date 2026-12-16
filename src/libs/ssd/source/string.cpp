#include "ssd/ssd_allocator.h"
#include "ssd/ssd_debug.h"
#include "ssd/ssd_hash.h"
#include "ssd/ssd_text.h"

namespace ssd {

String::String() {
  m_memoryBlock.unknown00 = nullptr;
  m_memoryBlock.unknown08 = 0;
}

String::~String() { FreeImpl(); }

void String::FreeImpl() {
  if (m_memoryBlock.unknown00 != nullptr) {
    Allocator *allocator = SoundMemory::allocator_;
    Allocator::Block *block = allocator->GetMemoryBlock(m_memoryBlock.unknown00);
    allocator->DeleteBufferImpl(block);
    m_memoryBlock.unknown00 = nullptr;
    m_memoryBlock.unknown08 = 0;
  }
}

void String::Set(const char *text) {
  Utf8ToUTF16(text, &m_memoryBlock);
  SSD_ASSERT(m_memoryBlock.unknown00 != nullptr,
             u"Assert : \"%s\", %s:%d, %s",
             u"data_.GetAdrs() != ssd_null",
             u"D:/ssd/ssd51/ssd/sources/util/string.cpp",
             0x41,
             u"メモリが確保できませんでした。: textBuf == nullptr");
  char16_t *buffer = static_cast<char16_t *>(m_memoryBlock.unknown00);
  unknown10 = buffer;
  m_hash = Hash();
  m_hash.CalcTextHash(buffer);
}

// 0x71009a4920. The block is reused when it is big enough (the else branch asserts that the text still points at it), otherwise freed and
// allocated again. Measured: storing the text through the `void *` member gives 89 instructions (GVN PRE of the member address), through
// the char16_t member 87 with FreeImpl() (the game keeps &m_memoryBlock in a register: the inlined MemoryBlock::unknown004) and the copy
// loop needs its own walk pointer (`*++destination`) for the game's register order.
void String::Set(const char16_t *text) {
  unsigned long length = TextRef::unknown002(text);
  unsigned long count = length + 1;
  unsigned long size = (count + 1) * 2;
  if (m_memoryBlock.unknown00 != nullptr && m_memoryBlock.unknown08 < size) {
    m_memoryBlock.unknown004();
  }
  char16_t *textBuf;
  if (m_memoryBlock.unknown00 == nullptr) {
    Allocator::Block *buffer = SoundMemory::allocator_->NewBufferImpl(count, 2, 16);
    textBuf = buffer != nullptr ? static_cast<char16_t *>(buffer->unknown08) : nullptr;
    SSD_ASSERT(textBuf != nullptr, u"Assert : \"%s\", %s:%d, %s", u"textBuf != ssd_null", u"D:/ssd/ssd51/ssd/sources/util/string.cpp", 0x55, u"メモリが確保できませんでした。: textBuf == nullptr");
    m_memoryBlock.unknown00 = textBuf;
    m_memoryBlock.unknown08 = size;
  } else {
    SSD_ASSERT(unknown10 == m_memoryBlock.unknown00,
               u"Assert : \"%s\", %s:%d, %s",
               u"tchar_ == data_.GetAdrs<ssd_tchar>()",
               u"D:/ssd/ssd51/ssd/sources/util/string.cpp",
               0x5c,
               u"Stringのメンバ情報に異常があります。: tchar_ != data_.GetAdrs<ssd_tchar>()");
    textBuf = static_cast<char16_t *>(m_memoryBlock.unknown00);
  }
  unknown10_utf16 = textBuf;
  char16_t c = *text;
  *textBuf = c;
  char16_t *destination = textBuf;
  while (c != 0) {
    c = *++text;
    *++destination = c;
  }
  m_hash = Hash();
  m_hash.CalcTextHash(unknown10_utf16);
}

void String::Set(const TextRef &text) {
  if (text.unknown18 == TEXT_ENCODE_UTF8) {
    Set(static_cast<const char *>(text.unknown10));
  } else {
    Set(static_cast<const char16_t *>(text.unknown10));
  }
}

} // namespace ssd
