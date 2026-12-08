#pragma once

#include <optional>

#include "core/types.hpp"

namespace platform {

class Buffer;

class VertexArray final {
public:
  struct Attribute {
    enum class Type : u8 {
      F32,
      I8,
      I16,
      I32,
      U8,
      U16,
      U32,
    };

    u32 location{};
    u32 binding_index{};
    i32 component_count{};
    Type type{Type::F32};
    bool normalized{false};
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
