#include "anm/anm_asm_callback_detector.h"

#include <algorithm>

#include "mm/mm_std_base.h"
#include "mm_mtl/vector.h"

namespace anm {

// Inferred comparator: orders a keyframe annotation against a frame; original name unknown.
struct unknown001 {
  bool operator()(const AsmKeyframeAnnotation &annotation, f32 frame) const { return annotation.unknown00 < frame; }
};

// Inferred comparator: orders a keyframe annotation up to a frame before that frame; original name unknown.
struct unknown011 {
  bool operator()(const AsmKeyframeAnnotation &annotation, f32 frame) const { return annotation.unknown00 <= frame; }
};

void CallBackDetector::execute(AsmListener &listener, AsmListener::CallBackType type, const mm::mtl::Vector<AsmAnnotetion> &annotations) {
  MM_ASSERT(annotations.size() != 0);
  for (const AsmAnnotetion *it = annotations.begin(), *last = annotations.end(); it != last; ++it) {
    listener.callback(type, *it);
  }
}

void CallBackDetector::executeStartFrame(AsmListener &listener, f32 frame, const mm::mtl::Vector<AsmKeyframeAnnotation> &annotations) {
  const AsmKeyframeAnnotation *it = std::lower_bound(annotations.begin(), annotations.end(), frame, unknown001());
  const AsmKeyframeAnnotation *last = annotations.end();
  for (; it != last && it->unknown00 == frame; ++it) {
    listener.callback(AsmListener::CALLBACK_FRAME, it->unknown08);
  }
}

void CallBackDetector::executeFrame(AsmListener &listener, f32 previousFrame, f32 frame, bool reverse, bool looped, const mm::mtl::Vector<AsmKeyframeAnnotation> &annotations) {
// __LINE__ must be 96 as in the original: it is the line argument of the assert.
#line 96
  MM_ASSERT(annotations.size() != 0);
  const AsmKeyframeAnnotation *it = std::lower_bound(annotations.begin(), annotations.end(), previousFrame, unknown011());
  if (reverse) {
    s32 index = it - annotations.begin();
    // The loops from index pass *it at every step, as the game does.
    if (looped) {
      for (s32 i = index; i >= 0; i--) {
        listener.callback(AsmListener::CALLBACK_FRAME, it->unknown08);
      }
      for (s32 i = annotations.size() - 1; i >= 0; i--) {
        const AsmKeyframeAnnotation &annotation = annotations[i];
        if (annotation.unknown00 >= frame && previousFrame != frame) {
          listener.callback(AsmListener::CALLBACK_FRAME, annotation.unknown08);
        } else {
          break;
        }
      }
    } else {
      for (s32 i = index; i >= 0; i--) {
        const AsmKeyframeAnnotation &annotation = annotations[i];
        if (annotation.unknown00 <= previousFrame) {
          if (annotation.unknown00 >= frame && previousFrame != frame) {
            listener.callback(AsmListener::CALLBACK_FRAME, it->unknown08);
          } else {
            break;
          }
        }
      }
    }
  } else {
    const AsmKeyframeAnnotation *last = annotations.end();
    if (looped) {
      for (; it != last; ++it) {
        listener.callback(AsmListener::CALLBACK_FRAME, it->unknown08);
      }
      for (it = annotations.begin(), last = annotations.end(); it != last && it->unknown00 <= frame; ++it) {
        listener.callback(AsmListener::CALLBACK_FRAME, it->unknown08);
      }
    } else {
      if (it != last && previousFrame != frame) {
        for (; it != last && it->unknown00 <= frame; ++it) {
          listener.callback(AsmListener::CALLBACK_FRAME, it->unknown08);
        }
      }
    }
  }
}

} // namespace anm
