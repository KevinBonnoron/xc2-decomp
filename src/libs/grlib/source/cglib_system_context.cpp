#include "grlib/cglib_system_context.h"

#include <string.h>

#include "grlib/cglib_color_buffer.h"
#include "grlib/cglib_depth_buffer.h"
#include "grlib/cglib_depth_target.h"
#include "grlib/cglib_device_vi.h"
#include "grlib/cglib_manager.h"
#include "grlib/cglib_mem_handle.h"
#include "grlib/cglib_mem_pool.h"
#include "grlib/cglib_release_obj.h"
#include "grlib/cglib_render_target.h"
#include "grlib/cglib_texture_buffer.h"
#include "ml/critical_section.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "nvn/nvn.h"

namespace grlib {

namespace context {

// Game symbols at 0x7100f7e4f8, 0x7100f7e4fc, 0x7100f7e500, 0x7100f7e504 and 0x7100f7e508.
const u32 CGLibSystemContext::ETCBUFFER_128_SIZE = 0x180000;
const u32 CGLibSystemContext::ETCBUFFER_256_SIZE = 0x180000;
const u32 CGLibSystemContext::ETCBUFFER_512_SIZE = 0x300000;
const u32 CGLibSystemContext::ETCBUFFER_768_SIZE = 0x600000;
const u32 CGLibSystemContext::ETCBUFFER_1024_SIZE = 0x300000;

ml::CriticalSection &CGLibSystemContext::getCriticalSection() {
  static ml::CriticalSection s_criticalSection;
  return s_criticalSection;
}

CGLibSystemContext::CGLibSystemContext() : unknown2448(0), unknown2450(0), unknown2540(false) {}

CGLibSystemContext::~CGLibSystemContext() { ; }

void CGLibSystemContext::createMemPool(CGLibMemPool &memPool, mtl::ALLOC_HANDLE handle, u32 flags) {
  memPool.setupBuffer(reinterpret_cast<void *>(mtl::MemManager::getTopAdr(handle)), mtl::MemManager::getTotalSize(handle), flags);
}

bool CGLibSystemContext::isRelease() { return true; }

void CGLibSystemContext::beginRegisterRenderTarget() {
  unknown25ac = 0;
  unknown2648 = nullptr;
}

void CGLibSystemContext::setRegisterRenderTarget(CGLibColorBuffer &colorBuffer, GrlMrtType mrt) {
  unknown25b0[mrt] = &colorBuffer.unknown10;
  unknown25f0[mrt] = colorBuffer.unknown38;
  unknown25ac++;
}

void CGLibSystemContext::setRegisterDepthTarget(CGLibDepthBuffer &depthBuffer) { unknown2648 = depthBuffer.unknown10; }

void CGLibSystemContext::endRegisterRenderTarget() { nvnCommandBufferSetRenderTargets(unknown1070.unknown00, unknown25ac, unknown25f0, unknown25b0, unknown2648, nullptr); }

void CGLibSystemContext::createUniformBuffer() {
  unknown2570 = 0x700000;
  unknown2558[0] = static_cast<u32>(unknown10.cntOffset(0x700000, 0x100));
  unknown2558[1] = static_cast<u32>(unknown10.cntOffset(unknown2570, 0x100));
  unknown2550 = static_cast<u8 *>(unknown10.unknown18);
  unknown2548 = nvnMemoryPoolGetBufferAddress(unknown10.m_memoryPool);
  unknown2568 = 0;
  unknown2578 = static_cast<u32>(unknown10.cntOffset(0x80000, 0x1000));
}

void CGLibSystemContext::setup() {
  NVNdevice *device = &CGLibManager::get()->unknown00;
  unknown2540 = true;
  auto queryDescriptors = [device](NVNdeviceInfo textureInfo, int &textures, NVNdeviceInfo samplerInfo, int &samplers) {
    nvnDeviceGetInteger(device, textureInfo, &textures);
    nvnDeviceGetInteger(device, samplerInfo, &samplers);
  };
  nvnDeviceGetInteger(device, NVN_DEVICE_INFO_COUNTER_ALIGNMENT, &s_nvReportCounterSize);
  queryDescriptors(NVN_DEVICE_INFO_TEXTURE_DESCRIPTOR_SIZE, s_nvTextureSize, NVN_DEVICE_INFO_SAMPLER_DESCRIPTOR_SIZE, s_nvSamplerSize);
  queryDescriptors(NVN_DEVICE_INFO_RESERVED_TEXTURE_DESCRIPTORS, s_nNnumReservedTextures, NVN_DEVICE_INFO_RESERVED_SAMPLER_DESCRIPTORS, s_nNumReservedSamplers);
  nvnDeviceGetInteger(device, NVN_DEVICE_INFO_LINEAR_TEXTURE_STRIDE_ALIGNMENT, &s_nLinerTextureStride);

  unknowne90.createMemPoolTbl(0x2000);
  unknowne60.createTexture(0x2800);
  unknowneb8.setup(0x3000);
  createMemPool(unknown2458, CGLibMemHandle::s_hCntHandle, 0x12);
  createMemPool(unknown2478, CGLibMemHandle::s_hPxlHandle, 0xa4);
  createMemPool(unknown2498, CGLibMemHandle::s_hVtxHandle, 0x24);
  createMemPool(unknown24b8, CGLibMemHandle::s_hUniHandle, 0x24);
  unknown10.setupHandle(CGLibMemHandle::s_hDefHandle, 0x1ec2000, 0x22);
  unknown60.setupHandle(CGLibMemHandle::s_hDefHandle, 0x4000, 0x22);
  unknown38.setupHandle(CGLibMemHandle::s_hDefHandle, 0x180000, 0x22);
  const u32 uniforms[][2] = {{ETCBUFFER_128_SIZE, 128}, {ETCBUFFER_256_SIZE, 256}, {ETCBUFFER_512_SIZE, 512}, {ETCBUFFER_768_SIZE, 768}, {ETCBUFFER_1024_SIZE, 1024}};
  for (int i = 0; i < 5; i++) {
    unknownf08[i].createUniform(uniforms[i][0], uniforms[i][1]);
  }
  unknowne38.createOcclusion(0x2000);
  unknownef8.setup();
  unknown2448 = 0;
  unknown2450 = 0;
  unknown1070.setDefaults();

  unknown538.setupTbl(CGLibMemHandle::s_hDefHandle, 0xa000 - s_nNnumReservedTextures, 0);
  unknown5a0.setupTbl(CGLibMemHandle::s_hDefHandle, 0x1000 - s_nNumReservedSamplers, 0);
  unknown608.setup(CGLibMemHandle::s_hDefHandle, 0x1000 - s_nNumReservedSamplers);
  unknown38.cntOffset(unknown538.setup(unknown38, unknown38.unknown20, 0xa000), 0x20);
  unknown38.cntOffset(unknown5a0.setup(unknown38, unknown38.unknown20, 0x1000), 0x20);
  unknown1110.setup(device);
  u32 offset = unknown10.cntOffset(0x1000, 8);
  unknown448.setup(offset, 0x1000, unknown10, 0x400);
  for (int i = 0; i < 2; i++) {
    offset = unknown10.cntOffset(0x20000, 8);
    unknown88[i].setup(offset, 0x20000, unknown10, 0x50000);
  }
  for (int i = 0; i < 2; i++) {
    offset = unknown10.cntOffset(0x800000, 8);
    unknown268[i].setup(offset, 0x800000, unknown10, 0x300000);
  }
  createUniformBuffer();

  {
    float blendColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    unknown448.begin();
    NVNcommandBuffer *cmdBuf = &unknown448.unknown00;
    nvnCommandBufferBindBlendState(cmdBuf, &unknown1070.unknown08);
    nvnCommandBufferBindColorState(cmdBuf, &unknown1070.unknown1c);
    nvnCommandBufferSetBlendColor(cmdBuf, blendColor);
    nvnCommandBufferBindChannelMaskState(cmdBuf, &unknown1070.unknown14);
    nvnCommandBufferBindPolygonState(cmdBuf, &unknown1070.unknown30);
    nvnCommandBufferBindDepthStencilState(cmdBuf, &unknown1070.unknown28);
    nvnCommandBufferSetShaderScratchMemory(cmdBuf, unknown10.m_memoryPool, unknown2578, 0x80000);
    nvnCommandBufferSetDepthRange(cmdBuf, 0.0f, 1.0f);
    unknown448.end();
  }
  unknown2320.setup();
  unknown25ac = 0;
  unknown25a8 = 0;
  unknown2630.unknown00 = 0.0f;
  unknown2630.unknown04 = 0.0f;
  unknown2630.unknown08 = 1280.0f;
  unknown2630.unknown0c = 720.0f;
  unknown25a0 = 0;
  unknown2598 = 0;
  unknown2588[1] = nullptr;
  unknown2588[0] = nullptr;
  unknown2580 = nullptr;

  float clearColor[4] = {};
  const NVNformat formats[] = {NVN_FORMAT_RGBA8, NVN_FORMAT_RGBA16, NVN_FORMAT_RGBA16F, NVN_FORMAT_RG16F, NVN_FORMAT_RG32F};
  for (NVNformat format : formats) {
    nvnDeviceRegisterFastClearColor(&CGLibManager::get()->unknown00, clearColor, format);
  }
  nvnDeviceRegisterFastClearDepth(&CGLibManager::get()->unknown00, 1.0f);
}

bool CGLibSystemContext::cleanup() {
  if (unknown2540) {
    unknown2320.release();
    for (int i = 0; i < 2; i++) {
      unknown88[i].release();
      unknown268[i].release();
    }
    unknown24d8.release();
    unknown608.release();
    unknown538.release();
    unknown5a0.release();
    unknowne38.release();
    unknowne60.release();
    unknownef8.release();
    if (unknown2580 != nullptr) {
      mtl::MemManager::deallocate(unknown2580, 0, false);
      unknown2580 = nullptr;
    }
    for (int i = 0; i < 2; i++) {
      if (unknown2588[i] != nullptr) {
        mtl::MemManager::deallocate(unknown2588[i], 0, false);
        unknown2588[i] = nullptr;
      }
    }
    unknowneb8.release();
    for (int i = 0; i < 5; i++) {
      unknownf08[i].release();
    }
    unknown10.release();
    unknown38.release();
    unknown1110.release();
    unknown2458.release();
    unknown2478.release();
    unknown2498.release();
    unknown24b8.release();
    unknowne90.release();
    unknown2540 = false;
  }
  return true;
}

void CGLibSystemContext::begin() {
  bool present = unknown1110.unknownfcb;
  int previous = !CGLibManager::s_nDblNowIdx;
  CGLibCmdBuffer &cmd = unknown88[previous];
  // Inferred name; kept as an exception to the unknown-name rule (AGENTS.md): single-user helper whose existence only the match proves; rename if a sibling build gives a symbol.
  // At 0x71007a85a8, nested tests and a direct && skip the second presentation test; a bitwise & materializes both predicates.
  auto submit = [&](bool enabled, bool used) {
    if (enabled && used) {
      nvnQueueSubmitCommands(&CGLibManager::get()->unknown3000, 1, &cmd.unknownc0);
    }
  };
  submit(present, (cmd.unknowne0 | cmd.unknowne4) != 0);
  unknown1110.renderWindow(&CGLibManager::get()->unknown3000);
  {
    ml::CS lock(getCriticalSection());
    unknowneb8.update();
  }
  beginRegisterRenderTarget();
  unknown2568 = unknown2558[CGLibManager::s_nDblNowIdx];
  unknown2574 = unknown2570;
  unknown1070.begin();
  unknown08 = &unknown88[CGLibManager::s_nDblNowIdx];
  unknown1070.unknown00 = &unknown268[CGLibManager::s_nDblNowIdx].unknown00;
  unknown08->begin();
  unknown448.call();
  unknown268[CGLibManager::s_nDblNowIdx].begin();
  // 0x71007a87d8 passes this + 0x24d8 to both reset and begin.
  unknown24d8.reset();
  unknown24d8.begin();
  unknown538.bind();
  unknown5a0.bind();
  CGLibSystemContext::get()->setMainFrameBuffer();
  if (unknown2588[CGLibManager::s_nDblNowIdx] != nullptr) {
    mtl::MemManager::deallocate(unknown2588[CGLibManager::s_nDblNowIdx], 0, false);
    unknown2588[CGLibManager::s_nDblNowIdx] = nullptr;
  }
  unknown60.unknown20 = CGLibManager::s_nDblNowIdx * 0x2000;
}

void CGLibSystemContext::end() {
  unknown24d8.end();
  unknown268[CGLibManager::s_nDblNowIdx].end();
  unknown268[CGLibManager::s_nDblNowIdx].call();
  unknown88[CGLibManager::s_nDblNowIdx].end();
  unknown1070.unknown00 = nullptr;
  unknown08 = nullptr;
  unknown1110.unknownfc9 = false;
}

void CGLibSystemContext::setMainFrameBuffer() { unknown1110.unknown000[unknown1110.unknownfc4].setRenderTarget(*unknown1110.unknown790.unknown120); }

void CGLibSystemContext::releaseDelayMempool(NVNmemoryPool *pool, void *buffer) {
  ml::CS lock(getCriticalSection());
  CGLibReleaseObj *obj = unknowneb8.createObj();
  obj->unknown00.unknown18 = 3;
  obj->unknown00.unknown1a = 0;
  obj->unknown00.unknown00 = pool;
  obj->unknown00.unknown08 = buffer;
}

void CGLibSystemContext::releaseDelayTexture(NVNtexture *texture, void *buffer, int textureId, int samplerId) {
  ml::CS lock(getCriticalSection());
  CGLibReleaseObj *obj = unknowneb8.createObj();
  obj->unknown00.unknown18 = 1;
  obj->unknown00.unknown1a = 1;
  if (texture != nullptr) {
    obj->unknown00.unknown18 = 5;
    obj->unknown00.unknown00 = texture;
  }
  obj->unknown00.unknown08 = buffer;
  obj->unknown00.unknown10 = textureId;
  obj->unknown00.unknown14 = samplerId;
}

void CGLibSystemContext::releaseDelaySampler(CGLibBuffResSamObj *sampler) {
  ml::CS lock(getCriticalSection());
  CGLibReleaseObj *obj = unknowneb8.createObj();
  obj->unknown00.unknown00 = sampler;
  obj->unknown00.unknown18 = 1;
  obj->unknown00.unknown1a = 2;
}

void CGLibSystemContext::releaseDelayVertex(CGLibMemType &memType) {
  if (memType.unknown08 != CGLibMemType::TYPE_UNKNOWN_5) {
    ml::CS lock(getCriticalSection());
    CGLibReleaseObj *obj = unknowneb8.createObj();
    reinterpret_cast<CGLibMemType &>(obj->unknown00) = memType;
    obj->unknown00.unknown18 = 1;
    obj->unknown00.unknown1a = 3;
  }
  memType.m_buffer = nullptr;
  memType.unknown08 = CGLibMemType::TYPE_UNKNOWN_5;
}

void CGLibSystemContext::getUniformoGpuAddress(u64 &address, const CGLibMemType &memType) {
  if (memType.unknown08 == CGLibMemType::TYPE_UNKNOWN_6) {
    u64 offset = reinterpret_cast<u64>(memType.m_buffer) - reinterpret_cast<u64>(unknown24b8.unknown18);
    address = offset + nvnMemoryPoolGetBufferAddress(unknown24b8.m_memoryPool);
  } else {
    CGLibMemPool &memPool = unknownf08[memType.unknown08].unknown28;
    u64 offset = reinterpret_cast<u64>(memType.m_buffer) - reinterpret_cast<u64>(memPool.unknown18);
    address = offset + nvnMemoryPoolGetBufferAddress(memPool.m_memoryPool);
  }
}

void CGLibSystemContext::getVertexGpuAddress(u64 &address, const CGLibMemType &memType) {
  if (memType.unknown08 == CGLibMemType::TYPE_UNKNOWN_6) {
    u64 offset = reinterpret_cast<u64>(memType.m_buffer) - reinterpret_cast<u64>(unknown2498.unknown18);
    address = offset + nvnMemoryPoolGetBufferAddress(unknown2498.m_memoryPool);
  } else {
    CGLibMemPool &memPool = unknownf08[memType.unknown08].unknown28;
    u64 offset = reinterpret_cast<u64>(memType.m_buffer) - reinterpret_cast<u64>(memPool.unknown18);
    address = offset + nvnMemoryPoolGetBufferAddress(memPool.m_memoryPool);
  }
}

void CGLibSystemContext::getGlbUniformParam(u8 *&buffer, u64 &address) {
  buffer = unknown2550 + unknown2568;
  address = unknown2548 + unknown2568;
}

void CGLibSystemContext::nextGlbUniformOfs(u32 size) {
  u32 alignedSize = size + (-size & 0xff);
  unknown2568 += alignedSize;
  unknown2574 -= alignedSize;
}

u64 CGLibSystemContext::getPixelResAreaGpuAddress(u32 offset) { return unknown25a0 + offset; }

u32 CGLibSystemContext::getPixelResAreaOffset(u32 offset) { return unknown25a8 + offset; }

} // namespace context

CGLibDisplay::CGLibDisplay() {
  unknownfc8 = false;
  unknownfca = false;
  unknownfc0 = 0;
  unknownfb8 = 0;
  unknownfbc = 0;
  unknownfb0 = 0;
  unknownfb4 = 0;
  unknownfc4 = 1;
  unknownfcb = true;
  unknownfc9 = true;
}

CGLibDisplay::~CGLibDisplay() { release(); }

void CGLibDisplay::setup(NVNdevice *device) {
  unknownfc8 = true;
  nvnSyncInitialize(&unknownfd0, device);
  nvnSyncInitialize(&unknown1010, device);
  nvnWindowBuilderSetDefaults(&unknown1050);
  nvnWindowBuilderSetDevice(&unknown1050, device);
  nvnWindowBuilderSetNativeWindow(&unknown1050, CGLibManager::get()->unknown5000.unknown00);
  NVNtextureBuilder builder;
  nvnTextureBuilderSetDevice(&builder, device);
  nvnTextureBuilderSetDefaults(&builder);
  nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_2D);
  nvnTextureBuilderSetFormat(&builder, NVN_FORMAT_RGBA8);
  nvnTextureBuilderSetSize2D(&builder, 1280, 720);
  unknownfb0 = nvnTextureBuilderGetStorageSize(&builder);
  unknownfb8 = nvnTextureBuilderGetStorageAlignment(&builder);
  nvnTextureBuilderSetDevice(&builder, device);
  nvnTextureBuilderSetDefaults(&builder);
  nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_2D);
  nvnTextureBuilderSetFormat(&builder, NVN_FORMAT_DEPTH24_STENCIL8);
  nvnTextureBuilderSetSize2D(&builder, 1280, 720);
  unknownfb4 = nvnTextureBuilderGetStorageSize(&builder);
  unknownfbc = nvnTextureBuilderGetStorageAlignment(&builder);
  resize(1280, 720);
}

