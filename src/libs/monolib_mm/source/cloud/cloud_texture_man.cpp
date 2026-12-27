#include "cloud/cloud_texture_man.h"

#include "cloud/cloud_data_man.h"
#include "cloud/cloud_man.h"
#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "mtl/alloc_handle.h"
#include "types.h"

namespace cloud {

CloudTextureMan::CloudTextureMan() : unknown00{nullptr, nullptr, nullptr, nullptr} {}

CloudTextureMan::~CloudTextureMan() { releaseTexture(); }

void CloudTextureMan::createTexture() {
  releaseTexture();
  for (u32 i = 0; i < 4; i++) {
    unknown00[i] = new (CloudMan::get()->unknown10) grlib::CGLibTextureBuffer();
  }
  CloudDataMan *dataMan = CloudMan::get()->unknown30;
  for (u32 i = 0; i < 4; i++) {
    grlib::CGLibTexture::createTextureImagePtrs(*unknown00[i], dataMan->unknown08[i + 1], dataMan->unknown30[i + 1], false, nullptr, true);
  }
}

void CloudTextureMan::releaseTexture() {
  for (u32 i = 0; i < 4; i++) {
    if (unknown00[i] != nullptr) {
      delete unknown00[i];
      unknown00[i] = nullptr;
    }
  }
}

} // namespace cloud
