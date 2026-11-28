#pragma once

#include <glm/glm.hpp>

#include <cstddef>

#include "types.hpp"

struct PointLight final {
  glm::vec3 position{};
  f32 range{};
  glm::vec3 color{};
  f32 intensity{};
};

static_assert(sizeof(PointLight) == 32);
static_assert(offsetof(PointLight, position) == 0);
static_assert(offsetof(PointLight, range) == 12);
static_assert(offsetof(PointLight, color) == 16);
static_assert(offsetof(PointLight, intensity) == 28);
