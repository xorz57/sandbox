#include "context.hpp"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_video.h>
#include <glad/gl.h>
#include <spdlog/spdlog.h>

#include <optional>
#include <utility>

#include "core/scope_exit.hpp"
#include "core/types.hpp"
#include "platform/window.hpp"

namespace platform {

namespace {

[[nodiscard]] std::optional<i32> ToSwapInterval(Context::VSyncMode mode) {
  switch (mode) {
    using enum Context::VSyncMode;
  case Disabled:
    return 0;
  case Enabled:
    return 1;
  case Adaptive:
    return -1;
  default:
    spdlog::error("Context: invalid vertical synchronization mode.");
    return std::nullopt;
  }
}

} // namespace

Context::~Context() { Reset(); }

Context::Context(Context &&other) noexcept
    : m_handle{std::exchange(other.m_handle, nullptr)} {}

Context &Context::operator=(Context &&other) noexcept {
  if (this != &other) {
    Reset();
    m_handle = std::exchange(other.m_handle, nullptr);
  }

  return *this;
}

std::optional<Context> Context::Create(const std::optional<Window> &window) {
  if (!window) {
    return std::nullopt;
  }

  SDL_GLContext handle{SDL_GL_CreateContext(window->GetHandle())};
  if (handle == nullptr) {
    spdlog::error("Context: failed to create OpenGL context: {}.", SDL_GetError());
    return std::nullopt;
  }
  ScopeExit context_guard{[handle] { SDL_GL_DestroyContext(handle); }};

  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
  if (gladLoadGL(reinterpret_cast<GLADloadfunc>(SDL_GL_GetProcAddress)) == 0) {
    spdlog::error("Context: failed to initialize GLAD.");
    return std::nullopt;
  }

  context_guard.Release();

  return std::optional<Context>{Context{handle}};
}

void Context::SetVSync(VSyncMode mode) {
  const auto interval{ToSwapInterval(mode)};
  if (!interval) {
    return;
  }

  if (SDL_GL_SetSwapInterval(*interval)) {
    return;
  }

  spdlog::error("Context: failed to set vertical synchronization mode: {}.", SDL_GetError());
}

void Context::SwapBuffers(const std::optional<Window> &window) {
  if (!window) {
    return;
  }

  SDL_GL_SwapWindow(window->GetHandle());
}

SDL_GLContext Context::GetHandle() const { return m_handle; }

Context::Context(SDL_GLContext handle)
    : m_handle{handle} {}

void Context::Reset() {
  if (m_handle == nullptr) {
    return;
  }

  SDL_GL_DestroyContext(m_handle);
  m_handle = nullptr;
}

} // namespace platform
