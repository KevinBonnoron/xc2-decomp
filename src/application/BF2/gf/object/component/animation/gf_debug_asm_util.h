#pragma once
#include "types.h"

namespace gf {
class GfComAsm;

namespace DebugAsmUtil {

u32 getFrameCount(const GfComAsm *comAsm, const char *state);
f32 getCurrentClipFrame(const GfComAsm *comAsm, u32 layer);
void setCurrentClipFrame(const GfComAsm *comAsm, u32 layer, f32 frame);

} // namespace DebugAsmUtil
} // namespace gf
