#pragma once
#include <stddef.h>

#include "gf/event/gf_event.h"
#include "gf/game/quest/gf_quest_id.h"
#include "gf/game/quest/gf_quest_info.h"
#include "gf/game/sequential_play/gf_play_factory.h"
#include "gf/game/talk/gf_game_talk.h"
#include "gf/menu/gf_menu_common_window_param.h"
#include "gf/menu/object/gf_menu_obj_common_text.h"
#include "gf/request/gf_req_command.h"
#include "gmk/gmk_manager.h"
#include "mm_mtl/fixed_queue.h"
#include "mm_mtl/fixed_vector.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/intrusive_ptr.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace mm {
namespace mtl {
class RTTI;
} // namespace mtl
} // namespace mm

namespace fw {
class Camera;
struct UpdateInfo;
} // namespace fw

namespace gf {

struct GF_OBJ_HANDLE;
struct GF_SCOM_HANDLE;
class GfDeadCamera;
class GfMenuCallContext;
class IFieldSeq;

struct ParamReturnTitle {
  bool unknown00; // Inferred role: wait voice; original member name unknown.
  bool unknown01; // Inferred role: game clear; original member name unknown.
};

struct GfSequentialPlaySignal {
  bool isActive;
};

enum PCOMTYPE {
  PCOMTYPE_UNKNOWN_0,         // Inferred role: pcomtype event fade; original name unknown.
  PCOMTYPE_UNKNOWN_1,         // Inferred role: pcomtype pause; original name unknown.
  PCOMTYPE_UNKNOWN_2,         // Inferred role: pcomtype state; original name unknown.
  PCOMTYPE_UNKNOWN_3,         // Inferred role: pcomtype wait; original name unknown.
  PCOMTYPE_UNKNOWN_4,         // Inferred role: pcomtype wait event; original name unknown.
  PCOMTYPE_UNKNOWN_5,         // Inferred role: pcomtype mapjump; original name unknown.
  PCOMTYPE_UNKNOWN_6,         // Inferred role: pcomtype player stop; original name unknown.
  PCOMTYPE_UNKNOWN_8 = 8,     // Inferred role: pcomtype after event script; original name unknown.
  PCOMTYPE_UNKNOWN_9,         // Inferred role: pcomtype event; original name unknown.
  PCOMTYPE_UNKNOWN_10,        // Inferred role: pcomtype callback event sequence; original name unknown.
  PCOMTYPE_UNKNOWN_11,        // Inferred role: pcomtype open menu; original name unknown.
  PCOMTYPE_UNKNOWN_12,        // Inferred role: pcomtype open menu2; original name unknown.
  PCOMTYPE_UNKNOWN_13,        // Inferred role: pcomtype menu chapter save; original name unknown.
  PCOMTYPE_UNKNOWN_14,        // Inferred role: pcomtype menu chapter; original name unknown.
  PCOMTYPE_UNKNOWN_15,        // Inferred role: pcomtype menu chapter end; original name unknown.
  PCOMTYPE_UNKNOWN_16,        // Inferred role: pcomtype menu zone; original name unknown.
  PCOMTYPE_UNKNOWN_17,        // Inferred role: pcomtype menu dummy tutorial; original name unknown.
  PCOMTYPE_UNKNOWN_18,        // Inferred role: pcomtype menu quest list; original name unknown.
  PCOMTYPE_UNKNOWN_21 = 0x15, // Inferred role: pcomtype menu kizunaring; original name unknown.
  PCOMTYPE_UNKNOWN_22,        // Inferred role: pcomtype menu precious; original name unknown.
  PCOMTYPE_UNKNOWN_23,        // Inferred role: pcomtype menu common; original name unknown.
  PCOMTYPE_UNKNOWN_24,        // Inferred role: pcomtype menu common from param; original name unknown.
  PCOMTYPE_UNKNOWN_25,        // Inferred role: pcomtype salvage; original name unknown.
  PCOMTYPE_UNKNOWN_26,        // Inferred role: pcomtype collect; original name unknown.
  PCOMTYPE_UNKNOWN_27,        // Inferred role: pcomtype field tbox; original name unknown.
  PCOMTYPE_UNKNOWN_28,        // Inferred role: pcomtype field seq; original name unknown.
  PCOMTYPE_UNKNOWN_29,        // Inferred role: pcomtype wait player to start gmk tuto; original name unknown.
  PCOMTYPE_UNKNOWN_30,        // Inferred role: pcomtype gmk tutorial seq; original name unknown.
  PCOMTYPE_UNKNOWN_31,        // Inferred role: pcomtype gmk camera seq; original name unknown.
  PCOMTYPE_UNKNOWN_32,        // Inferred role: pcomtype player dead; original name unknown.
  PCOMTYPE_UNKNOWN_33,        // Inferred role: pcomtype talk; original name unknown.
  PCOMTYPE_UNKNOWN_34,        // Inferred role: pcomtype quest order ui; original name unknown.
  PCOMTYPE_UNKNOWN_35,        // Inferred role: pcomtype quest complete ui; original name unknown.
  PCOMTYPE_UNKNOWN_36,        // Inferred role: pcomtype return title; original name unknown.
  PCOMTYPE_UNKNOWN_37,        // Inferred role: pcomtype battle start; original name unknown.
  PCOMTYPE_UNKNOWN_38,        // Inferred role: pcomtype execute signal; original name unknown.
  PCOMTYPE_UNKNOWN_39,        // Inferred role: pcomtype mini game; original name unknown.
  PCOMTYPE_UNKNOWN_40,        // Inferred role: pcomtype chain attack; original name unknown.
  PCOMTYPE_UNKNOWN_41,        // Inferred role: pcomtype arts movie; original name unknown.
  PCOMTYPE_UNKNOWN_42,        // Inferred role: pcomtype reset blade; original name unknown.
  PCOMTYPE_UNKNOWN_43,        // Inferred role: pcomtype mover switch; original name unknown.
};

class GfPlayCom {
public:
  GfPlayCom(PCOMTYPE type, bool isContinue) : unknown08(true), unknown09(isContinue), unknown0c(type) {}
  virtual const mm::mtl::RTTI *getRTTI() const;
  virtual ~GfPlayCom() {}
  virtual const char *getFuncName() const = 0;
  virtual void start();
  virtual void end() {}
  virtual bool update(const fw::UpdateInfo &, bool) { return true; }

