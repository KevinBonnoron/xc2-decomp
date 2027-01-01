#include "ptlib/renderer/particle_renderer_eff_state.h"

#include "grlib/cglib_ctl_vertex.h"

namespace ptlib {
namespace renderer {

namespace {
EffStateManager *unknown001;
const GrlTexClamp unknown002[3] = {GRL_TEX_CLAMP_UNKNOWN_0, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_1};

// Inferred role: the four corners of the quad of unknown500, two bytes each (game data at 0x71011b9040); original name unknown.
u8 unknown003[8] = {0, 0, 255, 0, 255, 255, 0, 255};

// Inferred role: indices of unknown578[0] (game data at 0x7100f85028); original name unknown.
const u8 unknown004[4] = {0, 1, 2, 3};

// Inferred role: indices of unknown578[1] (game data at 0x7100f8502c); original name unknown.
const u8 unknown005[48] = {14, 15, 19, 19, 15, 18, 18, 15, 16, 18, 16, 17, 1, 0, 8, 8, 0, 7, 2, 1, 9, 9, 1, 8, 3, 2, 10, 10, 2, 9, 4, 3, 11, 11, 3, 10, 5, 4, 12, 12, 4, 11, 6, 5, 13, 13, 5, 12};

// Inferred role: indices of unknown578[2], 0 to 199 (game data at 0x71011b9048); original name unknown.
u8 unknown006[200] = {0,   1,   2,   3,   4,   5,   6,   7,   8,   9,   10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  32,  33,
                      34,  35,  36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,  64,  65,  66,  67,
                      68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,  80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,  96,  97,  98,  99,  100, 101,
                      102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135,
                      136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169,
                      170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199};
} // namespace

EffStateManager *EffStateManager::get() { return unknown001; }

EffStateManager::EffStateManager() { unknown001 = this; }

EffStateManager::~EffStateManager() {
  for (int i = 0; i < 7; i++) {
    unknown400[i].release();
    unknown470[i].release();
  }
  unknown4e0.release();
  unknown4f0.release();
  unknown500.release();
  unknown528.release();
  for (int i = 0; i < 4; i++) {
    unknown578[i].release();
  }
  unknown001 = nullptr;
}

void EffStateManager::init(StaticAllocObj *allocator) {
  initSampler();
  initVtxFetch();
  initVtxIndex();
}

void EffStateManager::begin() { unknown618.beginInstansBuff(); }

void EffStateManager::initSampler() {
  for (int r = 0; r < 3; r++) {
    for (int t = 0; t < 3; t++) {
      for (int s = 0; s < 3; s++) {
        grlib::CGLibSampler &sampler = unknown00[s + t * 3 + r * 9];
        sampler.initSampler(GRL_TEX_CLAMP_UNKNOWN_0, GRL_TEX_MAG_FILTER_UNKNOWN_1);
        sampler.setClamp(unknown002[s], unknown002[t], unknown002[r]);
        sampler.updateData();
      }
    }
  }
  unknown360.initSampler(GRL_TEX_CLAMP_UNKNOWN_6, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown360.setDepthCompare(static_cast<GrlTexCompare>(3));
  unknown360.setBorderType(GRL_TEX_BORDER_UNKNOWN_2);
  unknown360.updateData();
  unknown380.initSampler(GRL_TEX_CLAMP_UNKNOWN_6, GRL_TEX_MAG_FILTER_UNKNOWN_1);
  unknown380.setBorderType(GRL_TEX_BORDER_UNKNOWN_2);
  unknown380.updateData();
  unknown3e0.initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_0);
  unknown3e0.updateData();
  unknown3a0.initSampler(GRL_TEX_CLAMP_UNKNOWN_0, GRL_TEX_MAG_FILTER_UNKNOWN_0);
  unknown3a0.setClamp(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2);
  unknown3a0.updateData();
  unknown3c0.initSampler(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_MAG_FILTER_UNKNOWN_0);
  unknown3c0.setClamp(GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2, GRL_TEX_CLAMP_UNKNOWN_2);
  unknown3c0.updateData();
}

void EffStateManager::initVtxFetch() {
  grlib::CGLibVtxAttr attributes[11];
  for (u32 i = 0; i < 4; i++) {
    attributes[i] = {unknown073_46, i, i * 0x10, 0};
  }
  for (u32 i = 4; i < 11; i++) {
    attributes[i] = {unknown073_46, i, i * 0x10, 0};
    unknown400[i - 4].createFetchObj(attributes, i + 1);
  }
  attributes[0] = {unknown073_13, 0, 0, 0};
  for (u32 i = 1; i < 5; i++) {
    attributes[i] = {unknown073_46, i, (i - 1) * 0x10, 1};
  }
  // The original writes a 12th attribute into the 11-entry array (original bug, reproduced).
  for (u32 i = 5; i < 12; i++) {
    attributes[i] = {unknown073_46, i, (i - 1) * 0x10, 1};
    unknown470[i - 5].createFetchObj(attributes, i + 1);
  }
  attributes[0] = {unknown073_46, 0, 0, 0};
  attributes[1] = {unknown073_22, 1, 0x10, 0};
  attributes[2] = {unknown073_37, 2, 0x18, 0};
  unknown4e0.createFetchObj(attributes, 3);
  attributes[0] = {unknown073_46, 0, 0, 0};
  attributes[1] = {unknown073_47, 1, 0x10, 0};
  unknown4f0.createFetchObj(attributes, 2);
}

void EffStateManager::initVtxIndex() {
  void *buffer;
  u32 size;
  unknown500.createCopyVertexBuff(unknown003, 8, 2);
  unknown528.createVertexBuff(3528, 2);
  unknown528.lock(&buffer, &size);
  u8 *vertex = static_cast<u8 *>(buffer);
  u32 vertexOffset = 0;
  for (int i = 0; i < 6; i++) {
    int columns = (i + 1) * 2;
    f32 scaleX = 1.0f / (columns - 1);
    for (int j = 0; j < 6; j++) {
      int rows = (j + 1) * 2;
      unknown648[i][j] = vertexOffset;
      f32 scaleY = 1.0f / (rows - 1);
      for (int k = 0; k < rows; k++) {
        for (int l = 0; l < columns; l++) {
          vertex[0] = static_cast<u8>(l * scaleX * 255.0f);
          vertex[1] = static_cast<u8>(k * scaleY * 255.0f);
          vertex += 2;
          vertexOffset++;
        }
      }
    }
  }
  unknown528.unlock();

  unknown550.createIndexBuff(5184, GRL_PRIMITIVE_UNKNOWN_7, GRL_INDEX_FORMAT_UNKNOWN_0);
  unknown550.lock(&buffer, &size);
  u8 *index8 = static_cast<u8 *>(buffer);
  u32 indexOffset = 0;
  for (int i = 0; i < 6; i++) {
    int columns = (i + 1) * 2;
    for (int j = 0; j < 6; j++) {
      unknown690[i][j] = indexOffset;
      int rows = (j + 1) * 2;
      u32 count = 0;
      for (int k = 0; k < rows - 1; k++) {
        for (int l = 0; l < columns - 1; l++) {
          index8[0] = k * columns + l;
          index8[1] = k * columns + l + 1;
          index8[2] = (k + 1) * columns + l + 1;
          index8[3] = (k + 1) * columns + l;
          index8 += 4;
          count += 4;
        }
      }
      unknown6d8[i][j] = count;
      indexOffset += count;
    }
  }
  // The original unlocks the vertex buffer again here, not unknown550 (original bug, reproduced).
  unknown528.unlock();

  unknown578[0].createCopyIndexBuff(unknown004, 4, GRL_PRIMITIVE_UNKNOWN_7, GRL_INDEX_FORMAT_UNKNOWN_0);
  unknown578[1].createCopyIndexBuff(unknown005, 48, GRL_PRIMITIVE_UNKNOWN_4, GRL_INDEX_FORMAT_UNKNOWN_0);
  unknown578[2].createCopyIndexBuff(unknown006, 200, GRL_PRIMITIVE_UNKNOWN_5, GRL_INDEX_FORMAT_UNKNOWN_0);
  unknown578[3].createIndexBuff(1824, GRL_PRIMITIVE_UNKNOWN_4, GRL_INDEX_FORMAT_UNKNOWN_1);
  unknown578[3].lock(&buffer, &size);
  u16 *index16 = static_cast<u16 *>(buffer);
  int n = 0;
  for (int i = 0; i < 19; i++) {
    for (int j = 0; j < 16; j++) {
      index16[n++] = j + i * 16;
      index16[n++] = j + (i + 1) * 16;
      index16[n++] = j + i * 16 + 1;
      index16[n++] = j + i * 16 + 1;
      index16[n++] = j + (i + 1) * 16;
      index16[n++] = j + (i + 1) * 16 + 1;
    }
  }
  unknown578[3].unlock();
  unknown618.createInstansBuffer(0x300000);
}

} // namespace renderer
} // namespace ptlib
