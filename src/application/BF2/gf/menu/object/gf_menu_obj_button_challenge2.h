#pragma once
#include <stddef.h>

#include "gf/menu/gf_menu_object.h"
#include "gf/menu/gf_menu_sequence.h"
#include "mm_math/mm_pnt.h"
#include "mm_mtl/fixed_vector.h"
#include "types.h"
#include "ui/ctrl/ui_ctrl_simple.h"
#include "ui/event/ui_object_listener.h"

namespace gf {

class GfMenuCallContext;

class GfMenuObjButtonChallenge2 : public GfMenuObject {
public:
  // Layout from the open overload with two bool arguments (0x7100420938): its arguments fill the first two members and the constant 0.25 the last one.
  struct OptionParam {
    bool unknown00; // Inferred role: display the button (isDispButton argument of open); original member name unknown.
    bool unknown01; // Inferred role: play the sound (isSound argument of open); original member name unknown.
    bool unknown02; // Role and original member name unknown.
    f32 unknown04;  // Inferred role: constant 0.25 set by open, a time; original member name unknown.
  };

  // Inferred role: one challenge of the open parameter; original name unknown.
  struct unknown002 {
    u8 unknown00;  // Role and original member name unknown.
    u8 unknown01;  // Role and original member name unknown.
    u8 unknown02;  // Role and original member name unknown.
    u16 unknown04; // Role and original member name unknown.
    u16 unknown06; // Role and original member name unknown.
    u8 unknown08;  // Role and original member name unknown.
    u16 unknown0a; // Role and original member name unknown.
    u16 unknown0c; // Role and original member name unknown.
    u16 unknown0e; // Role and original member name unknown.
    u16 unknown10; // Role and original member name unknown.
    u16 unknown12; // Role and original member name unknown.

    // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only
    // the match proves; rename if a sibling build gives a symbol. Role: the ring size under which a challenge with one
    // threshold succeeds. User: pushChallengeButton (0x7100422710). Without it (the ternary or a limit local at the test,
    // one arm per threshold, a pointer or a copy of the challenge, about 30 forms) the limit is a select or the add takes
    // its operands in the other order.
    int getRingLimit(s16 offset) const { return (unknown06 == 0 ? unknown04 : unknown06) + offset; }
  };

  // Inferred role: ring interpolation and its updater; original name unknown.
  struct unknown005 {
    ui::UICtrlSimple<1> unknown00;                          // Role and original member name unknown.
    ui::UICtrlSimpleUpdater<ui::UICtrlSimple<1>> unknown28; // Role and original member name unknown.
  };

  // Inferred role: timing of a V2 challenge; original type name unknown. seqRunningV2 converts the elapsed time at 0x494
  // to the frame at 0x490, which seqWaitMashingV2 increments up to the limit at 0x498. Resetting the three as direct
  // members moves the updater vtable load before the first ring's list node address in the constructor (0x710041ffd4).
  struct unknown013 {
    u32 unknown00; // Inferred role: current frame; original member name unknown.
    f32 unknown04; // Inferred role: elapsed time; original member name unknown.
    u32 unknown08; // Inferred role: frame limit; original member name unknown.
  };

  struct OpenParam {
    OpenParam() : unknown00(0), unknown02(0), unknown04(0), m_optionParam{false, true, false, 0.25f} {}

    u16 unknown00;                                 // Role and original member name unknown.
    u16 unknown02;                                 // Role and original member name unknown.
    u8 unknown04;                                  // Role and original member name unknown.
    mm::mtl::FixedVector<unknown002, 3> unknown08; // Inferred role: challenges; original member name unknown.
    OptionParam m_optionParam;                     // Inferred role: display options; original member name unknown.
  };

  class MainListener : public ui::UIObjectListener {
  public:
    MainListener(GfMenuObjButtonChallenge2 *owner) : unknown0c(0), _10(), m_menuObjButtonChallenge2(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    int unknown0c; // Inferred role: 1 while a challenge is open; original member name unknown.
    u8 _10[0x1c - 0x10];
    GfMenuObjButtonChallenge2 *m_menuObjButtonChallenge2; // Inferred role: owner; original member name unknown.
  };