void CGLibDisplay::release() {
  if (unknownfc8) {
    unknownfc8 = false;
    nvnSyncFinalize(&unknownfd0);
    nvnSyncFinalize(&unknown1010);
    unknown000[0].releaseTexture();
    unknown000[1].releaseTexture();
    nvnWindowFinalize(&unknown1090);
    unknownfca = false;
  }
}

void CGLibDisplay::updateWindow(NVNqueue *queue) {}

void CGLibDisplay::renderWindow(NVNqueue *queue) {
  if (unknownfcb) {
    nvnQueueFenceSync(queue, &unknownfd0, NVN_SYNC_CONDITION_ALL_GPU_COMMANDS_COMPLETE, 1);
    nvnQueuePresentTexture(queue, &unknown1090, unknownfc0);
  }
  nvnWindowAcquireTexture(&unknown1090, &unknownfd0, &unknownfc0);
  unknownfc4 = unknownfc0;
}

void CGLibDisplay::updateEnd(NVNqueue *queue) { unknownfc9 = false; }

void CGLibDisplay::resize(u32 width, u32 height) {
  if (unknownfca) {
    nvnWindowFinalize(&unknown1090);
  }
  unknownfca = true;
  unknown000[0].unknown70->unknown10 |= CGLibTextureBuffer::FLAG_UNKNOWN_2;
  unknown000[1].unknown70->unknown10 |= CGLibTextureBuffer::FLAG_UNKNOWN_2;
  unknown000[0].setTextureInfo(width, height, GRL_SURFACE_FORMAT_UNKNOWN_37, false, 0);
  unknown000[1].setTextureInfo(width, height, GRL_SURFACE_FORMAT_UNKNOWN_37, false, 0);
  unknown790.setTextureInfo(width, height, GRL_DEPTH_FORMAT_UNKNOWN_3, false, 0);
  memset(unknown000[0].unknown70->m_buffer, 0, unknown000[0].unknown70->unknown30);
  memset(unknown000[1].unknown70->m_buffer, 0, unknown000[1].unknown70->unknown30);
  NVNtexture *textures[2] = {unknown000[0].unknown70->unknown18, unknown000[1].unknown70->unknown18};
  nvnWindowBuilderSetTextures(&unknown1050, 2, textures);
  nvnWindowInitialize(&unknown1090, &unknown1050);
}

void CGLibDisplay::updateSignaled() { unknownfcb = !unknownfc9; }

void CGLibDisplay::swapChain(NVNqueue *queue) {
  if (unknownfcb) {
    nvnSyncWait(&unknownfd0, 0xffffffffffffffff);
  }
}

void CGLibDisplay::fasteTargetClear() {}

CGLibPipeline::CGLibPipeline() {}

CGLibPipeline::~CGLibPipeline() {}

} // namespace grlib

template mm::mtl::PtrSingleton<grlib::context::CGLibSystemContext>::~PtrSingleton();

// The game builds this file in the same unit: CGLibPipeline::setDefaults (0x71007a7aa4), relase (0x71007a8524) and begin (0x71007a8928) sit among the functions of this file (0x71007a6f4c to
// 0x71007abea4), before its CGLibPipeline constructor (0x71007abe9c).
#include "cglib_pipeline.cpp"
