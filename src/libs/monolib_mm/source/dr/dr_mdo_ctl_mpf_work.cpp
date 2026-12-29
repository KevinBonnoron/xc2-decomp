#include "dr/dr_mdo_ctl_mpf_work.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "dr/dr_calc_view_work.h"
#include "dr/dr_man.h"
#include "dr/dr_mdo_ctl_mpf_auto.h" // IWYU pragma: keep
#include "dr/dr_mdo_mpf_man.h"
#include "dr/dr_mpf_work_auto_inf.h"
#include "dr/dr_res_mdo_pnt_alpha.h"
#include "grlib/cglib_vtx_instans.h"
#include "ml/align.h"
#include "ml/rand.h"
#include "mm_math/mm_math.h"
#include "mm_math/mm_quat.h"
#include "mm_math/mm_vec3_na.h"

namespace ml {

void DrMdoCtlMpfWindCalc::init() {
  for (int i = 0; i < 3; i++) {
    unknown00[i] = mm::Vec3(0.0f, i, 0.0f);
    unknown30[i] = mm::Vec3::zero;
  }
  unknown70 = mm::Mat44::identity;
  unknownb0 = mm::Mat44::identity;
  f32 x = (mtRand() % 100) * 0.01f - 0.5f;
  f32 z = (mtRand() % 100) * 0.01f - 0.5f;
  unknown60 = mm::Vec3(x, 0.0f, z);
  if (!unknown60.unknown003()) {
    unknown60.unknown001();
  } else {
    unknown60 = mm::Vec3(0.0f, 0.0f, 1.0f);
  }
}

void DrMdoCtlMpfWindCalc::calcUpdate(f32 unknown1, f32 unknown2, f32 unknown3) {
  f32 step = unknown1 * unknown2;
  f32 force = step;
  // A weak wind at the normal frame rate halves the force on a tip that is nearly at rest.
  if (unknown1 == 1.0f && unknown3 <= 0.3f) {
    bool isStill = unknown30[2].unknown005(unknown30[2]) <= 0.0001f;
    if (isStill) {
      force = step * 0.5f;
    }
  }
  f32 random = (rand() % 500) * 0.002f;
  unknown60 += mm::Vec3(((rand() % 500) * 0.002f - 0.5f) * 0.4f * unknown2, 0.0f, ((rand() % 500) * 0.002f - 0.5f) * 0.4f * unknown2);
  unknown60.unknown001();
  // The game spills y first; of the six orders of these three copies only this one matches.
  mm::Vec3 wind;
  wind.y = unknown60.y;
  wind.x = unknown60.x;
  wind.z = unknown60.z;
  wind *= random * unknown3;

  // The springs between the three joints.
  for (int i = 0; i < 2; i++) {
    mm::Vec3 delta = unknown00[i] - unknown00[i + 1];
    f32 length = delta.unknown007();
    f32 stretch = (length - 1.0f) * 0.4f;
    f32 speed = delta.unknown005(unknown30[i] - unknown30[i + 1]);
    f32 inverse = 0.0001f <= length ? 1.0f / length : 10000.0f;
    f32 damper = inverse * (speed * 0.5f);
    mm::Vec3 direction = delta * inverse;
    f32 spring = -(force * (stretch + damper));
    mm::Vec3 push = direction * spring;
    unknown30[i] += push;
    unknown30[i + 1] -= push;
  }
  // The lower joints are pulled towards their rest position, one unit of height apart.
  for (int i = 1; i < 3; i++) {
    mm::Vec3 delta(unknown00[i].x, i - unknown00[i].y, unknown00[i].z);
    f32 length = delta.unknown007();
    if (length >= 0.0001f) {
      f32 pull = length * 0.13f;
      mm::Vec3 push = delta * (1.0f / length) * (force * pull);
      unknown30[i].x -= push.x;
      unknown30[i].y += push.y;
      unknown30[i].z -= push.z;
    }
  }

  mm::Vec3 windForce = wind * (force * 0.033333335f);
  unknown30[2] += windForce;
  mm::Vec3 flutter(windForce.x * ((rand() % 100 + 100) * 0.005f), windForce.y * ((rand() % 100 + 100) * 0.005f), windForce.z * ((rand() % 100 + 100) * 0.005f));
  unknown30[1] += flutter;
  f32 damping = step * -0.02f + 1.0f;
  for (int i = 1; i < 3; i++) {
    mm::Vec3 &velocity = unknown30[i];
    velocity *= damping;
    if (velocity.x > 0.3f) {
      velocity.x = 0.3f;
    }
    if (velocity.y > 0.3f) {
      velocity.y = 0.3f;
    }
    if (velocity.z > 0.3f) {
      velocity.z = 0.3f;
    }
    if (velocity.x < -0.3f) {
      velocity.x = -0.3f;
    }
    if (velocity.y < -0.3f) {
      velocity.y = -0.3f;
    }
    if (velocity.z < -0.3f) {
      velocity.z = -0.3f;
    }
  }
  for (int i = 1; i < 3; i++) {
    unknown00[i] += unknown30[i] * step;
  }

  mm::Quat rotation;
  mm::Vec3 direction = unknown00[2] - unknown00[0];
  direction.unknown001();
  mm::unknown005(rotation, mm::Vec3::unitY, direction);
  mm::unknown001(unknown70, rotation);

  direction = unknown00[1] - unknown00[0];
  direction.unknown001();
  mm::unknown005(rotation, mm::Vec3::unitY, direction);
  mm::unknown001(unknownb0, rotation);

  unknown00[0] = mm::Vec3::zero;
  unknown30[0] = mm::Vec3::zero;
}

DrMdoCtlMpfWork::DrMdoCtlMpfWork() {}

int DrMdoCtlMpfWork::calcRenderListWork(int count, const MdsMpfObjData *data) {
  int size = count * 0x1d0;
  return size + DrResMdoPntAlphaMan::getWrkSize(0x80);
}

int DrMdoCtlMpfWork::setupRenderListWork(u8 *work, int count, const MdsMpfObjData *data, DrMdoMpfMan *man) {
  m_drMdoMpfMan = man;
  m_mdsMpfObjData = data;
  unknown40 = count;
  unknown08 = work;
  int offset = count * 32 * sizeof(u16) * 2;
  u32 countOffset = 0;
  u32 indexOffset = offset;
  // Each pair of count arrays occupies one 0x80-byte block, followed after all counts by two index blocks per object.
  // Counting the alpha blocks from count + 1 gives the game's w12 induction (0x71007f8c88); two byte offsets swap w11 and w12.
  u32 alphaBlock = count + 1;
  offset += count * 32 * sizeof(u32) * 2;
  m_wkMpfObjSelect = reinterpret_cast<_wkMpfObjSelect *>(work + offset);
  offset += count * sizeof(_wkMpfObjSelect);
  for (int i = 0; i < count; i++) {
    m_wkMpfObjSelect[i].unknown24 = i;
    m_wkMpfObjSelect[i].unknown00 = reinterpret_cast<u16 *>(unknown08 + countOffset);
    countOffset += 32 * sizeof(u16);
    m_wkMpfObjSelect[i].unknown10 = reinterpret_cast<u16 *>(unknown08 + countOffset);
    countOffset += 32 * sizeof(u16);
    m_wkMpfObjSelect[i].unknown08 = reinterpret_cast<u32 *>(unknown08 + indexOffset);
    m_wkMpfObjSelect[i].unknown18 = reinterpret_cast<u32 *>(unknown08 + alphaBlock * 0x80);
    if (data[i].unknown06 < 2) {
      m_wkMpfObjSelect[i].unknown22 = 1;
    } else {
      m_wkMpfObjSelect[i].unknown22 = 2;
    }
    if ((data[i].unknown00 & 2) != 0) {
      m_wkMpfObjSelect[i].unknown22 |= 4;
    }
    m_wkMpfObjSelect[i].m_objChk = 0;
    indexOffset += 2 * 32 * sizeof(u32);
    alphaBlock += 2;
  }
  m_wkMpfObjBuff = reinterpret_cast<_wkMpfObjBuff **>(work + offset);
  offset += count * sizeof(_wkMpfObjBuff *);
  m_wkMpfAlphaObjBuff = reinterpret_cast<_wkMpfAlphaObjBuff **>(work + offset);
  offset += count * sizeof(_wkMpfAlphaObjBuff *);
  return DrResMdoPntAlphaMan::setWrk(unknown28, 0x80, work + offset) + offset;
}

void DrMdoCtlMpfWork::changeMemWork(const MdsMpfObjData *data) { m_mdsMpfObjData = data; }

u32 DrMdoCtlMpfWork::getObjChk(int index) { return m_wkMpfObjSelect[index].m_objChk; }

void DrMdoCtlMpfWork::beginList() {
  u8 *work = static_cast<u8 *>(m_drMdoMpfMan->unknown001(unknown40 * (sizeof(_wkMpfObjBuff) + sizeof(_wkMpfAlphaObjBuff))));
  _wkMpfObjBuff *buffs = reinterpret_cast<_wkMpfObjBuff *>(work);
  _wkMpfAlphaObjBuff *alphaBuffs = reinterpret_cast<_wkMpfAlphaObjBuff *>(work + unknown40 * sizeof(_wkMpfObjBuff));
  const MdsMpfObjData *data = m_mdsMpfObjData;
  for (int i = 0; i < unknown40; i++, data++) {
    m_wkMpfObjBuff[i] = &buffs[i];
    m_wkMpfAlphaObjBuff[i] = &alphaBuffs[i];
    m_wkMpfObjSelect[i].m_wkMpfObjBuff = m_wkMpfObjBuff[i];
    m_wkMpfObjSelect[i].m_wkMpfObjBuff->unknown00 = 0;
    m_wkMpfObjSelect[i].m_wkMpfObjBuff->m_wkMpfObjBuff = nullptr;
    m_wkMpfObjSelect[i].m_wkMpfAlphaObjBuff = m_wkMpfAlphaObjBuff[i];
    m_wkMpfObjSelect[i].m_wkMpfAlphaObjBuff->unknown00 = 0;
    m_wkMpfObjSelect[i].m_wkMpfAlphaObjBuff->m_wkMpfAlphaObjBuff = nullptr;
    m_wkMpfObjSelect[i].unknown22 &= ~8;
    m_wkMpfObjSelect[i].m_objChk = 0;
    if (data->unknown06 == 1 || data->unknown06 == 3) {
      m_wkMpfObjSelect[i].m_wkMpfObjBuff->unknown18.unknown00_1 = &DrMdoCtlMpfWork::auto_fastSet;
      m_wkMpfObjSelect[i].m_wkMpfAlphaObjBuff->unknown20.unknown00_1 = &DrMdoCtlMpfWork::auto_alpha_fastSet;
    } else {
      m_wkMpfObjSelect[i].m_wkMpfObjBuff->unknown18.unknown00 = &DrMdoCtlMpfWork::mpf_fastSet;
      m_wkMpfObjSelect[i].m_wkMpfAlphaObjBuff->unknown20.unknown00 = &DrMdoCtlMpfWork::mpf_alpha_fastSet;
    }
  }
  unknown28->update(DrMan::getIns()->unknown1c8c);
  int size = unknown40 << 7;
  memset(unknown08, 0, size);
}

// 0x71007fa770: tail calls of the model or billboard list of the object (bit 0 of the select flags). `select` and `scale` are the values both calls share; the
// scale (`ldr h0`, 0.01f after the select address) is read before the select flags. Declaring the select before the scale matches (20 instructions), the other order or
// the two buffers as locals do not (about 350 declaration orders compiled).
void DrMdoCtlMpfWork::createAutoList(int index, DrCalcViewWork *view, grlib::CGLibVtxInstans *instans) {
  _wkMpfObjSelect *select = &m_wkMpfObjSelect[index];
  f32 scale = m_mdsMpfObjData[index].unknown02 * 0.01f;
  if (select->unknown22 & 1) {
    createAutoMdlRenderList(select, view, instans, scale, m_wkMpfObjBuff[index], m_wkMpfAlphaObjBuff[index]);
  } else {
    createAutoBillRenderList(select, view, instans, scale, m_wkMpfObjBuff[index], m_wkMpfAlphaObjBuff[index]);
  }
}

// 0x71007fa7c0: same shape as createAutoList.
void DrMdoCtlMpfWork::createPosList(int index, grlib::CGLibVtxInstans *instans) {
  _wkMpfObjSelect *select = &m_wkMpfObjSelect[index];
  f32 scale = m_mdsMpfObjData[index].unknown02 * 0.01f;
  if (select->unknown22 & 1) {
    createPosMdlRenderList(select, instans, scale, m_wkMpfObjBuff[index], m_wkMpfAlphaObjBuff[index]);
  } else {
    createPosBillRenderList(select, instans, scale, m_wkMpfObjBuff[index], m_wkMpfAlphaObjBuff[index]);
  }
}

// Inferred role: size of the instance of a position from its type; original name unknown.
static f32 unknown032(const MdsMpfPosData *pos, f32 step, f32 scale) {
  u32 type = pos->unknown0c.unknown03;
  return step * (type & 0xf) + 1.0f - scale;
}

// Inferred role: fills the model instance of a position, scaled by its size and turned by its angle; original name unknown.
static void unknown031(_wkMpfInsMdlVertex *vertex, const MdsMpfPosData *pos, f32 size) {
  f32 angle = pos->unknown0c.unknown03 * (6.2831855f / 256.0f);
  f32 sine = sinf(angle) * size;
  f32 cosine = cosf(angle) * size;
  // A mm::Vec3 local: GVN then widens x and y to one 64-bit load as in the game; field-wise copies keep 32-bit loads. [1][2] and [1][3] are stored after row 2 (the game's order).
  mm::Vec3 position(pos->unknown00, pos->unknown04, pos->unknown08);
  vertex->unknown00[0][0] = cosine;
  vertex->unknown00[0][1] = 0.0f;
  vertex->unknown00[0][2] = sine;
  vertex->unknown00[0][3] = position.x;
  vertex->unknown00[1][0] = 0.0f;
  vertex->unknown00[1][1] = size;
  vertex->unknown00[2][0] = -sine;
  vertex->unknown00[2][1] = 0.0f;
  vertex->unknown00[2][2] = cosine;
  vertex->unknown00[1][2] = 0.0f;
  vertex->unknown00[1][3] = position.y;
  vertex->unknown00[2][3] = position.z;
  vertex->unknown30 = pos->unknown0c;
}

// Inferred layout: instance of a billboard; original type and member names unknown.
struct unknown1041 {
  f32 unknown00;
  f32 unknown04;
  f32 unknown08;
  unknown737 unknown0c;
  u8 _10[0x18 - 0x10];
};

static_assert(sizeof(unknown1041) == 0x18, "");

// Inferred layout: size of the billboards of a type; original type and member names unknown.
struct unknown1042 {
  f32 unknown00;
  f32 unknown04;
};

// Inferred layout: size and type of a group of billboards; original type and member names unknown.
struct unknown1043 {
  f32 unknown00;
  f32 unknown04;
  s32 unknown08;
};

// Inferred role: fills the billboard instance of a position; original name unknown.
static void unknown1044(unknown1041 *vertex, const MdsMpfPosData *pos) {
  // A mm::Vec3 local, as in unknown031: x and y are then one 64-bit load.
  mm::Vec3 position(pos->unknown00, pos->unknown04, pos->unknown08);
  vertex->unknown00 = position.x;
  vertex->unknown04 = position.y;
  vertex->unknown08 = position.z;
  vertex->unknown0c = pos->unknown0c;
}

// Inferred role: takes the next billboard instance of a type; original name unknown.
static unknown1041 *unknown1045(void *const *vertices, u16 *indices, u32 type) {
  unknown1041 *vertex = static_cast<unknown1041 *>(vertices[type]) + indices[type];
  indices[type]++;
  return vertex;
}

// 0x7100801808, 393 instructions: billboard instances (0x18 bytes) of the positions, in one run or grouped by type (flag 4), with the size of each type in front.
// The two layout loops and the copy loops stay written out, as in the game and createPosMdlRenderList.
void DrMdoCtlMpfWork::createPosBillRenderList(_wkMpfObjSelect *select, grlib::CGLibVtxInstans *instans, f32 scale, _wkMpfObjBuff *buff, _wkMpfAlphaObjBuff *alphaBuff) {
  if (select->m_objChk == 0) {
    return;
  }
  u32 offset = instans->unknown08;
  if ((offset & 0x1f) != 0) {
    offset = unknown991<32>(offset);
    instans->unknown08 = offset;
  }
  void *buffer = instans->getNextInstansBuff();
  u32 headerSize = select->unknown22 & 4 ? 0x180 : 0x100;
  select->unknown2e = (select->unknown22 & 4) | 8;
  select->unknown28 = offset;
  select->unknown2c = headerSize;
  u8 *data = static_cast<u8 *>(buffer) + headerSize;
  u32 dataOffset = offset + headerSize;
  void *posVertex[32];
  u16 posIndex[32];
  void *alphaVertex[32];
  u16 alphaIndex[32];
  bool hasAlpha = false;
  if (scale == 0.0f && !(select->unknown22 & 4)) {
    unknown1042 *sizes = static_cast<unknown1042 *>(buffer);
    sizes->unknown00 = 1.0f;
    sizes->unknown04 = 1.0f;
    select->unknown26 = 1;
    select->unknown08[0] = dataOffset;
    select->unknown18[0] = 0;
    s32 posTotal = 0;
    s32 alphaTotal = 0;
    for (int i = 0; i < 32; i++) {
      posTotal += select->unknown00[i];
      alphaTotal += select->unknown10[i];
    }
    select->unknown00[0] = posTotal;
    posVertex[0] = data;
    size_t posSize = posTotal * sizeof(unknown1041);
    alphaVertex[0] = data + posSize;
    select->unknown10[0] = alphaTotal;
    select->unknown18[0] = posSize + dataOffset;
    instans->unknown08 += headerSize + select->m_objChk * sizeof(unknown1041);
  } else if (select->unknown22 & 4) {
    select->unknown26 = 0;
    f32 step = (scale + scale) * 0.03125f;
    unknown1043 *groups = static_cast<unknown1043 *>(buffer);
    u32 used = 0;
    for (int i = 0; i < 32; i++) {
      posIndex[i] = 0;
      alphaIndex[i] = 0;
      if (select->unknown00[i] != 0 || select->unknown10[i] != 0) {
        posVertex[i] = data + used;
        select->unknown08[select->unknown26] = used + dataOffset;
        select->unknown00[select->unknown26] = select->unknown00[i];
        used += select->unknown00[i] * sizeof(unknown1041);
        alphaVertex[i] = data + used;
        select->unknown18[select->unknown26] = used + dataOffset;
        select->unknown10[select->unknown26] = select->unknown10[i];
        used += select->unknown10[i] * sizeof(unknown1041);
        select->unknown26++;
        groups->unknown04 = step * i - scale + 1.0f;
        groups->unknown00 = (i & 1) == 0 ? -1.0f : 1.0f;
        groups->unknown08 = i * 2;
        groups++;
      }
    }
    instans->unknown08 += headerSize + select->m_objChk * sizeof(unknown1041);
    for (_wkMpfObjBuff *chunk = buff; chunk != nullptr; chunk = chunk->m_wkMpfObjBuff) {
      const void **entry = chunk->unknown08;
      int count = chunk->unknown00;
      for (int i = 0; i < count; i++, entry++) {
        const MdsMpfPosData *pos = static_cast<const MdsMpfPosData *>(*entry);
        unknown1044(unknown1045(posVertex, posIndex, pos->unknown0c.unknown03 & 0xf), pos);
      }
    }
    for (_wkMpfAlphaObjBuff *chunk = alphaBuff; chunk != nullptr; chunk = chunk->m_wkMpfAlphaObjBuff) {
      const void **entry = chunk->unknown08;
      u8 *alpha = chunk->unknown10;
      int count = chunk->unknown00;
      for (int i = 0; i < count; i++, entry++, alpha++) {
        const MdsMpfPosData *pos = static_cast<const MdsMpfPosData *>(*entry);
        unknown1041 *vertex = unknown1045(alphaVertex, alphaIndex, pos->unknown0c.unknown03 & 0xf);
        unknown1044(vertex, pos);
        vertex->unknown0c.unknown03 = *alpha;
        hasAlpha = true;
      }
    }
    if (hasAlpha) {
      select->unknown22 |= 8;
    }
    return;
  } else {
    select->unknown26 = 0;
    f32 step = (scale + scale) * 0.03125f;
    unknown1042 *sizes = static_cast<unknown1042 *>(buffer);
    u32 used = 0;
    for (int i = 0; i < 32; i++) {
      posIndex[i] = 0;
      alphaIndex[i] = 0;
      if (select->unknown00[i] != 0 || select->unknown10[i] != 0) {
        posVertex[i] = data + used;
        select->unknown08[select->unknown26] = used + dataOffset;
        select->unknown00[select->unknown26] = select->unknown00[i];
        used += select->unknown00[i] * sizeof(unknown1041);
        alphaVertex[i] = data + used;
        select->unknown18[select->unknown26] = used + dataOffset;
        select->unknown10[select->unknown26] = select->unknown10[i];
        used += select->unknown10[i] * sizeof(unknown1041);
        select->unknown26++;
        sizes->unknown04 = step * i - scale + 1.0f;
        sizes->unknown00 = (i & 1) == 0 ? -1.0f : 1.0f;
        sizes++;
      }
    }
    instans->unknown08 += headerSize + select->m_objChk * sizeof(unknown1041);
  }
  unknown1041 *vertex = static_cast<unknown1041 *>(posVertex[0]);
  for (_wkMpfObjBuff *chunk = buff; chunk != nullptr; chunk = chunk->m_wkMpfObjBuff) {
    const void **entry = chunk->unknown08;
    int count = chunk->unknown00;
    for (int i = 0; i < count; i++, vertex++) {
      unknown1044(vertex, static_cast<const MdsMpfPosData *>(entry[i]));
    }
  }
  for (_wkMpfAlphaObjBuff *chunk = alphaBuff; chunk != nullptr; chunk = chunk->m_wkMpfAlphaObjBuff) {
    const void **entry = chunk->unknown08;
    u8 *alpha = chunk->unknown10;
    int count = chunk->unknown00;
    for (int i = 0; i < count; i++, vertex++) {
      unknown1044(vertex, static_cast<const MdsMpfPosData *>(entry[i]));
      vertex->unknown0c.unknown03 = alpha[i];
      hasAlpha = true;
    }
  }
  if (hasAlpha) {
    select->unknown22 |= 8;
  }
}

// 0x7100801238, 372 instructions: model instances (0x38 bytes) of the positions, in one run (flag 4 clear) or grouped by type (flag 4 set). The four copy loops stay written out
// (pointer walk in the first mode, per-type arrays in the second), as in the game. Measured: the alpha run of the first mode starts from the array slot, not from a local;
// the chunk count is read once per chunk (`count`), else the per-iteration reload of the u8 stores gives a different loop.
void DrMdoCtlMpfWork::createPosMdlRenderList(_wkMpfObjSelect *select, grlib::CGLibVtxInstans *instans, f32 scale, _wkMpfObjBuff *buff, _wkMpfAlphaObjBuff *alphaBuff) {
  if (select->m_objChk == 0) {
    return;
  }
  u32 offset = instans->unknown08;
  if ((offset & 0x1f) != 0) {
    offset = unknown991<32>(offset);
    instans->unknown08 = offset;
  }
  void *buffer = instans->getNextInstansBuff();
  unknown738 *layout = static_cast<unknown738 *>(buffer);
  u32 *list = layout->unknown00;
  f32 step = (scale + scale) * 0.03125f;
  void *posVertex[32];
  u16 posIndex[32];
  void *alphaVertex[32];
  u16 alphaIndex[32];
  bool hasAlpha = false;
  if ((select->unknown22 & 4) == 0) {
    select->unknown26 = 1;
    select->unknown28 = 0;
    select->unknown2c = 0;
    select->unknown08[0] = offset;
    s32 posTotal = 0;
    s32 alphaTotal = 0;
    for (int i = 0; i < 32; i++) {
      posTotal += select->unknown00[i];
      alphaTotal += select->unknown10[i];
    }
    select->unknown00[0] = posTotal;
    _wkMpfInsMdlVertex *vertex = static_cast<_wkMpfInsMdlVertex *>(buffer);
    posVertex[0] = vertex;
    size_t posSize = posTotal * sizeof(_wkMpfInsMdlVertex);
    alphaVertex[0] = static_cast<u8 *>(buffer) + posSize;
    select->unknown10[0] = alphaTotal;
    select->unknown18[0] = posSize + offset;
    instans->unknown08 += select->m_objChk * sizeof(_wkMpfInsMdlVertex);
    for (_wkMpfObjBuff *chunk = buff; chunk != nullptr; chunk = chunk->m_wkMpfObjBuff) {
      const void **entry = chunk->unknown08;
      int count = chunk->unknown00;
      for (int i = 0; i < count; i++, entry++, vertex++) {
        const MdsMpfPosData *pos = static_cast<const MdsMpfPosData *>(*entry);
        unknown031(vertex, pos, unknown032(pos, step, scale));
      }
    }
    vertex = static_cast<_wkMpfInsMdlVertex *>(alphaVertex[0]);
    for (_wkMpfAlphaObjBuff *chunk = alphaBuff; chunk != nullptr; chunk = chunk->m_wkMpfAlphaObjBuff) {
      const void **entry = chunk->unknown08;
      u8 *alpha = chunk->unknown10;
      int count = chunk->unknown00;
      for (int i = 0; i < count; i++, entry++, alpha++, vertex++) {
        const MdsMpfPosData *pos = static_cast<const MdsMpfPosData *>(*entry);
        unknown031(vertex, pos, unknown032(pos, step, scale));
        vertex->unknown30.unknown03 = *alpha;
        hasAlpha = true;
      }
    }
  } else {
    select->unknown2e = 4;
    select->unknown2c = 0x80;
    select->unknown28 = offset;
    select->unknown26 = 0;
    u32 used = 0;
    u32 dataOffset = offset + 0x80;
    u8 *data = layout->unknown80;
    for (int i = 0; i < 32; i++) {
      posIndex[i] = 0;
      alphaIndex[i] = 0;
      if (select->unknown00[i] != 0 || select->unknown10[i] != 0) {
        posVertex[i] = data + used;
        select->unknown08[select->unknown26] = used + dataOffset;
        select->unknown00[select->unknown26] = select->unknown00[i];
        used += select->unknown00[i] * sizeof(_wkMpfInsMdlVertex);
        alphaVertex[i] = data + used;
        select->unknown18[select->unknown26] = used + dataOffset;
        select->unknown10[select->unknown26] = select->unknown10[i];
        used += select->unknown10[i] * sizeof(_wkMpfInsMdlVertex);
        select->unknown26++;
        *list++ = i * 2;
      }
    }
    instans->unknown08 += select->m_objChk * sizeof(_wkMpfInsMdlVertex) + 0x80;
    for (_wkMpfObjBuff *chunk = buff; chunk != nullptr; chunk = chunk->m_wkMpfObjBuff) {
      const void **entry = chunk->unknown08;
      int count = chunk->unknown00;
      for (int i = 0; i < count; i++, entry++) {
        const MdsMpfPosData *pos = static_cast<const MdsMpfPosData *>(*entry);
        f32 size = unknown032(pos, step, scale);
        u32 type = pos->unknown0c.unknown03 & 0xf;
        unknown031(static_cast<_wkMpfInsMdlVertex *>(posVertex[type]) + posIndex[type]++, pos, size);
      }
    }
    for (_wkMpfAlphaObjBuff *chunk = alphaBuff; chunk != nullptr; chunk = chunk->m_wkMpfAlphaObjBuff) {
      const void **entry = chunk->unknown08;
      u8 *alpha = chunk->unknown10;
      int count = chunk->unknown00;
      for (int i = 0; i < count; i++, entry++, alpha++) {
        const MdsMpfPosData *pos = static_cast<const MdsMpfPosData *>(*entry);
        f32 size = unknown032(pos, step, scale);
        u32 type = pos->unknown0c.unknown03 & 0xf;
        _wkMpfInsMdlVertex *vertex = static_cast<_wkMpfInsMdlVertex *>(alphaVertex[type]) + alphaIndex[type]++;
        unknown031(vertex, pos, size);
        vertex->unknown30.unknown03 = *alpha;
        hasAlpha = true;
      }
    }
  }
  if (hasAlpha) {
    select->unknown22 |= 8;
  }
}

// `inline`: createAutoMdlRenderList matches only with it.
// 0x71008031d8: shortest rotation from Y to the direction (mm::unknown005), then Quat::mul with the rotation about Y of half the angle (unknown001), as a scaled 3x4 matrix with the position.
inline void SetMpfBuffPosData(_wkMpfInsMdlVertex *vertex, f32, f32, f32 scale, f32 posX, f32 posY, f32 posZ, f32 dirX, f32 dirY, f32 dirZ, f32 angle) {
  mm::Quat first;
  mm::unknown005(first, mm::Vec3::unitY, mm::Vec3(dirX, dirY, dirZ));
  mm::Quat second;
  second.unknown001(angle * 0.5f);
  mm::Quat rotation = mm::Quat::mul(first, second);
  mm::Mat44 matrix;
  mm::quatToMatrix(matrix, rotation);
  for (int row = 0; row < 3; row++) {
    for (int column = 0; column < 3; column++) {
      vertex->unknown00[row][column] = matrix.rows[row][column] * scale;
    }
  }
  vertex->unknown00[0][3] = posX;
  vertex->unknown00[1][3] = posY;
  vertex->unknown00[2][3] = posZ;
}

void DrMdoCtlMpfWork::mpf_countSet(_wkMpfObjBuff *buff, const MdsMpfPosData *pos, int index) {
  buff->unknown08[buff->unknown00] = pos;
  if (buff->unknown00++ > 62) {
    buff->unknown18.unknown00 = &DrMdoCtlMpfWork::mpf_changeSet;
  }
}

// 0x71008035b8: the chunk (unknown732, 0x228 bytes) comes from the temporary memory (DrMdoMpfMan::unknown001, inlined). The entries pointer is stored
// first: written after the first entry the address of the entry array has two users and the store becomes a pre-indexed `str x2, [x9, #40]!`
// (measured with the five stores in all 120 orders; only this order gives the game's plain store and the later `add x9, x8, #40`).
void DrMdoCtlMpfWork::mpf_changeSet(_wkMpfObjBuff *buff, const MdsMpfPosData *pos, int index) {
  unknown732 *chunk = static_cast<unknown732 *>(m_drMdoMpfMan->unknown001(sizeof(unknown732)));
  if (chunk != nullptr) {
    chunk->m_wkMpfObjBuff.unknown08 = chunk->unknown28;
    chunk->unknown28[0] = pos;
    chunk->m_wkMpfObjBuff.unknown00 = 1;
    chunk->m_wkMpfObjBuff.unknown18.unknown00 = &DrMdoCtlMpfWork::mpf_countSet;
    chunk->m_wkMpfObjBuff.m_wkMpfObjBuff = nullptr;
    m_wkMpfObjSelect[index].m_wkMpfObjBuff = &chunk->m_wkMpfObjBuff;
    buff->m_wkMpfObjBuff = &chunk->m_wkMpfObjBuff;
  } else {
    m_wkMpfObjSelect[index].m_objChk--;
    buff->unknown00 = 0;
  }
}

void DrMdoCtlMpfWork::auto_countSet(_wkMpfObjBuff *buff, const _MPFWorkAutoInf *work, int index) {
  buff->unknown08[buff->unknown00] = work;
  if (buff->unknown00++ > 62) {
    buff->unknown18.unknown00_1 = &DrMdoCtlMpfWork::auto_changeSet;
  }
}

// 0x710080365c: same as mpf_changeSet with the auto work entry and store function.
void DrMdoCtlMpfWork::auto_changeSet(_wkMpfObjBuff *buff, const _MPFWorkAutoInf *work, int index) {
  unknown732 *chunk = static_cast<unknown732 *>(m_drMdoMpfMan->unknown001(sizeof(unknown732)));
  if (chunk != nullptr) {
    chunk->m_wkMpfObjBuff.unknown08 = chunk->unknown28;
    chunk->unknown28[0] = work;
    chunk->m_wkMpfObjBuff.unknown00 = 1;
    chunk->m_wkMpfObjBuff.unknown18.unknown00_1 = &DrMdoCtlMpfWork::auto_countSet;
    chunk->m_wkMpfObjBuff.m_wkMpfObjBuff = nullptr;
    m_wkMpfObjSelect[index].m_wkMpfObjBuff = &chunk->m_wkMpfObjBuff;
    buff->m_wkMpfObjBuff = &chunk->m_wkMpfObjBuff;
  } else {
    m_wkMpfObjSelect[index].m_objChk--;
    buff->unknown00 = 0;
  }
}

void DrMdoCtlMpfWork::mpf_alpha_countSet(_wkMpfAlphaObjBuff *buff, const MdsMpfPosData *pos, int index, f32 alpha) {
  buff->unknown08[buff->unknown00] = pos;
  buff->unknown10[buff->unknown00] = static_cast<u8>(alpha * 255.0f);
  if (buff->unknown00++ > 14) {
    buff->unknown20.unknown00 = &DrMdoCtlMpfWork::mpf_alpha_changeSet;
  }
}

void DrMdoCtlMpfWork::auto_alpha_countSet(_wkMpfAlphaObjBuff *buff, const _MPFWorkAutoInf *work, int index) {
  buff->unknown08[buff->unknown00] = work;
  if (buff->unknown00++ > 14) {
    buff->unknown20.unknown00_1 = &DrMdoCtlMpfWork::auto_alpha_changeSet;
  }
}

void DrMdoCtlMpfWork::mpf_alpha_changeSet(_wkMpfAlphaObjBuff *buff, const MdsMpfPosData *pos, int index, f32 alpha) {
  unknown734 *chunk = static_cast<unknown734 *>(m_drMdoMpfMan->unknown001(sizeof(unknown734)));
  if (chunk != nullptr) {
    chunk->unknown00.m_wkMpfAlphaObjBuff.unknown08 = chunk->unknown00.unknown30;
    chunk->unknown00.m_wkMpfAlphaObjBuff.unknown10 = chunk->unknownb0;
    chunk->unknown00.m_wkMpfAlphaObjBuff.m_wkMpfAlphaObjBuff = nullptr;
    chunk->unknown00.unknown30[0] = pos;
    chunk->unknownb0[0] = static_cast<u8>(alpha * 255.0f);
    chunk->unknown00.m_wkMpfAlphaObjBuff.unknown00 = 1;
    chunk->unknown00.m_wkMpfAlphaObjBuff.unknown20.unknown00 = &DrMdoCtlMpfWork::mpf_alpha_countSet;
    m_wkMpfObjSelect[index].m_wkMpfAlphaObjBuff = &chunk->unknown00.m_wkMpfAlphaObjBuff;
    buff->m_wkMpfAlphaObjBuff = &chunk->unknown00.m_wkMpfAlphaObjBuff;
  } else {
    m_wkMpfObjSelect[index].m_objChk--;
    buff->unknown00 = 0;
  }
}

void DrMdoCtlMpfWork::auto_alpha_changeSet(_wkMpfAlphaObjBuff *buff, const _MPFWorkAutoInf *work, int index) {
  unknown733 *chunk = static_cast<unknown733 *>(m_drMdoMpfMan->unknown001(sizeof(unknown733)));
  if (chunk != nullptr) {
    chunk->m_wkMpfAlphaObjBuff.unknown08 = chunk->unknown30;
    chunk->m_wkMpfAlphaObjBuff.m_wkMpfAlphaObjBuff = nullptr;
    chunk->unknown30[0] = work;
    chunk->m_wkMpfAlphaObjBuff.unknown00 = 1;
    chunk->m_wkMpfAlphaObjBuff.unknown20.unknown00_1 = &DrMdoCtlMpfWork::auto_alpha_countSet;
    m_wkMpfObjSelect[index].m_wkMpfAlphaObjBuff = &chunk->m_wkMpfAlphaObjBuff;
    buff->m_wkMpfAlphaObjBuff = &chunk->m_wkMpfAlphaObjBuff;
  } else {
    m_wkMpfObjSelect[index].m_objChk--;
    buff->unknown00 = 0;
  }
}

void DrMdoCtlMpfWork::mpf_fastSet(_wkMpfObjBuff *buff, const MdsMpfPosData *pos, int index) {
  const void **list = static_cast<const void **>(m_drMdoMpfMan->unknown001(0x200));
  buff->unknown08 = list;
  if (list != nullptr) {
    list[0] = pos;
    buff->unknown18.unknown00 = &DrMdoCtlMpfWork::mpf_countSet;
    buff->unknown00 = 1;
  } else {
    m_wkMpfObjSelect[index].m_objChk--;
    buff->unknown00 = 0;
  }
}

void DrMdoCtlMpfWork::auto_fastSet(_wkMpfObjBuff *buff, const _MPFWorkAutoInf *work, int index) {
  const void **list = static_cast<const void **>(m_drMdoMpfMan->unknown001(0x200));
  buff->unknown08 = list;
  if (list != nullptr) {
    list[0] = work;
    buff->unknown18.unknown00_1 = &DrMdoCtlMpfWork::auto_countSet;
    buff->unknown00 = 1;
  } else {
    m_wkMpfObjSelect[index].m_objChk--;
    buff->unknown00 = 0;
  }
}

void DrMdoCtlMpfWork::mpf_alpha_fastSet(_wkMpfAlphaObjBuff *buff, const MdsMpfPosData *pos, int index, f32 alpha) {
  unknown735 *chunk = static_cast<unknown735 *>(m_drMdoMpfMan->unknown001(sizeof(unknown735)));
  buff->unknown08 = chunk->unknown00;
  buff->unknown10 = chunk->unknown80;
  if (chunk != nullptr) {
    chunk->unknown00[0] = pos;
    buff->unknown10[0] = static_cast<u8>(alpha * 255.0f);
    buff->unknown00 = 1;
    buff->unknown20.unknown00 = &DrMdoCtlMpfWork::mpf_alpha_countSet;
  } else {
    m_wkMpfObjSelect[index].m_objChk--;
    buff->unknown00 = 0;
  }
}

void DrMdoCtlMpfWork::auto_alpha_fastSet(_wkMpfAlphaObjBuff *buff, const _MPFWorkAutoInf *work, int index) {
  const void **list = static_cast<const void **>(m_drMdoMpfMan->unknown001(0x80));
  buff->unknown08 = list;
  if (list != nullptr) {
    list[0] = work;
    buff->unknown20.unknown00_1 = &DrMdoCtlMpfWork::auto_alpha_countSet;
    buff->unknown00 = 1;
  } else {
    m_wkMpfObjSelect[index].m_objChk--;
    buff->unknown00 = 0;
  }
}

void DrMdoCtlMpfWork::stockObj(int index, const MdsMpfPosData *pos) {
  m_wkMpfObjSelect[index].m_objChk++;
  m_wkMpfObjSelect[index].unknown00[pos->unknown0c.unknown03 & 0xf]++;
  (this->*m_wkMpfObjSelect[index].m_wkMpfObjBuff->unknown18.unknown00)(m_wkMpfObjSelect[index].m_wkMpfObjBuff, pos, index);
}

void DrMdoCtlMpfWork::stockObj(int index, const MdsMpfPosData *pos, f32 alpha) {
  m_wkMpfObjSelect[index].m_objChk++;
  m_wkMpfObjSelect[index].unknown10[pos->unknown0c.unknown03 & 0xf]++;
  (this->*m_wkMpfObjSelect[index].m_wkMpfAlphaObjBuff->unknown20.unknown00)(m_wkMpfObjSelect[index].m_wkMpfAlphaObjBuff, pos, index, alpha);
}

// Inferred role: type of a point of a work list, from the bits of its address; original name unknown.
static u64 unknown1046(const unknown513 *point) {
  u64 address = reinterpret_cast<u64>(point);
  return ((address >> 8) + (address >> 16) + (address >> 24)) & 0xf;
}

// The points of a work list follow its header.
void DrMdoCtlMpfWork::stockPos(int index, const _MPFWorkAutoInf *work) {
  m_wkMpfObjSelect[index].m_objChk += work->unknown00;
  const unknown513 *point = reinterpret_cast<const unknown513 *>(work + 1);
  int count = work->unknown00;
  for (int i = 0; i < count; i++, point++) {
    m_wkMpfObjSelect[index].unknown00[unknown1046(point)]++;
  }
  (this->*m_wkMpfObjSelect[index].m_wkMpfObjBuff->unknown18.unknown00_1)(m_wkMpfObjSelect[index].m_wkMpfObjBuff, work, index);
}

void DrMdoCtlMpfWork::stockAlphaPos(int index, const _MPFWorkAutoInf *work) {
  m_wkMpfObjSelect[index].m_objChk += work->unknown00;
  const unknown513 *point = reinterpret_cast<const unknown513 *>(work + 1);
  int count = work->unknown00;
  for (int i = 0; i < count; i++, point++) {
    m_wkMpfObjSelect[index].unknown10[unknown1046(point)]++;
  }
  (this->*m_wkMpfObjSelect[index].m_wkMpfAlphaObjBuff->unknown20.unknown00_1)(m_wkMpfObjSelect[index].m_wkMpfAlphaObjBuff, work, index);
}

// Inferred layout: instance of an auto billboard; original type and member names unknown.
struct unknown1051 {
  f32 unknown00[3];
  unknown516 unknown0c;
  u8 _10[0x14 - 0x10];
  s8 unknown14[3];
  u8 unknown17;
};

static_assert(sizeof(unknown1051) == 0x18, "");

// Inferred role: fills the billboard instance of a point of an auto work list; original name unknown.
static void unknown1053(unknown1051 *vertex, const unknown513 *point) {
  mm::Vec3 position(point->unknown00.x, point->unknown00.y, point->unknown00.z);
  mm::Vec3 normal(point->unknown10, point->unknown14, point->unknown18);
  vertex->unknown00[0] = position.x;
  vertex->unknown00[1] = position.y;
  vertex->unknown00[2] = position.z;
  vertex->unknown14[0] = static_cast<s32>(normal.x * 127.0f);
  vertex->unknown14[1] = static_cast<s32>(normal.y * 127.0f);
  vertex->unknown14[2] = static_cast<s32>(normal.z * 127.0f);
  vertex->unknown17 = 0;
}

// Inferred role: moves the fade of a point towards its visibility and returns it; original name unknown.
static f32 unknown1052(unknown513 *point, const DrCalcViewWork *view, f32 fadeRadius, f32 range) {
  f32 alpha = point->unknown1c;
  const mm::Vec3 &position = point->unknown00;
  f32 dx = position.x - view->unknown400.x;
  f32 dy = position.y - view->unknown400.y;
  f32 dz = position.z - view->unknown400.z;
  f32 distance = dx * dx + dy * dy + dz * dz;
  f32 fadeStep = DrMan::getIns()->m_glbSpd * 0.1f;
  bool isNear = fadeRadius * fadeRadius < distance && distance < range;
  if (isNear) {
    if (view->unknown9b0 == 0) {
      alpha += fadeStep;
      if (alpha > 1.0f) {
        alpha = 1.0f;
      }
    } else {
      alpha = 1.0f;
    }
    point->unknown1c = alpha;
  } else {
    if (view->unknown9b0 != 0) {
      alpha = 0.0f;
    } else {
      alpha -= fadeStep;
      if (alpha < 0.0f) {
        alpha = 0.0f;
      }
    }
    point->unknown1c = alpha;
  }
  return alpha;
}

void DrMdoCtlMpfWork::createAutoBillRenderList(_wkMpfObjSelect *select, DrCalcViewWork *view, grlib::CGLibVtxInstans *instans, f32 scale, _wkMpfObjBuff *buff, _wkMpfAlphaObjBuff *alphaBuff) {
  if (select->m_objChk == 0) {
    return;
  }
  u32 offset = instans->unknown08;
  if ((offset & 0x1f) != 0) {
    offset = unknown991<32>(offset);
    instans->unknown08 = offset;
  }
  void *buffer = instans->getNextInstansBuff();
  bool grouped = (select->unknown22 & 4) != 0;
  u32 headerSize = grouped ? 0x180 : 0x100;
  select->unknown2e = grouped ? 12 : 8;
  select->unknown28 = offset;
  select->unknown2c = headerSize;
  unknown1051 *data = reinterpret_cast<unknown1051 *>(static_cast<u8 *>(buffer) + headerSize);
  u32 dataOffset = offset + headerSize;
  unknown1051 *posVertex[32];
  s16 posIndex[32];
  unknown1051 *fadeVertex[32];
  s16 fadeSlot[32];
  bool isSingle;
  if (scale == 0.0f && !(select->unknown22 & 4)) {
    select->unknown08[0] = dataOffset;
    s32 posTotal = 0;
    s32 alphaTotal = 0;
    for (int i = 0; i < 32; i++) {
      posTotal += select->unknown00[i];
      alphaTotal += select->unknown10[i];
    }
    posVertex[0] = data;
    select->unknown00[0] = posTotal;
    size_t usedSize = (posTotal + alphaTotal) * sizeof(unknown1051);
    fadeVertex[0] = reinterpret_cast<unknown1051 *>(reinterpret_cast<u8 *>(data) + usedSize);
    select->unknown10[0] = 0;
    select->unknown18[0] = usedSize + dataOffset;
    isSingle = true;
    unknown1042 *sizes = static_cast<unknown1042 *>(buffer);
    sizes->unknown00 = 1.0f;
    sizes->unknown04 = 1.0f;
    select->unknown26 = 1;
  } else {
    select->unknown26 = 0;
    f32 step = (scale + scale) * 0.03125f;
    if (grouped) {
      unknown1043 *groups = static_cast<unknown1043 *>(buffer);
      u32 used = 0;
      for (int i = 0; i < 32; i++) {
        posIndex[i] = 0;
        fadeSlot[i] = 0;
        if (select->unknown00[i] != 0 || select->unknown10[i] != 0) {
          posVertex[i] = reinterpret_cast<unknown1051 *>(reinterpret_cast<u8 *>(data) + used);
          select->unknown08[select->unknown26] = used + dataOffset;
          select->unknown00[select->unknown26] = select->unknown00[i];
          used += (select->unknown00[i] + select->unknown10[i]) * sizeof(unknown1051);
          fadeVertex[i] = reinterpret_cast<unknown1051 *>(reinterpret_cast<u8 *>(data) + used);
          select->unknown18[select->unknown26] = used + dataOffset;
          select->unknown10[select->unknown26] = 0;
          f32 size = (step * i - scale) + 1.0f;
          groups->unknown00 = (i & 1) == 0 ? -1.0f : 1.0f;
          groups->unknown04 = size;
          groups->unknown08 = i * 2;
          groups++;
          fadeSlot[i] = select->unknown26;
          select->unknown26++;
        }
      }
    } else {
      unknown1042 *sizes = static_cast<unknown1042 *>(buffer);
      u32 used = 0;
      for (int i = 0; i < 32; i++) {
        posIndex[i] = 0;
        fadeSlot[i] = 0;
        if (select->unknown00[i] != 0 || select->unknown10[i] != 0) {
          posVertex[i] = reinterpret_cast<unknown1051 *>(reinterpret_cast<u8 *>(data) + used);
          select->unknown08[select->unknown26] = used + dataOffset;
          select->unknown00[select->unknown26] = select->unknown00[i];
          used += (select->unknown00[i] + select->unknown10[i]) * sizeof(unknown1051);
          fadeVertex[i] = reinterpret_cast<unknown1051 *>(reinterpret_cast<u8 *>(data) + used);
          select->unknown18[select->unknown26] = used + dataOffset;
          select->unknown10[select->unknown26] = 0;
          f32 size = (step * i - scale) + 1.0f;
          sizes->unknown00 = (i & 1) == 0 ? -1.0f : 1.0f;
          sizes->unknown04 = size;
          sizes++;
          fadeSlot[i] = select->unknown26;
          select->unknown26++;
        }
      }
    }
    isSingle = false;
  }
  instans->unknown08 += headerSize + unknown991<32>(static_cast<u32>(select->m_objChk * sizeof(unknown1051)));
  f32 fadeRadius = m_mdsMpfObjData[select->unknown24].unknown08 * 2.5f;
  if (isSingle) {
    unknown1051 *solid = posVertex[0];
    for (_wkMpfObjBuff *chunk = buff; chunk != nullptr; chunk = chunk->m_wkMpfObjBuff) {
      s32 count = chunk->unknown00;
      for (int i = 0; i < count; i++) {
        const _MPFWorkAutoInf *work = static_cast<const _MPFWorkAutoInf *>(chunk->unknown08[i]);
        u32 pointCount = work->unknown00;
        if (pointCount != 0) {
          const unknown513 *point = reinterpret_cast<const unknown513 *>(work + 1);
          for (u32 k = 0; k < pointCount; k++, point++, solid++) {
            unknown1053(solid, point);
            solid->unknown0c = point->unknown0d;
          }
        }
      }
    }
    unknown1051 *fade = fadeVertex[0];
    bool hasFade = false;
    for (_wkMpfAlphaObjBuff *chunk = alphaBuff; chunk != nullptr; chunk = chunk->m_wkMpfAlphaObjBuff) {
      s32 count = chunk->unknown00;
      for (int i = 0; i < count; i++) {
        _MPFWorkAutoInf *work = static_cast<_MPFWorkAutoInf *>(const_cast<void *>(chunk->unknown08[i]));
        u32 pointCount = work->unknown00;
        if (pointCount != 0) {
          f32 range = work->unknown10 * work->unknown10;
          unknown513 *point = reinterpret_cast<unknown513 *>(work + 1);
          for (u32 k = 0; k < pointCount; k++, point++) {
            f32 alpha = unknown1052(point, view, fadeRadius, range);
            if (alpha != 0.0f) {
              if (alpha >= 1.0f && work->unknown20 >= 1.0f) {
                unknown1053(solid, point);
                select->unknown00[0]++;
                solid->unknown0c = point->unknown0d;
                solid++;
              } else {
                select->unknown10[0]++;
                select->unknown18[0] -= sizeof(unknown1051);
                unknown1051 *vertex = --fade;
                unknown1053(vertex, point);
                vertex->unknown0c = point->unknown0d;
                hasFade = true;
                vertex->unknown0c.unknown03 = static_cast<s32>(alpha * work->unknown20 * 255.0f);
              }
            }
          }
        }
      }
    }
    if (hasFade) {
      select->unknown22 |= 8;
    }
  } else {
    for (_wkMpfObjBuff *chunk = buff; chunk != nullptr; chunk = chunk->m_wkMpfObjBuff) {
      s32 count = chunk->unknown00;
      for (int i = 0; i < count; i++) {
        const _MPFWorkAutoInf *work = static_cast<const _MPFWorkAutoInf *>(chunk->unknown08[i]);
        u32 pointCount = work->unknown00;
        if (pointCount != 0) {
          const unknown513 *point = reinterpret_cast<const unknown513 *>(work + 1);
          for (u32 k = 0; k < pointCount; k++, point++) {
            size_t type = unknown1046(point);
            unknown1051 *vertex = posVertex[type] + posIndex[type]++;
            unknown1053(vertex, point);
            vertex->unknown0c = point->unknown0d;
          }
        }
      }
    }
    bool hasFade = false;
    for (_wkMpfAlphaObjBuff *chunk = alphaBuff; chunk != nullptr; chunk = chunk->m_wkMpfAlphaObjBuff) {
      s32 count = chunk->unknown00;
      for (int i = 0; i < count; i++) {
        _MPFWorkAutoInf *work = static_cast<_MPFWorkAutoInf *>(const_cast<void *>(chunk->unknown08[i]));
        u32 pointCount = work->unknown00;
        if (pointCount != 0) {
          f32 range = work->unknown10 * work->unknown10;
          unknown513 *point = reinterpret_cast<unknown513 *>(work + 1);
          for (u32 k = 0; k < pointCount; k++, point++) {
            size_t type = unknown1046(point);
            s16 slot = fadeSlot[type];
            f32 alpha = unknown1052(point, view, fadeRadius, range);
            if (alpha != 0.0f) {
              if (alpha >= 1.0f && work->unknown20 >= 1.0f) {
                unknown1051 *vertex = posVertex[type] + posIndex[type];
                posIndex[type]++;
                unknown1053(vertex, point);
                vertex->unknown0c = point->unknown0d;
                select->unknown00[slot]++;
              } else {
                hasFade = true;
                unknown1051 *vertex = --fadeVertex[type];
                unknown1053(vertex, point);
                vertex->unknown0c = point->unknown0d;
                vertex->unknown0c.unknown03 = static_cast<s32>(alpha * work->unknown20 * 255.0f);
                select->unknown18[slot] -= sizeof(unknown1051);
                select->unknown10[slot]++;
              }
            }
          }
        }
      }
    }
    if (hasFade) {
      select->unknown22 |= 8;
    }
  }
}

// Inferred role: type (0 to 15) of a point of an auto work list, taken from the address of the point; original name unknown.
static s32 unknown033(const unknown513 *point) {
  u32 address = reinterpret_cast<size_t>(point);
  return ((address >> 8) + (address >> 16) + (address >> 24)) & 0xf;
}

// Inferred role: angle of a point of an auto work list, taken from the address of the point; original name unknown.
static f32 unknown034(const unknown513 *point) {
  u32 address = reinterpret_cast<size_t>(point);
  return ((address + (address >> 1) + (address >> 2)) & 0xff) * (6.2831855f / 256.0f);
}

void DrMdoCtlMpfWork::createAutoMdlRenderList(_wkMpfObjSelect *select, DrCalcViewWork *view, grlib::CGLibVtxInstans *instans, f32 scale, _wkMpfObjBuff *buff, _wkMpfAlphaObjBuff *alphaBuff) {
  if (select->m_objChk == 0) {
    return;
  }
  u32 offset = instans->unknown08;
  if ((offset & 0x1f) != 0) {
    offset += -offset & 0x1f;
    instans->unknown08 = offset;
  }
  void *buffer = instans->getNextInstansBuff();
  unknown738 *layout = static_cast<unknown738 *>(buffer);
  f32 step = (scale + scale) * 0.03125f;
  _wkMpfInsMdlVertex *posVertex[32];
  u16 posIndex[32];
  _wkMpfInsMdlVertex *fadeVertex[32];
  s16 fadeSlot[32];
  bool isSingle;
  s32 listSize;
  if ((select->unknown22 & 4) == 0) {
    select->unknown26 = 1;
    select->unknown28 = 0;
    select->unknown2c = 0;
    s32 posTotal = 0;
    s32 alphaTotal = 0;
    select->unknown08[0] = offset;
    for (int i = 0; i < 32; i++) {
      posTotal += select->unknown00[i];
      alphaTotal += select->unknown10[i];
    }
    _wkMpfInsMdlVertex *vertex = static_cast<_wkMpfInsMdlVertex *>(buffer);
    posVertex[0] = vertex;
    select->unknown00[0] = posTotal;
    size_t usedSize = (posTotal + alphaTotal) * sizeof(_wkMpfInsMdlVertex);
    fadeVertex[0] = reinterpret_cast<_wkMpfInsMdlVertex *>(static_cast<u8 *>(buffer) + usedSize);
    select->unknown10[0] = 0;
    select->unknown18[0] = usedSize + offset;
    isSingle = true;
    listSize = 0;
    select->unknown26 = 1;
  } else {
    select->unknown2e = 4;
    select->unknown2c = 0x80;
    select->unknown28 = offset;
    select->unknown26 = 0;
    u32 used = 0;
    u32 dataOffset = offset + 0x80;
    u8 *data = layout->unknown80;
    u32 *list = layout->unknown00;
    for (int i = 0; i < 32; i++) {
      posIndex[i] = 0;
      fadeSlot[i] = 0;
      if (select->unknown00[i] != 0 || select->unknown10[i] != 0) {
        posVertex[i] = reinterpret_cast<_wkMpfInsMdlVertex *>(data + used);
        select->unknown08[select->unknown26] = used + dataOffset;
        select->unknown00[select->unknown26] = select->unknown00[i];
        used += (select->unknown00[i] + select->unknown10[i]) * sizeof(_wkMpfInsMdlVertex);
        fadeVertex[i] = reinterpret_cast<_wkMpfInsMdlVertex *>(data + used);
        select->unknown18[select->unknown26] = used + dataOffset;
        select->unknown10[select->unknown26] = 0;
        fadeSlot[i] = select->unknown26;
        select->unknown26++;
        *list++ = i * 2;
      }
    }
    isSingle = false;
    listSize = 0x80;
  }
  instans->unknown08 += listSize + select->m_objChk * sizeof(_wkMpfInsMdlVertex);
  f32 fadeRadius = m_mdsMpfObjData[select->unknown24].unknown08;
  fadeRadius = DrMan::getIns()->unknown1dfc ? fadeRadius * 2.5f : 0.0f;
  bool hasFade = false;
  if (isSingle) {
    _wkMpfInsMdlVertex *solid = posVertex[0];
    for (; buff != nullptr; buff = buff->m_wkMpfObjBuff) {
      s32 count = buff->unknown00;
      for (int i = 0; i < count; i++) {
        const _MPFWorkAutoInf *work = static_cast<const _MPFWorkAutoInf *>(buff->unknown08[i]);
        u32 pointCount = work->unknown00;
        if (pointCount != 0) {
          const unknown513 *point = reinterpret_cast<const unknown513 *>(work + 1);
          for (u32 k = 0; k < pointCount; k++, point++, solid++) {
            f32 size = step * unknown033(point) + 1.0f - scale;
            f32 angle = unknown034(point);
            f32 sine = sinf(angle) * size;
            f32 cosine = cosf(angle) * size;
            SetMpfBuffPosData(solid, cosine, sine, size, point->unknown00.x, point->unknown00.y, point->unknown00.z, point->unknown10, point->unknown14, point->unknown18, angle);
            solid->unknown30_1 = point->unknown0c;
          }
        }
      }
    }
    _wkMpfInsMdlVertex *fade = fadeVertex[0];
    for (; alphaBuff != nullptr; alphaBuff = alphaBuff->m_wkMpfAlphaObjBuff) {
      s32 count = alphaBuff->unknown00;
      for (int i = 0; i < count; i++) {
        _MPFWorkAutoInf *work = static_cast<_MPFWorkAutoInf *>(const_cast<void *>(alphaBuff->unknown08[i]));
        u32 pointCount = work->unknown00;
        if (pointCount != 0) {
          f32 range = work->unknown10 * work->unknown10;
          unknown513 *point = reinterpret_cast<unknown513 *>(work + 1);
          for (u32 k = 0; k < pointCount; k++, point++) {
            f32 size = step * unknown033(point) + 1.0f - scale;
            f32 angle = unknown034(point);
            f32 sine = sinf(angle) * size;
            f32 cosine = cosf(angle) * size;
            f32 alpha = unknown1052(point, view, fadeRadius, range);
            if (alpha != 0.0f) {
              if (alpha >= 1.0f && work->unknown20 >= 1.0f) {
                SetMpfBuffPosData(solid, cosine, sine, size, point->unknown00.x, point->unknown00.y, point->unknown00.z, point->unknown10, point->unknown14, point->unknown18, angle);
                solid->unknown30_1 = point->unknown0c;
                select->unknown00[0]++;
                solid++;
              } else {
                select->unknown10[0]++;
                select->unknown18[0] -= sizeof(_wkMpfInsMdlVertex);
                _wkMpfInsMdlVertex *vertex = --fade;
                SetMpfBuffPosData(vertex, cosine, sine, size, point->unknown00.x, point->unknown00.y, point->unknown00.z, point->unknown10, point->unknown14, point->unknown18, angle);
                vertex->unknown30_1 = (point->unknown0c & 0xffffff) | (static_cast<s32>(alpha * 255.0f * work->unknown20) << 24);
                hasFade = true;
              }
            }
          }
        }
      }
    }
  } else {
    for (; buff != nullptr; buff = buff->m_wkMpfObjBuff) {
      s32 count = buff->unknown00;
      for (int i = 0; i < count; i++) {
        const _MPFWorkAutoInf *work = static_cast<const _MPFWorkAutoInf *>(buff->unknown08[i]);
        u32 pointCount = work->unknown00;
        if (pointCount != 0) {
          const unknown513 *point = reinterpret_cast<const unknown513 *>(work + 1);
          for (u32 k = 0; k < pointCount; k++, point++) {
            s32 type = unknown033(point);
            f32 size = step * type + 1.0f - scale;
            _wkMpfInsMdlVertex *vertex = posVertex[type] + posIndex[type];
            posIndex[type]++;
            f32 angle = unknown034(point);
            f32 sine = sinf(angle) * size;
            f32 cosine = cosf(angle) * size;
            SetMpfBuffPosData(vertex, cosine, sine, size, point->unknown00.x, point->unknown00.y, point->unknown00.z, point->unknown10, point->unknown14, point->unknown18, angle);
            vertex->unknown30_1 = point->unknown0c;
          }
        }
      }
    }
    for (; alphaBuff != nullptr; alphaBuff = alphaBuff->m_wkMpfAlphaObjBuff) {
      s32 count = alphaBuff->unknown00;
      for (int i = 0; i < count; i++) {
        _MPFWorkAutoInf *work = static_cast<_MPFWorkAutoInf *>(const_cast<void *>(alphaBuff->unknown08[i]));
        u32 pointCount = work->unknown00;
        if (pointCount != 0) {
          f32 range = work->unknown10 * work->unknown10;
          unknown513 *point = reinterpret_cast<unknown513 *>(work + 1);
          for (u32 k = 0; k < pointCount; k++, point++) {
            s32 type = unknown033(point);
            s16 slot = fadeSlot[type];
            f32 size = step * type + 1.0f - scale;
            f32 angle = unknown034(point);
            f32 sine = sinf(angle) * size;
            f32 cosine = cosf(angle) * size;
            f32 alpha = unknown1052(point, view, fadeRadius, range);
            if (alpha != 0.0f) {
              if (alpha >= 1.0f && work->unknown20 >= 1.0f) {
                _wkMpfInsMdlVertex *vertex = posVertex[type] + posIndex[type];
                posIndex[type]++;
                SetMpfBuffPosData(vertex, cosine, sine, size, point->unknown00.x, point->unknown00.y, point->unknown00.z, point->unknown10, point->unknown14, point->unknown18, angle);
                vertex->unknown30_1 = point->unknown0c;
                select->unknown00[slot]++;
              } else {
                hasFade = true;
                _wkMpfInsMdlVertex *vertex = --fadeVertex[type];
                SetMpfBuffPosData(vertex, cosine, sine, size, point->unknown00.x, point->unknown00.y, point->unknown00.z, point->unknown10, point->unknown14, point->unknown18, angle);
                vertex->unknown30_1 = (point->unknown0c & 0xffffff) | (static_cast<s32>(alpha * 255.0f * work->unknown20) << 24);
                select->unknown18[slot] -= sizeof(_wkMpfInsMdlVertex);
                select->unknown10[slot]++;
              }
            }
          }
        }
      }
    }
  }
  if (hasFade) {
    select->unknown22 |= 8;
  }
}

} // namespace ml
