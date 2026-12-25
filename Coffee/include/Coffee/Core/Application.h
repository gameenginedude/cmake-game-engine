#pragma once

#include "Coffee/Core/CoreDefs.h"
#include "Coffee/Core/Lifecycle.h"
#include "Coffee/Events/Observer.h"
#include "Coffee/Graphics/Graphics.h"
#include "Coffee/Logs.h"
#include <cassert>
#include <functional>
#include <stdexcept>

namespace Coffee {
namespace Core {

class Window;
class Time;

struct AppContext {
  Window *window{};
  Gfx::Graphics *graphics{};
};

class Application : public Events::Subscriber, public Events::Publisher {
public:
  using OnUpdateFunc = std::function<void(const FrameData &)>;

public:
  static Application &Get();

  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;
  Application(Application &&) = delete;
  Application &operator=(Application &&) = delete;

  void OnEvent(Events::Event &event) override {
    Get().PublishEvent(event); // publish to Application's subscribers ??
  }

  void Start();
  // optional, the Destroy will stop engine anyway. but if ya wanna get
  // some diagnostics before destroying, you can use this.
  void Stop();

  inline void GetContext(AppContext &ctx) const {
    if (!m_window || !m_graphics) {
      throw std::runtime_error("Window or Graphics nullptr");
    }

    ctx.window = m_window;
    ctx.graphics = m_graphics;
  }

private:
  Application();
  ~Application();

  void StartGame();
  void StopGame();

  // helper method to subscribe lifecycle instances
  void SubscribeLifecycle(Lifecycle *lifecycle) {
    assert(lifecycle->IsLifecycleType() && "pass lifecycle ptrs only!!");

    Get().AddSubscriber(lifecycle);
  }

private:
  bool m_isGameStillRunning = false;

  Window *m_window{};
  Time *m_time{};
  Gfx::Graphics *m_graphics{};
};

} // namespace Core
} // namespace Coffee
