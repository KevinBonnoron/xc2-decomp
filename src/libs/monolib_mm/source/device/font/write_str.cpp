#include "font/write_str.h"

#include <string.h>

#include "font/file.h"
#include "font/font_sys.h"
#include "font/stream.h"
#include "ml/cache_draw.h"
#include "ml/char_code.h"
#include "types.h"

static int s_unknown001;       // Inferred role: length of the converted string; original name unknown.
static char s_unknown002[256]; // Inferred role: the converted string; original name unknown.

// Inferred role: copies a string to a buffer, with each three byte UTF-8 character converted to Shift JIS (0x710078fed8); original name unknown.
static void unknown003(const char *string, char **result) {
  s_unknown001 = 0;
  for (int i = 0; string[i] != 0;) {
    const u8 *source = reinterpret_cast<const u8 *>(&string[i]);
    u8 byte = source[0];
    if (byte <= 0xdf && (byte < 0x81 || byte > 0x98)) {
      s_unknown002[s_unknown001++] = byte;
      i++;
      continue;
    }
    if ((byte & 0xf0) == 0xe0) {
      // The two arrays are declared around the two bytes: the other orders tried move the load of the second byte below the first test.
      char converted[4];
      u8 second = source[1];
      u8 third = source[2];
      u16 unicode[2];
      if ((third & 0xc0) == 0x80 && (second & 0xc0) == 0x80) {
        i += 3;
        unicode[1] = 0;
        unicode[0] = ((((second & 0x3f) << 6) | (third & 0x30)) | (((byte << 12) | third) & 0xf00f));
        mlUTF16toSJIS(converted, sizeof(converted), unicode);
        s_unknown002[s_unknown001++] = converted[0];
        s_unknown002[s_unknown001++] = converted[1];
        continue;
      }
    }
    s_unknown002[s_unknown001++] = byte;
    s_unknown002[s_unknown001++] = source[1];
    i += 2;
  }
  s_unknown002[s_unknown001++] = 0;
  *result = s_unknown002;
}

WriteStr::WriteStr() {
  m_limit_width = 0.0f;
  m_draw_flag = 0x111;
}

WriteStr::~WriteStr() {}

bool WriteStr::is_byte_code(const u8 *code) {
  u8 byte = *code;
  if (byte > 0x80 && byte < 0xa0) {
    return false;
  }
  if (byte >= 0xe0 && byte <= 0xef) {
    return false;
  }
  return true;
}

void WriteStr::print(const char *string, bool draw) {
  char *buffer = nullptr;
  unknown003(string, &buffer);
  File file(buffer, strlen(buffer));
  Stream stream(&file);
  float width = calc_string_width(buffer);
  calc_string_width_to_new_line(&file);
  float x = get_pos_x();
  float y = get_pos_y();
  if (m_draw_flag & 0x20) {
    x -= width * 0.5f;
    set_pos_x(x);
  } else if (m_draw_flag & 0x40) {
    x -= width;
    set_pos_x(x);
  }
  if (m_draw_flag & 0x200) {
    set_pos_y(y - calc_string_height(buffer) * 0.5f);
  } else if (m_draw_flag & 0x400) {
    set_pos_y(y - calc_string_height(buffer));
  } else if (m_draw_flag & 0x800) {
    set_pos_y(y - get_font()->get_font_size());
  }
  ml::DebDraw *debDraw = ml::DebDraw::get(0xffffffff);
  debDraw->setTex(get_font()->get_texobj());
  debDraw->begin(0xc, 8);
  while (!file.is_eof()) {
    u8 byte = stream.read_u8();
    u16 code = is_byte_code(&byte) ? byte : (byte << 8) | stream.read_u8();
    WriteChar::print(code, draw, debDraw);
    if (m_limit_width != 0.0f && get_pos_x() - x >= m_limit_width) {
      if (m_draw_flag & 2) {
        set_pos_x(x + (width - calc_string_width_to_new_line(&file)) * 0.5f);
      } else if (m_draw_flag & 4) {
        set_pos_x(x + (width - calc_string_width_to_new_line(&file)));
      } else {
        set_pos_x(x);
      }
      set_pos_y(get_pos_y() + get_font_width());
    }
  }
  debDraw->end();
  debDraw->clrTex();
}

float WriteStr::calc_string_width(const char *string) {
  File file(const_cast<char *>(string), strlen(string));
  Stream stream(&file);
  float width = 0.0f;
  float maxWidth = 0.0f;
  while (!file.is_eof()) {
    u8 byte = stream.read_u8();
    u16 code = is_byte_code(&byte) ? byte : (byte << 8) | stream.read_u8();
    get_font()->get_texture(code);
    width += (is_fixed_width() ? get_fixed_width() : get_font()->get_width()) * get_scale_h();
    maxWidth = width > maxWidth ? width : maxWidth;
    if (m_limit_width != 0.0f && width >= m_limit_width) {
      width = 0.0f;
    }
  }
  return maxWidth;
}

float WriteStr::calc_string_height(const char *string) {
  char *buffer = nullptr;
  unknown003(string, &buffer);
  File file(buffer, strlen(string));
  Stream stream(&file);
  float height = 0.0f;
  float width = 0.0f;
  while (!file.is_eof()) {
    u8 byte = stream.read_u8();
    u16 code = is_byte_code(&byte) ? byte : (byte << 8) | stream.read_u8();
    get_font()->get_texture(code);
    width += (is_fixed_width() ? get_fixed_width() : get_font()->get_width()) * get_scale_h();
    if (m_limit_width != 0.0f && width >= m_limit_width) {
      height += get_font_width();
      width = 0.0f;
    }
  }
  return height + get_font_width();
}

float WriteStr::calc_string_width_to_new_line(File *file) {
  Stream stream(file);
  u64 position = stream.pos();
  float width = 0.0f;
  float maxWidth = 0.0f;
  while (!file->is_eof()) {
    u8 byte = stream.read_u8();
    u16 code = is_byte_code(&byte) ? byte : (byte << 8) | stream.read_u8();
    get_font()->get_texture(code);
    width += (is_fixed_width() ? get_fixed_width() : get_font()->get_width()) * get_scale_h();
    maxWidth = width > maxWidth ? width : maxWidth;
    if (m_limit_width != 0.0f && width >= m_limit_width) {
      break;
    }
  }
  stream.pos(position);
  return maxWidth;
}

void WriteStr::set_limit_width(float width) { m_limit_width = width; }

float WriteStr::get_limit_width() const { return m_limit_width; }

void WriteStr::reset_limit_width() { m_limit_width = 0.0f; }

void WriteStr::set_draw_flag(u32 flag) { m_draw_flag = flag; }

u32 WriteStr::get_draw_flag() const { return m_draw_flag; }
