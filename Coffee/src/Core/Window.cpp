#include "Coffee/Core/Window.h"
#include "Coffee/Events/MouseEvents.h"
#include "Coffee/Events/WindowEvents.h"
#include "Coffee/Logs.h"
#include "GLFW/glfw3.h"
#include <iostream>

namespace Coffee {
namespace Core {

Window::Window() { COFFEE_PRINT("Window Created"); }
Window::~Window() { COFFEE_PRINT("Window Destroyed"); }

void Window::Create(const WindowConfig &config) {
  if (!glfwInit())
    std::cout << "Error initing glfw" << '\n';

  /* Create a windowed mode window and its OpenGL context */
  m_window =
      glfwCreateWindow(config.width, config.height, config.name, NULL, NULL);
  if (!m_window) {
    glfwTerminate();
    // throw err
  }

  /* Make the window's context current */
  glfwMakeContextCurrent(m_window);

  SetCallbacks();
}

void Window::PollEvents() const { glfwPollEvents(); }

void Window::SetCallbacks() {
  auto setCursorPos = [](GLFWwindow *, double x, double y) {
    // Create a MouseMoveEvent and Publish!
    Events::MouseMovedEvent mouseMovedEvent{x, y};
    Window::Get().PublishEvent(mouseMovedEvent);
  };

  auto setMouseClick = [](GLFWwindow *window, int button, int action,
                          int mods) {
    // Create a MouseCLickedEvent and Publish!
    double x, y;
    Events::MouseButtonType buttonType;

    // get x & y positions undert the cursor
    glfwGetCursorPos(window, &x, &y);

    if (action == GLFW_PRESS) {
      if (button == GLFW_MOUSE_BUTTON_LEFT)
        buttonType = Events::MouseButtonType::Left;
      else if (button == GLFW_MOUSE_BUTTON_RIGHT)
        buttonType = Events::MouseButtonType::Right;
      else if (button == GLFW_MOUSE_BUTTON_MIDDLE)
        buttonType = Events::MouseButtonType::Middle;
      else
        buttonType = Events::MouseButtonType::None;
    }

    Events::MouseClickedEvent mouseClickedEvent{x, y, buttonType};
    Window::Get().PublishEvent(mouseClickedEvent);
  };

  auto setWindowSize = [](GLFWwindow *, int x, int y) {
    static Events::WindowResizedEvent windowResizedEvent{};
    windowResizedEvent.SetWindowSize(x, y);

    Window::Get().PublishEvent(windowResizedEvent);
  };

  glfwSetCursorPosCallback(m_window, setCursorPos);
  glfwSetMouseButtonCallback(m_window, setMouseClick);
  glfwSetWindowSizeCallback(m_window, setWindowSize);
}

} // namespace Core
} // namespace Coffee
