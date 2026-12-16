#pragma once

namespace ml {

// Inferred type: link pair of the objects of a DrResChankList (previous at 0x08, next at 0x10); the original type name is unknown. The number
// is not the next of this file (unknown001 to unknown005 are its helpers): a namespace scope type of ml shares its name with the other headers
// of the unit, where unknown006 is already dr_mdo_mat.h's, so a number free in all of ml is used.
// Evidence: the constructors of DrCalcTexStmObj (0x71008b5078, `stp vptr, xzr` then `str xzr, [x0, #0x10]`) and DrCalcStmListObj store the links
// before the vptr, so they sit in a non-polymorphic base that the vptr precedes (the base starts at 0x08): its value-initialisation is the
// inlined store, and a polymorphic base like unknown133 in dr_res_mdo_seam_res.h matches the constructor but leaves the game's D2 destructor
// unemitted. The list unlinks an object through its pair and clears the pair as one object (unknown006: DrCalcTexStreamMan::clearMemObj
// 0x71008b47dc and DrResMdoSeamMemMan::clearMemObj read the previous object with a plain load at entry and the unlink takes the pair address as
// a value of its own, pre-indexed; changeList 0x71008b4d8c holds the pair of each object from its first load on). Measured 2026-12-04: with unknown002 and
// changeList on the plain object members (no pair reference) the two standalone changeList instances (0x71008b4d8c, 0x71008779ac) differ from the entry
// (110 instructions each), while every other user still matches; the pair reference is what the game's code shows.
// Evidence of the pair as one object, per class that takes it as a base (decision 20): clearMemObj reads the pair address with `ldr x11, [x9, #0x8]!`
// (0x71008b4804) and clears it with one `stp xzr, xzr, [x9]` (0x71008b4850); DrLightObj: the constructor 0x71007e9834 stores the next link before the vptr
// (`str xzr, [x0, #0x10]`, then `stp vptr, xzr, [x0]` at 0x71007e984c) and DrLightMan::updateAfterPnt 0x71007e87c8 addresses the pair with
// `ldr x9, [x8, #0x8]!` (0x71007e887c) and loads it with `ldp x9, x10, [x21, #0x8]` (0x71007e8890); DrGpuCheckObj: the constructor 0x710086cfa4 zeroes the
// pair with `stp xzr, xzr, [x19, #0x8]` (0x710086cfc0); DrMdlBase: DrMdoGrpObj::updateList 0x71007cfe64 (`ldr x11, [x10, #0x8]!` 0x71007cfecc, then
// `stp xzr, xzr, [x10]` 0x71007cff20); DrEnvironmentObj: no unit store of its own (the constructor 0x71007dfef4 merges the links with the vptr and
// m_drMan), it takes the base because DrResChankList<DrEnvironmentObj> unlinks through the same helpers (DrResChankList::unknown006 takes the pair).
template <typename T> struct unknown199 {
  T *unknown08; // Inferred role: previous object; original member name unknown.
  T *unknown10; // Inferred role: next object; original member name unknown.
};

// Doubly linked list of memory chunks, linked through T::unknown08 (previous) and T::unknown10 (next).
template <typename T> class DrResChankList {
public:
  // Inferred helper: unlinks an object from the list; original name unknown.
  void unknown001(T *obj) { unknown006(*obj); }

  // Inferred helper: unlinks the object of a link pair from the list and clears the pair; original name unknown.
  void unknown006(unknown199<T> &links) {
    if (links.unknown08 == nullptr) {
      if (links.unknown10 == nullptr) {
        unknown00 = nullptr;
        unknown08 = nullptr;
      } else {
        unknown00 = links.unknown10;
        unknown00->unknown08 = nullptr;
      }
    } else if (links.unknown10 == nullptr) {
      unknown08 = links.unknown08;
      unknown08->unknown10 = nullptr;
    } else {
      links.unknown08->unknown10 = links.unknown10;
      links.unknown10->unknown08 = links.unknown08;
    }
    links = unknown199<T>();
  }

  // Inferred helper: links an object at the head of the list; original name unknown. The link pair of the object is passed with it, as changeList
  // holds it (the pair address of an object is one value across its unlink and relink, 0x71008b4d8c).
  void unknown002(T *obj, unknown199<T> &links) {
    if (unknown00 == nullptr) {
      unknown00 = obj;
      unknown08 = obj;
      links.unknown10 = nullptr;
    } else {
      unknown00->unknown08 = obj;
      links.unknown10 = unknown00;
      unknown00 = obj;
    }
    links.unknown08 = nullptr;
  }

  // Inferred helper: links an object after another one; original name unknown.
  void unknown003(T *prev, T *obj) {
    T *next = prev->unknown10;
    prev->unknown10 = obj;
    obj->unknown08 = prev;
    if (next != nullptr) {
      obj->unknown10 = next;
      next->unknown08 = obj;
    } else {
      obj->unknown10 = nullptr;
      unknown08 = obj;
    }
  }

  // Inferred helper: links an object at the end of the list; original name unknown.
  void unknown004(T *obj) {
    if (unknown08 == nullptr) {
      unknown00 = obj;
      unknown08 = obj;
      obj->unknown08 = nullptr;
    } else {
      unknown08->unknown10 = obj;
      obj->unknown08 = unknown08;
      unknown08 = obj;
    }
    obj->unknown10 = nullptr;
  }

  // Inferred helper: deletes every object of the list and empties it; original name unknown.
  void unknown005() {
    for (T *obj = unknown00; obj != nullptr;) {
      T *next = obj->unknown10;
      delete obj;
      obj = next;
    }
    unknown00 = nullptr;
    unknown08 = nullptr;
  }

  void changeList(T *first, T *second);

  T *unknown00; // Inferred role: first object; original member name unknown.
  T *unknown08; // Inferred role: last object; original member name unknown.
};

template <typename T> void DrResChankList<T>::changeList(T *first, T *second) {
  unknown199<T> &firstLinks = *first;
  unknown199<T> &secondLinks = *second;
  T *firstPrev = firstLinks.unknown08;
  T *secondPrev = secondLinks.unknown08;
  if (firstPrev == second) {
    T *firstNext = firstLinks.unknown10;
    if (secondPrev == nullptr) {
      unknown00 = first;
    } else {
      secondPrev->unknown10 = first;
    }
    firstLinks.unknown08 = secondPrev;
    if (firstNext == nullptr) {
      unknown08 = second;
    } else {
      firstNext->unknown08 = second;
    }
    secondLinks.unknown08 = first;
    secondLinks.unknown10 = firstNext;
    firstLinks.unknown10 = second;
  } else if (secondPrev == first) {
    T *secondNext = secondLinks.unknown10;
    if (firstPrev == nullptr) {
      unknown00 = second;
    } else {
      firstPrev->unknown10 = second;
    }
    secondLinks.unknown08 = firstPrev;
    if (secondNext == nullptr) {
      unknown08 = first;
    } else {
      secondNext->unknown08 = first;
    }
    firstLinks.unknown08 = second;
    firstLinks.unknown10 = secondNext;
    secondLinks.unknown10 = first;
  } else {
    unknown006(firstLinks);
    unknown006(secondLinks);
    if (firstPrev == nullptr) {
      unknown002(second, secondLinks);
    } else {
      unknown003(firstPrev, second);
    }
    if (secondPrev == nullptr) {
      unknown002(first, firstLinks);
    } else {
      unknown003(secondPrev, first);
    }
  }
}

} // namespace ml
