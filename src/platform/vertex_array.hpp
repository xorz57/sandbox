#pragma once

#include <optional>

#include "core/types.hpp"

namespace platform {

class Buffer;

class VertexArray final {
public:
  struct Attribute {
    // clang-format off
    enum class Format : u8 {
      F16x1, F16x2, F16x3, F16x4,
      F32x1, F32x2, F32x3, F32x4,

      I8x1,  I8x2,  I8x3,  I8x4,
      I16x1, I16x2, I16x3, I16x4,
      I32x1, I32x2, I32x3, I32x4,

      U8x1,  U8x2,  U8x3,  U8x4,
      U16x1, U16x2, U16x3, U16x4,
      U32x1, U32x2, U32x3, U32x4,

      NormI8x1,  NormI8x2,  NormI8x3,  NormI8x4,
      NormI16x1, NormI16x2, NormI16x3, NormI16x4,
      NormU8x1,  NormU8x2,  NormU8x3,  NormU8x4,
      NormU16x1, NormU16x2, NormU16x3, NormU16x4,
    };
    // clang-format on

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

  void SetVertexBuffer(u32 binding_index, const Buffer &buffer, isize offset, i32 stride) const;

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
