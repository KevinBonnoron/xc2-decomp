#include "battle/misc_battle.h"

#include <float.h>
#include <math.h>

#include "anm/anm_pose.h"
#include "anm/anm_skeleton.h"
#include "battle/character/battle_character.h"
#include "battle/character/character_manager_battle.h"
#include "battle/character/character_parameter_battle.h"
#include "battle/utility_battle.h"
#include "bdat.h"
#include "framework/coli/coli_object.h"
#include "fw/fw_coli_check.h"
#include "fw/fw_model_object.h"
#include "fw/fw_transform.h"
#include "gf/data/gf_bdat_id.h"
#include "gf/data/gf_data_bdat.h"
#include "gf/game/gf_game_party.h"
#include "gf/object/component/gf_com_collider.h"
#include "gf/object/component/model/gf_com_model.h"
#include "gf/object/gf_obj.h"
#include "gf/object/gf_obj_acc.h"
#include "gf/object/gf_obj_handle.h"
#include "gf/object/gf_obj_util.h"
#include "gf/request/gf_req_scom.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_pnt.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3.h"
#include "mm_mtl/unique_ptr.h"
#include "scn/scn_obj_acc.h"

namespace gf {
enum VFPARTS : s32;
}

namespace idcoli {
class IDColiObj;
}

