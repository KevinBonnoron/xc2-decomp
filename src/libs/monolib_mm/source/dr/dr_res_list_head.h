#pragma once

namespace ml {

// Inferred type: first and last node of a doubly linked list whose nodes are linked through T::unknown00 (previous) and T::unknown08 (next); original
// type name unknown, named after the same roles in DrResChankList (unknown001 unlinks, unknown004 links at the end, unknown005 deletes all). Only the
// list heads have this type; the nodes keep plain link members.
// Evidence (decision 20): the game stores the two pointers of a head as one pair and addresses the head as one object. DrMdoTexSimpleMan::update
// (1.0.0: 0x7100830c70, 79 matching instructions) empties the list at 0x38 with `stp xzr, xzr, [x21]` (0x7100830cac, after `ldr x20, [x21, #0x38]!`), the
// list of the current buffer with `stp xzr, xzr, [x22]` (0x7100830d04) and sets first and last of the lists at 0x28 and 0x38 with `stp x20, x20, [x19, #0x28]`
// (0x7100830cf0) and `stp x9, x9, [x19, #0x38]` (0x7100830d88): the four lists of the class are one type. With helpers on loose first and last members the address folds into every
// access (78 instructions). DrMdoSmlShadowMan (addObjList 0x710083008c, 46 instructions; updateList 0x7100830144, 45; changeViewNum 0x710083029c, 38; delObjList 0x7100830230, 27) uses the same pair
// for its lists: `stp xzr, xzr, [x8, #0x50]` (0x7100830254), `stp x8, x8, [x0, #0x70]` (0x71008301e0), `stp xzr, xzr, [x19]` (0x7100830288). The game shares the store `x->next = nullptr` of the tail
// case with the last store of the emptied list (`str xzr, [x13, #8]` after `str xzr, [x13]`, 0x7100830100 and 0x7100830104). Measured: with the tests written `previous != nullptr` first (previous and
// next set, tail removed, head removed, list emptied: the block order of the game) the machine tail merge makes that shared store; with `previous == nullptr` first the emptied list keeps one `stp
// xzr, xzr` (47 instructions).
template <typename T> struct unknown198 {
  // Inferred helper: unlinks a node and clears its links; original name unknown.
  void unknown001(T *node) {
    T *previous = node->unknown00;
    T *next = node->unknown08;
    if (previous != nullptr) {
      if (next != nullptr) {
        previous->unknown08 = next;
        node->unknown08->unknown00 = node->unknown00;
      } else {
        unknown08 = previous;
        previous->unknown08 = nullptr;
      }
    } else if (next != nullptr) {
      unknown00 = next;
      next->unknown00 = nullptr;
    } else {
      unknown00 = nullptr;
      unknown08 = nullptr;
    }
    node->unknown00 = nullptr;
    node->unknown08 = nullptr;
  }

  // Inferred helper: links a node at the end of the list; original name unknown.
  void unknown004(T *node) {
    if (unknown08 == nullptr) {
      unknown00 = node;
      unknown08 = node;
      node->unknown00 = nullptr;
    } else {
      unknown08->unknown08 = node;
      node->unknown00 = unknown08;
      unknown08 = node;
    }
    node->unknown08 = nullptr;
  }

  // Inferred helper: deletes every node of the list and empties it; original name unknown.
  void unknown005() {
    T *node = unknown00;
    while (node != nullptr) {
      T *next = node->unknown08;
      delete node;
      node = next;
    }
    unknown00 = nullptr;
    unknown08 = nullptr;
  }

  T *unknown00; // Inferred role: first node; original member name unknown.
  T *unknown08; // Inferred role: last node; original member name unknown.
};

// Inferred helper: finds the node of a resource key in a list and adds a reference to it; original name unknown.
template <typename T> inline T *unknown103(T *first, const void *key) {
  for (T *node = first; node != nullptr; node = node->unknown08) {
    if (node->unknown10 == key) {
      node->unknown18++;
      return node;
    }
  }
  return nullptr;
}

} // namespace ml