  class RingListener : public ui::UIObjectListener {
  public:
    RingListener(GfMenuObjButtonChallenge2 *owner) : unknown0c(), _18(), m_menuObjButtonChallenge2(owner) {}
    void reciveEvent(const ui::EventData &event, u32 handle) override;

    // Inferred role: state of the ring; original type name unknown. A sub-object, not direct members: the game reads 0x10 and 0x14 with two 32-bit loads, while clang widens the load of a direct
    // member (aligned to 8 at 0x10) to both (822 instructions against 820); a member of a sub-object of ints is only aligned to 4.
    struct unknown012 {
      int unknown00; // Inferred role: 1 while the ring runs; original member name unknown.
      int unknown04; // Inferred role: 1 while the close animation is pending; original member name unknown.
      int unknown08; // Inferred role: challenge of the ring; original member name unknown.
    };

    unknown012 unknown0c; // Inferred role: state of the ring; original member name unknown.
    u8 _18[0x1c - 0x18];
    GfMenuObjButtonChallenge2 *m_menuObjButtonChallenge2; // Inferred role: owner; original member name unknown.
  };

  GfMenuObjButtonChallenge2(u32 handle);
  ~GfMenuObjButtonChallenge2() override;
  void initialize() override;
  void finalize() override;
  void update() override;
  static void open(GfMenuCallContext *context, const OpenParam &param, unsigned int sequence);
  static bool isValidParam(const OpenParam &param);
  static void open(GfMenuCallContext *context, unsigned int challenge, bool isDispButton, bool isSound);
  static void open(GfMenuCallContext *context, unsigned int challenge, const OptionParam &option);
  static void importOpenParam(OpenParam &param, unsigned int challenge);
  static void openSequence(GfMenuCallContext *context, unsigned int challenge, bool isDispButton, bool isSound);
  static void openSequence(GfMenuCallContext *context, unsigned int challenge, const OptionParam &option);
  static void resume(GfMenuCallContext *context);
  static void close(GfMenuCallContext *context);
  void setup(const OpenParam &param, unsigned int challenge, bool);
  void setupV2(const OpenParam &param);
  bool seqStart();
  bool seqRunningV2();
  bool seqAppearCursor();
  bool seqAppear();
  bool seqMovePush();
  bool seqMoveMashing();
  bool seqCheckSequence();
  bool seqResultStart();
  bool seqWaitRestartV2();
  bool seqWaitMashingV2();
  bool seqResultWait();
  bool seqWaitMashing();
  void pushChallengeButtonV2(u8 button);
  void pushChallengeButton(u8 button);
  bool seqClose();
  bool seqSuccess();
  bool seqFailed();
  void nextChallenge();
  static void dispRelationHUD(bool);
  static void setSpeedFactor(GfMenuCallContext *context, f32 speedFactor);
  u32 getResultPoint() const;
  void stopSeqCtrl();
  bool seqEnd();
  void notifyChallengeResult();
  bool getChallengeMashingWait(u32 &wait);
  void setRingScale(f32 scale);
  void setRingScaleV2(u32 index, f32 scale);
  void updateChallenge();
  bool isSeqCtrlBusy();

