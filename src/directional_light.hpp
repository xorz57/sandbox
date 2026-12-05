#pragma once

#include <glm/glm.hpp>

#include "core/types.hpp"

struct DirectionalLight final {
  glm::vec3 direction{}; // 12 Bytes
  glm::vec3 color{};     // 12 Bytes
  f32 intensity{};       // 4 Bytes
};