namespace btl {

constexpr f32 NORMALIZE_LENGTH_MIN = 0.000001f;
constexpr int KIZUNA_STAGE_TO_ID = 7;

void Misc::GetCrossDirection(const mm::Vec3 &direction, mm::Vec3 &cross, CROSS_MODE mode) {
  f32 z = direction.z;
  f32 x = direction.x;
  cross.x = mode == CROSS_MODE_LEFT ? -z : z;
  cross.z = mode == CROSS_MODE_LEFT ? x : -x;
  cross.y = 0.0f;
}

void Misc::GetPostureDirection(const mm::Quat &posture, mm::Vec3 &direction) { posture.unknown006(mm::Vec3::unitZ, direction); }

bool Misc::CalcDirection(const mm::Vec3 &from, const mm::Vec3 &to, mm::Vec3 &direction) {
  mm::Vec3 vector;
  vector.x = to.x - from.x;
  vector.y = to.y - from.y;
  vector.z = to.z - from.z;
  if (CalcLength(from, to) <= NORMALIZE_LENGTH_MIN) {
    direction = mm::Vec3::zero;
    return false;
  }

  Normalize(vector);
  direction = vector;
  return true;
}

f32 Misc::CalcAngle(const mm::Vec3 &from, const mm::Vec3 &to, bool isSigned) {
  mm::Vec3 left = from;
  mm::Vec3 right = to;
  if (!(fabsf(sqrtf(left.x * left.x + left.y * left.y + left.z * left.z) - 1.0f) <= NORMALIZE_LENGTH_MIN)) {
    Normalize(left);
  }
  if (!(fabsf(sqrtf(right.x * right.x + right.y * right.y + right.z * right.z) - 1.0f) <= NORMALIZE_LENGTH_MIN)) {
    Normalize(right);
  }
  f32 dot = left.x * right.x + left.y * right.y + left.z * right.z;
  f32 angle = mm::acos(mm::clamp(dot, -1.0f, 1.0f));
  if (isSigned) {
    f32 cross = left.z * right.x - left.x * right.z;
    return cross < 0.0f ? -angle : angle;
  }
  return angle;
}

f32 Misc::CalcRotY(const mm::Vec3 &direction) { return CalcAngle(mm::Vec3::unitZ, direction, true); }

f32 Misc::CalcLookAtAngle(const mm::Vec3 &from, const mm::Vec3 &to, ANGLE_MODE mode) {
  f32 x = to.x - from.x;
  f32 z = to.z - from.z;
  f32 angle;
  if (mode != ANGLE_MODE_UNKNOWN_0) {
    f32 length = sqrtf(x * x + z * z);
    if (length <= NORMALIZE_LENGTH_MIN) {
      return 0.0f;
    }
    x = 1.0f / length;
    z = to.y - from.y;
    angle = atanf(x * z);
  } else {
    f32 ratio;
    if (fabsf(x) > NORMALIZE_LENGTH_MIN) {
      ratio = z / x;
    } else {
      ratio = z * 1000000.0f;
    }
    angle = atanf(ratio);
  }
  if (x < 0.0f && fabsf(x) > NORMALIZE_LENGTH_MIN) {
    if (z < 0.0f) {
      angle += -3.1415927f;
    } else {
      angle += 3.1415927f;
    }
  }
  return angle;
}

void Misc::CalcRotAxis(const mm::Vec3 &direction, mm::Vec3 &axis) {
  mm::Vec3 normalized = direction;
  Normalize(normalized);
  if (normalized.y < 0.95f) {
    axis.unknown004(mm::Vec3(0.0f, 1.0f, 0.0f), normalized);
  } else {
    axis.unknown004(normalized, mm::Vec3(1.0f, 0.0f, 0.0f));
  }
  Normalize(axis);
}

f32 Misc::CalcSlipDirection(const mm::Vec3 &direction, mm::Vec3 &slip, f32 angle) {
  f32 result = CalcAngle(mm::Vec3::unitY, direction, false);
  if (result < angle) {
    return 0.0f;
  }

  f32 length = CalcLengthXZ(direction);
  f32 rate = direction.y / length;
  slip.x = rate * direction.x;
  slip.z = rate * direction.z;
  slip.y = direction.y < 0.0f ? length : -length;
  return result;
}

bool Misc::NormalizeXZ(mm::Vec3 &vector) {
  f32 length = sqrtf(vector.x * vector.x + vector.z * vector.z);
  if (length <= NORMALIZE_LENGTH_MIN) {
    vector = mm::Vec3::unitZ;
    return false;
  }

  f32 scale = 1.0f / length;
  vector.y = 0.0f;
  vector.x = scale * vector.x;
  vector.z = scale * vector.z;
  return true;
}

void Misc::Normalize(mm::Vec3 &vector) {
  f32 length = sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
  if (length > NORMALIZE_LENGTH_MIN) {
    f32 scale = 1.0f / length;
    vector.x = scale * vector.x;
    vector.y = scale * vector.y;
    vector.z = scale * vector.z;
    return;
  }

  if (length == 0.0f) {
    vector = mm::Vec3::unitZ;
    return;
  }

  vector *= 1000000.0f;
  length = sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
  if (length <= NORMALIZE_LENGTH_MIN) {
    vector = mm::Vec3::zero;
    return;
  }

  f32 scale = 1.0f / length;
  vector.x = scale * vector.x;
  vector.y = scale * vector.y;
  vector.z = scale * vector.z;
}

f32 Misc::CalcLength(const mm::Vec3 &from, const mm::Vec3 &to) {
  f32 x = to.x - from.x;
  f32 y = to.y - from.y;
  f32 z = to.z - from.z;
  return sqrtf(x * x + y * y + z * z);
}

bool Misc::CheckHitSegment(gf::GfComCollider *collider, const mm::Vec3 &start, const mm::Vec3 &end, mm::Vec3 *hit) {
  if (collider == nullptr) {
    return false;
  }
  fw::ColiObject *coli = collider->unknown001();
  if (coli == nullptr || coli->m_coliObject == nullptr) {
    return false;
  }
  idcoli::IDColiObj *coliObject = coli->m_coliObject;
  fw::TColiCheckResult<256> result;
  fw::ColiCheckConfig config;
  config.unknown00 = fw::ColiCheckConfig::FLAG_UNKNOWN_1;
  config.unknown10 = 1;
  f32 length = CalcLength(end, start);
  bool isHit;
  if (length > 0.001f) {
    isHit = fw::ColiCheck::testLineColi(result, coliObject, start, end, config);
  } else {
    isHit = fw::ColiCheck::testSphereColi(result, coliObject, start, length * 0.5f, config);
  }
  if (isHit && hit != nullptr) {
    *hit = result.getPosition(0);
    const fw::unknown031 *shape = coli->unknowne8.get();
    if (shape != nullptr && shape->unknown00 != fw::unknown031::TYPE_UNKNOWN_5) {
      gf::GfObj *obj = static_cast<gf::GfObj *>(collider->unknown08);
      gf::GfComModel *model = obj->getComponent<gf::GfComModel>();
      u32 count = model->unknown28->getBoneCount();
      if (count != 0) {
        anm::Pose *pose = model->unknown30;
        gf::GfObjAcc acc(obj);
        const fw::Transform &world = acc.getWorldTransform();
        mm::Vec3 hitPosition = result.getPosition(0);
        u32 step = (count + 24) / 25;
        u32 bone;
        if (step <= 1) {
          bone = 0;
        } else {
          bone = ml::mtRand(step);
        }
        f32 minimum = FLT_MAX;
        mm::Vec3 closest;
        for (; bone < count; bone += step) {
          fw::Transform transform;
          fw::TransformUtil::mul(world, pose->getBoneModelSpace(bone), 1.0f, &transform);
          f32 distance = CalcSquareLength(hitPosition, transform.unknown00);
          if (distance < minimum) {
            minimum = distance;
            closest = transform.unknown00;
          }
        }
        if (minimum != FLT_MAX) {
          mm::Vec3 direction = hitPosition - closest;
          Normalize(direction);
          f32 radius = fmaxf(sqrtf(minimum) * 0.1f, 0.15f);
          *hit = direction * radius;
          *hit += closest;
        }
      }
    }
  }
  return isHit;
}

f32 Misc::CalcSquareLength(const mm::Vec3 &from, const mm::Vec3 &to) {
  f32 x = to.x - from.x;
  f32 y = to.y - from.y;
  f32 z = to.z - from.z;
  return x * x + y * y + z * z;
}

f32 Misc::CalcLengthXZ(const mm::Vec3 &from, const mm::Vec3 &to) {
  f32 x = to.x - from.x;
  f32 z = to.z - from.z;
  return sqrtf(x * x + z * z);
}

f32 Misc::CalcSquareLengthXZ(const mm::Vec3 &from, const mm::Vec3 &to) {
  f32 x = to.x - from.x;
  f32 z = to.z - from.z;
  return x * x + z * z;
}

f32 Misc::CalcLengthXZ(const mm::Vec3 &vector) { return sqrtf(vector.x * vector.x + vector.z * vector.z); }

f32 Misc::CalcSquareLengthXZ(const mm::Vec3 &vector) { return vector.x * vector.x + vector.z * vector.z; }

bool Misc::CalcDirectionXZ(const mm::Vec3 &from, const mm::Vec3 &to, mm::Vec3 &direction) {
  direction.x = to.x - from.x;
  direction.z = to.z - from.z;
  return NormalizeXZ(direction);
}

f32 Misc::InnerProductXZ(const mm::Vec3 &left, const mm::Vec3 &right) { return left.x * right.x + left.z * right.z; }

f32 Misc::CalcOuterProductY(const mm::Vec3 &left, const mm::Vec3 &right) { return left.z * right.x - left.x * right.z; }

void Misc::RandomVector(mm::Vec3 &vector) {
  vector.x = 0.5f - ml::mtRandf1();
  vector.y = 0.5f - ml::mtRandf1();
  vector.z = 0.5f - ml::mtRandf1();
  Normalize(vector);
}

void Misc::RandomVectorXZ(mm::Vec3 &vector) {
  vector.x = 0.5f - ml::mtRandf1();
  vector.z = 0.5f - ml::mtRandf1();
  NormalizeXZ(vector);
}

bool Misc::GetObjectTransform(const gf::GfObj *obj, mm::Vec3 &transform, TRANS_TYPE type) {
  if (obj == nullptr) {
    return false;
  }
  gf::GfObjAcc objectAcc(const_cast<gf::GfObj *>(obj));
  const fw::Transform &world = objectAcc.getWorldTransform();
  if (type == TRANS_TYPE_POSITION) {
    transform = world.unknown00;
  } else if (type == TRANS_TYPE_DIRECTION) {
    world.unknown10.unknown006(mm::Vec3::unitZ, transform);
  } else {
    return false;
  }
  return true;
}

bool Misc::GetObjectTransform(gf::GF_OBJ_HANDLE *handle, mm::Vec3 &transform, TRANS_TYPE type) {
  if (handle == gf::unknown020) {
    return false;
  }

  return GetObjectTransform(gf::GfObjUtil::getObj(handle), transform, type);
}

bool Misc::GetObjectDirection(const gf::GfObj *obj, mm::Vec3 &direction, bool isXZ) {
  if (!GetObjectTransform(obj, direction, TRANS_TYPE_DIRECTION)) {
    return false;
  }

  if (isXZ) {
    NormalizeXZ(direction);
  }

  return true;
}

bool Misc::GetNodePosition(gf::GF_OBJ_HANDLE *handle, const char *node, mm::Vec3 &position) {
  gf::GfObj *obj = gf::GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return false;
  }

