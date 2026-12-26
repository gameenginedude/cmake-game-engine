
#include "Coffee/Coffee.h"

#include <iostream>
#include <string_view>

using namespace Coffee;
using namespace Events;
using namespace Core;

class GameSystem : public Lifecycle {
public:
  bool HandleMouseClick(MouseClickedEvent &click) {
    if (click.GetMouseButtonType() == MouseButtonType::Middle) {
      playerCharacter->Move();
    }

    return true;
  }
  void OnEvent(Event &event) override {
    Dispatcher dispatch{event};
    dispatch.Dispatch<MouseClickedEvent>(
        [this](MouseClickedEvent &click) { return HandleMouseClick(click); });
  }
  void OnStart() override {
    Loaders::CppFriendlyFormat fileData{};
    Loaders::GltfLoader loader{};
    std::string_view filePath = "some/path/to/your/3dModel.gltf";
    loader.LoadFrom3DFile(filePath, fileData);
    loader.ExtractSceneInfoFrom3DFile(fileData, scene);
    playerCharacter = scene.FindGameObjectByName("player-character");
    engine.GetContext(ctx);
    ctx.graphics->RegisterScene(scene);
  }
  void OnUpdate(FrameData &) override {}
  void OnRender(FrameData &) override {
    // runs inside game loop
    // ctx.graphics->PaintFrame();
  }
  void OnStop() override {}

private:
  Gfx::Scene scene{};
  Gfx::GameObject *playerCharacter;
  Application &engine = Application::Get();
  AppContext ctx{};
};

class UISystem : public Lifecycle {
  bool HandleMouseClick(MouseClickedEvent &click) {
    if (click.GetMouseXY().x < 100 && click.GetMouseXY().y < 100 &&
        click.GetMouseButtonType() == MouseButtonType::Left) {
      engine.Stop();
    }

    return false;
  }

  void OnEvent(Event &event) override {
    Dispatcher dispatch{event};
    dispatch.Dispatch<MouseClickedEvent>(
        [this](MouseClickedEvent &click) { return HandleMouseClick(click); });
  }
  void OnStart() override {}
  void OnUpdate(FrameData &) override {}
  void OnRender(FrameData &) override {}
  void OnStop() override {}

private:
  Application &engine = Application::Get();
};
// class AudioSystem : public Lifecycle {};
// class DialogueSystem : public Lifecycle {};
// class CombatSystem : public Lifecycle {};

int main() {
  Application &engine = Application::Get();

  UISystem ui{};
  GameSystem game{};

  engine.SubscribeLifecycle(&ui);
  engine.SubscribeLifecycle(&game);

  engine.Start();

  return 0;
}
