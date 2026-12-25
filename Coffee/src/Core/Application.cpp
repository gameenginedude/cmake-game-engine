#include "Coffee/Core/Application.h"
#include "Coffee/Core/Lifecycle.h"
#include "Coffee/Core/Time.h"
#include "Coffee/Core/Window.h"
#include "Coffee/Graphics/Graphics.h"
#include "Coffee/Logs.h"
#include <cassert>

namespace Coffee {
namespace Core {

Application::Application() {
  m_window = &Window::Get();
  m_graphics = &Gfx::Graphics::Get();
  m_time = &Time::Get();

  COFFEE_PRINT("Application Created");
}
Application::~Application() { COFFEE_PRINT("Application Destroyed"); }

Application &Application::Get() {
  static Application instance;
  return instance;
}

void Application::Start() {
  // window stuff

  m_window->Create({.width = 1920, .height = 1080, .name = "Game Window"});
  m_graphics->Init();

  Application &app = Application::Get();

  m_window->AddSubscriber(&app);
  m_window->AddSubscriber(m_graphics);

  for (auto *sub : m_subscribers) {
    if (sub->IsLifecycleType()) {
      static_cast<Lifecycle *>(sub)->OnStart();
    }
  }

  StartGame();
}
void Application::Stop() {
  StopGame();

  for (auto *sub : m_subscribers) {
    if (sub->IsLifecycleType()) {
      static_cast<Lifecycle *>(sub)->OnStop();
    }
  }
}

void Application::StartGame() {
  m_isGameStillRunning = true;
  while (m_isGameStillRunning) {
    // The Game Loop.

    m_window->PollEvents();
    // Update all the data specific to the frame, and then paint the frame

    FrameData timeData = m_time->UpdateFrameTime();

    for (auto *sub : m_subscribers) {
      if (sub->IsLifecycleType()) {
        static_cast<Lifecycle *>(sub)->OnUpdate(timeData);
      }
    }

    for (auto *sub : m_subscribers) {
      if (sub->IsLifecycleType()) {
        static_cast<Lifecycle *>(sub)->OnRender(timeData);
      }
    }
  }
}
void Application::StopGame() { m_isGameStillRunning = false; }

} // namespace Core
} // namespace Coffee
