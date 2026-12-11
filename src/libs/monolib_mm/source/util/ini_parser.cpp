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

const char *IniParser::getKeyValue(const char *section, const char *key) const {
  for (const KeyParam *param = unknown0000.begin(); param != unknown0000.end(); param++) {
    if (strcmp(param->unknown00.c_str(), key) == 0 && strcmp(param->unknown108.c_str(), section) == 0) {
      return param->unknown84.c_str();
    }
  }
  return "";
}

} // namespace ml
