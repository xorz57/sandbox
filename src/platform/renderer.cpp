#include "renderer.hpp"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

#include <optional>

#include "core/types.hpp"
#include "vertex_array.hpp"

namespace platform {

namespace {

void SetCapability(u32 capability, bool enabled) { enabled ? glEnable(capability) : glDisable(capability); }

[[nodiscard]] std::optional<u32> ToGLPrimitiveType(Renderer::PrimitiveType primitive_type) {
  switch (primitive_type) {
    using enum Renderer::PrimitiveType;
  case Points:
    return GL_POINTS;
  case Lines:
    return GL_LINES;
  case LineStrip:
    return GL_LINE_STRIP;
  case LineLoop:
    return GL_LINE_LOOP;
  case Triangles:
    return GL_TRIANGLES;
  case TriangleStrip:
    return GL_TRIANGLE_STRIP;
  case TriangleFan:
    return GL_TRIANGLE_FAN;
  default:
    spdlog::error("Renderer: invalid primitive type.");
    return std::nullopt;
  }
}

[[nodiscard]] std::optional<u32> ToGLIndexType(Renderer::IndexType index_type) {
  switch (index_type) {
    using enum Renderer::IndexType;
  case U8:
    return GL_UNSIGNED_BYTE;
  case U16:
    return GL_UNSIGNED_SHORT;
  case U32:
    return GL_UNSIGNED_INT;
  default:
    spdlog::error("Renderer: invalid index type.");
    return std::nullopt;
  }
}

} // namespace

void Renderer::SetViewport(i32 x, i32 y, i32 width, i32 height) { glViewport(x, y, width, height); }

void Renderer::SetClearColor(const glm::vec4 &color) {
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-union-access)
  glClearColor(color.r, color.g, color.b, color.a);
}

void Renderer::SetMultisampling(bool enabled) { SetCapability(GL_MULTISAMPLE, enabled); }

void Renderer::SetFaceCulling(bool enabled) { SetCapability(GL_CULL_FACE, enabled); }

void Renderer::SetFaceCullingMode(FaceCullingMode face_culling_mode) {
  switch (face_culling_mode) {
    using enum FaceCullingMode;
  case Front:
    glCullFace(GL_FRONT);
    return;
  case Back:
    glCullFace(GL_BACK);
    return;
  case FrontAndBack:
    glCullFace(GL_FRONT_AND_BACK);
    return;
  default:
    spdlog::error("Renderer: invalid face culling mode.");
    return;
  }
}

void Renderer::SetWinding(Winding winding) {
  switch (winding) {
    using enum Winding;
  case Clockwise:
    glFrontFace(GL_CW);
    return;
  case CounterClockwise:
    glFrontFace(GL_CCW);
    return;
  default:
    spdlog::error("Renderer: invalid winding.");
    return;
  }
}

void Renderer::SetWireframe(bool enabled) { glPolygonMode(GL_FRONT_AND_BACK, enabled ? GL_LINE : GL_FILL); }

void Renderer::SetDepthTesting(bool enabled) { SetCapability(GL_DEPTH_TEST, enabled); }

void Renderer::SetFramebufferSRGB(bool enabled) { SetCapability(GL_FRAMEBUFFER_SRGB, enabled); }

void Renderer::Clear() { glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); }

void Renderer::DrawIndexed(const VertexArray &vertex_array,
                           PrimitiveType primitive_type,
                           IndexType index_type,
                           i32 index_count) {
  const auto mode{ToGLPrimitiveType(primitive_type)};
  if (!mode) {
    return;
  }

  const auto type{ToGLIndexType(index_type)};
  if (!type) {
    return;
  }

  vertex_array.Bind();

  glDrawElements(*mode, index_count, *type, nullptr);
}

} // namespace platform
