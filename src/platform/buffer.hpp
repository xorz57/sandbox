#pragma once

#include <cstddef>
#include <optional>
#include <span>

#include "core/types.hpp"

namespace platform {

class Buffer final {
public:
  ~Buffer();

  Buffer(const Buffer &) = delete;
  Buffer(Buffer &&other) noexcept;

  Buffer &operator=(const Buffer &) = delete;
  Buffer &operator=(Buffer &&other) noexcept;

  [[nodiscard]] static std::optional<Buffer> Create(std::span<const std::byte> data);

  template <typename T>
  [[nodiscard]] static std::optional<Buffer> Create(std::span<const T> data) {
    return Create(std::as_bytes(data));
  }

  [[nodiscard]] usize GetSize() const;

  [[nodiscard]] u32 GetHandle() const;

private:
  Buffer(u32 handle, usize size);

  void Reset();

  u32 m_handle;
  usize m_size;
};

} // namespace platform
