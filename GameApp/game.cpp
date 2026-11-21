
#include "Coffee/Coffee.h"

#include <string_view>

using namespace Coffee;

struct MovePlayer {
  MovePlayer(Gfx::GameObject *gameObj) : gameObjectPtr(gameObj) {
    // gameObjectPtr is initialized with value "gameObj" as soon as the
    // MovePlayer object is created!!!!
  }
  void operator()(const Core::FrameData &frameData) { gameObjectPtr->Move(); }
  Gfx::GameObject *gameObjectPtr;
};

void OnUpdate(const Core::FrameData &frameData) {
  COFFEE_PRINT("Time elapsed: " << frameData.elapsed_S);
}

int main() {
  Core::Application &engine = Core::Application::Get();
  Loaders::GltfLoader loader{};

  std::string_view filePath = "some/path/to/your/3dModel.gltf";
  Loaders::CppFriendlyFormat fileData;

  Gfx::Scene scene{};

  loader.LoadFrom3DFile(filePath, fileData);
  loader.ExtractSceneInfoFrom3DFile(fileData, scene);

  Gfx::GameObject *playerCharacter =
      scene.FindGameObjectByName("player-character");

  MovePlayer movePlayer{playerCharacter};

  engine.Start(movePlayer);

  Core::AppContext ctx;
  engine.GetContext(ctx);

  // engine.Start(OnUpdate);
  engine.Start(movePlayer);

  ctx.graphics->RegisterScene(scene);
  ctx.graphics->PaintFrame();

  engine.Stop(); // optional, the destroy will stop engine anyway.
  engine.Destroy();

  return 0;
}
