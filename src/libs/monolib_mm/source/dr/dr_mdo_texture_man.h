#pragma once
#include <stddef.h>

#include "dr/dr_res_list_head.h"
#include "types.h"

namespace grlib {
class CGLibTextureBuffer;
} // namespace grlib

namespace ml {
class DrMan;
class DrCalcStmListObj;
class DrResEtcTexList;
class DrResMdoTexList;
struct MdsTexHeader;

class DrMdoTextureMan {
public:
  DrMdoTextureMan(DrMan *drMan);
  ~DrMdoTextureMan();
  DrResMdoTexList *createTextureObj(const u8 *data);
  DrResMdoTexList *createTextureObj(const u8 *header, const u8 *data);
  DrResMdoTexList *createTextureObj(const u8 *header, DrCalcStmListObj *stmList, const u8 *data, const MdsTexHeader *stmHeader);
  DrResMdoTexList *createTextureObj(const u8 *header, DrCalcStmListObj *stmList, const u8 *data, const u16 *stmTexIdx);
  DrResEtcTexList *createEtxTexture(const u8 *data);
  void releaseTextureObj(DrResMdoTexList *list);
  void update();
  grlib::CGLibTextureBuffer *getTextureID(u32 id);
  grlib::CGLibTextureBuffer *getTextureName(const char *name);

  DrMan *m_drMan;                        // Inferred role: dr man; original member name unknown.
  unknown198<DrResMdoTexList> unknown08; // Inferred role: mdo texture lists; original member name unknown.
  unknown198<DrResEtcTexList> unknown18; // Inferred role: etc texture lists; original member name unknown.
};

static_assert(offsetof(DrMdoTextureMan, unknown08) == 0x08, "");
static_assert(offsetof(DrMdoTextureMan, unknown18) == 0x18, "");

} // namespace ml
