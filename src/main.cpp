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

#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

#include "camera.hpp"
#include "core/scope_exit.hpp"
#include "core/types.hpp"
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

using platform::Context;
using platform::Mesh;
using platform::Program;
using platform::Renderer;
using platform::Texture;
using platform::Window;

// NOLINTNEXTLINE(readability-function-cognitive-complexity)
int main() {
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
    spdlog::error("SDL: failed to initialize: {}.", SDL_GetError());
    return EXIT_FAILURE;
  }
  const auto sdl_guard{ScopeExit{[] { SDL_Quit(); }}};

  const char *base_path{SDL_GetBasePath()};
  if (base_path == nullptr) {
    spdlog::error("SDL: failed to get base path: {}.", SDL_GetError());
    return EXIT_FAILURE;
  }
  const std::filesystem::path assets{std::filesystem::path{base_path} / "assets"};

  auto window{Window::Create("sandbox", 1'280, 720)};
  if (!window) {
    return EXIT_FAILURE;
  }

  auto context{Context::Create(window)};
  if (!context) {
    return EXIT_FAILURE;
  }

  Context::SetVSync(Context::VSyncMode::Enabled);

  window->Show();

  Renderer::SetMultisampling(true);

  const MeshData cube_mesh_data{primitives::MakeCube()};
  auto cube_mesh{Mesh::Create(cube_mesh_data.vertices, cube_mesh_data.elements)};
  if (!cube_mesh) {
    return EXIT_FAILURE;
  }

  const MeshData plane_mesh_data{primitives::MakePlane()};
  auto plane_mesh{Mesh::Create(plane_mesh_data.vertices, plane_mesh_data.elements)};
  if (!plane_mesh) {
    return EXIT_FAILURE;
  }

  auto diffuse_texture{Texture::Create(assets / "textures/checkerboard.png", Texture::ColorSpace::SRGB)};
  if (!diffuse_texture.has_value()) {
    return EXIT_FAILURE;
  }

  auto lit_program{Program::Create(assets / "shaders/lit.vert.glsl", assets / "shaders/lit.frag.glsl")};
  if (!lit_program.has_value()) {
    return EXIT_FAILURE;
  }

  auto unlit_program{Program::Create(assets / "shaders/unlit.vert.glsl", assets / "shaders/unlit.frag.glsl")};
  if (!unlit_program.has_value()) {
    return EXIT_FAILURE;
  }

  const glm::vec3 ambient_light{0.02F, 0.02F, 0.02F};

  const std::vector<PointLight> point_lights{
      PointLight{
          .position = {2.0F, 1.0F, 2.0F},
          .range = 8.0F,
          .color = {1.0F, 0.0F, 0.0F},
          .intensity = 1.0F,
      },
      PointLight{
          .position = {-2.0F, 1.0F, -2.0F},
          .range = 8.0F,
          .color = {0.0F, 0.0F, 1.0F},
          .intensity = 1.0F,
      },
  };

  const std::vector<DirectionalLight> directional_lights{
      // DirectionalLight{
      //     .direction = {0.0F, -1.0F, 0.0F},
      //     .color = {1.0F, 1.0F, 1.0F},
      //     .intensity = 1.0F,
      // },
  };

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

    Renderer::SetFaceCulling(true);
    Renderer::SetDepthTesting(true);
    Renderer::SetFramebufferSRGB(true);

    Renderer::SetViewport(0, 0, w, h);
    Renderer::SetClearColor({0.0F, 0.0F, 0.0F, 1.0F});
    Renderer::Clear();

    const f32 aspect_ratio{static_cast<f32>(w) / static_cast<f32>(h)};

    const glm::mat4 view{camera.ComputeViewMatrix()};
    const glm::mat4 projection{camera.ComputeProjectionMatrix(aspect_ratio)};

    diffuse_texture->Bind(0);

    lit_program->Use();
    lit_program->SetUniform("u_projection", projection);
    lit_program->SetUniform("u_view", view);

    lit_program->SetUniform("u_camera_position", camera.position);

    lit_program->SetUniform("u_diffuse_texture", 0);

    lit_program->SetUniform("u_ambient_light", ambient_light);

    lit_program->SetUniform("u_point_light_count", static_cast<i32>(point_lights.size()));
    for (usize i{}; i < point_lights.size(); ++i) {
      const std::string light_uniform{"u_point_lights[" + std::to_string(i) + "]."};
      lit_program->SetUniform(light_uniform + "position", point_lights.at(i).position);
      lit_program->SetUniform(light_uniform + "color", point_lights.at(i).color);
      lit_program->SetUniform(light_uniform + "intensity", point_lights.at(i).intensity);
      lit_program->SetUniform(light_uniform + "range", point_lights.at(i).range);
    }

    lit_program->SetUniform("u_directional_light_count", static_cast<i32>(directional_lights.size()));
    for (usize i{}; i < directional_lights.size(); ++i) {
      const std::string light_uniform{"u_directional_lights[" + std::to_string(i) + "]."};
      lit_program->SetUniform(light_uniform + "direction", directional_lights.at(i).direction);
      lit_program->SetUniform(light_uniform + "color", directional_lights.at(i).color);
      lit_program->SetUniform(light_uniform + "intensity", directional_lights.at(i).intensity);
    }

    {
      glm::mat4 model{glm::mat4{1.0F}};
      model = glm::scale(model, {10.0F, 1.0F, 10.0F});
      lit_program->SetUniform("u_model", model);
      lit_program->SetUniform("u_normal_matrix", glm::transpose(glm::inverse(glm::mat3{model})));
      plane_mesh->Draw();
    }

    {
      glm::mat4 model{glm::mat4{1.0F}};
      model = glm::translate(model, {0.0F, 2.0F, 0.0F});
      model = glm::rotate(model, time, {1.0F, 1.0F, 1.0F});
      model = glm::scale(model, {1.0F, 1.0F, 1.0F});
      lit_program->SetUniform("u_model", model);
      lit_program->SetUniform("u_normal_matrix", glm::transpose(glm::inverse(glm::mat3{model})));
      cube_mesh->Draw();
    }

    unlit_program->Use();

    unlit_program->SetUniform("u_projection", projection);
    unlit_program->SetUniform("u_view", view);

    for (usize i{}; i < point_lights.size(); ++i) {
      glm::mat4 model{glm::mat4{1.0F}};
      model = glm::translate(model, point_lights.at(i).position);
      unlit_program->SetUniform("u_model", model);
      unlit_program->SetUniform("u_color", point_lights.at(i).color);
      cube_mesh->Draw();
    }

    Context::SwapBuffers(window);
  }

  return EXIT_SUCCESS;
}
