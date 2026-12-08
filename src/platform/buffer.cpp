#include "buffer.hpp"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

#include <cstddef>
#include <optional>
#include <span>
#include <utility>

#include "core/types.hpp"

namespace platform {

Buffer::~Buffer() { Reset(); }

Buffer::Buffer(Buffer &&other) noexcept
    : m_handle{std::exchange(other.m_handle, 0)},
      m_size{std::exchange(other.m_size, 0)} {}

Buffer &Buffer::operator=(Buffer &&other) noexcept {
  if (this != &other) {
    Reset();
    m_handle = std::exchange(other.m_handle, 0);
    m_size = std::exchange(other.m_size, 0);
  }

  return *this;
}

std::optional<Buffer> Buffer::Create(std::span<const std::byte> data) {
  if (data.empty()) {
    spdlog::error("Buffer: data must not be empty.");
    return std::nullopt;
  }

  u32 handle{};
  glCreateBuffers(1, &handle);
  if (handle == 0) {
    spdlog::error("Buffer: failed to create OpenGL buffer.");
    return std::nullopt;
  }

  glNamedBufferStorage(handle, static_cast<GLsizeiptr>(data.size_bytes()), data.data(), 0);

  return std::optional<Buffer>{Buffer{handle, data.size_bytes()}};
}

usize Buffer::GetSize() const { return m_size; }

u32 Buffer::GetHandle() const { return m_handle; }

Buffer::Buffer(u32 handle, usize size)
    : m_handle{handle},
      m_size{size} {}

void Buffer::Reset() {
  if (m_handle == 0) {
    return;
  }

  glDeleteBuffers(1, &m_handle);
  m_handle = 0;
  m_size = 0;
}

} // namespace platform