  static mm::mtl::RTTI m_rtti;

  bool unknown08;     // Inferred role: start request; original member name unknown.
  bool unknown09;     // Inferred role: continue; original member name unknown.
  PCOMTYPE unknown0c; // Inferred role: type; original member name unknown.
};

static_assert(sizeof(GfPlayCom) == 0x10, "");
// Inferred macro name; macros leave no trace in the binary.
#define GF_PLAY_COM(funcName)                                                                                                                                                                          \
public:                                                                                                                                                                                                \
  static mm::mtl::RTTI m_rtti;                                                                                                                                                                         \
  const mm::mtl::RTTI *getRTTI() const override { return &m_rtti; }                                                                                                                                    \
  const char *getFuncName() const override {                                                                                                                                                           \
    static const char *func = funcName;                                                                                                                                                                \
    return func;                                                                                                                                                                                       \
  }

class GfPlayComEventFade : public GfPlayCom {
  GF_PLAY_COM("PlayComEventFade")

public:
  GfPlayComEventFade() : GfPlayCom(PCOMTYPE_UNKNOWN_0, false), unknown10(0) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComEventFade *create();

  int unknown10; // Inferred role: fade state; original member name unknown.
  f32 unknown14; // Inferred role: wait seconds before the fade in; original member name unknown.
  f32 unknown18; // Inferred role: fade in seconds; original member name unknown.
  f32 unknown1c; // Inferred role: seconds left before the fade in is forced; original member name unknown.
};

static_assert(offsetof(GfPlayComEventFade, unknown10) == 0x10, "");
static_assert(offsetof(GfPlayComEventFade, unknown1c) == 0x1c, "");
static_assert(sizeof(GfPlayComEventFade) == 0x20, "");

class GfPlayComPause : public GfPlayCom {
  GF_PLAY_COM("PlayComPause")

public:
  GfPlayComPause(u32 pauseBits) : GfPlayCom(PCOMTYPE_UNKNOWN_1, true), unknown10(pauseBits) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComPause *create(u32 pauseBits);

  u32 unknown10; // Inferred role: pause bits; original member name unknown.
};

static_assert(sizeof(GfPlayComPause) == 0x18, "");

class GfPlayComState : public GfPlayCom {
  GF_PLAY_COM("PlayComState")

public:
  GfPlayComState(GF_STATE state, bool isSequence) : GfPlayCom(PCOMTYPE_UNKNOWN_2, true), unknown10(state), unknown14(isSequence) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComState *create(GF_STATE state, bool isSequence);

  GF_STATE unknown10; // Inferred role: state; original member name unknown.
  bool unknown14;     // Inferred role: sequence; original member name unknown.
};

static_assert(sizeof(GfPlayComState) == 0x18, "");

class GfPlayComWait : public GfPlayCom {
  GF_PLAY_COM("PlayComWait")

public:
  GfPlayComWait(f32 time) : GfPlayCom(PCOMTYPE_UNKNOWN_3, false), unknown10(time) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComWait *create(f32 time);

  f32 unknown10; // Inferred role: time; original member name unknown.
};

static_assert(sizeof(GfPlayComWait) == 0x18, "");

class GfPlayComWaitEvent : public GfPlayCom {
  GF_PLAY_COM("PlayComWaitEvent")

public:
  GfPlayComWaitEvent(f32 time, GF_OBJ_HANDLE *handle) : GfPlayCom(PCOMTYPE_UNKNOWN_4, false), unknown10(time), m_GF_OBJ_HANDLE(handle), unknown20(-1) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComWaitEvent *create(f32 time, GF_OBJ_HANDLE *handle);

