#include "battle/shake_camera_manager.h"

#include <math.h>

#include "battle/misc_battle.h"
#include "fw/fw_update_info.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"

namespace btl {

constexpr f32 PI = 3.14159265f;

ShakeCameraManager::ShakeCameraManager() : unknownb0(false) {}

ShakeCameraManager::~ShakeCameraManager() { DeleteAllData(); }

void ShakeCameraManager::DeleteAllData() {
  for (ShakeCameraElement *element : unknown08) {
    delete element;
  }
  unknown08.clear();
}

void ShakeCameraManager::RegisterData(ShakeCameraElement *element) {
  if (unknown08.size() == unknown08.capacity()) {
    ShakeCameraElement *oldest = *unknown08.begin();
    unknown08.erase(unknown08.begin());
    delete oldest;
  }
  unknown08.push_back(element);
}

void ShakeCameraManager::Update(const fw::UpdateInfo &updateInfo) {
  for (auto it = unknown08.begin(); it != unknown08.end();) {
    ShakeCameraElement *element = *it;
    if (unknownb0) {
      element->StopEternalShake();
    }
    f32 time = updateInfo.unknown001(element->unknown18);
    if (element->Update(time)) {
      it = unknown08.erase(it);
      delete element;
    } else {
      ++it;
    }
  }
  unknownb0 = false;
}

void ShakeCameraManager::ApplyShake(mm::Vec3 &position, mm::Vec3 &target) {
  mm::Vec3 positionShift = mm::Vec3::zero;
  mm::Vec3 targetShift = mm::Vec3::zero;
  for (ShakeCameraElement *element : unknown08) {
    mm::Vec3 elementPositionShift;
    mm::Vec3 elementTargetShift;
    element->CalcShift(position, target, elementPositionShift, elementTargetShift);
    // Each axis adds opposing shifts and otherwise keeps the larger one.
    for (int i = 0; i < mm::Vec3::MAX_NUM; i++) {
      f32 shift = elementPositionShift[i];
      if (shift * positionShift[i] < 0.0f) {
        positionShift[i] = shift + positionShift[i];
      } else {
        f32 current = fabsf(positionShift[i]);
        if (fabsf(shift) > current) {
          positionShift[i] = shift;
        }
      }
    }
    for (int i = 0; i < mm::Vec3::MAX_NUM; i++) {
      f32 shift = elementTargetShift[i];
      if (shift * targetShift[i] < 0.0f) {
        targetShift[i] = shift + targetShift[i];
      } else {
        f32 current = fabsf(targetShift[i]);
        if (fabsf(shift) > current) {
          targetShift[i] = shift;
        }
      }
    }
  }
  position += positionShift;
  target += targetShift;
}

ShakeCameraElement::ShakeCameraElement() : unknown08(0), unknown10(0.0f), unknown14(0.0f), unknown18(true) {}

ShakeCameraElement::~ShakeCameraElement() {}

bool ShakeCameraElement::ProgressShakeCounter(f32 time) {
  f32 total = unknown14 + time;
  if (total >= unknown10) {
    unknown14 = total - unknown10;
    return true;
  }

  unknown14 = total;
  return false;
}

ShakeCameraElementRandom::ShakeCameraElementRandom() : unknown4c(PHASE_FADE_IN), unknown50(0.0f), unknown54(false), unknown55(false) {
  unknown20 = mm::Vec3::zero;
  unknown30 = mm::Vec3::zero;
}

void ShakeCameraElementRandom::StopEternalShake() {
  if (unknown44 < 0.0f) {
    unknown44 = 0.0f;
  }
}

bool ShakeCameraElementRandom::Update(f32 time) {
  int isProgress = ProgressShakeCounter(time);
  f32 phaseTime = unknown50 + time;
  switch (unknown4c) {
  case PHASE_FADE_IN:
    if (phaseTime < unknown40) {
      break;
    }
    phaseTime -= unknown40;
    unknown4c = PHASE_KEEP;
    // fall through
  case PHASE_KEEP:
    if (unknown44 < 0.0f || phaseTime < unknown44) {
      break;
    }
    if (unknown48 <= 0.0f) {
      return true;
    }
    phaseTime -= unknown44;
    unknown4c = PHASE_FADE_OUT;
    // fall through
  case PHASE_FADE_OUT:
    if (phaseTime >= unknown48) {
      return true;
    }
    break;
  }
  unknown50 = phaseTime;

  isProgress |= !unknown55;
  if (isProgress == 1) {
    f32 power = unknown0c;
    int type = unknown08;
    unknown20 = unknown30;
    mm::Vec3 shift;
    if (unknown54) {
      f32 previous = unknown20.y;
      shift = mm::Vec3::unitY;
      if (previous > 0.0f || (previous == 0.0f && ml::mtRandf1() > 0.5f)) {
        shift.y = -shift.y;
      }
    } else {
      Misc::RandomVector(shift);
    }

    switch (type) {
    case 0:
      shift *= power * (ml::mtRandf1() * 0.25f + 0.75f);
      break;
    case 1: {
      if (!unknown55) {
        unknown20 = mm::Vec3::unitZ;
      }
      f32 angle = ml::mtRandf1() * 0.25f + 0.75f;
      mm::Vec3 direction = mm::Vec3::unitZ;
      Misc::TurnDirectionAngle(direction, shift, power * angle, true);
      shift = direction;
      break;
    }
    case 2:
      break;
    default:
      return true;
    }

    unknown30 = shift;
    unknown55 = true;
  }
  return false;
}

void ShakeCameraElementRandom::CalcShift(const mm::Vec3 &position, const mm::Vec3 &target, mm::Vec3 &positionShift, mm::Vec3 &targetShift) {
  if (!unknown55) {
    positionShift = mm::Vec3::zero;
    targetShift = mm::Vec3::zero;
    return;
  }

  f32 progress = unknown14 / unknown10;
  // Local copies of unknown20 and unknown30. The game spills both copies to
  // the stack; reading the members directly does not match.
  mm::Vec3 previous = unknown20;
  mm::Vec3 next = unknown30;
  f32 rate;
  if (unknown4c == PHASE_FADE_IN) {
    rate = __builtin_fminf(unknown50 / unknown40, 1.0f);
  } else if (unknown4c == PHASE_FADE_OUT) {
    rate = __builtin_fmaxf(1.0f - unknown50 / unknown48, 0.0f);
  } else {
    rate = 1.0f;
  }

  switch (unknown08) {
  case 0: {
    previous *= 1.0f - progress;
    next *= progress;
    mm::Vec3 result = (previous + next) * rate;
    targetShift = result;
    positionShift = result;
    break;
  }
  case 1: {
    positionShift = mm::Vec3::zero;
    // Stays a local: the game calls CalcAngle before it copies previous into
    // direction. Inlining it into the TurnDirectionAngle call does not match.
    f32 angle = progress * Misc::CalcAngle(previous, next, false);
    // A second copy of previous. Turning previous in place does not match.
    mm::Vec3 direction = previous;
    Misc::TurnDirectionAngle(direction, next, angle, true);
    f32 x = position.x - target.x;
    f32 y = position.y - target.y;
    f32 z = position.z - target.z;
    // Written out by hand. The game inlines sqrtf and calls neither
    // Misc::CalcLength nor the Vec3 operator-; both forms do not match.
    f32 length = sqrtf(x * x + y * y + z * z);
    direction *= length;
    mm::Vec3 forward;
    forward.x = target.x - position.x;
    forward.y = target.y - position.y;
    forward.z = target.z - position.z;
    Misc::Normalize(forward);

    mm::Quat rotation;
    mm::unknown005(rotation, mm::Vec3::unitZ, forward);
    targetShift = rotation.rotate(direction) * rate;
    break;
  }
  case 2:
    break;
  default:
    positionShift = mm::Vec3::zero;
    targetShift = mm::Vec3::zero;
    break;
  }
}

ShakeCameraElementAxis::ShakeCameraElementAxis() : unknown20(), unknown30(0), unknown38(0), unknown3c(0), unknown40(false) {}

bool ShakeCameraElementAxis::Update(f32 time) {
  if (!ProgressShakeCounter(time)) {
    return false;
  }

  unknown38++;
  if (unknown38 < unknown30) {
    return false;
  }

  if (unknown3c == 0 && unknown34 > 0) {
    unknown38 = 0;
    unknown3c = 1;
    return false;
  }

  return true;
}

void ShakeCameraElementAxis::CalcShift(const mm::Vec3 &position, const mm::Vec3 &target, mm::Vec3 &positionShift, mm::Vec3 &targetShift) {
  f32 shift = unknown0c;
  f32 period = unknown10;
  f32 time = unknown14;
  f32 angle = time / period * (PI * 2.0f);
  if (!unknown40) {
    angle += PI * 1.5f;
  }
  f32 wave = sinf(angle);
  if (!unknown40) {
    wave = (wave + 1.0f) * 0.5f;
  }
  shift *= wave;
  if (unknown3c == 1) {
    shift *= 1.0f - powf((time + period * unknown38) / (period * unknown34), 0.75f);
  }

  switch (unknown08) {
  case 0: {
    mm::Vec3 vector(shift * unknown20.x, shift * unknown20.y, shift * unknown20.z);
    positionShift = vector;
    targetShift = vector;
    break;
  }
  case 1: {
    positionShift = mm::Vec3::zero;
    mm::Vec3 forward;
    forward.x = target.x - position.x;
    forward.y = target.y - position.y;
    forward.z = target.z - position.z;
    Misc::Normalize(forward);
    mm::Vec3 direction = forward;
    Misc::TurnDirectionAngle(direction, unknown20, shift, true);
    f32 x = position.x - target.x;
    f32 y = position.y - target.y;
    f32 z = position.z - target.z;
    f32 length = sqrtf(x * x + y * y + z * z);
    mm::Vec3 shiftedTarget(length * direction.x, length * direction.y, length * direction.z);
    shiftedTarget += position;
    targetShift.x = shiftedTarget.x - target.x;
    targetShift.y = shiftedTarget.y - target.y;
    targetShift.z = shiftedTarget.z - target.z;
    break;
  }
  case 2:
    break;
  default:
    positionShift = mm::Vec3::zero;
    targetShift = mm::Vec3::zero;
    break;
  }
}

void ShakeCameraElementCameraAxis::SetData(SHAKE_AXIS shakeAxis, int loopCount, int fadeOutLoopCount, bool isBothSides) {
  unknown003(mm::Vec3::zero, loopCount, fadeOutLoopCount, isBothSides);
  this->unknown44 = shakeAxis;
  switch (shakeAxis) {
  case SHAKE_AXIS_LEFT:
  case SHAKE_AXIS_DOWN:
  case SHAKE_AXIS_BACK:
    unknown48 = true;
    break;
  default:
    unknown48 = false;
    break;
  }
}

void ShakeCameraElementCameraAxis::CalcShift(const mm::Vec3 &position, const mm::Vec3 &target, mm::Vec3 &positionShift, mm::Vec3 &targetShift) {
  mm::Vec3 forward;
  forward.x = position.x - target.x;
  forward.y = position.y - target.y;
  forward.z = position.z - target.z;
  Misc::Normalize(forward);
  mm::Vec3 axis;
  if (unknown44 == SHAKE_AXIS_FRONT || unknown44 == SHAKE_AXIS_BACK) {
    axis = forward;
  } else {
    mm::Vec3 right;
    right.unknown004(mm::Vec3::unitY, forward);
    Misc::Normalize(right);
    if (unknown44 == SHAKE_AXIS_RIGHT || unknown44 == SHAKE_AXIS_LEFT) {
      axis = right;
    } else {
      axis.unknown004(forward, right);
    }
  }
  if (unknown48) {
    axis = -axis;
  }
  unknown20 = axis;
  ShakeCameraElementAxis::CalcShift(position, target, positionShift, targetShift);
}

} // namespace btl
