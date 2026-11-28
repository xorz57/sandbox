#pragma once

#include <glm/glm.hpp>

#include <cstddef>

struct Vertex final {
  glm::vec3 position{};
  glm::vec3 normal{};
  glm::vec2 uv{};
};

static_assert(sizeof(Vertex) == 32);
static_assert(offsetof(Vertex, position) == 0);
static_assert(offsetof(Vertex, normal) == 12);
static_assert(offsetof(Vertex, uv) == 24);
