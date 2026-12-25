#pragma once

namespace ml {

// Inferred role: a size or an offset rounded up to the next multiple of num; original name unknown.
template <int num, typename T> inline T unknown990(T size) { return size + (num - size % num) % num; }

// Inferred role: the same for a power of two, padded with the low bits of the negated value (another result for a signed type); original name unknown.
template <int num, typename T> inline T unknown991(T size) { return size + (-size & (num - 1)); }

} // namespace ml
