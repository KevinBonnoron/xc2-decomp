#pragma once
#include "types.h"

namespace nn {

// The accessor names are the public SDK ones (the nn::Result of vapours, which open-ead nnheaders includes); no
// function of the class is in the game's symbols. The bit fields are the game's: ml::DevFileNxTh::writeBlock masks
// 0x3fffff (0x710072b7ec), takes the module from the low 9 bits (0x710072b8c4) and the description from the 13 bits
// above them (0x710072b8d0). It also picks between a file size and -1 on a non-zero value (0x710072b844), the order
// of ml::DevFileUtilNx::getFileSize written with IsFailure.
class Result {
public:
  bool IsSuccess() const { return value == 0; }
  bool IsFailure() const { return value != 0; }
  int GetModule() const { return value & 0x1ff; }
  int GetDescription() const { return value >> 9 & 0x1fff; }
  u32 GetInnerValueForDebug() const { return value & 0x3fffff; }

private:
  u32 value;
};

} // namespace nn
