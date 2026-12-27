#pragma once
#include "mm_mtl/fixstr.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace fw {
class RenderResource;
} // namespace fw

namespace event {

class IResPackEvent;

class ResPack {
public:
  // Evidence: func_loading (0x7100098024) addresses an entry as data + index * 0x90 with its fields at +0x10, +0x14 and +0x20, and the header (count at
  // +4) in front of the first entry.
  struct File {
    u8 _0[0x10 - 0x0];
    u32 unknown10; // Inferred role: offset; original member name unknown.
    u32 unknown14; // Inferred role: size; original member name unknown.
    u8 _18[0x20 - 0x18];
    char unknown20[0x70]; // Inferred role: path; original member name unknown.
  };

  struct Data {
    u8 _0[0x4 - 0x0];
    u32 count;
    u8 _8[0x10 - 0x8];
  };

  ResPack();
  virtual ~ResPack();
  void clear();
  void update();
  void draw();
  void load(mtl::ALLOC_HANDLE handle, const char *path, IResPackEvent *event);
  void func_loading();

  bool isLoading() const { return unknown98 ? true : false; }

private:
  mtl::ALLOC_HANDLE m_ALLOC_HANDLE; // Inferred role: handle; original member name unknown.
  mm::mtl::FixStr<128> unknown0c;   // Inferred role: path; original member name unknown.
  IResPackEvent *m_iResPackEvent;   // Inferred role: event; original member name unknown.
  void (ResPack::*unknown98)();     // Inferred role: func; original member name unknown.
  fw::RenderResource *unknowna8;    // Inferred role: resource; original member name unknown.
};

static_assert(sizeof(ResPack) == 0xb0, "");

} // namespace event
