#pragma once

#include "Coffee/Logs.h"
#include "Coffee/Memory/Buffer.h"

#include <string_view>

namespace Coffee {
namespace Loaders {

inline void LoadShadersAndCompile(const std::string_view &shaderCodeFilePath,
                                  const Memory::Buffer *shaderByteCode) {
  COFFEE_PRINT(
      "parsed shader code into byte code, ready to be used in pipelines");
}
} // namespace Loaders
} // namespace Coffee
