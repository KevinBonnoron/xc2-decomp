// The sort of the clustered loads of clang 3.9.1 (MachineScheduler.cpp:1411) as a Visual C++ build of LLVM does it; msvc-load-clustering.py puts the code of
// msvcSort in place of the libstdc++ one in the official binary (decision 66 of docs/decisions.md).
//
// Written from a description of what std::sort of Visual C++ 2013 to 2017 does: insertion sort up to 32 elements; above, a quicksort which takes the median of
// three elements (of three medians above 40) as pivot, gathers every element equal to it in the middle, and turns to a heap sort after too many divisions.
// No Microsoft code is copied. Only the order in which equal elements come out matters here, so each exchange of the description is kept.
//
// Freestanding: one function, no call, no data, no relocation.

#define INLINE static inline __attribute__((always_inline))

typedef long Index;

// BaseMemOpClusterMutation::MemOpInfo of LLVM 3.9.1.
struct Item {
  void *unit;
  unsigned baseReg;
  Index offset;
};

struct Range {
  Item *first;
  Item *last;
  Index divisions;
};

static const Index INSERTION_MAX = 32;
static const Index MEDIAN_OF_MEDIANS_ABOVE = 40;

INLINE bool before(const Item &a, const Item &b) { return a.baseReg < b.baseReg || (a.baseReg == b.baseReg && a.offset < b.offset); }

// *a takes *b, *b takes *c and *c the old *a: with c == b this exchanges two elements, and with a == b or b == c it still does.
INLINE void rotate(Item *a, Item *b, Item *c) {
  Item kept = *a;
  *a = *b;
  *b = *c;
  *c = kept;
}

INLINE void exchange(Item *a, Item *b) { rotate(a, b, b); }

INLINE void insertionSort(Item *first, Item *last) {
  for (Item *next = first + 1; next < last; ++next) {
    Item value = *next;
    Item *hole = next;
    for (; hole > first && before(value, hole[-1]); --hole) {
      *hole = hole[-1];
    }
    *hole = value;
  }
}

// Leaves the pivot at `middle`; `back` is the last element. Above the limit the median of each of three trios is moved to their centre first; the last trio is then
// the three centres, and without a step the two ends and the middle.
INLINE void choosePivot(Item *first, Item *middle, Item *back, Index count) {
  Index step = count - 1 > MEDIAN_OF_MEDIANS_ABOVE ? count >> 3 : 0;
  Item *trio[4][3] = {{first, first + step, first + 2 * step},
                      {middle - step, middle, middle + step},
                      {back - 2 * step, back - step, back},
                      {first + step, middle, back - step}};
  for (int i = step ? 0 : 3; i < 4; ++i) {
    for (int pass = 0; pass < 3; ++pass) {
      Item *low = trio[i][pass & 1];
      Item *high = trio[i][(pass & 1) + 1];
      if (before(*high, *low)) {
        exchange(high, low);
      }
    }
  }
}

// Three-way division of [first, last): the elements equal to the pivot end up in [equalFirst, equalLast).
INLINE void divide(Item *first, Item *last, Item *&equalFirst, Item *&equalLast) {
  Index count = last - first;
  Item *lo = first + (count >> 1);
  choosePivot(first, lo, last - 1, count);
  Item *hi = lo + 1;
  // The equal block [lo, hi) starts as the pivot alone; an equal neighbour joins it by an exchange with itself.
  Item *up = hi;
  Item *down = lo;
  for (;;) {
    for (; up < last; ++up) {
      if (before(*up, *lo)) {
        break;
      }
      if (!before(*lo, *up)) {
        exchange(hi++, up);
      }
    }
    for (; first < down; --down) {
      if (before(*lo, down[-1])) {
        break;
      }
      if (!before(down[-1], *lo)) {
        exchange(--lo, down - 1);
      }
    }
    if (down == first && up == last) {
      break;
    }
    Item *a;
    Item *b;
    Item *c;
    if (down == first) {
      // Nothing left below: the equal block moves up by one to let the low element in.
      a = lo++;
      b = up++;
      c = hi++;
    } else if (up == last) {
      // Nothing left above: the equal block moves down by one to let the high element in.
      a = --down;
      b = --lo;
      c = --hi;
    } else {
      a = up++;
      b = c = --down;
    }
    rotate(a, b, c);
  }
  equalFirst = lo;
  equalLast = hi;
}

// Takes the hole down to a leaf along the larger children, then moves `value` up from there.
INLINE void siftIn(Item *first, Index hole, Index size, const Item &value) {
  Index top = hole;
  Index child = hole;
  Index lastParent = (size - 1) >> 1;
  while (child < lastParent) {
    child = 2 * child + 2;
    if (before(first[child], first[child - 1])) {
      --child;
    }
    first[hole] = first[child];
    hole = child;
  }
  if (child == lastParent && (size & 1) == 0) {
    first[hole] = first[size - 1];
    hole = size - 1;
  }
  while (top < hole && before(first[(hole - 1) >> 1], value)) {
    first[hole] = first[(hole - 1) >> 1];
    hole = (hole - 1) >> 1;
  }
  first[hole] = value;
}

// The two phases share one loop so that siftIn is emitted once.
INLINE void heapSort(Item *first, Index size) {
  Index unordered = size >> 1;
  while (size > 1) {
    Item value;
    Index hole = 0;
    if (unordered > 0) {
      hole = --unordered;
      value = first[hole];
    } else {
      --size;
      value = first[size];
      first[size] = first[0];
    }
    siftIn(first, hole, size, value);
  }
}

// The arguments of the libstdc++ function which this one replaces begin with the same two.
extern "C" void msvcSort(Item *first, Item *last) {
  Range pending[64];
  int count = 0;
  Index divisions = last - first;
  for (;;) {
    while (last - first > INSERTION_MAX && divisions > 0) {
      Item *equalFirst;
      Item *equalLast;
      divide(first, last, equalFirst, equalLast);
      divisions = (divisions >> 1) + (divisions >> 2);
      // The parts can be sorted in any order. One stays pending per level, and `divisions` allows under 60 levels to a list of 2^24 elements.
      pending[count++] = {equalLast, last, divisions};
      last = equalFirst;
    }
    if (last - first > INSERTION_MAX) {
      heapSort(first, last - first);
    } else {
      insertionSort(first, last);
    }
    if (count == 0) {
      return;
    }
    --count;
    first = pending[count].first;
    last = pending[count].last;
    divisions = pending[count].divisions;
  }
}
