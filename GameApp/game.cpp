
#include "Coffee/Coffee.h"
#include "Coffee/Core/CoreDefs.h"
#include "Coffee/Events/Event.h"
#include "Coffee/Events/MouseEvents.h"

#include <iostream>
#include <string_view>

using namespace Coffee;

class GameSystem : public Core::Lifecycle {
public:
  bool HandleMouseClick(Events::MouseClickedEvent &click) {
    // click event
    return true;
  }

  void OnEvent(Events::Event &event) override {
    Events::Dispatcher dispatcher{event};
    dispatcher.Dispatch<Events::MouseClickedEvent>(
        [this](Events::MouseClickedEvent &click) {
          return HandleMouseClick(click);
        });
  }

  void OnStart() override {}
  void OnUpdate(Core::FrameData &) override {}
  void OnRender(Core::FrameData &) override {}
  void OnStop() override {}
};

// class UISystem : public Core::Lifecycle {};
// class AudioSystem : public Core::Lifecycle {};
// class DialogueSystem : public Core::Lifecycle {};
// class CombatSystem : public Core::Lifecycle {};

int main() {
  Core::Application &engine = Core::Application::Get();
  Loaders::CppFriendlyFormat fileData{};

  Loaders::GltfLoader loader{};
  std::string_view filePath = "some/path/to/your/3dModel.gltf";
  loader.LoadFrom3DFile(filePath, fileData);

  Gfx::Scene scene{};
  loader.ExtractSceneInfoFrom3DFile(fileData, scene);
  Gfx::GameObject *playerCharacter =
      scene.FindGameObjectByName("player-character");

  Core::AppContext ctx;
  engine.GetContext(ctx);
  ctx.graphics->RegisterScene(scene);

  engine.Start();
  ctx.graphics->PaintFrame();

  engine.Stop();

  return 0;
}
