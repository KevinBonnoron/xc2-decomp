#pragma once

namespace ml {

// Inferred role: a size or an offset rounded up to the next multiple of num; original name unknown.
template <int num, typename T> inline T unknown990(T size) { return size + (num - size % num) % num; }

// Inferred role: unknown990 in place, for an alignment known at run time (DrPixlMemMan); original name unknown.
template <typename T> inline void unknown992(T &size, T alignment) { size += (alignment - size % alignment) % alignment; }

// Inferred role: the same for a power of two, padded with the low bits of the negated value (another result for a signed type); original name unknown.
template <int num, typename T> inline T unknown991(T size) { return size + (-size & (num - 1)); }

} // namespace ml
