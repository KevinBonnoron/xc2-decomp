#pragma once
#include "gf/event/gf_event.h"
#include "gf/field/gf_real_time.h"
#include "mm_mtl/fixstr.h"
#include "mm_mtl/singleton.h"
#include "types.h"

namespace fw {
struct UpdateInfo;
}

namespace gf {

struct GfSetupParam;

constexpr u32 SECONDS_UNKNOWN_60 = 60; // Inferred role: seconds per minute; original name unknown.

enum TIME_RANGE {
  TIME_RANGE_UNKNOWN_0, // Inferred role: time range morning; original name unknown.
  TIME_RANGE_UNKNOWN_1, // Inferred role: time range noontime; original name unknown.
  TIME_RANGE_UNKNOWN_2, // Inferred role: time range afternoon; original name unknown.
  TIME_RANGE_UNKNOWN_3, // Inferred role: time range evening; original name unknown.
  TIME_RANGE_UNKNOWN_4, // Inferred role: time range late night; original name unknown.
  TIME_RANGE_UNKNOWN_5, // Inferred role: time range dawn; original name unknown.
  TIME_RANGE_UNKNOWN_6, // Inferred role: time range daytime; original name unknown.
  TIME_RANGE_UNKNOWN_7, // Inferred role: time range nighttime; original name unknown.
};

struct ElapseTime {
  u32 unknown00_0 : 6;  // Inferred role: second; original member name unknown.
  u32 unknown00_6 : 6;  // Inferred role: minute; original member name unknown.
  u32 unknown01_4 : 20; // Inferred role: hour; original member name unknown.

  // Inferred role: the time as one word, the form stored in item and blade save data; original name unknown.
  u32 unknown002() const { return unknown00_0 | (unknown00_6 << 6) | (unknown01_4 << 12); }
  void getTime(mm::mtl::FixStr<16> &string) const;
};

static_assert(sizeof(ElapseTime) == 4, "");

struct GameTime {
  u32 m_sec : 6;  // Inferred role: second; named after the game accessor gf::GfFieldTime::getSec.
  u32 m_min : 6;  // Inferred role: minute; named after the game accessor gf::GfFieldTime::getMin.
  u32 m_hour : 5; // Inferred role: hour; named after the game accessor gf::GfFieldTime::getHour.
  u32 m_day : 15; // Inferred role: day; named after the game accessor gf::GfFieldTime::getDay.

  GameTime &operator=(GameTime other) {
    m_sec = other.m_sec;
    m_min = other.m_min;
    m_hour = other.m_hour;
    m_day = other.m_day;
    return *this;
  }

  u32 convMin() const;
  u32 convSec() const;
};

static_assert(sizeof(GameTime) == 4, "");

// Inferred role: time range data; original type name unknown.
struct unknown131 {
  u16 unknown00; // Inferred role: start hour; original member name unknown.
  u16 unknown02; // Inferred role: start minute; original member name unknown.
  u16 unknown04; // Inferred role: end hour; original member name unknown.
  u16 unknown06; // Inferred role: end minute; original member name unknown.
};

static_assert(sizeof(unknown131) == 8, "");

class GfFieldTime : public mm::mtl::PtrSingleton<GfFieldTime> {
public:
  enum {
    TIME_STOP_BIT_UNKNOWN_0 = 1 << 0, // Inferred role: time stop bit game; original name unknown.
    TIME_STOP_BIT_UNKNOWN_1 = 1 << 1, // Inferred role: time stop bit field script; original name unknown.
  };

  GfFieldTime(const GfSetupParam &param);
  void initialize(const GfSetupParam &param);
  ~GfFieldTime();
  void clear();
  u32 getTimeRange(u32 hour, u32 minute) const;
  u32 getTimeRangeDN() const;
  void getRealTime(RealTime &realTime) const;
  void setTime(u32 hour, u32 minute);
  const GameTime &getGameTime() const;
  void setupGame();
  void setElapseTime(const ElapseTime &elapseTime);
  void setGameTime(const GameTime &gameTime);
  void setTimeStop(bool isStop);
  void gevReloadBdat(RELOAD_BDAT reload, u32 value);
  static void build(const GfSetupParam &param);
  static void destroy();
  void finalize();
  void update(const fw::UpdateInfo &info);
  void updateElapseTime(const fw::UpdateInfo &info);
  bool isTimeStop() const;
  void saveRealTime();
  s32 diffRealTimeSec(const RealTime &realTime, const RealTime &baseRealTime) const;
  f32 calcGameTime(f32 hour, f32 minute) const;
  void unknown001(u32 hour, u32 minute);
  const char *getTimeRangeName() const;
  u32 getTimeRange() const;
  bool getTimeRangeName(u8 *&bdat, u32 &textId) const;
  void getGameTime(mm::mtl::FixStr<16> &string) const;
  u32 getHour() const;
  u32 getMin() const;
  void getElapseTime(mm::mtl::FixStr<16> &string) const;
  const ElapseTime &getElapseTime() const;
  void nextDay();
  void saveSuspendRealTime();
  void setDay(u32 day);
  void setHour(u32 hour);
  void setMin(u32 minute);
  u32 getTime(u32 &hour, u32 &minute) const;
  u32 getDay() const;
  u32 getSec() const;
  u32 getTime() const;
  void setTimeSpeed(f32 timeSpeed);
  f32 toRealTime(f32 gameTime) const;
  f32 toGameTime(f32 realTime) const;
  const unknown131 *getRangeData(u32 timeRange) const;
  void setTimeRange(u32 timeRange);
  void setTimeRangeBit(u32 timeRangeBits);
  u32 getTimeRangeBits(u32 timeRange) const;
  u32 getTimeRangeBits() const;
  s32 diffRealTimeMin(const RealTime &realTime, const RealTime &baseRealTime) const;
  f32 diffRealTime(const RealTime &realTime, const RealTime &baseRealTime) const;
  void setFieldScriptTimeStop(bool isStop);
  void setDebugStop(bool isStop);
  bool isDebugStop() const;

private:
  bool unknown08;       // Inferred role: initialized; original member name unknown.
  u32 unknown0c;        // Inferred role: time stop bits; original member name unknown.
  ElapseTime unknown10; // Inferred role: base elapse time; original member name unknown.
  ElapseTime m_elapseTime;
  RealTime unknown18; // Inferred role: real time; original member name unknown.
  RealTime unknown20; // Inferred role: elapse start real time; original member name unknown.
  u32 unknown28;      // Inferred role: unused28; original member name unknown.
  GameTime m_gameTime;
  f32 unknown30; // Inferred role: time; original member name unknown.
  f32 unknown34; // Inferred role: prev time; original member name unknown.
  f32 unknown38; // Inferred role: time fraction; original member name unknown.
  f32 m_timeSpeed;
  u32 m_timeRange;
  u32 unknown44; // Inferred role: prev time range; original member name unknown.
  u32 unknown48; // Inferred role: time range dn; original member name unknown.
  u32 unknown4c; // Inferred role: unused4c; original member name unknown.
  bool m_debugStop;
};

static_assert(sizeof(GfFieldTime) == 0x58, "");

ElapseTime operator+(const ElapseTime &elapseTime, const ElapseTime &otherElapseTime);
GameTime operator+(const GameTime &gameTime, const GameTime &otherGameTime);
GameTime operator-(const GameTime &gameTime, const GameTime &otherGameTime);
ElapseTime operator-(const ElapseTime &elapseTime, const ElapseTime &otherElapseTime);

} // namespace gf
