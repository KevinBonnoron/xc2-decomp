#include <assert.h>
#include <stddef.h>

#include "font/file.h"
#include "font/font_sys.h"
#include "font/stream.h"
#include "grlib/cglib_acc_util_texture.h"
#include "grlib/cglib_texture.h"
#include "grlib/cglib_texture_buffer.h"
#include "types.h"

FontSys::FontSys() : m_head(nullptr), m_data(nullptr), m_width(0.0f), m_height(0.0f), m_ux(0.0f), m_vy(0.0f), m_uw(0.0f), m_vh(0.0f), m_texobj(nullptr) {
  for (int i = 0; i < HASH_UNKNOWN_101; i++) {
    unknown08[i] = nullptr;
  }
}

void FontSys::Header::read(Stream *stream) {
  m_signature = stream->read_u32();
  m_cmp = m_signature == 0x43544e46;
#line 31
  assert(m_signature == 0x00544e46 || m_cmp);
  unknown04 = stream->read_u32();
  unknown08 = stream->read_u16();
  unknown0a = stream->read_u8();
  m_font_size = stream->read_u8();
  m_origin_width = stream->read_u8();
  m_origin_height = stream->read_u8();
}

FontSys::~FontSys() {}

float FontSys::get_font_size() const {
#line 239
  assert(m_head);
  return m_head->m_font_size;
}

float FontSys::get_origin_width() const {
#line 249
  assert(m_head);
  return m_head->m_origin_width;
}

float FontSys::get_origin_height() const {
#line 259
  assert(m_head);
  return m_head->m_origin_height;
}

// Inferred role: hash of the bytes of a character code, shared by get_texture and construct; original name unknown.
static inline u32 unknown005(const u16 &code) {
  const u8 *bytes = reinterpret_cast<const u8 *>(&code);
  u32 hash = 5381;
  for (int i = sizeof(code) - 1; i >= 0; i--) {
    hash = hash * 65599 + bytes[i];
  }
  return hash;
}

void FontSys::get_texture(u16 code) {
  if ((code & 0xff00) == 0xff00) {
    code &= 0xff;
  }
  for (unknown002 *node = unknown08[unknown005(code) % HASH_UNKNOWN_101]; node != nullptr; node = node->unknown00) {
    if (node->unknown08 == code) {
      const unknown001 *glyph = node->unknown10;
      m_width = glyph->unknown04;
      m_height = glyph->unknown08;
      m_ux = glyph->unknown0c;
      m_vy = glyph->unknown10;
      m_uw = glyph->unknown14;
      m_vh = glyph->unknown18;
      return;
    }
  }
  m_width = 0.0f;
  m_height = 0.0f;
  m_ux = 0.0f;
  m_vy = 0.0f;
  m_uw = 0.0f;
  m_vh = 0.0f;
}

