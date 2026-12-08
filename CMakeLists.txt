cmake_minimum_required(VERSION 3.28)

project(
  sandbox
  VERSION 0.1.0
  DESCRIPTION "Sandbox"
  LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(BUILD_SHARED_LIBS OFF)

add_subdirectory(vendor SYSTEM)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

include(CopyAssets)

add_executable(${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PUBLIC src)
target_sources(
  ${PROJECT_NAME}
  PRIVATE src/main.cpp
          src/platform/buffer.cpp
          src/platform/context.cpp
          src/platform/program.cpp
          src/platform/renderer.cpp
          src/platform/texture.cpp
          src/platform/vertex_array.cpp
          src/platform/window.cpp
          src/camera.cpp
          src/mesh.cpp
          src/primitives.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE glad::glad)
target_link_libraries(${PROJECT_NAME} PRIVATE glm::glm)
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)
target_link_libraries(${PROJECT_NAME} PRIVATE spdlog::spdlog)
target_link_libraries(${PROJECT_NAME} PRIVATE stb::image)

target_copy_assets(${PROJECT_NAME} "${CMAKE_CURRENT_SOURCE_DIR}/assets")