  return GetNodePosition(obj, node, position);
}

bool Misc::GetNodePosition(gf::GfObj *obj, const char *node, mm::Vec3 &position) {
  gf::GfObjAcc acc(obj);
  int bone = acc.getBoneIdx(node);
  if (bone < 0) {
    return false;
  }

  fw::Transform transform;
  acc.getBoneTransform(transform, bone);
  position = transform.unknown00;
  return true;
}

int Misc::GetPartyID(const gf::GfObj *obj) {
  if (obj == nullptr) {
    return -1;
  }

  return GetPartyID(obj->unknownf8);
}

int Misc::GetPartyID(gf::GF_OBJ_HANDLE *handle) {
  if (!Utility::IsThirdCharacter(handle)) {
    return gf::GfGameParty::getPartyId(handle);
  }

  for (int i = 0; i < 3; i++) {
    gf::GF_OBJ_HANDLE *driver = gf::GfGameParty::getHandleDriver(i);
    if (driver == gf::unknown020) {
      continue;
    }
    gf::GfObjAcc acc(driver);
    if (acc.getBdatId() == 1) {
      return i;
    }
  }

  return -1;
}

void Misc::GetKizunaMinMax(int stage, int &minimum, int &maximum) {
  int id = CovertKizunaStageToID(stage);
  u8 *bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_KIZUNA);
  minimum = static_cast<u16>(Bdat::getValCheck(bdat, "KizunaMin", id, 2));
  maximum = static_cast<u16>(Bdat::getValCheck(bdat, "KizunaMax", id, 2));
}

