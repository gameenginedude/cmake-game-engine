#pragma once

#include <GLFW/glfw3.h>

namespace Coffee {
namespace Core {
class Window {
public:
  static Window &Get() {
    static Window instance;
    return instance;
  }

  Window(const Window &) = delete;
  Window &operator=(const Window &) = delete;
  Window(Window &&) = delete;
  Window &operator=(Window &&) = delete;

  void Create();
  void StartGameLoop();

private:
  Window();
  ~Window();

private:
  GLFWwindow *m_window = nullptr;
};

} // namespace Core

} // namespace Coffee
