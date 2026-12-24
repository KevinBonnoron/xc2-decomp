#pragma once
#include <stddef.h>

namespace mm {
namespace mtl {

template <typename T, size_t N> class FixedArray {
public:
  // Declared inline like the element loops of construct.h: the game inlines it into ml::DevFileTh::Impl::~Impl (0x7100730bbc, 531 instructions; 463 without the keyword, in the class or after it).
  // An implicit destructor gives the same code there, but the units that emit it with an explicit instantiation cannot name it.
  inline ~FixedArray() {}

  T &operator[](size_t index) { return mData[index]; }
  T *begin() { return mData; }
  T *end() { return mData + N; }
  const T *begin() const { return mData; }
  const T *end() const { return mData + N; }
  const T &operator[](size_t index) const { return mData[index]; }
  size_t size() const { return N; }

  void assign(const T &value) {
    for (T *it = begin(); it != end(); ++it) {
      *it = value;
    }
  }

private:
  T mData[N];
};

} // namespace mtl
} // namespace mm