int Misc::CovertKizunaStageToID(int stage) { return KIZUNA_STAGE_TO_ID - stage; }

int Misc::GetKizunaStage(int kizuna, f32 *rate) {
  for (int stage = 0; stage < 6; stage++) {
    int minimum;
    int maximum;
    GetKizunaMinMax(stage, minimum, maximum);
    if (minimum <= kizuna && kizuna <= maximum) {
      if (rate != nullptr) {
        if (minimum >= kizuna) {
          *rate = 0.0f;
        } else if (maximum <= kizuna) {
          *rate = 1.0f;
        } else {
          f32 span = static_cast<f32>(maximum - minimum);
          f32 offset = static_cast<f32>(kizuna - minimum);
          *rate = offset / span;
        }
      }
      return stage;
    }
  }
  if (rate != nullptr) {
    *rate = 1.0f;
  }
  return 6;
}

// Inferred role: checks whether point lies on the segment and writes it to cross when non-null; original name unknown.
static bool unknown002(const mm::Pnt<f32> &point, const Misc::SEGMENT_2D &segment, mm::Pnt<f32> *cross) {
  if (Misc::CheckOnSegment2D(point, segment)) {
    if (cross != nullptr) {
      *cross = point;
    }
    return true;
  }
  return false;
}

bool Misc::GetCrossPosition2D(const SEGMENT_2D &first, const SEGMENT_2D &second, mm::Pnt<f32> *cross) {
  mm::Pnt<f32> a0 = first.unknown00;
  mm::Pnt<f32> a1 = first.unknown08;
  mm::Pnt<f32> b0 = second.unknown00;
  mm::Pnt<f32> b1;
  b1.x = second.unknown08.x;
  b1.y = second.unknown08.y;
  f32 ax = a1.x - a0.x;
  f32 by = b1.y - b0.y;
  f32 ay = a1.y - a0.y;
  f32 bx = b1.x - b0.x;
  f32 det = ax * by - ay * bx;
  if (fabsf(det) <= NORMALIZE_LENGTH_MIN) {
    if (unknown002(a0, second, cross)) {
      return true;
    }
    if (unknown002(a1, second, cross)) {
      return true;
    }
    if (unknown002(b0, first, cross)) {
      return true;
    }
    if (unknown002(b1, first, cross)) {
      return true;
    }
    return false;
  }
  f32 invDet = 1.0f / det;
  f32 dx = b0.x - a0.x;
  f32 dy = b0.y - a0.y;
  f32 t = (dx * by - dy * bx) * invDet;
  if (t < 0.0f || 1.0f < t) {
    return false;
  }
  f32 u = (dx * ay - dy * ax) * invDet;
  if (u < 0.0f || 1.0f < u) {
    return false;
  }
  if (cross != nullptr) {
    cross->x = a0.x + ax * t;
    cross->y = a0.y + ay * t;
  }
  return true;
}

