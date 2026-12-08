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
  const u32 offset{attribute.offset};

  switch (attribute.format) {
    using enum VertexArray::Attribute::Format;
  case F16x1:
    glVertexArrayAttribFormat(handle, location, 1, GL_HALF_FLOAT, GL_FALSE, offset);
    return true;
  case F16x2:
    glVertexArrayAttribFormat(handle, location, 2, GL_HALF_FLOAT, GL_FALSE, offset);
    return true;
  case F16x3:
    glVertexArrayAttribFormat(handle, location, 3, GL_HALF_FLOAT, GL_FALSE, offset);
    return true;
  case F16x4:
    glVertexArrayAttribFormat(handle, location, 4, GL_HALF_FLOAT, GL_FALSE, offset);
    return true;
  case F32x1:
    glVertexArrayAttribFormat(handle, location, 1, GL_FLOAT, GL_FALSE, offset);
    return true;
  case F32x2:
    glVertexArrayAttribFormat(handle, location, 2, GL_FLOAT, GL_FALSE, offset);
    return true;
  case F32x3:
    glVertexArrayAttribFormat(handle, location, 3, GL_FLOAT, GL_FALSE, offset);
    return true;
  case F32x4:
    glVertexArrayAttribFormat(handle, location, 4, GL_FLOAT, GL_FALSE, offset);
    return true;
  case I8x1:
    glVertexArrayAttribIFormat(handle, location, 1, GL_BYTE, offset);
    return true;
  case I8x2:
    glVertexArrayAttribIFormat(handle, location, 2, GL_BYTE, offset);
    return true;
  case I8x3:
    glVertexArrayAttribIFormat(handle, location, 3, GL_BYTE, offset);
    return true;
  case I8x4:
    glVertexArrayAttribIFormat(handle, location, 4, GL_BYTE, offset);
    return true;
  case I16x1:
    glVertexArrayAttribIFormat(handle, location, 1, GL_SHORT, offset);
    return true;
  case I16x2:
    glVertexArrayAttribIFormat(handle, location, 2, GL_SHORT, offset);
    return true;
  case I16x3:
    glVertexArrayAttribIFormat(handle, location, 3, GL_SHORT, offset);
    return true;
  case I16x4:
    glVertexArrayAttribIFormat(handle, location, 4, GL_SHORT, offset);
    return true;
  case I32x1:
    glVertexArrayAttribIFormat(handle, location, 1, GL_INT, offset);
    return true;
  case I32x2:
    glVertexArrayAttribIFormat(handle, location, 2, GL_INT, offset);
    return true;
  case I32x3:
    glVertexArrayAttribIFormat(handle, location, 3, GL_INT, offset);
    return true;
  case I32x4:
    glVertexArrayAttribIFormat(handle, location, 4, GL_INT, offset);
    return true;
  case U8x1:
    glVertexArrayAttribIFormat(handle, location, 1, GL_UNSIGNED_BYTE, offset);
    return true;
  case U8x2:
    glVertexArrayAttribIFormat(handle, location, 2, GL_UNSIGNED_BYTE, offset);
    return true;
  case U8x3:
    glVertexArrayAttribIFormat(handle, location, 3, GL_UNSIGNED_BYTE, offset);
    return true;
  case U8x4:
    glVertexArrayAttribIFormat(handle, location, 4, GL_UNSIGNED_BYTE, offset);
    return true;
  case U16x1:
    glVertexArrayAttribIFormat(handle, location, 1, GL_UNSIGNED_SHORT, offset);
    return true;
  case U16x2:
    glVertexArrayAttribIFormat(handle, location, 2, GL_UNSIGNED_SHORT, offset);
    return true;
  case U16x3:
    glVertexArrayAttribIFormat(handle, location, 3, GL_UNSIGNED_SHORT, offset);
    return true;
  case U16x4:
    glVertexArrayAttribIFormat(handle, location, 4, GL_UNSIGNED_SHORT, offset);
    return true;
  case U32x1:
    glVertexArrayAttribIFormat(handle, location, 1, GL_UNSIGNED_INT, offset);
    return true;
  case U32x2:
    glVertexArrayAttribIFormat(handle, location, 2, GL_UNSIGNED_INT, offset);
    return true;
  case U32x3:
    glVertexArrayAttribIFormat(handle, location, 3, GL_UNSIGNED_INT, offset);
    return true;
  case U32x4:
    glVertexArrayAttribIFormat(handle, location, 4, GL_UNSIGNED_INT, offset);
    return true;
  case NormI8x1:
    glVertexArrayAttribFormat(handle, location, 1, GL_BYTE, GL_TRUE, offset);
    return true;
  case NormI8x2:
    glVertexArrayAttribFormat(handle, location, 2, GL_BYTE, GL_TRUE, offset);
    return true;
  case NormI8x3:
    glVertexArrayAttribFormat(handle, location, 3, GL_BYTE, GL_TRUE, offset);
    return true;
  case NormI8x4:
    glVertexArrayAttribFormat(handle, location, 4, GL_BYTE, GL_TRUE, offset);
    return true;
  case NormI16x1:
    glVertexArrayAttribFormat(handle, location, 1, GL_SHORT, GL_TRUE, offset);
    return true;
  case NormI16x2:
    glVertexArrayAttribFormat(handle, location, 2, GL_SHORT, GL_TRUE, offset);
    return true;
  case NormI16x3:
    glVertexArrayAttribFormat(handle, location, 3, GL_SHORT, GL_TRUE, offset);
    return true;
  case NormI16x4:
    glVertexArrayAttribFormat(handle, location, 4, GL_SHORT, GL_TRUE, offset);
    return true;
  case NormU8x1:
    glVertexArrayAttribFormat(handle, location, 1, GL_UNSIGNED_BYTE, GL_TRUE, offset);
    return true;
  case NormU8x2:
    glVertexArrayAttribFormat(handle, location, 2, GL_UNSIGNED_BYTE, GL_TRUE, offset);
    return true;
  case NormU8x3:
    glVertexArrayAttribFormat(handle, location, 3, GL_UNSIGNED_BYTE, GL_TRUE, offset);
    return true;
  case NormU8x4:
    glVertexArrayAttribFormat(handle, location, 4, GL_UNSIGNED_BYTE, GL_TRUE, offset);
    return true;
  case NormU16x1:
    glVertexArrayAttribFormat(handle, location, 1, GL_UNSIGNED_SHORT, GL_TRUE, offset);
    return true;
  case NormU16x2:
    glVertexArrayAttribFormat(handle, location, 2, GL_UNSIGNED_SHORT, GL_TRUE, offset);
    return true;
  case NormU16x3:
    glVertexArrayAttribFormat(handle, location, 3, GL_UNSIGNED_SHORT, GL_TRUE, offset);
    return true;
  case NormU16x4:
    glVertexArrayAttribFormat(handle, location, 4, GL_UNSIGNED_SHORT, GL_TRUE, offset);
    return true;
  }
  spdlog::error("VertexArray: invalid attribute format.");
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

void VertexArray::SetVertexBuffer(u32 binding_index, const Buffer &buffer, isize offset, i32 stride) const {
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