  f32 unknown10;                  // Inferred role: time; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: handle; original member name unknown.
  u32 unknown20;                  // Inferred role: request; original member name unknown.
};

static_assert(offsetof(GfPlayComWaitEvent, unknown10) == 0x10, "");
static_assert(offsetof(GfPlayComWaitEvent, m_GF_OBJ_HANDLE) == 0x18, "");
static_assert(offsetof(GfPlayComWaitEvent, unknown20) == 0x20, "");
static_assert(sizeof(GfPlayComWaitEvent) == 0x28, "");

class GfPlayComMapjump : public GfPlayCom {
  GF_PLAY_COM("PlayComMapjump")

public:
  GfPlayComMapjump(const GfMapjumpInfo &info) : GfPlayCom(PCOMTYPE_UNKNOWN_5, false), unknown10(-1), m_mapjumpInfo(info) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComMapjump *create(const GfMapjumpInfo &info);

  u32 unknown10;               // Inferred role: request; original member name unknown.
  GfMapjumpInfo m_mapjumpInfo; // Inferred role: mapjump info; original member name unknown.
};

static_assert(sizeof(GfPlayComMapjump) == 0x130, "");

class GfPlayComWaitBattleEnd : public GfPlayCom {
  GF_PLAY_COM("PlayComWaitBattleEnd")

public:
  GfPlayComWaitBattleEnd(u32 battle) : GfPlayCom(PCOMTYPE_UNKNOWN_6, true), unknown10(false), unknown18(battle) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComWaitBattleEnd *create(u32 battle);

  bool unknown10; // Inferred role: unknown; original member name unknown.
  f32 unknown14;  // Inferred role: elapsed time; original member name unknown.
  u32 unknown18;  // Inferred role: battle event; original member name unknown.

  static int s_activate;
};

static_assert(offsetof(GfPlayComWaitBattleEnd, unknown10) == 0x10, "");
static_assert(offsetof(GfPlayComWaitBattleEnd, unknown14) == 0x14, "");
static_assert(offsetof(GfPlayComWaitBattleEnd, unknown18) == 0x18, "");
static_assert(sizeof(GfPlayComWaitBattleEnd) == 0x20, "");

class GfPlayComEventPlayerStop : public GfPlayCom {
  GF_PLAY_COM("PlayComEventPlayerStop")

public:
  GfPlayComEventPlayerStop(bool isStop);
  void start() override;
  void end() override {}
  bool update(const fw::UpdateInfo &, bool) override { return true; }
  static GfPlayComEventPlayerStop *create(bool isStop);

  bool unknown10; // Inferred role: stop; original member name unknown.
};

static_assert(sizeof(GfPlayComEventPlayerStop) == 0x18, "");

class GfPlayComResetBladePlayerStop : public GfPlayCom {
  GF_PLAY_COM("GfPlayComResetBladePlayerStop")

public:
  GfPlayComResetBladePlayerStop(bool isStop);
  void start() override;
  void end() override {}
  bool update(const fw::UpdateInfo &, bool) override { return true; }
  static GfPlayComResetBladePlayerStop *create(bool isStop);

  bool unknown10; // Inferred role: stop; original member name unknown.
};

static_assert(sizeof(GfPlayComResetBladePlayerStop) == 0x18, "");

class GfPlayComAfterEventScript : public GfPlayCom {
  GF_PLAY_COM("PlayComAfterEventScript")

public:
  GfPlayComAfterEventScript(u32 event);
  ~GfPlayComAfterEventScript() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComAfterEventScript *create(u32 event);

  int unknown10;                    // Inferred role: state; original member name unknown.
  u32 unknown14;                    // Inferred role: event; original member name unknown.
  GF_SCOM_HANDLE *m_GF_SCOM_HANDLE; // Inferred role: handle; original member name unknown.

  static int s_activate;
};

static_assert(sizeof(GfPlayComAfterEventScript) == 0x20, "");

class GfPlayComEvent : public GfPlayCom, public IGfEvent {
  GF_PLAY_COM("PlayComEvent")

public:
  GfPlayComEvent(u32 event, u32 param0, u32 param1, bool isEndFadeOut);
  ~GfPlayComEvent() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  void gevPlayEvent(GEV event, u32 value) override;
  static GfPlayComEvent *create(u32 event, u32 param0, u32 param1, bool isEndFadeOut);
  static GfPlayComEvent *create(const char *name, u32 param0, u32 param1, bool isEndFadeOut);

  u32 unknown18;  // Inferred role: event; original member name unknown.
  u32 unknown1c;  // Inferred role: param0; original member name unknown.
  u32 unknown20;  // Inferred role: param1; original member name unknown.
  bool unknown24; // Inferred role: end fade out; original member name unknown.
  bool unknown25; // Inferred role: event end; original member name unknown.
  bool unknown26; // Inferred role: battle event; original member name unknown.

  static int m_activate;
};

static_assert(offsetof(GfPlayComEvent, unknown18) == 0x18, "");
static_assert(offsetof(GfPlayComEvent, unknown24) == 0x24, "");
static_assert(offsetof(GfPlayComEvent, unknown26) == 0x26, "");
static_assert(sizeof(GfPlayComEvent) == 0x28, "");

class GfPlayComCallbackEventSequence : public GfPlayCom {
  GF_PLAY_COM("PlayComCallbackEventSequence")

public:
  GfPlayComCallbackEventSequence(int sequence, bool isStart) : GfPlayCom(PCOMTYPE_UNKNOWN_10, false), unknown10(sequence), unknown14(isStart) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComCallbackEventSequence *create(int sequence, bool isStart);

