#include "Coffee/Logs.h"
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS

#include "Coffee/Renderer/Renderer.h"
// #include <vulkan/vulkan.h>

#if defined(__INTELLISENSE__) || !defined(USE_CPP20_MODULES)
#include <vulkan/vulkan_raii.hpp>
#else
import vulkan_hpp;
#endif

namespace Coffee {
namespace Gfx {

vk::Instance vkInstance;

Renderer::Renderer() { COFFEE_PRINT("Renderer Created"); }
Renderer::~Renderer() {
  if (vkInstance)
    vkInstance.destroy();
  COFFEE_PRINT("Renderer Destroyed");
}

void Renderer::Init() {
  // --- IGNORE THIS BLOCK ---
  // constexpr vk::ApplicationInfo appInfo{
  //     .pApplicationName = "Hello Triangle",
  //     .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
  //     .pEngineName = "No Engine",
  //     .engineVersion = VK_MAKE_VERSION(1, 0, 0),
  //     .apiVersion = vk::ApiVersion14};
  //
  // vk::InstanceCreateInfo createInfo{.pApplicationInfo = &appInfo};
  //
  // vkInstance = vk::createInstance(createInfo);
  //
  // if (vkInstance)
  //   COFFEE_PRINT("Vulkan inited!");
}

} // namespace Gfx
} // namespace Coffee
