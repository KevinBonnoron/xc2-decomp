#include "ml/ini_parser.h"

#include <string.h>

namespace ml {

int IniParser::getCode(const unsigned char *data, int &type, int &size) {
  unsigned char first = data[0];
  if ((first >= 0x81 && first <= 0x9f) || (first >= 0xe0 && first <= 0xef)) {
    unsigned char second = data[1];
    if ((second >= 0x40 && second <= 0x7e) || (second >= 0x80 && second <= 0xfc)) {
      size = 2;
      type = 2;
      return (data[0] << 8) | data[1];
    }
  }
  if (first != 13) {
    if (first == 10) {
      size = 1;
      type = 3;
      return 10;
    }
  } else if (data[1] == 10) {
    size = 2;
    type = 3;
    return 10;
  }
  size = 1;
  if (first == 0) {
    type = 3;
    return 0;
  }
  type = 1;
  return data[0];
}

bool IniParser::getLine(unsigned char *data, int &position, int size) {
  if (data[position] == 0) {
    return false;
  }
  int length = 0;
  while (data[position] != 0) {
    if (position >= size) {
      data[position] = 0;
      return true;
    }
    int type;
    int codeSize;
    int code = getCode(data + position, type, codeSize);
    length += codeSize;
    if (length > 254) {
      return false;
    }
    switch (type & 3) {
    case 1:
      position += 1;
      break;
    case 2:
      position += 2;
      break;
    case 3:
      data[position] = 0;
      if (code != 0) {
        position += codeSize;
      }
      return true;
    }
  }
  return true;
}

int IniParser::splitToken(unsigned char *data, unsigned char **tokens, int maxTokens) {
  unsigned char *current = data;
  int length = 0;
  int advance;
  bool inToken = false;
  int count = 0;
  while (*current != 0) {
    unsigned char first = current[0];
    if (!(((first >= 0x81 && first <= 0x9f) || (first >= 0xe0 && first <= 0xef)) && ((current[1] >= 0x40 && current[1] <= 0x7e) || (current[1] >= 0x80 && current[1] <= 0xfc)))) {
      if (first == '\t' || first == ' ' || first == ',' || first == '=') {
        if (inToken) {
          *current = 0;
        } else if (length == 0 && first == ',') {
          *current = 0;
          tokens[count++] = current;
        }
        length = 0;
        inToken = false;
        advance = 1;
      } else if (first == '\n' || first == '#' || first == ';' || (first == '\r' && current[1] == '\n') || (first == '/' && current[1] == '/')) {
        break;
      } else {
        if (!inToken) {
          tokens[count++] = current;
        }
        length += 1;
        inToken = true;
        advance = 1;
      }
    } else {
      if (!inToken) {
        tokens[count++] = current;
      }
      length += 2;
      inToken = true;
      advance = 2;
    }
    current += advance;
  }
  *current = 0;
  return count;
}

void IniParser::parse(char *data, int size) {
  unknown0000.clear();
  unsigned char *tokens[256];
  mm::mtl::FixStr<128> section;
  int position = 0;
  // Two loops, one per key and one over the lines it skips: with one loop there are 363 instructions against 364.
  for (;;) {
    for (;;) {
      if (position >= size) {
        return;
      }
      unsigned char *line = reinterpret_cast<unsigned char *>(data) + position;
      if (!getLine(reinterpret_cast<unsigned char *>(data), position, size)) {
        return;
      }
      switch (line[0]) {
      case ';':
      case '#':
        continue;
      case '/':
        if (line[1] == '/') {
          continue;
        }
        break;
      case '[': {
        mm::mtl::FixStr<128> name(reinterpret_cast<const char *>(line));
        if (name[name.length() - 1] == ']') {
          if (name.length() < 3) {
            section.clear();
          } else {
            name.erase(0, 1);
            name.erase(name.length() - 1, 1);
            section = name;
          }
        }
        break;
      }
      }
      tokens[0] = nullptr;
      tokens[1] = nullptr;
      int count = splitToken(line, tokens, 256);
      if (count != 0) {
        KeyParam param;
        param.unknown00 = reinterpret_cast<const char *>(tokens[0]);
        if (count > 1) {
          param.unknown84 = reinterpret_cast<const char *>(tokens[1]);
          param.unknown108 = section.c_str();
        } else {
          param.unknown108 = section.c_str();
          param.unknown84.clear();
        }
        unknown0000.push_back(param);
        break;
      }
    }
  }
}

const char *IniParser::getKeyValue(const char *section, const char *key) const {
  for (const KeyParam *param = unknown0000.begin(); param != unknown0000.end(); param++) {
    if (strcmp(param->unknown00.c_str(), key) == 0 && strcmp(param->unknown108.c_str(), section) == 0) {
      return param->unknown84.c_str();
    }
  }
  return "";
}

} // namespace ml
