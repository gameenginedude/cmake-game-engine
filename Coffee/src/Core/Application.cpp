#include "Coffee/Core/Application.h"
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

  StartGame();
}
void Application::Stop() { StopGame(); }

void Application::StartGame() {
  m_isGameStillRunning = true;
  while (m_isGameStillRunning) {
    // The Game Loop.

    m_window->PollEvents();
    // Update all the data specific to the frame, and then paint the frame

    FrameData timeData = m_time->UpdateFrameTime();
    // let the game dev use this area
    //
    // onUpdate(timeData);
  }
}
void Application::StopGame() { m_isGameStillRunning = false; }

} // namespace Core
} // namespace Coffee
