#pragma once

#include <optional>

#include "core/types.hpp"

namespace platform {

class Buffer;

class VertexArray final {
public:
  struct Attribute {
    enum class Format : u8 {
      F32x1,
      F32x2,
      F32x3,
      F32x4,
      I32x1,
      I32x2,
      I32x3,
      I32x4,
      U32x1,
      U32x2,
      U32x3,
      U32x4,
      U8x4,
      NormU8x4,
      NormU16x4,
    };

    u32 location{};
    u32 binding_index{};
    Format format{Format::F32x1};
    u32 offset{};
  };

  ~VertexArray();

  VertexArray(const VertexArray &) = delete;
  VertexArray(VertexArray &&other) noexcept;

  VertexArray &operator=(const VertexArray &) = delete;
  VertexArray &operator=(VertexArray &&other) noexcept;

  [[nodiscard]] static std::optional<VertexArray> Create();

  void SetVertexBuffer(u32 binding_index, const Buffer &buffer, i32 stride, isize offset = 0) const;

  void SetIndexBuffer(const Buffer &buffer) const;

  void SetAttribute(const Attribute &attribute) const;

  void Bind() const;

  [[nodiscard]] u32 GetHandle() const;

private:
  explicit VertexArray(u32 handle);

  void Reset();

  u32 m_handle;
};

} // namespace platform
