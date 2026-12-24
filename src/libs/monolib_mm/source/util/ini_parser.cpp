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

const char *IniParser::getKeyValue(const char *section, const char *key) const {
  for (const KeyParam *param = unknown0000.begin(); param != unknown0000.end(); param++) {
    if (strcmp(param->unknown00.c_str(), key) == 0 && strcmp(param->unknown108.c_str(), section) == 0) {
      return param->unknown84.c_str();
    }
  }
  return "";
}

} // namespace ml
