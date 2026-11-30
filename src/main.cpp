#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_timer.h>
#include <glm/ext/scalar_constants.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <spdlog/spdlog.h>

#include <array>
#include <cstdlib>
#include <filesystem>

#include "camera.hpp"
#include "directional_light.hpp"
#include "mesh_data.hpp"
#include "platform/context.hpp"
#include "platform/mesh.hpp"
#include "platform/program.hpp"
#include "platform/renderer.hpp"
#include "platform/texture.hpp"
#include "platform/window.hpp"
#include "point_light.hpp"
#include "primitives.hpp"
#include "scope_exit.hpp"
#include "types.hpp"

// NOLINTNEXTLINE(readability-function-cognitive-complexity)
int main() {
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
    spdlog::error("SDL: failed to initialize: {}.", SDL_GetError());
    return EXIT_FAILURE;
  }
  const auto sdl_guard{ScopeExit{[] { SDL_Quit(); }}};

  // Assets are copied next to the executable at build time, so resolve them from there.
  const char *base_path{SDL_GetBasePath()};
  if (base_path == nullptr) {
    spdlog::error("SDL: failed to get base path: {}.", SDL_GetError());
    return EXIT_FAILURE;
  }
  const std::filesystem::path assets_dir{std::filesystem::path{base_path} / "assets"};

  auto window{platform::Window::Create("sandbox", 1'280, 720)};
  if (!window) {
    return EXIT_FAILURE;
  }

  auto context{platform::Context::Create(window)};
  if (!context) {
    return EXIT_FAILURE;
  }

  platform::Context::SetVSync(platform::Context::VSyncMode::Enabled);

  window->Show();

  platform::Renderer::SetMultisampling(true);

  const MeshData mesh_data{primitives::MakeCube()};

  auto mesh{platform::Mesh::Create(mesh_data.vertices, mesh_data.elements)};
  if (!mesh) {
    return EXIT_FAILURE;
  }

  auto texture{platform::Texture::Create(assets_dir / "textures/checkerboard.png", platform::Texture::ColorSpace::SRGB)};
  if (!texture.has_value()) {
    return EXIT_FAILURE;
  }

  auto blinn_phong_program{platform::Program::Create(assets_dir / "shaders/blinn_phong")};
  if (!blinn_phong_program.has_value()) {
    return EXIT_FAILURE;
  }

  auto unlit_color_program{platform::Program::Create(assets_dir / "shaders/unlit_color")};
  if (!unlit_color_program.has_value()) {
    return EXIT_FAILURE;
  }

  std::array<PointLight, 2> point_lights{
      PointLight{
          .position = {2.0F, 1.0F, 2.0F},
          .range = 8.0F,
          .color = {0.0F, 1.0F, 0.0F},
          .intensity = 1.0F,
      },
      PointLight{
          .position = {-2.0F, 1.0F, -2.0F},
          .range = 8.0F,
          .color = {0.0F, 0.0F, 1.0F},
          .intensity = 1.0F,
      },
  };

  const DirectionalLight directional_light{
      .direction = {0.0F, 1.0F, 0.0F},
      .color = {1.0F, 0.0F, 0.0F},
      .intensity = 1.0F,
  };

  const glm::vec3 ambient_light{0.02F, 0.02F, 0.02F};

  Camera camera{.position = {0.0F, 2.0F, 8.0F}};

  bool running{true};

  while (running) {
    const f32 time{static_cast<f32>(SDL_GetTicks()) / SDL_MS_PER_SECOND};

    SDL_Event event{};
#pragma region ProcessEvents
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        running = false;
        break;
      case SDL_EVENT_KEY_DOWN:
        if (!event.key.repeat && (event.key.key == SDLK_RETURN) && static_cast<bool>(event.key.mod & SDL_KMOD_ALT)) {
          window->ToggleFullscreen();
        }
        break;
      default:
        break;
      }
    }
#pragma endregion ProcessEvents

    const auto [w, h]{window->GetSize()};

    platform::Renderer::SetFaceCulling(true);
    platform::Renderer::SetDepthTesting(true);
    platform::Renderer::SetFramebufferSRGB(true);

    platform::Renderer::SetViewport(0, 0, w, h);
    platform::Renderer::SetClearColor({0.0F, 0.0F, 0.0F, 1.0F});
    platform::Renderer::Clear();

    const f32 aspect_ratio{static_cast<f32>(w) / static_cast<f32>(h)};

    const glm::mat4 view{camera.ComputeViewMatrix()};
    const glm::mat4 projection{camera.ComputeProjectionMatrix(aspect_ratio)};

    texture->Bind(0);

    blinn_phong_program->Use();
    blinn_phong_program->SetUniform("u_projection", projection);
    blinn_phong_program->SetUniform("u_view", view);
    blinn_phong_program->SetUniform("u_texture", 0);
    blinn_phong_program->SetUniform("u_point_lights[0].position", point_lights.at(0).position);
    blinn_phong_program->SetUniform("u_point_lights[0].color", point_lights.at(0).color);
    blinn_phong_program->SetUniform("u_point_lights[0].intensity", point_lights.at(0).intensity);
    blinn_phong_program->SetUniform("u_point_lights[0].range", point_lights.at(0).range);
    blinn_phong_program->SetUniform("u_point_lights[1].position", point_lights.at(1).position);
    blinn_phong_program->SetUniform("u_point_lights[1].color", point_lights.at(1).color);
    blinn_phong_program->SetUniform("u_point_lights[1].intensity", point_lights.at(1).intensity);
    blinn_phong_program->SetUniform("u_point_lights[1].range", point_lights.at(1).range);
    blinn_phong_program->SetUniform("u_directional_light.direction", directional_light.direction);
    blinn_phong_program->SetUniform("u_directional_light.color", directional_light.color);
    blinn_phong_program->SetUniform("u_directional_light.intensity", directional_light.intensity);
    blinn_phong_program->SetUniform("u_ambient_light", ambient_light);
    blinn_phong_program->SetUniform("u_camera_position", camera.position);

    {
      glm::mat4 model{glm::mat4{1.0F}};
      model = glm::translate(model, {0.0F, -0.5F, 0.0F});
      model = glm::scale(model, {8.0F, 1.0F, 8.0F});
      blinn_phong_program->SetUniform("u_model", model);
      blinn_phong_program->SetUniform("u_normal_matrix", glm::transpose(glm::inverse(glm::mat3{model})));
      mesh->Draw();
    }

    {
      glm::mat4 model{glm::mat4{1.0F}};
      model = glm::translate(model, {0.0F, 2.0F, 0.0F});
      model = glm::rotate(model, time, {1.0F, 1.0F, 1.0F});
      model = glm::scale(model, {1.0F, 1.0F, 1.0F});
      blinn_phong_program->SetUniform("u_model", model);
      blinn_phong_program->SetUniform("u_normal_matrix", glm::transpose(glm::inverse(glm::mat3{model})));
      mesh->Draw();
    }

    unlit_color_program->Use();
    unlit_color_program->SetUniform("u_projection", projection);
    unlit_color_program->SetUniform("u_view", view);

    for (usize i{}; i < point_lights.size(); ++i) {
      glm::mat4 model{glm::mat4{1.0F}};
      model = glm::translate(model, point_lights.at(i).position);
      unlit_color_program->SetUniform("u_model", model);
      unlit_color_program->SetUniform("u_color", point_lights.at(i).color);
      mesh->Draw();
    }

    platform::Context::SwapBuffers(window);
  }

  return EXIT_SUCCESS;
}