  int unknown10;  // Inferred role: sequence; original member name unknown.
  bool unknown14; // Inferred role: start; original member name unknown.
};

static_assert(sizeof(GfPlayComCallbackEventSequence) == 0x18, "");

class GfPlayComOpenMenu : public GfPlayCom {
  GF_PLAY_COM("GfPlayComOpenMenu")

public:
  GfPlayComOpenMenu();
  ~GfPlayComOpenMenu() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComOpenMenu *create(u32 menu);

  u32 unknown10; // Inferred role: menu; original member name unknown.

  static int s_active;
};

static_assert(sizeof(GfPlayComOpenMenu) == 0x18, "");

class GfPlayComOpenMenu2 : public GfPlayCom {
  GF_PLAY_COM("GfPlayComOpenMenu")

public:
  GfPlayComOpenMenu2(u32 type, MAINMENU menu) : GfPlayCom(PCOMTYPE_UNKNOWN_12, false), unknown18(0), unknown1c(0) {
    this->unknown10 = type;
    this->unknown14 = menu;
  }
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComOpenMenu2 *create(u32 type, MAINMENU menu);

  u32 unknown10;      // Inferred role: type; original member name unknown.
  MAINMENU unknown14; // Inferred role: menu; original member name unknown.
  int unknown18;      // Inferred role: state; original member name unknown.
  int unknown1c;      // Inferred role: wait count; original member name unknown.
};

static_assert(sizeof(GfPlayComOpenMenu2) == 0x20, "");

class GfPlayComStartTutorial : public GfPlayCom {
  GF_PLAY_COM("GfPlayComStartTutorial")

public:
  GfPlayComStartTutorial(u32 tutorial) : GfPlayCom(PCOMTYPE_UNKNOWN_12, false), unknown10(tutorial) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComStartTutorial *create(u32 tutorial);

  u32 unknown10; // Inferred role: tutorial; original member name unknown.

  static int s_activateCount;
};

static_assert(sizeof(GfPlayComStartTutorial) == 0x18, "");

class GfPlayComMiniGame : public GfPlayCom {
  GF_PLAY_COM("GfPlayComMiniGame")

public:
  GfPlayComMiniGame() : GfPlayCom(PCOMTYPE_UNKNOWN_39, false) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComMiniGame *create();
};

static_assert(sizeof(GfPlayComMiniGame) == 0x10, "");

class GfPlayComMenuChapterSave : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuChapterSave")

public:
  GfPlayComMenuChapterSave(u32 chapter) : GfPlayCom(PCOMTYPE_UNKNOWN_13, false), unknown10(chapter) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static bool isDisp();
  static GfPlayComMenuChapterSave *create(u32 chapter);

  u32 unknown10;  // Inferred role: chapter; original member name unknown.
  bool unknown14; // Inferred role: open; original member name unknown.

  static bool s_bExist;
};

static_assert(sizeof(GfPlayComMenuChapterSave) == 0x18, "");

class GfPlayComMenuCommon : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuCommon")

public:
  GfPlayComMenuCommon(u32 window, u32 handle);
  ~GfPlayComMenuCommon() override;
  void start() override;
  void end() override {}
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static bool isDisp(u32 window);
  static u32 getResult(u32 window);
  static GfPlayComMenuCommon *create(u32 window);

  u32 unknown10; // Inferred role: window; original member name unknown.
  u32 unknown14; // Inferred role: id; original member name unknown.

  static mm::mtl::FixedQueue<u32, 32> s_list;
  static u32 s_gblHandle;
};

static_assert(sizeof(GfPlayComMenuCommon) == 0x18, "");

class GfPlayComMenuCommonFromParam : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuCommon")

public:
  GfPlayComMenuCommonFromParam(const MenuCommonWindowParam &param, u32 handle);
  ~GfPlayComMenuCommonFromParam() override;
  void start() override;
  void end() override {}
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static bool isDisp(u32 window);
  static u32 getResult(u32 window);
  static GfPlayComMenuCommonFromParam *create(const MenuCommonWindowParam &param);

  MenuCommonWindowParam m_menuCommonWindowParam; // Inferred role: window param; original member name unknown.
  u32 unknown60;                                 // Inferred role: id; original member name unknown.

  static mm::mtl::FixedQueue<u32, 32> s_list;
  static u32 s_gblHandle;
};

static_assert(sizeof(GfPlayComMenuCommonFromParam) == 0x68, "");

class GfPlayComMenuChapter : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuChapter")

public:
  GfPlayComMenuChapter(u32 chapter);
  ~GfPlayComMenuChapter() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComMenuChapter *create(u32 chapter);

  u32 unknown10; // Inferred role: chapter; original member name unknown.

  static int s_activate;
};

static_assert(sizeof(GfPlayComMenuChapter) == 0x18, "");

class GfPlayComMenuChapterEnd : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuChapterEnd")

