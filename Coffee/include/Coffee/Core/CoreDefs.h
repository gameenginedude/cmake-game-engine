#pragma once

#include <cstdint>
namespace Coffee {
namespace Core {

//
struct WindowConfig {
  uint16_t width{};
  uint16_t height{};
  const char *name{};
};

// time data (in the video)
struct FrameData {
  double elapsed_S = 0.;   // time elapsed in sec
  double delta_S = 0.0166; // delta in sec
};

} // namespace Core
} // namespace Coffee
