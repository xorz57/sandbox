#include "primitives.hpp"

#include "mesh_data.hpp"
#include "types.hpp"

namespace primitives {

MeshData MakeTriangle() {
  // clang-format off
  return MeshData{
      .vertices =
          {
              // +z Front
              {.position = {-0.5F, -0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 0.0F,  0.0F}},
              {.position = { 0.5F, -0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 1.0F,  0.0F}},
              {.position = { 0.0F,  0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 0.5F,  1.0F}},
          },
      .elements = {0, 1, 2}, // +z Front
  };
  // clang-format on
}

MeshData MakeQuad() {
  // clang-format off
  return MeshData{
      .vertices =
          {
              // +z Front
              {.position = {-0.5F, -0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 0.0F,  0.0F}},
              {.position = { 0.5F, -0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 1.0F,  0.0F}},
              {.position = { 0.5F,  0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 1.0F,  1.0F}},
              {.position = {-0.5F,  0.5F,  0.0F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 0.0F,  1.0F}},
          },
      .elements = {0, 1, 2, 2, 3, 0}, // +z Front
  };
  // clang-format on
}

MeshData MakePlane() {
  constexpr u32 segments{10};
  constexpr u32 stride{segments + 1};

  MeshData plane;
  plane.vertices.reserve(static_cast<usize>(stride) * stride);
  plane.elements.reserve(static_cast<usize>(segments) * segments * 6);

  for (u32 z{}; z <= segments; ++z) {
    for (u32 x{}; x <= segments; ++x) {
      plane.vertices.push_back({
          .position = {(static_cast<f32>(x) / segments) - 0.5F, 0.0F, 0.5F - (static_cast<f32>(z) / segments)},
          .normal = {0.0F, 1.0F, 0.0F},
          .uv = {static_cast<f32>(x) / segments, static_cast<f32>(z) / segments},
      });
    }
  }

  for (u32 z{}; z < segments; ++z) {
    for (u32 x{}; x < segments; ++x) {
      const u32 tl{(z * stride) + x};
      const u32 tr{tl + 1};
      const u32 bl{tl + stride};
      const u32 br{bl + 1};
      plane.elements.insert(plane.elements.end(), {tl, tr, br, br, bl, tl});
    }
  }

  return plane;
}

MeshData MakeCube() {
  // clang-format off
  return MeshData{
      .vertices =
          {
              // +z Front
              {.position = {-0.5F, -0.5F,  0.5F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 0.0F,  0.0F}},
              {.position = { 0.5F, -0.5F,  0.5F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 1.0F,  0.0F}},
              {.position = { 0.5F,  0.5F,  0.5F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 1.0F,  1.0F}},
              {.position = {-0.5F,  0.5F,  0.5F}, .normal = { 0.0F,  0.0F,  1.0F}, .uv = { 0.0F,  1.0F}},
              // -z Back
              {.position = { 0.5F, -0.5F, -0.5F}, .normal = { 0.0F,  0.0F, -1.0F}, .uv = { 0.0F,  0.0F}},
              {.position = {-0.5F, -0.5F, -0.5F}, .normal = { 0.0F,  0.0F, -1.0F}, .uv = { 1.0F,  0.0F}},
              {.position = {-0.5F,  0.5F, -0.5F}, .normal = { 0.0F,  0.0F, -1.0F}, .uv = { 1.0F,  1.0F}},
              {.position = { 0.5F,  0.5F, -0.5F}, .normal = { 0.0F,  0.0F, -1.0F}, .uv = { 0.0F,  1.0F}},
              // -x Left
              {.position = {-0.5F, -0.5F, -0.5F}, .normal = {-1.0F,  0.0F,  0.0F}, .uv = { 0.0F,  0.0F}},
              {.position = {-0.5F, -0.5F,  0.5F}, .normal = {-1.0F,  0.0F,  0.0F}, .uv = { 1.0F,  0.0F}},
              {.position = {-0.5F,  0.5F,  0.5F}, .normal = {-1.0F,  0.0F,  0.0F}, .uv = { 1.0F,  1.0F}},
              {.position = {-0.5F,  0.5F, -0.5F}, .normal = {-1.0F,  0.0F,  0.0F}, .uv = { 0.0F,  1.0F}},
              // +x Right
              {.position = { 0.5F, -0.5F,  0.5F}, .normal = { 1.0F,  0.0F,  0.0F}, .uv = { 0.0F,  0.0F}},
              {.position = { 0.5F, -0.5F, -0.5F}, .normal = { 1.0F,  0.0F,  0.0F}, .uv = { 1.0F,  0.0F}},
              {.position = { 0.5F,  0.5F, -0.5F}, .normal = { 1.0F,  0.0F,  0.0F}, .uv = { 1.0F,  1.0F}},
              {.position = { 0.5F,  0.5F,  0.5F}, .normal = { 1.0F,  0.0F,  0.0F}, .uv = { 0.0F,  1.0F}},
              // +y Top
              {.position = {-0.5F,  0.5F,  0.5F}, .normal = { 0.0F,  1.0F,  0.0F}, .uv = { 0.0F,  0.0F}},
              {.position = { 0.5F,  0.5F,  0.5F}, .normal = { 0.0F,  1.0F,  0.0F}, .uv = { 1.0F,  0.0F}},
              {.position = { 0.5F,  0.5F, -0.5F}, .normal = { 0.0F,  1.0F,  0.0F}, .uv = { 1.0F,  1.0F}},
              {.position = {-0.5F,  0.5F, -0.5F}, .normal = { 0.0F,  1.0F,  0.0F}, .uv = { 0.0F,  1.0F}},
              // -y Bottom
              {.position = {-0.5F, -0.5F, -0.5F}, .normal = { 0.0F, -1.0F,  0.0F}, .uv = { 0.0F,  0.0F}},
              {.position = { 0.5F, -0.5F, -0.5F}, .normal = { 0.0F, -1.0F,  0.0F}, .uv = { 1.0F,  0.0F}},
              {.position = { 0.5F, -0.5F,  0.5F}, .normal = { 0.0F, -1.0F,  0.0F}, .uv = { 1.0F,  1.0F}},
              {.position = {-0.5F, -0.5F,  0.5F}, .normal = { 0.0F, -1.0F,  0.0F}, .uv = { 0.0F,  1.0F}},
          },
      .elements =
          {
               0,  1,  2,  2,  3,  0, // +z Front
               4,  5,  6,  6,  7,  4, // -z Back
               8,  9, 10, 10, 11,  8, // -x Left
              12, 13, 14, 14, 15, 12, // +x Right
              16, 17, 18, 18, 19, 16, // +y Top
              20, 21, 22, 22, 23, 20, // -y Bottom
          },
  };
  // clang-format on
}

} // namespace primitives