public:
  GfPlayComMenuChapterEnd(u32 chapter);
  ~GfPlayComMenuChapterEnd() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComMenuChapterEnd *create(u32 chapter);

  u32 unknown10; // Inferred role: chapter; original member name unknown.

  static int s_activate;
};

static_assert(sizeof(GfPlayComMenuChapterEnd) == 0x18, "");

class GfPlayComMenuZone : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuZone")

public:
  GfPlayComMenuZone(u32 zone);
  ~GfPlayComMenuZone() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComMenuZone *create(u32 zone);

  u32 unknown10; // Inferred role: zone; original member name unknown.
  f32 unknown14; // Inferred role: time; original member name unknown.

  static int s_activate;
};

static_assert(sizeof(GfPlayComMenuZone) == 0x18, "");

class GfPlayComMenuDummyTutorial : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuDummyTutorial")

public:
  GfPlayComMenuDummyTutorial(u32 tutorial);
  ~GfPlayComMenuDummyTutorial() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComMenuDummyTutorial *create(u32 tutorial);

  u32 unknown10; // Inferred role: tutorial; original member name unknown.

  static int s_activate;
};

static_assert(sizeof(GfPlayComMenuDummyTutorial) == 0x18, "");

class GfPlayComMenuQuestList : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuQuestList")

public:
  GfPlayComMenuQuestList() : GfPlayCom(PCOMTYPE_UNKNOWN_18, false) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComMenuQuestList *create();
};

static_assert(sizeof(GfPlayComMenuQuestList) == 0x10, "");

class GfPlayComMenuKizunaring : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuKizunaring")

public:
  GfPlayComMenuKizunaring(u32 blade) : GfPlayCom(PCOMTYPE_UNKNOWN_21, false), unknown10(blade) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComMenuKizunaring *create(u32 blade);

  u32 unknown10; // Inferred role: blade; original member name unknown.
};

static_assert(sizeof(GfPlayComMenuKizunaring) == 0x18, "");

class GfPlayComMenuPrecious : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuPrecious")

public:
  GfPlayComMenuPrecious(u32 item);
  ~GfPlayComMenuPrecious() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComMenuPrecious *create(u32 item);

  u32 unknown10; // Inferred role: item; original member name unknown.

  static int s_activate;
};

static_assert(sizeof(GfPlayComMenuPrecious) == 0x18, "");

class GfPlayComSalvage : public GfPlayCom {
  GF_PLAY_COM("PlayComSalvage")

public:
  enum STATE {
    STATE_UNKNOWN_0, // Inferred role: state wait; original name unknown.
    STATE_UNKNOWN_1, // Inferred role: state salvage; original name unknown.
  };

  GfPlayComSalvage(GF_OBJ_HANDLE *handle);
  void start() override;
  void end() override;
  bool updateForWait(const fw::UpdateInfo &info);
  bool updateForSalvage(const fw::UpdateInfo &info, bool isCancel);
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComSalvage *create(GF_OBJ_HANDLE *handle);

  u32 unknown10;                  // Inferred role: pause; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: handle; original member name unknown.
  int unknown20;                  // Inferred role: wait frame; original member name unknown.
  STATE unknown24;                // Inferred role: state; original member name unknown.
};

static_assert(sizeof(GfPlayComSalvage) == 0x28, "");

class GfPlayComCollect : public GfPlayCom, public mm::mtl::PtrSingleton<GfPlayComCollect> {
  GF_PLAY_COM("PlayComCollect")

public:
  GfPlayComCollect(GF_OBJ_HANDLE *handle);
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComCollect *create(GF_OBJ_HANDLE *handle);

  u32 unknown18;                  // Inferred role: player pause; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: handle; original member name unknown.
};

static_assert(offsetof(GfPlayComCollect, unknown18) == 0x18, "");
static_assert(offsetof(GfPlayComCollect, m_GF_OBJ_HANDLE) == 0x20, "");
static_assert(sizeof(GfPlayComCollect) == 0x28, "");

class GfPlayComFieldTbox : public GfPlayCom, public mm::mtl::PtrSingleton<GfPlayComFieldTbox> {
  GF_PLAY_COM("PlayComFieldTbox")

public:
  explicit GfPlayComFieldTbox(GF_OBJ_HANDLE *handle);
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  bool isOpenFinish() const;
  bool updateForCheckOpenFinish(const fw::UpdateInfo &info);
  bool updateForCompleteQuest(const fw::UpdateInfo &info);
  bool updateForWaitItemDrop(const fw::UpdateInfo &info);
  static GfPlayComFieldTbox *create(GF_OBJ_HANDLE *handle);

  u32 unknown18;                  // Inferred role: player pause; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: handle; original member name unknown.
  QuestID m_questID;              // Inferred role: quest of the treasure box; original member name unknown.
  u32 unknown2c;                  // Inferred role: update step (0 wait for the opening, 1 wait for the quest, 2 wait for the items); original member name unknown.
  f32 unknown30;                  // Inferred role: elapsed time of the step; original member name unknown.
  u8 _34[0x38 - 0x34];
};

