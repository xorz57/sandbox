#pragma once

#include <optional>
#include <span>

#include "core/types.hpp"
#include "platform/buffer.hpp"
#include "platform/vertex_array.hpp"
#include "vertex.hpp"

class Mesh final {
public:
  [[nodiscard]] static std::optional<Mesh> Create(std::span<const Vertex> vertices, std::span<const u32> indices);

  void Draw() const;

private:
  Mesh(platform::Buffer vertex_buffer,
       platform::Buffer index_buffer,
       platform::VertexArray vertex_array,
       i32 index_count);

  platform::Buffer m_vertex_buffer;
  platform::Buffer m_index_buffer;
  platform::VertexArray m_vertex_array;
  i32 m_index_count;
};
