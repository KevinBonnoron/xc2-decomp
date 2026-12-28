#pragma once
#include "mm/mm_std_base.h"
#include "mm_math/mm_math.h"
#include "mm_mtl/algorithm.h"

namespace mm {
namespace mtl {

// Inferred role: fixed size bit flag set; original type name unknown.
template <unsigned int Size> class unknown027 {
public:
  unknown027() { clear(); }

  unknown027 &operator=(const unknown027 &other) {
    if (this != &other) {
      copy(other.mBits, unknown003, mBits);
    }
    return *this;
  }

  void clear() {
    for (unsigned int i = 0; i < unknown003; i++) {
      mBits[i] = 0;
    }
  }

  // The assert line of the game (27).
#line 26
  void set(unsigned int index) {
    MM_ASSERT(index < Size);
    mBits[wordIndex(index)] |= bit(index);
  }

  // The assert line of the game (169): its constant changes the instruction encoding.
#line 168
  void set(unsigned int index, bool value) {
    MM_ASSERT(index < Size);
    unknown008(wordIndex(index), bit(index), value);
  }

  // Inferred role: clears one bit; original name unknown. The assert line of the game (181).
#line 180
  void unknown004(unsigned int index) {
    MM_ASSERT(index < Size);
    mBits[wordIndex(index)] &= ~bit(index);
  }

  // Inferred role: replaces the stored words with a raw value; original name unknown.
  void unknown002(unsigned int value) {
    clear();
    mBits[0] = value;
  }

  // Inferred role: writes one bit; original name unknown. The assert line of the game (89), seen in gf::GfGameFlag::setLocal (0x71002b8958) and
  // gf::GfObjUtil::setFlag, tells it apart from set(unsigned int, bool) (169).
#line 88
  void unknown006(unsigned int index, bool value) {
    MM_ASSERT(index < Size);
    unknown008(wordIndex(index), bit(index), value);
  }

  // Inferred role: writes one bit when it differs from the value and tells whether it did; original name unknown.
  // Evidence: gf::GfObjUtil::setFlag (0x71005b1bfc): the asserts of lines 119 (reading the bit) and 89 (writing it), the word address and the mask
  // computed before the load of the word.
#line 118
  bool unknown007(unsigned int index, bool value) {
    MM_ASSERT(index < Size);
    unsigned int word = wordIndex(index);
    unsigned int mask = bit(index);
    if (((mBits[word] & mask) != 0) != value) {
#line 89
      MM_ASSERT(index < Size);
      if (value) {
        mBits[word] |= mask;
      } else {
        mBits[word] &= ~mask;
      }
      return true;
    }
    return false;
  }

  // Inferred role: reads one bit; original name unknown. The assert line of the game (119), seen in gf::GfGameFlag::getLocal, gf::GfGameFlag::setLocal
  // (0x71002b8928) and gf::GfDataEvent::isWatchedEventFlag, tells it apart from test() (133).
  // Word and mask are computed before the load, as in unknown006/unknown007 (gf::GfDataEvent::isWatchedEventFlag, 0x71002b14b8).
  // The index keeps its type: a u16 one is shifted in 64 bits (fw::PoseDebugDrawer::draw, 0x710014e7c0), where a u32 parameter shifts in 32.
#line 118
  template <typename T> bool unknown005(T index) const {
    MM_ASSERT(index < Size);
    unsigned int word = wordIndex(index);
    unsigned int mask = bit(index);
    return (mBits[word] & mask) != 0;
  }

  // The assert line of the game (133).
#line 132
  bool test(unsigned int index) const {
    MM_ASSERT(index < Size);
    if (unknown003 > 1) {
      return (mBits[wordIndex(index)] & bit(index)) != 0;
    }

    return (bit(index) & mBits[0]) != 0;
  }

  // Inferred role: tells whether any bit is set; original name unknown. The game keeps the loop over a single word (gf::GfMenuReference::isPartyStatusLock, 0x71003cd7f8,
  // 18 instructions): with `i++` clang folds it (12), whatever the condition.
  bool unknown009() const {
    for (unsigned int i = 0; i != unknown003; i = mm::min(i + 1, static_cast<unsigned int>(unknown003))) {
      if (unknown001(i) != 0) {
        return true;
      }
    }
    return false;
  }

  // Inferred role: sets one bit without the range check; original name unknown (btl::EffectObject::UpdateHit, 0x710007f168).
  void unknown011(unsigned int index) {
    unsigned int word = wordIndex(index);
    unsigned int mask = 1u << (index & 31);
    mBits[word] |= mask;
  }

  // Inferred role: walks the bits in order and keeps the current word; original name unknown (btl::EffectObject::UpdateHit, 0x710007f168).
  class const_iterator {
  public:
    const_iterator(const unsigned int *words) : m_words(words), m_index(0), m_word(words[0]), m_mask(1) {}

    bool operator*() const { return (m_word & m_mask) != 0; }
    const_iterator &operator++() {
      if (m_mask == 0x80000000) {
        m_word = m_words[++m_index];
        m_mask = 1;
      } else {
        m_mask <<= 1;
      }
      return *this;
    }

  private:
    const unsigned int *m_words;
    int m_index;
    unsigned int m_word;
    unsigned int m_mask;
  };

  const_iterator begin() const {
    const_iterator it(mBits);
    return it;
  }

  // Inferred role: one word of the bits; original name unknown.
  unsigned int unknown001(unsigned int word) const { return mBits[word]; }

  // Inferred role: writes one bit; original name unknown. The assert line of the game (104), seen in gf::GfMenuReference::setPartyStatusLock.
#line 103
  void unknown010(unsigned int index, bool value) {
    MM_ASSERT(index < Size);
    unknown008(wordIndex(index), bit(index), value);
  }

private:
  // Inferred role: update the selected word; original name unknown. Both writers compute the word and mask before the load
  // (GfObjUtil::setFlag and FixedObjectAllocator<MemManager::Region, 512>::deallocate at 0x710077f574).
  void unknown008(unsigned int word, unsigned int mask, bool value) {
    if (value) {
      mBits[word] |= mask;
    } else {
      mBits[word] &= ~mask;
    }
  }

  static const unsigned int unknown003 = (Size + 31) / 32; // Inferred role: number of 32-bit words holding the bits; original name unknown.

  template <typename T> static unsigned int wordIndex(T index) { return unknown003 > 1 ? index >> 5 : 0; }
  // gf::GfGameFlag::setLocal (0x71002b8664) passes an int and shifts it unsigned.
  static unsigned int wordIndex(int index) { return wordIndex(static_cast<unsigned int>(index)); }

  static unsigned int bit(unsigned int index) {
    unsigned long position = index;
    return static_cast<unsigned int>(1UL << (unknown003 > 1 ? position & 31 : position));
  }

  unsigned int mBits[unknown003];
};

} // namespace mtl
} // namespace mm
