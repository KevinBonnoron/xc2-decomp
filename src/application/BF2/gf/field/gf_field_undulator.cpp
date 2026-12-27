#include <math.h>

#include "bdat.h"
#include "framework/reference_frame.h"
#include "fw/fw_coli_check.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/field/gf_field_undulator.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_quat_impl_nx.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/intrusive_ptr.h"

namespace gf {

GfFieldUndulator::GfFieldUndulator(const CreateInfo *info) {
  m_createInfo.unknown00 = 0;
  m_createInfo.unknown04 = 0.0f;
  m_bdatInfo.unknown00 = false;
  m_bdatInfo.unknown01 = false;
  for (int i = 0; i < 5; ++i) {
    m_bdatInfo.unknown04[i] = 0.0f;
  }
  unknown20 = mm::Vec3::unitY;
  unknown30 = mm::Vec3::unitY;
  if (info != nullptr) {
    create(*info);
  }
}

void GfFieldUndulator::BdatInfo::create(int id) {
  u8 *bdat = GfDataBdat::getFP(BDAT_RSC_EN_UND);
  unknown00 = Bdat::getFlagVal(bdat, "Flag", id, "UndX") != 0;
  unknown01 = Bdat::getFlagVal(bdat, "Flag", id, "UndZ") != 0;
  unknown04[0] = static_cast<s8>(Bdat::getValCheck(bdat, "UndMinX", id, 4)) * mm::DEG_TO_RAD;
  unknown04[1] = static_cast<s8>(Bdat::getValCheck(bdat, "UndMaxX", id, 4)) * mm::DEG_TO_RAD;
  unknown04[2] = static_cast<s8>(Bdat::getValCheck(bdat, "UndMinZ", id, 4)) * mm::DEG_TO_RAD;
  unknown04[3] = static_cast<s8>(Bdat::getValCheck(bdat, "UndMaxZ", id, 4)) * mm::DEG_TO_RAD;
  u8 deg = Bdat::getValCheck(bdat, "UndDeg", id, 1);
  unknown04[4] = static_cast<f32>(deg) * 0.0017453292f;
}

void GfFieldUndulator::create(const CreateInfo &info) {
  m_bdatInfo.unknown01 = false;
  m_bdatInfo.unknown00 = false;
  m_createInfo = info;
  u16 paramId = Bdat::getValCheck(GfDataBdat::getFP(BDAT_CHR_EN_ARRANGE), "ParamID", info.unknown00, 2);
  u32 resourceId = static_cast<u16>(Bdat::getValCheck(GfDataBdat::getFP(BDAT_CHR_EN_PARAM), "ResourceID", paramId, 2));
  u8 undulation = Bdat::getValCheck(GfDataBdat::getFP(BDAT_RSC_EN), "Unduration", resourceId, 1);
  m_bdatInfo.create(undulation);
}

void GfFieldUndulator::dispose() {
  m_bdatInfo.unknown00 = false;
  m_bdatInfo.unknown01 = false;
}

void GfFieldUndulator::update(mm::mtl::IntrusivePtr<fw::ReferenceFrame> &frame, bool param2) {
  if (m_bdatInfo.isEnable()) {
    if (!param2) {
      castRay(frame, false);
    }
    apply(frame);
  }
}

void GfFieldUndulator::apply(mm::mtl::IntrusivePtr<fw::ReferenceFrame> &frame) {
  // The game (0x7100340b30) writes the pitch and the roll blocks out twice. A shared helper taking the angle and the two limits gives 212 instructions against the game's 214
  // (the clamp compare comes out swapped at +0x98, 0x7100340bc8); three ways of writing the clamp tried.
  fw::Transform &world = frame->unknown003();
  f32 pitch;
  if (!m_bdatInfo.unknown00) {
    pitch = atan2f(unknown30.z, unknown30.y);
  } else {
    f32 angle = atan2f(unknown20.z, unknown20.y);
    if (fabsf(angle) < m_bdatInfo.unknown04[0]) {
      pitch = 0.0f;
    } else {
      pitch = angle;
      if (m_bdatInfo.unknown04[1] < fabsf(angle)) {
        pitch = angle > 0.0f ? m_bdatInfo.unknown04[1] : -m_bdatInfo.unknown04[1];
      }
    }
  }
  f32 roll;
  if (!m_bdatInfo.unknown01) {
    roll = atan2f(-unknown30.x, unknown30.y);
  } else {
    f32 angle = atan2f(-unknown20.x, unknown20.y);
    if (fabsf(angle) < m_bdatInfo.unknown04[2]) {
      roll = 0.0f;
    } else {
      roll = angle;
      if (m_bdatInfo.unknown04[3] < fabsf(angle)) {
        roll = angle > 0.0f ? m_bdatInfo.unknown04[3] : -m_bdatInfo.unknown04[3];
      }
    }
  }
  mm::Quat rotation;
  mm::unknown005(rotation, mm::Vec3(pitch, 0.0f, roll));
  world.unknown10 = mm::Quat::mul(rotation, world.unknown10);
}

// Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol. Role: turns the ground
// normal back to the largest angle from the up vector. User: gf::GfFieldUndulator::castRay (0x7100340258). Tried without it, all 543 of 543 instructions with 16 to 35 register rows: the statements in
// the body, in a bare block, the quaternion stores y first, a Quat constructor, a helper for the four components only; a helper taking the largest angle by value gives 542.
static inline void limitNormalTilt(mm::Vec3 &normal, const mm::Vec3 &up, f32 angle, const GfFieldUndulator::BdatInfo &info) {
  if (info.unknown04[4] < fabsf(angle)) {
    mm::Vec3 axis;
    axis.unknown004(up, normal);
    if (!axis.unknown003()) {
      axis.unknown001();
      f32 limit = angle > 0.0f ? info.unknown04[4] : -info.unknown04[4];
      axis.unknown001();
      mm::Quat rotation;
      f32 half = limit * 0.5f;
      f32 sine = sinf(half);
      f32 cosine = cosf(half);
      rotation.x = axis.x * sine;
      rotation.y = axis.y * sine;
      rotation.z = axis.z * sine;
      rotation.w = cosine;
      normal = rotation.rotate(up);
    }
  }
}

void GfFieldUndulator::castRay(mm::mtl::IntrusivePtr<fw::ReferenceFrame> &frame, bool param2) {
  unknown20 = mm::Vec3::unitY;
  unknown30 = mm::Vec3::unitY;
  if (m_bdatInfo.isEnable()) {
    if (!m_bdatInfo.unknown00 && !m_bdatInfo.unknown01) {
      return;
    }
    const fw::Transform &world = frame->unknown40;
    mm::Vec3 up = world.unknown10.rotate(mm::Vec3::unitY);
    mm::Vec3 start = world.unknown00 + up;
    fw::TColiCheckResult<256> result;
    result.clear();
    fw::ColiCheckConfig config;
    config.unknown14 = true;
    config.unknown10 = 2;
    config.unknown04 = 0x80000020;
    config.unknown00 = fw::ColiCheckConfig::FLAG_UNKNOWN_0;
    config.unknown08 = m_createInfo.unknown04;
    mm::Vec3 end = start - (up + up);
    fw::ColiCheck::testLineChara(result, start, end, config);
    if (!result.isHit) {
      return;
    }
    mm::Vec3 normal = mm::Vec3::unitY;
    f32 angle = 0.0f;
    f32 nearest = 1.0e12f;
    u32 count = result.getCount();
    for (u32 i = 0; i < count; i++) {
      const mm::Vec3 &hitNormal = result.getNormal(i);
      f32 hitAngle = mm::acos(up.unknown005(hitNormal));
      if (hitAngle >= 1.5707964f) {
        continue;
      }
      const mm::Vec3 &position = result.getPosition(i);
      mm::Vec3 diff = start - position;
      f32 distance = diff.unknown005(diff);
      if (nearest < distance) {
        continue;
      }
      normal = hitNormal;
      nearest = distance;
      angle = hitAngle;
    }
    if (param2) {
      limitNormalTilt(normal, up, angle, m_bdatInfo);
    }
    mm::Quat inverse = mm::Quat::unknown002(world.unknown10);
    unknown20 = inverse.rotate(normal);
    unknown30 = inverse.rotate(mm::Vec3::unitY);
  }
}

} // namespace gf