bool Misc::CheckOnSegment2D(const mm::Pnt<f32> &point, const Misc::SEGMENT_2D &segment) {
  if (NORMALIZE_LENGTH_MIN < segment.unknown08.x - segment.unknown00.x) {
    f32 rate = (point.x - segment.unknown00.x) / (segment.unknown08.x - segment.unknown00.x);
    if (rate < 0.0f || 1.0f < rate) {
      return false;
    }
  } else {
    if (point.x != segment.unknown00.x) {
      return false;
    }
  }

  if (NORMALIZE_LENGTH_MIN < segment.unknown08.y - segment.unknown00.y) {
    f32 rate = (point.y - segment.unknown00.y) / (segment.unknown08.y - segment.unknown00.y);
    if (rate < 0.0f || 1.0f < rate) {
      return false;
    }
  } else {
    if (point.y != segment.unknown00.y) {
      return false;
    }
  }
  return true;
}

bool Misc::CheckInRange(const mm::Vec3 &position, const mm::Vec3 &target, f32 range, bool isXZ) {
  f32 length = isXZ ? CalcLengthXZ(position, target) : CalcLength(target, position);
  return length <= range;
}

// Inferred role: battle parameter of the character owning the handle, or null; original name unknown.
static const CharacterParameter *unknown001(gf::GF_OBJ_HANDLE *handle) {
  BattleCharacter *character = CharacterManager::get()->GetCharacterConst(handle);
  if (character == nullptr) {
    return nullptr;
  }
  return character->GetCharacterParameterConst(true);
}

bool Misc::CheckInRange(const mm::Vec3 &position, BattleCharacter *character, f32 range, bool isXZ) {
  if (character == nullptr) {
    return false;
  }

  const CharacterParameter *parameter = character->GetCharacterParameterConst(true);
  if (parameter != nullptr) {
    range += parameter->unknown2c;
  }

  return CheckInRange(position, character->unknown10, range, isXZ);
}

bool Misc::CheckInRange(const mm::Vec3 &position, gf::GF_OBJ_HANDLE *handle, f32 range, bool isXZ) {
  if (handle == gf::unknown020) {
    return false;
  }

  gf::GfObj *obj = gf::GfObjUtil::getObj(handle);
  if (obj == nullptr) {
    return false;
  }

  gf::GfObjAcc acc(obj);
  mm::Vec3 objPosition = acc.getWorldTransform().unknown00;

  const CharacterParameter *parameter = unknown001(handle);
  if (parameter != nullptr) {
    range += parameter->unknown2c;
  }

  return CheckInRange(position, objPosition, range, isXZ);
}

bool Misc::GetObjectDirection(gf::GF_OBJ_HANDLE *handle, mm::Vec3 &direction, bool isXZ) {
  if (handle == gf::unknown020) {
    return false;
  }

  bool isFound = GetObjectTransform(gf::GfObjUtil::getObj(handle), direction, TRANS_TYPE_DIRECTION);
  if (isFound && isXZ) {
    NormalizeXZ(direction);
  }

  return isFound;
}

f32 Misc::GetLandHeight(const mm::Vec3 &position, f32 distance, bool isUnder) {
  mm::Vec3 pos = position;
  pos.y += distance;
  mm::Vec3 result;
  if (isUnder) {
    if (!fw::ColiCheck::getSnapPos(result, pos, distance + 15.0f, 3)) {
      return position.y - 3000.0f;
    }
    return result.y;
  }

  u32 mask = 0x80000060;
  f32 range = distance + 5.0f;
  if (fw::ColiCheck::getSnapPos(result, pos, range, mask)) {
    return result.y;
  }
  pos.y -= range;
  if (!fw::ColiCheck::getSnapPos(result, pos, 10.0f, mask)) {
    return position.y - 3000.0f;
  }

  return result.y;
}

