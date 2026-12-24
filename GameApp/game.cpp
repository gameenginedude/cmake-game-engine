
#include "Coffee/Coffee.h"

#include <iostream>
#include <string_view>

using namespace Coffee;

class GameSystem {};

class UISystem {};

class AudioSystem {};

class DialogueSystem {};

class CombatSystem {};

// ... so on...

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
