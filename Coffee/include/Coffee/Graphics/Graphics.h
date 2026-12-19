#pragma once

#include "Coffee/Events/Event.h"
#include "Coffee/Events/MouseEvents.h"
#include "Coffee/Events/Observer.h"
#include "Coffee/Events/WindowEvents.h"
#include "Coffee/Graphics/Scene.h"
#include "Coffee/Logs.h"
#include <concepts>
#include <cstdint>
#include <functional>

namespace Coffee {
namespace Gfx {

class Renderer;
class OSWindow;

// NOTE: graphics systems design can be vastly different among different
// engines. this is just a very dumb example.

struct GraphicsConfig {
  // user defined config, very surface level, like which materials should
  // render? setting individual properties of materials, manage textures, high
  // level rendering settings
};

class Graphics : public Events::Subscriber {
public:
  static Graphics &Get() {
    static Graphics instance;
    return instance;
  }

  Graphics(const Graphics &) = delete;
  Graphics &operator=(const Graphics &) = delete;
  Graphics(Graphics &&) = delete;
  Graphics &operator=(Graphics &&) = delete;

  void OnEvent(Events::Event &event) override {
    using namespace Events;

    auto handleMouseMoveLambda = [this](MouseMovedEvent &mouseMove) -> bool {
      COFFEE_PRINT("Graphics class:: MouseMove detected:: X : "
                   << mouseMove.GetMouseXY().x
                   << ", Y : " << mouseMove.GetMouseXY().y << "\n");
      return true;
    };

    auto handleMouseClickedLambda =
        [this](MouseClickedEvent &mouseClick) -> bool {
      COFFEE_PRINT("Graphics class:: MouseClick detected:: X : "
                   << mouseClick.GetMouseXY().x
                   << ", Y : " << mouseClick.GetMouseXY().y << '\n'
                   << mouseClick.GetMouseButtonTypeName()
                   << " button clicked!\n");
      return true;
    };

    auto handleWindowSizeLamdba =
        [this](WindowResizedEvent &windowSize) -> bool {
      COFFEE_PRINT("Graphics class:: WindowResize detected:: W : "
                   << windowSize.GetWindowSize().width
                   << ", H : " << windowSize.GetWindowSize().height << '\n');
      return true;
    };

    Dispatcher eventDispatcher{event};

    eventDispatcher.Dispatch<MouseMovedEvent>(handleMouseMoveLambda);
    eventDispatcher.Dispatch<MouseClickedEvent>(handleMouseClickedLambda);
    eventDispatcher.Dispatch<WindowResizedEvent>(handleWindowSizeLamdba);
  }

  void Init();
  // registers the scene (sets the active scene that needs to be painted in the
  // current frame). probably in the gfxConfig, they can set which camera(s) to
  // use etc
  void RegisterScene(const Scene &scene);
  // paints frame based on the settings in the InitializeGraphics method
  void PaintFrame();

private:
  Graphics();
  ~Graphics();

private:
  // 3 methods below assume a simple setup
  //
  //  initialize graphics, where client
  // specifies window, gfxConf like all the rendering settings (including
  // renderpasses to use, custom shaders for some peipelines etc)
  void InitializeGraphics(OSWindow *window, const GraphicsConfig &gfxConf);

private:
  Renderer *m_renderer = nullptr;
};

} // namespace Gfx
} // namespace Coffee
