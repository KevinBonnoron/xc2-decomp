#pragma once
#include <stddef.h>

#include "framework/framework.h"
#include "framework/message/message_object.h"
#include "framework/object/updatable_object.h"
#include "framework/pointer_map.h"
#include "mm_mtl/bitflag.h"
#include "types.h"

namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm

namespace gf {

struct GF_OBJ_HANDLE;
struct GFOBJ_INFO;

enum {
  OBJ_STATE_UNKNOWN_0 = 0, // Inferred role: obj state updating; original name unknown.
  OBJ_STATE_UNKNOWN_1 = 1, // Inferred role: obj state update enable; original name unknown.
};

enum {
  OBJ_UNKNOWN_7 = 0x7, // Inferred role: obj attribute target mask; original name unknown.
};

enum {
  MSG_DEBUG_UNKNOWN_16777217 = 0x1000001, // Inferred role: msg debug activate object window; original name unknown.
  MSG_DEBUG_UNKNOWN_16777218 = 0x1000002, // Inferred role: msg debug deactivate object window; original name unknown.
};

struct MsgDebugActivateObjectWindow : fw::Message {};

struct MsgDebugDeactivateObjectWindow : fw::Message {};

class GfObj : public fw::UpdatableObject, public fw::MessageObject {
public:
  static mm::mtl::RTTI m_rtti;

  GfObj(u32 type, const fw::HandlePtr<fw::UpdatableObject> &handle, u32 layer);
  virtual ~GfObj();
  virtual void update(const fw::UpdateInfo &info);
  virtual void onEvent(const fw::ObjectEvent &event);
  static const char *getTypeName(u32 type);
  virtual bool recieveMessage(fw::MessageObject *sender, fw::Message &message);
  void procMsgActivateObjectDebugWindow(fw::MessageObject *sender, MsgDebugActivateObjectWindow &message);
  void procMsgDeactivateObjectDebugWindow(fw::MessageObject *sender, MsgDebugDeactivateObjectWindow &message);
  void setUpdateComponent(bool isUpdate);
  virtual const mm::mtl::RTTI *getRTTI() const;

  // Inferred role: handle of the object; original member name unknown.
  GF_OBJ_HANDLE *unknown001() const { return unknownf8; }

  GF_OBJ_HANDLE *unknownf8; // Inferred role: handle; original member name unknown.
  GFOBJ_INFO *unknown100;   // Inferred role: info; original member name unknown.
  u8 _108[0x110 - 0x108];
  u32 unknown110;                     // Inferred role: attribute; original member name unknown.
  mm::mtl::unknown027<32> unknown114; // Inferred role: flags; original member name unknown.
  bool unknown118;                    // Inferred role: exec update; original member name unknown.
};

static_assert(offsetof(GfObj, unknownf8) == 0xf8, "");
static_assert(offsetof(GfObj, unknown100) == 0x100, "");
static_assert(offsetof(GfObj, unknown110) == 0x110, "");
static_assert(offsetof(GfObj, unknown118) == 0x118, "");

class GfObjLayerSpeed {
public:
  struct Info {
    Info() : m_request(false), m_speed(1.0f) {}

    bool m_request; // Inferred role: request; named after the game accessor gf::GfObjLayerSpeed::isRequest.
    f32 m_speed;    // Inferred role: speed; named after the game accessor gf::GfObjLayerSpeed::getSpeed.
  };

  static void initialize();
  static void finalize();
  static void reqApplyModelLayerSpeed(u32 layer, f32 speed);
  static bool isRequest(u32 layer);
  static f32 getSpeed(u32 layer);
  static void cleanup();

private:
  static Info s_info[fw::Framework::LAYER_UNKNOWN_32];
};

static_assert(sizeof(GfObjLayerSpeed::Info) == 0x8, "");

} // namespace gf
