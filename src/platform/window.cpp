#include "window.hpp"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_video.h>
#include <spdlog/spdlog.h>

#include <array>
#include <cassert>
#include <optional>
#include <utility>

#include "core/types.hpp"

namespace platform {

Window::~Window() { Reset(); }

Window::Window(Window &&other) noexcept
    : m_handle{std::exchange(other.m_handle, nullptr)} {}

Window &Window::operator=(Window &&other) noexcept {
  if (this != &other) {
    Reset();
    m_handle = std::exchange(other.m_handle, nullptr);
  }

  return *this;
}

std::optional<Window> Window::Create(const char *title, i32 width, i32 height) {
  constexpr std::array<std::pair<SDL_GLAttr, i32>, 9> attributes{
      {
          {SDL_GL_CONTEXT_MAJOR_VERSION, 4},
          {SDL_GL_CONTEXT_MINOR_VERSION, 6},
          {SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE},
          {SDL_GL_DOUBLEBUFFER, 1},
          {SDL_GL_DEPTH_SIZE, 24},
          {SDL_GL_STENCIL_SIZE, 8},
          {SDL_GL_MULTISAMPLEBUFFERS, 1},
          {SDL_GL_MULTISAMPLESAMPLES, 4},
          {SDL_GL_FRAMEBUFFER_SRGB_CAPABLE, 1},
      },
  };

  for (const auto &[key, value] : attributes) {
    if (!SDL_GL_SetAttribute(key, value)) {
      spdlog::error("Window: failed to set OpenGL attribute {}: {}.", static_cast<i32>(key), SDL_GetError());
      return std::nullopt;
    }
  }

  const SDL_WindowFlags flags{SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN};
  SDL_Window *handle{SDL_CreateWindow(title, width, height, flags)};
  if (handle == nullptr) {
    spdlog::error("Window: failed to create SDL window: {}.", SDL_GetError());
    return std::nullopt;
  }

  return std::optional<Window>{Window{handle}};
}

void Window::Show() {
  assert(m_handle != nullptr);
  SDL_SetWindowPosition(m_handle, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
  SDL_ShowWindow(m_handle);
}

void Window::SetFullscreen(bool enabled) {
  assert(m_handle != nullptr);
  if (!SDL_SetWindowFullscreen(m_handle, enabled)) {
    spdlog::error("Window: failed to set fullscreen mode: {}.", SDL_GetError());
  }
}

void Window::ToggleFullscreen() {
  assert(m_handle != nullptr);
  const bool is_fullscreen{static_cast<bool>(SDL_GetWindowFlags(m_handle) & SDL_WINDOW_FULLSCREEN)};
  if (!SDL_SetWindowFullscreen(m_handle, !is_fullscreen)) {
    spdlog::error("Window: failed to set fullscreen mode: {}.", SDL_GetError());
  }
}

std::pair<i32, i32> Window::GetSize() const {
  i32 width{};
  i32 height{};
  SDL_GetWindowSizeInPixels(m_handle, &width, &height);

  return std::pair<i32, i32>{width, height};
}

SDL_Window *Window::GetHandle() const { return m_handle; }

Window::Window(SDL_Window *handle)
    : m_handle{handle} {}

void Window::Reset() {
  if (m_handle == nullptr) {
    return;
  }

  SDL_DestroyWindow(m_handle);
  m_handle = nullptr;
}

} // namespace platform
