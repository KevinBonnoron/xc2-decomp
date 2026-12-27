#pragma once
#include <stddef.h>

#include "types.h"

namespace ml {
class IDrDrawWorkInfo;
} // namespace ml

namespace cloud {

class CloudCalcParams;
class CloudMdlDataObj;
class CloudObj;
class CloudObjFlow;
class CloudObjMdl;
class CloudObjPlane;
class CloudObjReduction;
class CloudObjSky;

class CloudObjMan {
public:
  CloudObjMan();
  ~CloudObjMan();
  void allRelease();
  void creataFastSetup();
  CloudObjFlow *createFlow();
  CloudObjSky *createSky();
  CloudObjPlane *createPlane();
  CloudObjMdl *createMdl();
  CloudMdlDataObj *createMdlData(const void *data);
  void releaseMdlData(CloudMdlDataObj *mdlData);
  bool update(const ml::IDrDrawWorkInfo *workInfo);
  bool isRender() const;
  void alphaRender(const ml::IDrDrawWorkInfo *workInfo);

  CloudObj *unknown00; // Inferred role: head of the object list; original member name unknown.
  CloudObj *unknown08; // Inferred role: tail of the object list; original member name unknown.
  u32 unknown10;       // Inferred role: object count; original member name unknown.
  u8 _14[0x18 - 0x14];
  CloudMdlDataObj *unknown18; // Inferred role: head of the model data list; original member name unknown.
  CloudMdlDataObj *unknown20; // Inferred role: tail of the model data list; original member name unknown.
  u32 unknown28;              // Inferred role: model data count; original member name unknown.
  u8 _2c[0x30 - 0x2c];
  CloudObjFlow *m_cloudObjFlow;   // Named after the game type (decision 58): the only CloudObjFlow member of the class.
  CloudCalcParams *unknown38;     // Inferred role: calc params; original member name unknown.
  CloudObjReduction *unknown40;   // Inferred role: reduction renderer; original member name unknown.
  CloudObjMdl *m_cloudObjMdl;     // Named after the game type (decision 58): the only CloudObjMdl member of the class.
  CloudObjPlane *m_cloudObjPlane; // Named after the game type (decision 58): the only CloudObjPlane member of the class.
  bool unknown58;                 // Inferred role: is disp; original member name unknown.
  bool unknown59;                 // Inferred role: is plane; original member name unknown.
  bool unknown5a;                 // Inferred role: is plane side; original member name unknown.
  bool unknown5b;                 // Inferred role: skips the plane alpha render when set (CloudObjPlane::alphaRender); original member name unknown.
  bool unknown5c;                 // Inferred role: is sky; original member name unknown.
  bool unknown5d;                 // Inferred role: skips the sky alpha render when set (CloudObjSky::alphaRender); original member name unknown.
  bool unknown5e;                 // Inferred role: flag cleared by CloudObjMan::update and read before the frame render; original member name unknown.
  u8 _5f[0x61 - 0x5f];
  bool unknown61; // Inferred role: is mdl; original member name unknown.
  bool unknown62; // Inferred role: skips the model alpha render when set (CloudObjMdl); original member name unknown.
  bool unknown63; // Inferred role: skips the model render when set (CloudObjMdl); original member name unknown.
  u8 _64[0x66 - 0x64];
  bool unknown66; // Inferred role: is hole; original member name unknown.
  bool unknown67; // Inferred role: selects the model reduction render target in CloudObjMdl::renderLastPoli; original member name unknown.
  bool unknown68; // Inferred role: first plane state, cleared by CloudObjMan::update and read by CloudObjPlane; original member name unknown.
  bool unknown69; // Inferred role: second plane state, set by CloudObjPlane::updateSide; original member name unknown.
  u8 _6a[0x70 - 0x6a];
};

static_assert(offsetof(CloudObjMan, unknown08) == 0x08, "");
static_assert(offsetof(CloudObjMan, unknown10) == 0x10, "");
static_assert(offsetof(CloudObjMan, unknown18) == 0x18, "");
static_assert(offsetof(CloudObjMan, unknown20) == 0x20, "");
static_assert(offsetof(CloudObjMan, unknown28) == 0x28, "");
static_assert(offsetof(CloudObjMan, m_cloudObjFlow) == 0x30, "");
static_assert(offsetof(CloudObjMan, unknown38) == 0x38, "");
static_assert(offsetof(CloudObjMan, unknown40) == 0x40, "");
static_assert(offsetof(CloudObjMan, m_cloudObjMdl) == 0x48, "");
static_assert(offsetof(CloudObjMan, m_cloudObjPlane) == 0x50, "");
static_assert(offsetof(CloudObjMan, unknown58) == 0x58, "");
static_assert(offsetof(CloudObjMan, unknown5c) == 0x5c, "");
static_assert(offsetof(CloudObjMan, unknown5d) == 0x5d, "");
static_assert(offsetof(CloudObjMan, unknown5e) == 0x5e, "");
static_assert(offsetof(CloudObjMan, unknown61) == 0x61, "");
static_assert(offsetof(CloudObjMan, unknown62) == 0x62, "");
static_assert(offsetof(CloudObjMan, unknown63) == 0x63, "");
static_assert(offsetof(CloudObjMan, unknown66) == 0x66, "");
static_assert(offsetof(CloudObjMan, unknown67) == 0x67, "");
static_assert(sizeof(CloudObjMan) == 0x70, "");

} // namespace cloud