void FontSys::construct(void *data, int size) {
#line 113
  assert(m_data == NULL);
  m_data = data;
  File file(data, size);
  Stream stream(&file);
  m_head = new Header();
  m_head->read(&stream);
  int total = static_cast<int>(m_head->m_origin_width * m_head->m_origin_height);
  int half = static_cast<int>(total * 0.5f);
  int packedSize = half + total % half;
  stream.pos(m_head->unknown0a);
  u16 count = m_head->unknown08;
  u32 textureWidth = static_cast<u32>(m_head->m_origin_width) * 20;
  u32 textureHeight = (count / 20 + 1) * static_cast<u32>(m_head->m_origin_height);
  m_texobj = new grlib::CGLibTextureBuffer();
  grlib::CGLibTexture::createTextureBuff(*m_texobj, textureWidth, textureHeight, GRL_SURFACE_FORMAT_UNKNOWN_1);
  grlib::CGLibAcc2DTexture acc;
  acc.lock(*m_texobj);
  f32 width = textureWidth;
  f32 height = textureHeight;
  int index = 0;
  while (count != 0) {
    f32 cellX = (index % 20) * m_head->m_origin_width;
    f32 cellY = (index / 20) * m_head->m_origin_height;
    unknown001 *glyph = new unknown001();
    f32 baseU = cellX / width;
    f32 baseV = cellY / height;
    glyph->unknown00 = stream.read_u16();
    u8 offsetX = stream.read_u8();
    u8 offsetY = stream.read_u8();
    u8 glyphWidth = stream.read_u8();
    u8 glyphHeight = stream.read_u8();
    f32 u = baseU + offsetX / width;
    f32 v = baseV + offsetY / height;
    glyph->unknown0c = u;
    glyph->unknown10 = v;
    glyph->unknown14 = u + glyphWidth / width;
    glyph->unknown18 = v + glyphHeight / height;
    glyph->unknown04 = glyphWidth;
    glyph->unknown08 = glyphHeight;
    if (glyph->unknown00 > 0xff) {
      glyph->unknown00 = glyph->unknown00 >> 8 | glyph->unknown00 << 8;
    }
    if (!m_head->m_cmp) {
      u64 position = stream.pos();
      stream.pos(static_cast<u64>(m_head->m_origin_width * m_head->m_origin_height * 4.0f) + position);
      const u8 *pixel = static_cast<const u8 *>(data) + position;
      for (int y = 0; y < m_head->m_origin_height; y++) {
        for (int x = 0; x < m_head->m_origin_width; x++) {
          acc.setInt(*pixel, x, y);
          pixel += 4;
        }
      }
    } else {
      int baseX = static_cast<int>(cellX);
      int baseY = static_cast<int>(cellY);
      for (int i = 0, pixelIndex = 0; i < packedSize; i++, pixelIndex += 2) {
        u8 packed = stream.read_u8();
        int high = (packed >> 4) * 0xf;
        int low = (packed & 0xf) * 0xf;
        int x = pixelIndex % static_cast<int>(m_head->m_origin_width) + baseX;
        int y = pixelIndex / static_cast<int>(m_head->m_origin_width) + baseY;
        acc.setInt(high == 0xe1 ? 0xff : high, x, y);
        x = (pixelIndex + 1) % static_cast<int>(m_head->m_origin_width) + baseX;
        y = (pixelIndex + 1) / static_cast<int>(m_head->m_origin_width) + baseY;
        acc.setInt(low == 0xe1 ? 0xff : low, x, y);
      }
    }

    unknown002 **bucket = &unknown08[unknown005(glyph->unknown00) % HASH_UNKNOWN_101];
    count--;
    index++;
    unknown002 *node = *bucket;
    if (node == nullptr) {
      node = new unknown002();
      *bucket = node;
      node->unknown08 = glyph->unknown00;
      node->unknown10 = glyph;
    } else if (node->unknown08 == glyph->unknown00) {
      delete glyph;
    } else {
      while (node->unknown00 != nullptr && node->unknown00->unknown08 != glyph->unknown00) {
        node = node->unknown00;
      }
      if (node->unknown00 == nullptr) {
        node->unknown00 = new unknown002();
        node->unknown00->unknown08 = glyph->unknown00;
        node->unknown00->unknown10 = glyph;
      } else {
        delete glyph;
      }
    }
  }
  acc.unlock();
}

void *FontSys::destroy() {
  void *data = m_data;
  m_data = nullptr;
  delete m_head;
  for (;;) {
    unknown002 **slot = nullptr;
    for (int index = HASH_UNKNOWN_101 - 1; index >= 0; index--) {
      if (unknown08[index]) {
        slot = &unknown08[index];
        break;
      }
    }
    if (!slot) {
      break;
    }
    unknown001 *glyph;
    unknown002 *node = *slot;
    if (node->unknown00) {
      unknown002 **previous;
      // Measured at 0x710078ece4: walking with `node` itself gives 78 instructions against the game's 79 (the game keeps the
      // slot of the last node in its own register); a separate walker `last` gives 79 and the game's bytes.
      unknown002 *last = node;
      do {
        previous = slot;
        slot = &last->unknown00;
        last = *slot;
      } while (last->unknown00);
      node = last;
      node->unknown08 = 0;
      glyph = node->unknown10;
      (*slot)->unknown10 = nullptr;
      delete *slot;
      *slot = nullptr;
      (*previous)->unknown00 = nullptr;
    } else {
      node->unknown08 = 0;
      glyph = node->unknown10;
      (*slot)->unknown10 = nullptr;
      delete *slot;
      *slot = nullptr;
    }
    if (!glyph) {
      break;
    }
    delete glyph;
  }
  delete m_texobj;
  return data;
}

grlib::CGLibTextureBuffer *FontSys::get_texobj() { return m_texobj; }

float FontSys::get_width() const { return m_width; }

float FontSys::get_height() const { return m_height; }

float FontSys::get_ux() const { return m_ux; }

float FontSys::get_vy() const { return m_vy; }

float FontSys::get_uw() const { return m_uw; }

float FontSys::get_vh() const { return m_vh; }
