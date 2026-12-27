#include "rcha/csv_reader.h"

#include "ml/dev_file_th.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"

CsvReader::CsvReader() : unknown00(nullptr), unknown08(0) {}

CsvReader::~CsvReader() {
  if (unknown00 != nullptr) {
    mtl::MemManager::deallocate(unknown00, 0, false);
    unknown00 = nullptr;
  }
}

bool CsvReader::load(mtl::ALLOC_HANDLE handle, const char *path) {
  if (unknown00 != nullptr) {
    mtl::MemManager::deallocate(unknown00, 0, false);
    unknown00 = nullptr;
  }
  ml::DevFileParamTh param;
  param._08 = handle;
  param.unknown00 = path;
  param._54 = 0x1000;
  u8 *buffer = static_cast<u8 *>(ml::DevFileTh::readFileBlock(param, &unknown08, nullptr));
  unknown00 = buffer;
  if (buffer != nullptr) {
    parse(buffer, unknown08);
    return true;
  }
  return false;
}

int CsvReader::getMaxLine() const { return unknown10.size(); }

int CsvReader::getMaxCol(int line) const {
  if (line < getMaxLine()) {
    return unknown10[line].size();
  }
  return 0;
}

u8 *CsvReader::getStr(int line, int col) {
  if (line < getMaxLine() && col < getMaxCol(line)) {
    return unknown10[line][col];
  }
  return nullptr;
}

// Inferred role: splits a line into its cells and ends each with a zero, as ml::IniParser::splitToken does for tokens; original name unknown.
static inline int unknown001(u8 *data, u8 **cells) {
  u8 *current = data;
  int length = 0;
  int advance;
  bool inToken = false;
  int count = 0;
  while (*current != 0) {
    u8 first = current[0];
    if (!(((first >= 0x81 && first <= 0x9f) || (first >= 0xe0 && first <= 0xef)) && ((current[1] >= 0x40 && current[1] <= 0x7e) || (current[1] >= 0x80 && current[1] <= 0xfc)))) {
      if (first == '\t' || first == ' ' || first == ',') {
        if (inToken) {
          *current = 0;
        } else if (first == ',' && length == 0) {
          *current = 0;
          cells[count++] = current;
        }
        length = 0;
        inToken = false;
        advance = 1;
      } else if (first == '\n' || first == '#' || (first == '\r' && current[1] == '\n') || (first == '/' && current[1] == '/')) {
        break;
      } else {
        if (!inToken) {
          cells[count++] = current;
        }
        length += 1;
        inToken = true;
        advance = 1;
      }
    } else {
      if (!inToken) {
        cells[count++] = current;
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

void CsvReader::parse(u8 *data, int size) {
  unknown10.clear();
  u8 *cells[256];
  int position = 0;
  // Two loops, one per row and one over the lines it skips: ml::IniParser::parse has the same pair, and with one loop it has 363 instructions against 364.
  for (;;) {
    for (;;) {
      if (position >= size) {
        return;
      }
      u8 *line = data + position;
      if (!getLine(data, position)) {
        return;
      }
      switch (line[0]) {
      case '#':
        continue;
      case '/':
        if (line[1] == '/') {
          continue;
        }
        break;
      }
      cells[1] = nullptr;
      cells[2] = nullptr;
      int count = unknown001(line, cells);
      if (count != 0) {
        mm::mtl::FixedVector<u8 *, 16> row;
        for (int i = 0; i < count; i++) {
          u8 *cell = cells[i];
          row.push_back(cell);
        }
        unknown10.push_back(row);
        break;
      }
    }
  }
}

bool CsvReader::getLine(u8 *data, int &position) {
  if (data[position] == 0) {
    return false;
  }
  int length = 0;
  while (data[position] != 0) {
    if (position >= unknown08) {
      data[position] = 0;
      return true;
    }
    const u8 *current = data + position;
    u8 first = current[0];
    int type;
    int size;
    int code;
    if (((first >= 0x81 && first <= 0x9f) || (first >= 0xe0 && first <= 0xef)) && ((current[1] >= 0x40 && current[1] <= 0x7e) || (current[1] >= 0x80 && current[1] <= 0xfc))) {
      size = 2;
      type = 2;
      code = (current[0] << 8) | current[1];
    } else if (first == 10) {
      size = 1;
      type = 3;
      code = 10;
    } else if (first == 13 && current[1] == 10) {
      size = 2;
      type = 3;
      code = 10;
    } else if (first == 0) {
      size = 1;
      type = 3;
      code = 0;
    } else {
      size = 1;
      type = 1;
      code = current[0];
    }
    length += size;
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
        position += size;
      }
      return true;
    }
  }
  return true;
}
