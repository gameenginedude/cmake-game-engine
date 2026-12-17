#pragma once

#include "Coffee/Core/CoreDefs.h"
#include "Coffee/Events/Observer.h"
#include <GLFW/glfw3.h>

namespace Coffee {
namespace Core {
class Window : public Events::Publisher {
public:
  static Window &Get() {
    static Window instance;
    return instance;
  }

  Window(const Window &) = delete;
  Window &operator=(const Window &) = delete;
  Window(Window &&) = delete;
  Window &operator=(Window &&) = delete;

  void Create(const WindowConfig &);
  void PollEvents() const;

private:
  Window();
  ~Window();

  void SetCallbacks();

private:
  GLFWwindow *m_window = nullptr;
};

} // namespace Core

} // namespace Coffee
