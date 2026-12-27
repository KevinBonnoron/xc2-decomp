#pragma once

#include "grlib/cglib_uni_base_utility.h"

namespace grlib {
class CGLibDecShader;
} // namespace grlib

namespace ml {

// Inferred role: uniform utility of a shader with the named uniform block in use; original name unknown.
static inline grlib::CGLibUniformEtcUtility unknown907(const grlib::CGLibDecShader *shader, const char *block) {
  grlib::CGLibUniformEtcUtility uniform(shader);
  uniform.setUseUniformBlock(block);
  return uniform;
}

} // namespace ml

// Uploads and binds the uniform block, then draws the screen quads. A macro: through a function's reference, updateData and setUniformBlock stay virtual calls.
// Inferred macro name; macros leave no trace in the binary.
#define ML_DRAW_QUADS_WITH_UNIFORM(uniform, shdList)                                                                                                                                                   \
  do {                                                                                                                                                                                                 \
    (uniform).updateData();                                                                                                                                                                            \
    (uniform).setUniformBlock();                                                                                                                                                                       \
    (shdList)->renderQuads();                                                                                                                                                                          \
  } while (0)
