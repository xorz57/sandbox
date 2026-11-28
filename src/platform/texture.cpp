#include "texture.hpp"

#include <glad/gl.h>
#include <spdlog/spdlog.h>
#include <stb/stb_image.h>

#include <cassert>
#include <filesystem>
#include <optional>
#include <utility>

#include "scope_exit.hpp"
#include "types.hpp"

namespace platform {

namespace {

struct PixelFormat {
  u32 internal_format{};
  u32 format{};
  u32 type{};
};

} // namespace

Texture::~Texture() { Reset(); }

Texture::Texture(Texture &&other) noexcept
    : m_handle{std::exchange(other.m_handle, 0)} {}

Texture &Texture::operator=(Texture &&other) noexcept {
  if (this != &other) {
    Reset();
    m_handle = std::exchange(other.m_handle, 0);
  }

  return *this;
}

std::optional<Texture> Texture::Create(const std::filesystem::path &path, ColorSpace color_space) {
  stbi_set_flip_vertically_on_load(1);

  i32 w{};
  i32 h{};
  i32 n{};
  stbi_uc *pixels{stbi_load(path.string().c_str(), &w, &h, &n, 0)};
  if (pixels == nullptr) {
    spdlog::error("Texture: failed to load '{}': {}.", path.string(), stbi_failure_reason());
    return std::nullopt;
  }
  ScopeExit pixels_guard{[pixels] { stbi_image_free(pixels); }};

  i32 max_texture_size{};
  glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_texture_size);
  if (w > max_texture_size || h > max_texture_size) {
    spdlog::error("Texture: size {}x{} exceeds the maximum supported size of {}.", w, h, max_texture_size);
    return std::nullopt;
  }

  PixelFormat pixel_format{};

  const bool srgb{color_space == ColorSpace::SRGB};

  switch (n) {
  case 1:
    pixel_format.internal_format = GL_R8;
    pixel_format.format = GL_RED;
    pixel_format.type = GL_UNSIGNED_BYTE;
    break;
  case 2:
    pixel_format.internal_format = GL_RG8;
    pixel_format.format = GL_RG;
    pixel_format.type = GL_UNSIGNED_BYTE;
    break;
  case 3:
    pixel_format.internal_format = srgb ? GL_SRGB8 : GL_RGB8;
    pixel_format.format = GL_RGB;
    pixel_format.type = GL_UNSIGNED_BYTE;
    break;
  case 4:
    pixel_format.internal_format = srgb ? GL_SRGB8_ALPHA8 : GL_RGBA8;
    pixel_format.format = GL_RGBA;
    pixel_format.type = GL_UNSIGNED_BYTE;
    break;
  default:
    return std::nullopt;
  }

  u32 handle{};
  glCreateTextures(GL_TEXTURE_2D, 1, &handle);
  if (handle == 0) {
    spdlog::error("Texture: failed to create OpenGL texture.");
    return std::nullopt;
  }

  glTextureStorage2D(handle, 1, pixel_format.internal_format, w, h);

  i32 previous_unpack_alignment{};
  glGetIntegerv(GL_UNPACK_ALIGNMENT, &previous_unpack_alignment);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  ScopeExit unpack_alignment_guard{[previous_unpack_alignment] {
    glPixelStorei(GL_UNPACK_ALIGNMENT, previous_unpack_alignment);
  }};

  glTextureSubImage2D(handle, 0, 0, 0, w, h, pixel_format.format, pixel_format.type, pixels);

  glTextureParameteri(handle, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTextureParameteri(handle, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

  glTextureParameteri(handle, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTextureParameteri(handle, GL_TEXTURE_WRAP_T, GL_REPEAT);

  return std::optional<Texture>{Texture{handle}};
}

void Texture::Bind(u32 unit) const {
  assert(m_handle != 0);
  glBindTextureUnit(unit, m_handle);
}

void Texture::Unbind(u32 unit) { glBindTextureUnit(unit, 0); }

u32 Texture::GetHandle() const { return m_handle; }

Texture::Texture(u32 handle)
    : m_handle{handle} {}

void Texture::Reset() {
  if (m_handle == 0) {
    return;
  }

  glDeleteTextures(1, &m_handle);
  m_handle = 0;
}

} // namespace platform
