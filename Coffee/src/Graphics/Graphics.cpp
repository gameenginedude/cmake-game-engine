#include "Coffee/Graphics/Graphics.h"
#include "Coffee/Loaders/ShaderLoader.h"
#include "Coffee/Logs.h"
#include "Coffee/Memory/Memory.h"
#include "Coffee/Renderer/Renderer.h"

namespace Coffee {
namespace Gfx {

Graphics::Graphics() { COFFEE_PRINT("Graphics Created"); }
Graphics::~Graphics() { COFFEE_PRINT("Graphics Destroyed"); }

void Graphics::Init() {
  m_renderer = &Renderer::Get();
  m_renderer->Init();
}

void Graphics::InitializeGraphics(OSWindow *window,
                                  const GraphicsConfig &gfxConf) {
  // takes in window info, graphics config as set by the game developer, and
  // initializes required render passes, pipelines, shaders, etc

  // below dumb example initializes a basic material color pass
  ShaderModule basicMaterialShaders{};

  // takes in shader files (copied to ./install dir by cmake. at runtime, the
  // app will be in ./install/bin so we go one dir up to ./install/share) and
  // compiles it to bytecode
  Loaders::LoadShadersAndCompile("../share/Coffee/shaders/basic.vert",
                                 basicMaterialShaders.vertexShader);
  Loaders::LoadShadersAndCompile("../share/Coffee/shaders/basic.frag",
                                 basicMaterialShaders.fragmentShader);

  PipelineInfo basicMaterialPipeline = {
      // like some info about the material/surface properties specific to
      // pipeline type
  };

  RenderPassInfo basicMaterialPass = {
      // like some info about the attachments (like "canvas" information in
      // terms of painting analogy)
  };

  m_renderer->CreatePipeline(basicMaterialShaders, basicMaterialPipeline);
  m_renderer->CreateRenderPass(basicMaterialPass);

  COFFEE_PRINT("basic material render pass created, pipelines ready!");
  // similarly write your own pipelines / renderpasses as per your need.
}

void Graphics::PaintFrame() {
  // issues the draw command on the GPU
  m_renderer->IssueDrawCommandToGPU(Memory::Manager::GetGpuData());
};

void Graphics::RegisterScene(const Scene &scene) {
  // registers scene (copies all the scene specific data to GPU memory to get
  // ready for painting)
  //
  // in the below dumb examples, assume some data handle instead of nullptr,
  // pointing to data in the Scene
  Memory::Manager::CopyMeshRelatedDataToGPU(nullptr);
  Memory::Manager::CopyTransformsRelatedDataToGPU(nullptr);
  Memory::Manager::CopyMaterialsDataToGPU(nullptr);
}

} // namespace Gfx
} // namespace Coffee
