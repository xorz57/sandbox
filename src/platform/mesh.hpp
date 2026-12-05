#pragma once

#include <optional>
#include <span>

#include "core/types.hpp"
#include "vertex.hpp"

namespace platform {

class Mesh final {
public:
  ~Mesh();

  Mesh(const Mesh &) = delete;
  Mesh(Mesh &&other) noexcept;

  Mesh &operator=(const Mesh &) = delete;
  Mesh &operator=(Mesh &&other) noexcept;

  [[nodiscard]] static std::optional<Mesh> Create(std::span<const Vertex> vertices, std::span<const u32> indices);

  void Draw() const;

private:
  Mesh(u32 vbo, u32 ebo, u32 vao, i32 index_count);

  void Reset();

  u32 vbo_{};
  u32 ebo_{};
  u32 vao_{};
  i32 index_count_{};
};

} // namespace platform