static_assert(offsetof(GfPlayComFieldTbox, unknown18) == 0x18, "");
static_assert(offsetof(GfPlayComFieldTbox, m_GF_OBJ_HANDLE) == 0x20, "");
static_assert(sizeof(GfPlayComFieldTbox) == 0x38, "");

class GfPlayComFieldSeq : public GfPlayCom, public mm::mtl::PtrSingleton<GfPlayComFieldSeq> {
  GF_PLAY_COM("PlayComFieldSeq")

public:
  GfPlayComFieldSeq(IFieldSeq *sequence, GF_OBJ_HANDLE *handle);
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComFieldSeq *create(IFieldSeq *sequence, GF_OBJ_HANDLE *handle);

  IFieldSeq *m_iFieldSeq;         // Inferred role: sequence; original member name unknown.
  GF_OBJ_HANDLE *m_GF_OBJ_HANDLE; // Inferred role: handle; original member name unknown.
  u32 unknown28;                  // Inferred role: player pause; original member name unknown.
};

static_assert(offsetof(GfPlayComFieldSeq, m_iFieldSeq) == 0x18, "");
static_assert(offsetof(GfPlayComFieldSeq, m_GF_OBJ_HANDLE) == 0x20, "");
static_assert(offsetof(GfPlayComFieldSeq, unknown28) == 0x28, "");
static_assert(sizeof(GfPlayComFieldSeq) == 0x30, "");

class GfPlayComWaitPlayerToStartGmkTuto : public GfPlayCom {
  GF_PLAY_COM("PlayComWaitPlayerToStartGmkTuto")

public:
  GfPlayComWaitPlayerToStartGmkTuto() : GfPlayCom(PCOMTYPE_UNKNOWN_29, true) {}
  void start() override { unknown10 = 0.0f; }
  void end() override {}
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComWaitPlayerToStartGmkTuto *create();

  f32 unknown10; // Inferred role: time; original member name unknown.
};

static_assert(sizeof(GfPlayComWaitPlayerToStartGmkTuto) == 0x18, "");

class GfPlayComGmkTutorialSeq : public GfPlayCom {
  GF_PLAY_COM("PlayComGmkTutorialSeq")

public:
  GfPlayComGmkTutorialSeq(const char *name, u32 tutorial);
  ~GfPlayComGmkTutorialSeq() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComGmkTutorialSeq *create(const char *name, u32 tutorial);

  mm::mtl::FixStr<64> unknown10; // Inferred role: script name; original member name unknown.
  u32 unknown54;                 // Inferred role: tutorial; original member name unknown.
  int unknown58;                 // Inferred role: player pause; original member name unknown.

  static int s_activate;
};

static_assert(sizeof(GfPlayComGmkTutorialSeq) == 0x60, "");

class GfPlayComGmkCameraSeq : public GfPlayCom {
  GF_PLAY_COM("PlayComGmkCameraSeq")

public:
  GfPlayComGmkCameraSeq(mm::mtl::IntrusivePtr<fw::Camera> camera);
  ~GfPlayComGmkCameraSeq() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComGmkCameraSeq *create(mm::mtl::IntrusivePtr<fw::Camera> camera);

  mm::mtl::IntrusivePtr<fw::Camera> unknown10; // Inferred role: camera; original member name unknown.
  int unknown18;                               // Inferred role: player pause; original member name unknown.

  static int s_activate;
};

static_assert(offsetof(GfPlayComGmkCameraSeq, unknown10) == 0x10, "");
static_assert(offsetof(GfPlayComGmkCameraSeq, unknown18) == 0x18, "");
static_assert(sizeof(GfPlayComGmkCameraSeq) == 0x20, "");

class GfPlayComPlayerDead : public GfPlayCom, public mm::mtl::PtrSingleton<GfPlayComPlayerDead>, public IGfEvent {
  GF_PLAY_COM("PlayComPlayerDead")

public:
  GfPlayComPlayerDead(GfPlayerDead dead)
      : GfPlayCom(PCOMTYPE_UNKNOWN_32, false), unknown20(dead), unknown24(0.0f), unknown28(0.0f), unknown2c(15.0f), m_deadCamera(nullptr), unknown38(false), unknown39(false), unknown3a(false) {}
  void gevMapjump(GEV event, const MapjumpCallbackInfo &info) override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  void setupForFallout();
  static bool isDead();
  static bool replaceDeadType(GfPlayerDead dead);
  static GfPlayComPlayerDead *create(GfPlayerDead dead);

  GfPlayerDead unknown20;     // Inferred role: dead type; original member name unknown.
  f32 unknown24;              // Inferred role: unknown; original member name unknown.
  f32 unknown28;              // Inferred role: unknown; original member name unknown.
  f32 unknown2c;              // Inferred role: unknown; original member name unknown.
  GfDeadCamera *m_deadCamera; // Inferred role: dead camera; original member name unknown.
  bool unknown38;             // Inferred role: unknown; original member name unknown.
  bool unknown39;             // Inferred role: unknown; original member name unknown.
  bool unknown3a;             // Inferred role: unknown; original member name unknown.
  bool m_dead;
};

