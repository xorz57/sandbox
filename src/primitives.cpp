#include "primitives.hpp"

#include "core/types.hpp"
#include "mesh_data.hpp"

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
  MeshData cube;
  cube.vertices.reserve(24);
  cube.elements.reserve(36);

  const auto unit = [](u32 axis) {
    return glm::vec3{axis == 0 ? 1.0F : 0.0F, axis == 1 ? 1.0F : 0.0F, axis == 2 ? 1.0F : 0.0F};
  };

  for (u32 axis{}; axis < 3; ++axis) {
    for (const f32 sign : {1.0F, -1.0F}) {
      const glm::vec3 normal{unit(axis) * sign};
      const glm::vec3 up{axis == 1 ? unit(2) * -sign : unit(1)};
      const glm::vec3 right{glm::cross(up, normal)};

      const auto base{static_cast<u32>(cube.vertices.size())};
      for (u32 y{}; y <= 1; ++y) {
        for (u32 x{}; x <= 1; ++x) {
          const auto u{static_cast<f32>(x)};
          const auto v{static_cast<f32>(y)};
          cube.vertices.push_back({
              .position = (normal * 0.5F) + (right * (u - 0.5F)) + (up * (v - 0.5F)),
              .normal = normal,
              .uv = {u, v},
          });
        }
      }

      cube.elements.insert(cube.elements.end(), {base, base + 1, base + 3, base + 3, base + 2, base});
    }
  }

  return cube;
}

} // namespace primitives
