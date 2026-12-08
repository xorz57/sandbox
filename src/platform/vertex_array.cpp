#include "vertex_array.hpp"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

#include <cassert>
#include <optional>
#include <utility>

#include "buffer.hpp"
#include "core/types.hpp"

namespace platform {

namespace {

[[nodiscard]] bool SetAttributeFormat(u32 handle, const VertexArray::Attribute &attribute) {
  const u32 location{attribute.location};
  const i32 component_count{attribute.component_count};
  const auto normalized{static_cast<GLboolean>(attribute.normalized ? GL_TRUE : GL_FALSE)};
  const u32 offset{attribute.offset};

  switch (attribute.type) {
    using enum VertexArray::Attribute::Type;
  case F32:
    glVertexArrayAttribFormat(handle, location, component_count, GL_FLOAT, normalized, offset);
    return true;
  case I32:
    glVertexArrayAttribIFormat(handle, location, component_count, GL_INT, offset);
    return true;
  case U32:
    glVertexArrayAttribIFormat(handle, location, component_count, GL_UNSIGNED_INT, offset);
    return true;
  }
  spdlog::error("VertexArray: invalid attribute type.");
  return false;
}

} // namespace

VertexArray::~VertexArray() { Reset(); }

VertexArray::VertexArray(VertexArray &&other) noexcept
    : m_handle{std::exchange(other.m_handle, 0)} {}

VertexArray &VertexArray::operator=(VertexArray &&other) noexcept {
  if (this != &other) {
    Reset();
    m_handle = std::exchange(other.m_handle, 0);
  }

  return *this;
}

std::optional<VertexArray> VertexArray::Create() {
  u32 handle{};
  glCreateVertexArrays(1, &handle);
  if (handle == 0) {
    spdlog::error("VertexArray: failed to create OpenGL vertex array.");
    return std::nullopt;
  }

  return std::optional<VertexArray>{VertexArray{handle}};
}

void VertexArray::SetVertexBuffer(u32 binding_index, const Buffer &buffer, i32 stride, isize offset) const {
  assert(m_handle != 0);
  glVertexArrayVertexBuffer(m_handle, binding_index, buffer.GetHandle(), offset, stride);
}

void VertexArray::SetIndexBuffer(const Buffer &buffer) const {
  assert(m_handle != 0);
  glVertexArrayElementBuffer(m_handle, buffer.GetHandle());
}

void VertexArray::SetAttribute(const Attribute &attribute) const {
  assert(m_handle != 0);

  if (!SetAttributeFormat(m_handle, attribute)) {
    return;
  }

  glVertexArrayAttribBinding(m_handle, attribute.location, attribute.binding_index);
  glEnableVertexArrayAttrib(m_handle, attribute.location);
}

void VertexArray::Bind() const {
  assert(m_handle != 0);
  glBindVertexArray(m_handle);
}

u32 VertexArray::GetHandle() const { return m_handle; }

VertexArray::VertexArray(u32 handle)
    : m_handle{handle} {}

void VertexArray::Reset() {
  if (m_handle == 0) {
    return;
  }

  glDeleteVertexArrays(1, &m_handle);
  m_handle = 0;
}

} // namespace platform