static_assert(offsetof(GfPlayComPlayerDead, unknown20) == 0x20, "");
static_assert(offsetof(GfPlayComPlayerDead, m_deadCamera) == 0x30, "");
static_assert(offsetof(GfPlayComPlayerDead, m_dead) == 0x3b, "");
static_assert(sizeof(GfPlayComPlayerDead) == 0x40, "");

class GfPlayComTalk : public GfPlayCom, public mm::mtl::PtrSingleton<GfPlayComTalk> {
  GF_PLAY_COM("PlayComTalk")

public:
  GfPlayComTalk(const GfSetupPfTalk &talk);
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static u32 getQuestTargetNpc(u32 condId);
  static GfPlayComTalk *create(const GfSetupPfTalk &talk);

  GfSetupPfTalk m_setupPfTalk; // Inferred role: talk; original member name unknown.
  int unknown30;               // Inferred role: player pause; original member name unknown.
  u32 unknown34;               // Inferred role: npc; original member name unknown.
  u32 unknown38;               // Inferred role: map; original member name unknown.
  QuestID unknown3c;           // Inferred role: progress quest; original member name unknown.
  QuestID unknown40;           // Inferred role: last order quest; original member name unknown.

  static u32 s_questTargetNpc;
  static u32 s_questTargetCondID;
};

static_assert(sizeof(GfPlayComTalk) == 0x48, "");

class GfPlayComQuestOrderUI : public GfPlayCom {
  // The game's name has no "PlayCom" prefix (0x710118e5b8).
  GF_PLAY_COM("QuestOrderUI")

public:
  GfPlayComQuestOrderUI(QuestID quest, bool isForce);
  ~GfPlayComQuestOrderUI() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComQuestOrderUI *create(QuestID quest, bool isForce);

  QuestID m_questID;                    // Inferred role: quest; original member name unknown.
  bool unknown14;                       // Inferred role: force; original member name unknown.
  GfMenuCallContext *m_menuCallContext; // Inferred role: context; original member name unknown.
};

static_assert(sizeof(GfPlayComQuestOrderUI) == 0x20, "");

class GfPlayComQuestCompleteUI : public GfPlayCom {
  GF_PLAY_COM("QuestCompleteUI")

public:
  GfPlayComQuestCompleteUI(QuestID quest, QuestID child, QSTATE state);
  ~GfPlayComQuestCompleteUI() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComQuestCompleteUI *create(QuestID quest, QuestID child, QSTATE state);

  QuestID unknown10;                    // Inferred role: quest; original member name unknown.
  QuestID unknown14;                    // Inferred role: child quest; original member name unknown.
  QSTATE unknown18;                     // Inferred role: state; original member name unknown.
  GfMenuCallContext *m_menuCallContext; // Inferred role: context; original member name unknown.

  static int s_active;
};

static_assert(sizeof(GfPlayComQuestCompleteUI) == 0x28, "");

class GfPlayComGimmickTaskComplete : public GfPlayCom {
  GF_PLAY_COM("GimmickTaskComplete")

public:
  GfPlayComGimmickTaskComplete(gmk::GmkType gmkType, u32 gimmick, f32 time);
  void start() override {}
  void end() override {}
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComGimmickTaskComplete *create(gmk::GmkType gmkType, u32 gimmick, f32 time);

  gmk::GmkType unknown10; // Inferred role: gmk type; original member name unknown.
  u32 unknown14;          // Inferred role: gimmick; original member name unknown.
  f32 unknown18;          // Inferred role: time; original member name unknown.
};

static_assert(sizeof(GfPlayComGimmickTaskComplete) == 0x20, "");

class GfPlayComReturnTitle : public GfPlayCom, public mm::mtl::PtrSingleton<GfPlayComReturnTitle> {
  GF_PLAY_COM("PlayComReturnTitle")

public:
  GfPlayComReturnTitle(const ParamReturnTitle &param) : GfPlayCom(PCOMTYPE_UNKNOWN_36, false), m_paramReturnTitle(param), unknown1c(0) {}
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComReturnTitle *create(const ParamReturnTitle &param);

  ParamReturnTitle m_paramReturnTitle; // Inferred role: param; original member name unknown.
  int unknown1c;                       // Inferred role: wait frames; original member name unknown. Signed: update uses b.lt at 0x7100383d94.
};

static_assert(offsetof(GfPlayComReturnTitle, m_paramReturnTitle) == 0x18, "");
static_assert(offsetof(GfPlayComReturnTitle, unknown1c) == 0x1c, "");
static_assert(sizeof(GfPlayComReturnTitle) == 0x20, "");

class GfPlayComBattleStart : public GfPlayCom, public mm::mtl::PtrSingleton<GfPlayComBattleStart> {
  GF_PLAY_COM("PlayComBattleStart")

public:
  GfPlayComBattleStart(bool isStart) : GfPlayCom(PCOMTYPE_UNKNOWN_37, false), unknown18(isStart), unknown1c(0.0f), unknown20(0) {}
  void start() override {}
  void end() override {}
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComBattleStart *create(bool isStart);

