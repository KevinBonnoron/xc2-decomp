#include "framework/effect/effect_clip.h"

#include <string.h>

#include "anm/anm_asm_listener.h"
#include "anm/anm_res_asm.h"
#include "anm/anm_res_clip_data.h"
#include "anm/anm_res_state_data.h"
#include "framework/memory/framework_memory.h"
#include "mm_math/mm_math.h"

namespace fw {

EffectResData::EffectResData(mm::mtl::IAllocator *allocator) : unknown10(allocator) {}

EffectResData::~EffectResData() {}

EffectResData *EffectResData::createEffectResData(const SetupInfo &info) {
#line 63
  EffectResData *data = new (info.unknown00, 0x10, __FILE__, __LINE__) EffectResData(info.unknown00);
  if (data != nullptr) {
    data->init(info);
    data->addRef();
  }

  return data;
}

void EffectResData::initSub(u32 count, EffectAnnotationTbl *tbl) {
  auto findLastSubstring = [](const char *string, const char *word) {
    const char *result = nullptr;
    const char *found = strstr(string, word);
    while (found != nullptr) {
      result = found;
      if (*found == '\0') {
        break;
      }
      found = strstr(found + 1, word);
    }
    return result;
  };
  EffectAnnotationData data;
  for (u32 i = 0; i != count; i++) {
    data.unknown00 = tbl[i].unknown00;
    data.unknown24 = tbl[i].unknown100;
    data.unknown28 = tbl[i].unknown40;
    data.unknown4c.unknown00 = tbl[i].unknown104;
    data.unknown4c.unknown04 = tbl[i].unknownf8;
    data.unknown54 = tbl[i].unknown80;
    data.unknown78 = tbl[i].unknownc0;
    data.unknownd0 = mm::Vec3(tbl[i].unknowndc.x, tbl[i].unknowndc.y, tbl[i].unknowndc.z);
    data.unknowne0 = tbl[i].unknowne8;
    data.unknowne0 *= mm::DEG_TO_RAD;
    data.unknownf0.unknown09 = tbl[i].unknownbd;
    data.unknownf0.unknown0a = tbl[i].unknownbe;
    data.unknownf0.unknown0b = tbl[i].unknownbf;
    data.unknownf0.unknown05 = tbl[i].unknownf7;
    data.unknownf0.unknown04 = tbl[i].unknownf6;
    data.unknownf0.unknown06 = tbl[i].unknown114;
    data.unknownc0.unknown04 = tbl[i].unknown108;
    data.unknownf0.unknown07 = tbl[i].unknown115;
    data.unknownf0.unknown10 = tbl[i].unknown10c;
    data.unknownf0.unknown00 = tbl[i].unknown116;
    data.unknownf0.unknown24 = tbl[i].unknown110;
    data.unknownf0.unknown08 = tbl[i].unknown117;
    data.unknownf0.unknown18 = tbl[i].unknownfc;
    data.unknownf0.unknown1a = tbl[i].unknownf4;
    if (!data.unknown00.empty() && data.unknown28.empty()) {
      data.unknown28 = data.unknown00;
    }
    if (findLastSubstring(data.unknown00.c_str(), "_00") != nullptr || findLastSubstring(data.unknown00.c_str(), "_01") != nullptr || findLastSubstring(data.unknown00.c_str(), "_02") != nullptr) {
      data.unknown9c = data.unknown00;
      data.unknown9c.resize(data.unknown9c.length() - 3);
    } else {
      data.unknown9c = "";
    }
    auto setType = [&](const char *name, int type) {
      if (!strstr(data.unknown00.c_str(), name))
        return false;
      data.unknownf0.unknown14 = type;
      return true;
    };
    if (!setType("<SETUP>", 0) && !setType("<COMBAT>", 2) && !setType("<WPN_CHANGE>", 3) && !setType("<FOOTSTEP>", 4) && !setType("<PROG_HIT>", 8) && !setType("<PROG_BUFF>", 9)) {
      if (!data.unknown00.empty() && data.unknown4c.unknown00 == -1.0f) {
        data.unknownf0.unknown14 = 5;
      } else if (strstr(data.unknown28.c_str(), "<END>") != nullptr) {
        data.unknownf0.unknown14 = 7;
        data.unknown28 = data.unknown00;
      } else {
        data.unknownf0.unknown14 = 6;
      }
    }
    unknown10.push_back(data);
  }
}

void EffectResData::init(const SetupInfo &info) {
  u32 count = 0;
  for (u32 i = 0; i < info.unknown08.size(); i++) {
    u32 size = info.unknown08[i].unknown08 / sizeof(EffectAnnotationTbl);
    count += info.unknown08[i].unknown00 != nullptr ? size : 0;
  }
  unknown10.reserve(count, 16);
  for (u32 i = 0; i < info.unknown08.size(); i++) {
    u32 size = info.unknown08[i].unknown08 / sizeof(EffectAnnotationTbl);
    if (info.unknown08[i].unknown00 != nullptr) {
      initSub(size, info.unknown08[i].unknown00);
    }
  }
}

void EffectResData::term() { unknown10.clear(); }

// Inferred helper: playback length in frames of the last clip of a state, 3000 when the state is unknown; original name unknown.
static f32 unknown001(anm::ResASM *resAsm, const char *name) {
  const anm::ResStateData *state = resAsm->findResStateData(name);
  f32 frames = 3000.0f;
  if (state != nullptr && state->unknown08.size() != 0) {
    for (u32 i = 0; i < state->unknown08.size(); i++) {
      frames = state->unknown08[i].unknown14 * 30.0f;
    }
  }
  return frames;
}

// Ruling 8: the start frame block (clamp, the two flag bytes, setFrameAnnotation) is written out in cases 1, 6 and 7, and cases 6 and 7 share the end frame block too (case 7 adds the leave
// annotation). A helper for the start block gives 319 instructions with 6 differing rows, one for the whole body of cases 6 and 7 gives 319 with 12 rows: the clamp compares come out as
// `frame > limit` (fcmp operand order and b.le against b.pl) when the limit is an argument.
void EffectResData::registerAsmAnnotation(anm::ResASM *resAsm, u32 type, const char *name) {
  for (EffectAnnotationData *it = unknown10.begin(); it != unknown10.end(); ++it) {
    anm::AsmAnnotetion annotation;
    annotation.unknown00 = name;
    annotation.unknown08 = 3;
    annotation.unknown10_ptr = it;
    f32 start = unknown001(resAsm, it->unknown00.c_str());
    f32 startRound = start > 0.0f ? 0.5f : -0.5f;
    f32 end = unknown001(resAsm, it->unknown28.c_str());
    f32 endRound = end > 0.0f ? 0.5f : -0.5f;
    f32 startLimit = static_cast<f32>(static_cast<s32>(start + startRound)) - 0.1f;
    f32 endLimit = static_cast<f32>(static_cast<s32>(end + endRound)) - 0.1f;
    switch (it->unknownf0.unknown14) {
    case 1: {
      f32 frame = it->unknown24;
      if (frame == -1.0f) {
        resAsm->setEnterAnnotation(type, it->unknown00.c_str(), annotation);
      } else {
        if (startLimit < frame) {
          it->unknown24 = startLimit;
          frame = startLimit;
        }
        it->unknownf0.unknown20 = 1;
        it->unknownf0.unknown21 = 0;
        resAsm->setFrameAnnotation(type, it->unknown00.c_str(), frame, annotation);
      }
      break;
    }
    case 5: {
      resAsm->setEnterAnnotation(type, it->unknown00.c_str(), annotation);
      if (it->unknown9c.length() > 0 && strcmp(it->unknown9c.c_str(), it->unknown00.c_str()) != 0) {
        mm::mtl::FixStr<64> buffer;
        buffer.format("%s_%02d", it->unknown9c.c_str(), 0);
        resAsm->setLeaveAnnotation(type, buffer.c_str(), annotation);
        buffer.format("%s_%02d", it->unknown9c.c_str(), 1);
        resAsm->setLeaveAnnotation(type, buffer.c_str(), annotation);
        buffer.format("%s_%02d", it->unknown9c.c_str(), 2);
        resAsm->setLeaveAnnotation(type, buffer.c_str(), annotation);
      } else {
        resAsm->setLeaveAnnotation(type, it->unknown00.c_str(), annotation);
      }
      break;
    }
    case 6: {
      f32 frame = it->unknown24;
      if (startLimit < frame) {
        it->unknown24 = startLimit;
        frame = startLimit;
      }
      it->unknownf0.unknown20 = 1;
      it->unknownf0.unknown21 = 0;
      resAsm->setFrameAnnotation(type, it->unknown00.c_str(), frame, annotation);
      frame = it->unknown4c.unknown00;
      if (endLimit < frame) {
        it->unknown4c.unknown00 = endLimit;
        frame = endLimit;
      }
      it->unknownf0.unknown20 = 0;
      it->unknownf0.unknown21 = 1;
      if (strcmp(it->unknown00.c_str(), it->unknown28.c_str()) != 0 || it->unknown4c.unknown00 > 0.0f) {
        resAsm->setFrameAnnotation(type, it->unknown28.c_str(), frame, annotation);
      } else {
        it->unknownf0.unknown14 = 1;
      }
      break;
    }
    case 7: {
      f32 frame = it->unknown24;
      if (startLimit < frame) {
        it->unknown24 = startLimit;
        frame = startLimit;
      }
      it->unknownf0.unknown20 = 1;
      it->unknownf0.unknown21 = 0;
      resAsm->setFrameAnnotation(type, it->unknown00.c_str(), frame, annotation);
      frame = it->unknown4c.unknown00;
      if (endLimit < frame) {
        it->unknown4c.unknown00 = endLimit;
        frame = endLimit;
      }
      it->unknownf0.unknown20 = 0;
      it->unknownf0.unknown21 = 1;
      if (strcmp(it->unknown00.c_str(), it->unknown28.c_str()) != 0 || it->unknown4c.unknown00 > 0.0f) {
        resAsm->setFrameAnnotation(type, it->unknown28.c_str(), frame, annotation);
      } else {
        it->unknownf0.unknown14 = 1;
      }
      resAsm->setLeaveAnnotation(type, it->unknown00.c_str(), annotation);
      break;
    }
    }
  }

  resAsm->sortAnnotation(type);
}

} // namespace fw
template void mm::mtl::Vector<fw::EffectAnnotationData>::expand(size_t, size_t);
template void mm::mtl::Vector<fw::EffectAnnotationData>::push_back(const fw::EffectAnnotationData &);
