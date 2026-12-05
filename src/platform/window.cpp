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
    : m_window{std::exchange(other.m_window, nullptr)} {}

Window &Window::operator=(Window &&other) noexcept {
  if (this != &other) {
    Reset();
    m_window = std::exchange(other.m_window, nullptr);
  }

  return *this;
}

std::optional<Window> Window::Create(const char *title, i32 w, i32 h) {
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
      spdlog::error("SDL: failed to set OpenGL attribute {}: {}.", static_cast<i32>(key), SDL_GetError());
      return std::nullopt;
    }
  }

  const SDL_WindowFlags flags{SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN};
  SDL_Window *window{SDL_CreateWindow(title, w, h, flags)};
  if (window == nullptr) {
    spdlog::error("SDL: failed to create window: {}.", SDL_GetError());
    return std::nullopt;
  }

  return std::optional<Window>{Window{window}};
}

void Window::Show() {
  assert(m_window != nullptr);
  SDL_SetWindowPosition(m_window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
  SDL_ShowWindow(m_window);
}

void Window::SetFullscreen(bool fullscreen) {
  assert(m_window != nullptr);
  if (!SDL_SetWindowFullscreen(m_window, fullscreen)) {
    spdlog::error("SDL: failed to set fullscreen mode: {}.", SDL_GetError());
  }
}

void Window::ToggleFullscreen() {
  assert(m_window != nullptr);
  const bool is_fullscreen{static_cast<bool>(SDL_GetWindowFlags(m_window) & SDL_WINDOW_FULLSCREEN)};
  if (!SDL_SetWindowFullscreen(m_window, !is_fullscreen)) {
    spdlog::error("SDL: failed to set fullscreen mode: {}.", SDL_GetError());
  }
}

std::pair<i32, i32> Window::GetSize() const {
  i32 w{};
  i32 h{};
  SDL_GetWindowSizeInPixels(m_window, &w, &h);

  return std::pair<i32, i32>{w, h};
}

SDL_Window *Window::GetWindow() const { return m_window; }

Window::Window(SDL_Window *window)
    : m_window{window} {}

void Window::Reset() {
  if (m_window == nullptr) {
    return;
  }

  SDL_DestroyWindow(m_window);
  m_window = nullptr;
}

} // namespace platform