  bool unknown18; // Inferred role: start; original member name unknown.
  f32 unknown1c;  // Inferred role: wait time; original member name unknown.
  int unknown20;  // Inferred role: state; original member name unknown.
};

static_assert(sizeof(GfPlayComBattleStart) == 0x28, "");

class GfPlayComExecuteSignal : public GfPlayCom {
  GF_PLAY_COM("PlayComExecuteSignal")

public:
  GfPlayComExecuteSignal(bool isStart, GfSequentialPlaySignal *signal);
  void start() override;
  static GfPlayComExecuteSignal *create(bool isStart, GfSequentialPlaySignal *signal);

  bool unknown10;                                 // Inferred role: start; original member name unknown.
  GfSequentialPlaySignal *m_sequentialPlaySignal; // Inferred role: signal; original member name unknown.
};

static_assert(sizeof(GfPlayComExecuteSignal) == 0x20, "");

class GfPlayComChainAttack : public GfPlayCom {
  GF_PLAY_COM("ChainAttack")

public:
  GfPlayComChainAttack();
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComChainAttack *create();

  int unknown10; // Inferred role: state; original member name unknown.
  int unknown14; // Inferred role: wait count; original member name unknown.
};

static_assert(sizeof(GfPlayComChainAttack) == 0x18, "");

class GfPlayComArtsMovie : public GfPlayCom {
  GF_PLAY_COM("ArtsMovie")

public:
  GfPlayComArtsMovie(const char *name);
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComArtsMovie *create(const char *name);

  mm::mtl::FixStr<64> unknown10; // Inferred role: movie name; original member name unknown.
};

static_assert(sizeof(GfPlayComArtsMovie) == 0x58, "");

class GfPlayComResetBlade : public GfPlayCom {
  GF_PLAY_COM("ResetBlade")

public:
  GfPlayComResetBlade(u32 partyId, int blade);
  ~GfPlayComResetBlade() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComResetBlade *create(u32 partyId, int blade);
  static bool isPlaying(u32 partyId);

  u32 unknown10; // Inferred role: change blade request; original member name unknown.
  u32 unknown14; // Inferred role: party id; original member name unknown.
  int unknown18; // Inferred role: blade set; original member name unknown.
  int unknown1c; // Inferred role: wait frames; original member name unknown.
  int unknown20; // Inferred role: step; original member name unknown.

  static mm::mtl::FixedVector<u8, 3> s_execFlag;
};

static_assert(offsetof(GfPlayComResetBlade, unknown10) == 0x10, "");
static_assert(offsetof(GfPlayComResetBlade, unknown14) == 0x14, "");
static_assert(offsetof(GfPlayComResetBlade, unknown18) == 0x18, "");
static_assert(offsetof(GfPlayComResetBlade, unknown1c) == 0x1c, "");
static_assert(offsetof(GfPlayComResetBlade, unknown20) == 0x20, "");
static_assert(sizeof(GfPlayComResetBlade) == 0x28, "");

class GfPlayComMoverSwitch : public GfPlayCom {
  // The game's name has no "PlayCom" prefix (0x710118e5d0).
  GF_PLAY_COM("MoverSwitch")

public:
  GfPlayComMoverSwitch();
  ~GfPlayComMoverSwitch() override;
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComMoverSwitch *create();

  int unknown10; // Inferred role: unknown; original member name unknown.
  int unknown14; // Inferred role: state; original member name unknown.
  u32 unknown18; // Inferred role: unknown; original member name unknown.
};

static_assert(offsetof(GfPlayComMoverSwitch, unknown10) == 0x10, "");
static_assert(offsetof(GfPlayComMoverSwitch, unknown14) == 0x14, "");
static_assert(offsetof(GfPlayComMoverSwitch, unknown18) == 0x18, "");
static_assert(sizeof(GfPlayComMoverSwitch) == 0x20, "");

class GfPlayComHoodHomuraBattou : public GfPlayCom, public mm::mtl::PtrSingleton<GfPlayComHoodHomuraBattou> {
  // The game's name has no "PlayCom" prefix (0x710118e5d8).
  GF_PLAY_COM("HoodHomuraBattou")

public:
  GfPlayComHoodHomuraBattou();
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  static GfPlayComHoodHomuraBattou *create();
};

static_assert(sizeof(GfPlayComHoodHomuraBattou) == 0x18, "");

class GfPlayComMenuObjCommonText : public GfPlayCom {
  GF_PLAY_COM("PlayComMenuObjCommonText")

public:
  void start() override;
  void end() override;
  bool update(const fw::UpdateInfo &info, bool isCancel) override;
  GfPlayComMenuObjCommonText(GfMenuObjCommonText::OpenKizunaParam &param);
  ~GfPlayComMenuObjCommonText() override;
  static GfPlayComMenuObjCommonText *create(GfMenuObjCommonText::OpenKizunaParam &param);

  GfMenuObjCommonText::OpenKizunaParam m_openKizunaParam; // Inferred role: param; original member name unknown.
  GfMenuCallContext *m_menuCallContext;                   // Inferred role: context; original member name unknown.

  static int s_activate;
};

static_assert(sizeof(GfPlayComMenuObjCommonText) == 0x28, "");

} // namespace gf
