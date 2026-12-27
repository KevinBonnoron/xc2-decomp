#pragma once

#include <string.h>

#include "mm_mtl/allocator.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/vector.h"
#include "types.h"

namespace anm {

// Element of a parsed document. The importers pass it by value in one register (skd::setResCollision, 0x710097570c).
struct ElementHandle {
  void *pImpl; // Name from the "hNodeGroup.pImpl" assertion of skd_importer.cpp (0x7100977478).
};

// Names and slot order from the vtable of vw::AnmXmlParse, which implements it in Xenoblade Chronicles Definitive Edition (vtable 0x7101396698 there). It has no virtual destructor. The importers
// of skdlib call the slots at the same offsets.
class XmlInterface {
public:
  virtual bool parseXML(const char *path) = 0;
  virtual ElementHandle getRootElement() const = 0;
  virtual ElementHandle getFirstChildElement(const ElementHandle &parent) const = 0;
  virtual ElementHandle getFirstChildElement(const ElementHandle &parent, const char *name) const = 0;
  virtual ElementHandle getNextSiblingElement(const ElementHandle &element) const = 0;
  virtual ElementHandle getNextSiblingElement(const ElementHandle &element, const char *name) const = 0;
  virtual const char *getName(const ElementHandle &element) const = 0;
  virtual const char *getAttribute(const char *name, const ElementHandle &element) const = 0;
  virtual const char *getText(const ElementHandle &element) const = 0;
};

// Inferred helper: copies a string into a new block; original name unknown. Used by the importers of anmlib and skdlib.
static inline char *unknown015(const char *string, mm::mtl::IAllocator *allocator) {
  u32 length = strlen(string) + 1;
  char *buffer = static_cast<char *>(allocator->allocate(length, 8));
  memcpy(buffer, string, length);
  return buffer;
}

void parseArrayStr(const char *str, mm::mtl::Vector<mm::mtl::FixStr<32>> *array);

} // namespace anm
