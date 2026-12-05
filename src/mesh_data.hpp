#pragma once

#include <vector>

#include "core/types.hpp"
#include "vertex.hpp"

struct MeshData final {
  std::vector<Vertex> vertices;
  std::vector<u32> elements;
};
