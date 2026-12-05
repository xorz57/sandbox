#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>

#include "core/types.hpp"

struct Camera final {
  glm::vec3 position{};
  glm::quat orientation{1.0F, 0.0F, 0.0F, 0.0F};
  f32 yfov{glm::pi<float>() / 3.0F};
  f32 znear{0.1F};
  f32 zfar{100.0F};

  [[nodiscard]] glm::mat4 ComputeProjectionMatrix(f32 aspect_ratio) const;

  [[nodiscard]] glm::mat4 ComputeViewMatrix() const;
};