  u8 _24[0x28 - 0x24];
  OpenParam m_openParam;                                   // Inferred role: parameter of the running challenge; original member name unknown.
  u32 unknown80;                                           // Inferred role: current challenge; original member name unknown.
  u32 unknown84;                                           // Role and original member name unknown, cleared by the constructor.
  int unknown88;                                           // Role and original member name unknown, cleared by the constructor.
  u32 unknown8c;                                           // Role and original member name unknown, cleared by the constructor.
  int unknown90;                                           // Inferred role: challenge in progress; original member name unknown.
  u32 unknown94;                                           // Inferred role: number of challenges done before the current one; original member name unknown.
  u32 unknown98;                                           // Inferred role: points gained; original member name unknown.
  f32 unknown9c;                                           // Role and original member name unknown, 1.0 at start.
  GfMenuSequence<GfMenuObjButtonChallenge2, 8> unknown0a0; // Inferred role: queued steps; original member name unknown.
  mm::mtl::FixedVector<int, 4> unknown330;                 // Inferred role: running controls; original member name unknown.
  mm::mtl::FixedVector<f32, 1> unknown348;                 // Role and original member name unknown.
  bool unknown358;                                         // Role and original member name unknown, cleared by the constructor.
  bool unknown359;                                         // Inferred role: challenge result notified flag; original member name unknown, cleared by the constructor.
  u16 unknown35a;                                          // Role and original member name unknown, cleared by the constructor.
  u16 unknown35c;                                          // Role and original member name unknown.
  u16 unknown35e;                                          // Role and original member name unknown.
  mm::Pnt<s16> unknown360;                                 // Inferred role: center of the ring; original member name unknown.
  u8 _364[0x368 - 0x364];
  ui::UICtrlSimple<1> unknown368;                          // Role and original member name unknown.
  ui::UICtrlSimpleUpdater<ui::UICtrlSimple<1>> unknown390; // Role and original member name unknown.
  s16 unknown3b0;                                          // Inferred role: minimum ring size; original member name unknown.
  s16 unknown3b2;                                          // Inferred role: maximum ring size; original member name unknown.
  u8 _3b4[0x3b8 - 0x3b4];
  unknown005 unknown3b8[3]; // Inferred role: ring interpolation of each challenge; original member name unknown.
  unknown013 unknown490;    // Inferred role: timing of the V2 challenge; original member name unknown.
  u32 unknown49c;           // Inferred role: mask of completed challenges; original member name unknown.
  bool unknown4a0;          // Inferred role: ready to restart a V2 challenge; original member name unknown.
  u8 _4a1[0x4a8 - 0x4a1];
};

static_assert(offsetof(GfMenuObjButtonChallenge2::OptionParam, unknown04) == 0x4, "");
static_assert(sizeof(GfMenuObjButtonChallenge2::OptionParam) == 0x8, "");
static_assert(sizeof(GfMenuObjButtonChallenge2::unknown002) == 0x14, "");
static_assert(offsetof(GfMenuObjButtonChallenge2::OpenParam, unknown08) == 0x8, "");
static_assert(offsetof(GfMenuObjButtonChallenge2::OpenParam, m_optionParam) == 0x50, "");
static_assert(sizeof(GfMenuObjButtonChallenge2::OpenParam) == 0x58, "");
static_assert(offsetof(GfMenuObjButtonChallenge2::MainListener, m_menuObjButtonChallenge2) == 0x20, "");
static_assert(sizeof(GfMenuObjButtonChallenge2::MainListener) == 0x28, "");
static_assert(offsetof(GfMenuObjButtonChallenge2::RingListener, m_menuObjButtonChallenge2) == 0x20, "");
static_assert(sizeof(GfMenuObjButtonChallenge2::RingListener) == 0x28, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, m_openParam) == 0x28, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown80) == 0x80, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown90) == 0x90, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown94) == 0x94, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown98) == 0x98, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown9c) == 0x9c, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown0a0) == 0xa0, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown330) == 0x330, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown348) == 0x348, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown358) == 0x358, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown360) == 0x360, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown368) == 0x368, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown390) == 0x390, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown3b0) == 0x3b0, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown3b8) == 0x3b8, "");
static_assert(sizeof(GfMenuObjButtonChallenge2::unknown005) == 0x48, "");
static_assert(sizeof(GfMenuObjButtonChallenge2::unknown013) == 0xc, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown490) == 0x490, "");
static_assert(offsetof(GfMenuObjButtonChallenge2, unknown4a0) == 0x4a0, "");
static_assert(sizeof(GfMenuObjButtonChallenge2) == 0x4a8, "");

} // namespace gf
