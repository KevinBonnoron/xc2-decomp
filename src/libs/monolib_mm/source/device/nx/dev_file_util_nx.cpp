#include "device/nx/dev_file_util_nx.h"

#include <string.h>

#include "ml/file_handle_th.h"
#include "ml/work_root.h"
#include "mtl/alloc_handle.h"
#include "mtl/mem_manager.h"
#include "nn/fs.h"
#include "nn/result.h"
#include "zlib/zlib.h"

namespace ml {

s64 DevFileUtilNx::getFileSize(nn::fs::FileHandle &handle) {
  s64 size = 0;
  nn::Result result = nn::fs::GetFileSize(&size, handle);
  return result.IsFailure() ? -1 : size;
}

s64 DevFileUtilNx::getFileSize(const char *path) {
  unknown002 file;
  file.isOpen = nn::fs::OpenFile(&file.handle, path, 1).IsSuccess();
  s64 size;
  if (file.isOpen) {
    size = getFileSize(file.handle);
  } else {
    size = -1;
  }
  return size;
}

// Inferred role: header of a compressed file, 0x30 bytes; original type name unknown.
struct unknown202 {
  static const u32 SIGNATURE = 0x31636278; // "xbc1" in a little endian word; inferred name.

  unknown202() : unknown00(SIGNATURE) {}

