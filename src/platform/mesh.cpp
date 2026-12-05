#include "mesh.hpp"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

#include <cassert>
#include <cstddef>
#include <optional>
#include <span>
#include <utility>

#include "core/scope_exit.hpp"
#include "core/types.hpp"
#include "vertex.hpp"

namespace platform {

Mesh::~Mesh() { Reset(); }

Mesh::Mesh(Mesh &&other) noexcept
    : vbo_{std::exchange(other.vbo_, 0)},
      ebo_{std::exchange(other.ebo_, 0)},
      vao_{std::exchange(other.vao_, 0)},
      index_count_{std::exchange(other.index_count_, 0)} {}

Mesh &Mesh::operator=(Mesh &&other) noexcept {
  if (this != &other) {
    Reset();
    vbo_ = std::exchange(other.vbo_, 0);
    ebo_ = std::exchange(other.ebo_, 0);
    vao_ = std::exchange(other.vao_, 0);
    index_count_ = std::exchange(other.index_count_, 0);
  }

  return *this;
}

std::optional<Mesh> Mesh::Create(std::span<const Vertex> vertices, std::span<const u32> indices) {
  if (vertices.empty() || indices.empty()) {
    spdlog::error("Mesh: vertices and indices must not be empty.");
    return std::nullopt;
  }

  u32 vbo{};
  glCreateBuffers(1, &vbo);
  if (vbo == 0) {
    spdlog::error("Mesh: failed to create vertex buffer.");
    return std::nullopt;
  }
  ScopeExit vbo_guard{[&vbo] { glDeleteBuffers(1, &vbo); }};

  glNamedBufferStorage(vbo, static_cast<GLsizeiptr>(vertices.size_bytes()), vertices.data(), 0);

  u32 ebo{};
  glCreateBuffers(1, &ebo);
  if (ebo == 0) {
    spdlog::error("Mesh: failed to create element buffer.");
    return std::nullopt;
  }
  ScopeExit ebo_guard{[&ebo] { glDeleteBuffers(1, &ebo); }};

  glNamedBufferStorage(ebo, static_cast<GLsizeiptr>(indices.size_bytes()), indices.data(), 0);

  u32 vao{};
  glCreateVertexArrays(1, &vao);
  if (vao == 0) {
    spdlog::error("OpenGL: failed to create vertex array.");
    return std::nullopt;
  }

  glVertexArrayVertexBuffer(vao, 0, vbo, 0, static_cast<i32>(sizeof(Vertex)));
  glVertexArrayElementBuffer(vao, ebo);

  glEnableVertexArrayAttrib(vao, 0);
  glVertexArrayAttribFormat(vao, 0, 3, GL_FLOAT, GL_FALSE, static_cast<u32>(offsetof(Vertex, position)));
  glVertexArrayAttribBinding(vao, 0, 0);

  glEnableVertexArrayAttrib(vao, 1);
  glVertexArrayAttribFormat(vao, 1, 3, GL_FLOAT, GL_FALSE, static_cast<u32>(offsetof(Vertex, normal)));
  glVertexArrayAttribBinding(vao, 1, 0);

  glEnableVertexArrayAttrib(vao, 2);
  glVertexArrayAttribFormat(vao, 2, 2, GL_FLOAT, GL_FALSE, static_cast<u32>(offsetof(Vertex, uv)));
  glVertexArrayAttribBinding(vao, 2, 0);

  vbo_guard.Release();
  ebo_guard.Release();

  return Mesh{vbo, ebo, vao, static_cast<i32>(indices.size())};
}

void Mesh::Draw() const {
  assert(vao_ != 0);
  glBindVertexArray(vao_);
  glDrawElements(GL_TRIANGLES, index_count_, GL_UNSIGNED_INT, nullptr);
}

Mesh::Mesh(u32 vbo, u32 ebo, u32 vao, i32 index_count)
    : vbo_{vbo},
      ebo_{ebo},
      vao_{vao},
      index_count_{index_count} {}

void Mesh::Reset() {
  if (vao_ != 0) {
    glDeleteVertexArrays(1, &vao_);
    vao_ = 0;
  }
  if (vbo_ != 0) {
    glDeleteBuffers(1, &vbo_);
    vbo_ = 0;
  }
  if (ebo_ != 0) {
    glDeleteBuffers(1, &ebo_);
    ebo_ = 0;
  }
  index_count_ = 0;
}

} // namespace platform
