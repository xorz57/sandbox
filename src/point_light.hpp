#pragma once

#include <glm/glm.hpp>

#include <cstddef>

#include "core/types.hpp"

struct PointLight final {
  glm::vec3 position{}; // 12 Bytes
  f32 range{};          // 4 Bytes
  glm::vec3 color{};    // 12 Bytes
  f32 intensity{};      // 4 Bytes
};

static_assert(sizeof(PointLight) == 32);
static_assert(offsetof(PointLight, position) == 0);
static_assert(offsetof(PointLight, range) == 12);
static_assert(offsetof(PointLight, color) == 16);
static_assert(offsetof(PointLight, intensity) == 28);