bool Misc::IsInWater(const mm::Vec3 &position, f32 depth) {
  mm::Vec3 pos = position;
  pos.y += depth;
  mm::Vec3 result;
  bool found = fw::ColiCheck::getSnapPos(result, pos, depth + 15.0f, 3);
  f32 first = position.y - 3000.0f;
  if (found) {
    first = result.y;
  }
  if (first < position.y || !(first > position.y - 2999.0f)) {
    return false;
  }
  pos = position;
  pos.y += depth;
  f32 range = depth + 5.0f;
  f32 height;
  if (fw::ColiCheck::getSnapPos(result, pos, range, 0x80000060) || (pos.y -= range, fw::ColiCheck::getSnapPos(result, pos, 10.0f, 0x80000060))) {
    height = result.y;
  } else {
    height = position.y - 3000.0f;
  }
  return !(height > position.y - 2999.0f) | (height < position.y) | (height > first);
}

void Misc::SetVolumeFadeRate(gf::GF_OBJ_HANDLE *handle, f32 rate, u32 attribute, int parts) {
  gf::SCOM_OBJ_VFADE::createBattleParts(handle, 0.0f, rate, attribute, static_cast<gf::VFPARTS>(parts >= 0 ? parts : -1));
  gf::GfObjAcc acc(handle);
  if (rate <= 0.0f) {
    acc.setAlphaNormal(0.0f);
  } else {
    gf::GfObjAcc accVisible(handle);
    accVisible.setAlphaNormal(1.0f);
  }
}

f32 Misc::GetVolumeFadeAlphaRate(gf::GF_OBJ_HANDLE *handle) {
  f32 rate = 0.0f;
  gf::GfObj *obj = gf::GfObjUtil::getObj(handle);
  if (obj != nullptr) {
    gf::GfComModel *model = obj->getComponent<gf::GfComModel>();
    if (model != nullptr && model->unknown18 != nullptr) {
      ml::ScnObjAccVolumeFade fade(model->unknown18->getInterface());
      rate = 1.0f - fade.getRatio(0);
    }
  }
  return rate;
}

const char *Misc::GetArtsTypeName(int) { return ""; }

void Misc::TurnDirectionAngle(const mm::Vec3 &from, const mm::Vec3 &to, mm::Vec3 &direction, f32 angle, bool isRadian) {
  mm::Vec3 vector;
  vector.x = to.x - from.x;
  vector.y = to.y - from.y;
  vector.z = to.z - from.z;
  Normalize(vector);
  TurnDirectionAngle(direction, vector, angle, isRadian);
}

f32 Misc::TurnDirectionAngle(mm::Vec3 &direction, const mm::Vec3 &axis, f32 angle, bool isRadian) {
  mm::Vec3 vector = direction;
  f32 dot = vector.x * axis.x + vector.y * axis.y + vector.z * axis.z;
  if (dot >= 1.0f) {
    return 0.0f;
  }

  f32 between = mm::acos(fmaxf(dot, -1.0f));
  if (between <= angle && !isRadian) {
    direction = axis;
    return between;
  }

  mm::Vec3 normal;
  normal.x = vector.y * axis.z - vector.z * axis.y;
  normal.y = vector.z * axis.x - vector.x * axis.z;
  normal.z = vector.x * axis.y - vector.y * axis.x;
  Normalize(normal);

  mm::Vec3 cross;
  cross.x = normal.y * vector.z - normal.z * vector.y;
  cross.y = normal.z * vector.x - normal.x * vector.z;
  cross.z = normal.x * vector.y - normal.y * vector.x;
  f32 projection = mm::clamp(normal.x * vector.x + normal.y * vector.y + normal.z * vector.z, -1.0f, 1.0f);
  f32 cosine = cosf(angle);
  f32 sine = sinf(angle);
  mm::Vec3 parallel = normal * projection;
  direction = parallel + (vector - parallel) * cosine;
  direction += cross * sine;
  return angle;
}

} // namespace btl