  u32 unknown00; // Inferred role: signature; original member name unknown.
  u32 unknown04; // Role and original member name unknown.
  u32 unknown08; // Inferred role: size of the uncompressed data; original member name unknown.
  u32 unknown0c; // Inferred role: size of the compressed data; original member name unknown.
  u8 _10[0x30 - 0x10];
};

bool DevFileUtilNx::readFile(FileHandleTh *&handle, nn::fs::FileHandle &file, int size, s64 offset, void *buffer, u32 bufferSize, FileReadResult &result) {
  result.unknown0c = 0;
  result.unknown10 = 0;
  s64 fileSize = getFileSize(file);
  if (fileSize < 0 || (handle->unknown94 & 0x10000)) {
    return false;
  }
  unknown202 header;
  if (fileSize > sizeof(header)) {
    nn::fs::ReadFile(file, offset, &header, sizeof(header));
    if (header.unknown00 == unknown202::SIGNATURE) {
      size = header.unknown0c;
      offset += sizeof(header);
      void *input = mtl::MemManager::allocate(WorkRoot::getMemTMP(), 0x80000, 0x1000, false, "no name", 0);
      z_stream stream;
      memset(&stream, 0, sizeof(stream));
      inflateInit_(&stream, ZLIB_VERSION, sizeof(stream));
      stream.next_out = static_cast<Bytef *>(buffer);
      stream.avail_out = header.unknown08;
      stream.zalloc = zlibAlloc;
      stream.zfree = zlibFree;
      bool finished = false;
      while (!(handle->unknown94 & 0x10000)) {
        if (stream.avail_in == 0) {
          int chunk = size > 0x80000 ? 0x80000 : size;
          nn::fs::ReadFile(file, offset, input, chunk);
          size -= chunk;
          offset += chunk;
          stream.next_in = static_cast<Bytef *>(input);
          stream.avail_in = chunk;
        }
        int status = inflate(&stream, Z_NO_FLUSH);
        finished |= status == Z_STREAM_END;
        if (status == Z_STREAM_END || stream.avail_out == 0) {
          break;
        }
      }
      inflateEnd(&stream);
      if (input != nullptr) {
        mtl::MemManager::deallocate(input, 0, false);
      }
      if (!finished) {
        return false;
      }
      result.unknown00 = header.unknown08;
      result.unknown08 = true;
      return true;
    }
  }
  if (size == 0) {
    size = static_cast<int>(fileSize) - static_cast<int>(offset);
  }
  if (size > static_cast<int>(bufferSize)) {
    return false;
  }
  result.unknown00 = 0;
  result.unknown08 = false;
  while (size > 0) {
    if (handle->unknown94 & 0x10000) {
      return false;
    }
    int chunk = size > 0x100000 ? 0x100000 : size;
    nn::fs::ReadFile(file, offset, buffer, chunk);
    size -= chunk;
    buffer = static_cast<u8 *>(buffer) + chunk;
    offset += chunk;
    result.unknown00 += chunk;
  }
  return true;
}

bool DevFileUtilNx::readFileSlice(FileHandleTh *handle, nn::fs::FileHandle &file, s64 size, s64 offset, void *buffer, u32 bufferSize, FileReadResult &result) {
  s64 position = static_cast<u32>(handle->unknown14) + offset;
  if (handle->unknown94 & 0x10000) {
    return false;
  }
  result.unknown0c = 0;
  result.unknown10 = 0;
  unknown202 header;
  bool copyHeader = false;
  bool isCompressed = false;
  if (size > sizeof(header)) {
    nn::fs::ReadFile(file, position, &header, sizeof(header));
    if (header.unknown00 == unknown202::SIGNATURE) {
      position += sizeof(header);
      if (handle->unknown24 == 0 || handle->unknown24 >= header.unknown08) {
        isCompressed = true;
      } else {
        copyHeader = true;
      }
    } else {
      copyHeader = true;
    }
  }
  if (isCompressed) {
    int remaining = header.unknown0c;
    if (!handle->setReadBuffer(header.unknown08, 0x1000, 0x1000)) {
      return false;
    }
    z_stream stream;
    memset(&stream, 0, sizeof(stream));
    inflateInit_(&stream, ZLIB_VERSION, sizeof(stream));
    stream.next_out = static_cast<Bytef *>(handle->unknown08) + handle->m_currentPtr;
    stream.avail_out = header.unknown08;
    stream.zalloc = zlibAlloc;
    stream.zfree = zlibFree;
    while (true) {
      if (handle->unknown94 & 0x10000) {
        inflateEnd(&stream);
        return false;
      }
      if (stream.avail_in == 0) {
        int chunk = remaining > 0x80000 ? 0x80000 : remaining;
        nn::fs::ReadFile(file, position, buffer, chunk);
        remaining -= chunk;
        position += chunk;
        stream.next_in = static_cast<Bytef *>(buffer);
        stream.avail_in = chunk;
      }
      int status = inflate(&stream, Z_NO_FLUSH);
      if (status == Z_STREAM_END || stream.avail_out == 0) {
        if (status != Z_STREAM_END) {
          inflateEnd(&stream);
          return false;
        }
        handle->unknown18 = header.unknown08;
        handle->m_currentPtr = header.unknown08;
        break;
      }
    }
    inflateEnd(&stream);
    result.unknown00 = header.unknown08;
    result.unknown08 = true;
  } else {
    s64 remaining = size - static_cast<u32>(handle->unknown14);
    u32 limit = handle->unknown18;
    s64 readSize = remaining;
    if (limit != 0 && remaining > limit) {
      readSize = limit;
    }
    if (!handle->setReadBuffer(readSize, 0x1000, 0x1000)) {
      return false;
    }
    if (copyHeader) {
      memcpy(static_cast<u8 *>(handle->unknown08) + handle->m_currentPtr, &header, sizeof(header));
      handle->m_currentPtr += sizeof(header);
      position += sizeof(header);
      readSize -= sizeof(header);
    }
    result.unknown00 = 0;
    while (readSize > 0) {
      if (handle->unknown94 & 0x10000) {
        return false;
      }
      int chunk = readSize < 0x200000 ? readSize : 0x100000;
      nn::fs::ReadFile(file, position, static_cast<u8 *>(handle->unknown08) + handle->m_currentPtr, chunk);
      readSize -= chunk;
      result.unknown00 += chunk;
      position += chunk;
      handle->m_currentPtr += chunk;
    }
    result.unknown08 = false;
  }
  return true;
}

void *DevFileUtilNx::zlibAlloc(void *opaque, u32 items, u32 size) {
  u32 total = size * items;
  void *address = mtl::MemManager::allocate(WorkRoot::getMemTMP(), total, 4, false, "no name", 0);
  if (size != 0 && address != nullptr) {
    memset(address, 0, size);
  }
  return address;
}

bool DevFileUtilNx::getTimeStamp(nn::fs::FileHandle &handle, u32 &first, u32 &second) {
  first = 0;
  second = 0;
  return false;
}

bool DevFileUtilNx::getTimeStamp(const char *path, u32 &first, u32 &second) {
  first = 0;
  second = 0;
  return false;
}

void DevFileUtilNx::zlibFree(void *opaque, void *address) { mtl::MemManager::deallocate(address, 0, false); }

} // namespace ml
