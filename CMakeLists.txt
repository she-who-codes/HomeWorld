cmake_minimum_required(VERSION 3.25)

# Allow older third-party CMakeLists under CMake 4.x
set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "" FORCE)

project(HomeWorld VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
include(CTest)

# Keep third-party targets quiet and consistent with /MD on MSVC
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

# -----------------------------------------------------------------------------
# Open-Source Dependencies (Permissive Licenses: MIT / zlib / BSD)
# -----------------------------------------------------------------------------

# 1. GLFW (Window, OpenGL context, Input)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)

# 2. GLM (Math)
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
    GIT_SHALLOW TRUE
)

# 3. Jolt Physics (3D Physics, Terrain & CharacterVirtual)
set(TARGET_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(TARGET_HELLO_WORLD OFF CACHE BOOL "" FORCE)
set(TARGET_PERFORMANCE_TEST OFF CACHE BOOL "" FORCE)
set(TARGET_SAMPLES OFF CACHE BOOL "" FORCE)
set(TARGET_VIEWER OFF CACHE BOOL "" FORCE)
set(USE_STATIC_MSVC_RUNTIME_LIBRARY OFF CACHE BOOL "" FORCE)
set(CROSS_PLATFORM_DETERMINISTIC ON CACHE BOOL "" FORCE)
FetchContent_Declare(
    JoltPhysics
    GIT_REPOSITORY https://github.com/jrouwe/JoltPhysics.git
    GIT_TAG v5.6.0
    GIT_SHALLOW TRUE
    SOURCE_SUBDIR Build
)

# 4. EnTT (Entity Component System)
FetchContent_Declare(
    entt
    GIT_REPOSITORY https://github.com/skypjack/entt.git
    GIT_TAG v3.14.0
    GIT_SHALLOW TRUE
    SYSTEM
)

# 5. Dear ImGui (Debug & Prototype UI)
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.93.1-docking
    GIT_SHALLOW TRUE
)

# 6. cgltf (glTF/glb loader - header-only)
FetchContent_Declare(
    cgltf
    GIT_REPOSITORY https://github.com/jkuhlmann/cgltf.git
    GIT_TAG v1.9
    GIT_SHALLOW TRUE
)

# 7. stb (stb_image - header-only)
FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

# 8. miniaudio (Audio playback & synthesis - builds the `miniaudio` library target)
set(MINIAUDIO_NO_LIBVORBIS ON CACHE BOOL "" FORCE)
set(MINIAUDIO_NO_LIBOPUS ON CACHE BOOL "" FORCE)
set(MINIAUDIO_NO_EXTRA_NODES ON CACHE BOOL "" FORCE)
FetchContent_Declare(
    miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG 0.11.26
    GIT_SHALLOW TRUE
)

# 9. nlohmann/json (Data & configs)
set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(
    glfw
    glm
    JoltPhysics
    entt
    imgui
    cgltf
    stb
    miniaudio
    nlohmann_json
)

# Build Dear ImGui static library with GLFW + OpenGL3 backends
add_library(imgui_lib STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui_lib PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)
target_link_libraries(imgui_lib PUBLIC glfw)

# OpenGL package
find_package(OpenGL REQUIRED)

# -----------------------------------------------------------------------------
# HomeWorld Engine Library
# -----------------------------------------------------------------------------
add_library(homeworld_engine STATIC
    src/engine/core/Engine.cpp
    src/engine/core/Input.cpp
    src/engine/gl/GlLoader.cpp
    src/engine/gl/Shader.cpp
    src/engine/gl/Mesh.cpp
    src/engine/gl/Texture.cpp
    src/engine/render/Camera.cpp
    src/engine/render/Renderer.cpp
    src/engine/physics/PhysicsWorld.cpp
    src/engine/audio/AudioEngine.cpp
)

target_include_directories(homeworld_engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${cgltf_SOURCE_DIR}
    ${stb_SOURCE_DIR}
)

target_link_libraries(homeworld_engine PUBLIC
    glfw
    OpenGL::GL
    glm::glm
    Jolt
    EnTT::EnTT
    imgui_lib
    miniaudio
    nlohmann_json::nlohmann_json
)

target_compile_definitions(homeworld_engine PUBLIC
    HOMEWORLD_ASSETS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets"
    GLM_ENABLE_EXPERIMENTAL
    GLFW_INCLUDE_NONE
)

if(MSVC)
    target_compile_options(homeworld_engine PRIVATE /W4 /permissive-)
else()
    target_compile_options(homeworld_engine PRIVATE -Wall -Wextra -Wpedantic)
endif()

# -----------------------------------------------------------------------------
# HomeWorld Executable
# -----------------------------------------------------------------------------
add_executable(HomeWorld
    src/game/main.cpp
    src/game/ValleyScene.cpp
    src/game/DebugOverlay.cpp
)
target_link_libraries(HomeWorld PRIVATE homeworld_engine)

if(MSVC)
    target_compile_options(HomeWorld PRIVATE /W4 /permissive-)
else()
    target_compile_options(HomeWorld PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Copy assets alongside the executable for portable runs
add_custom_command(TARGET HomeWorld POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:HomeWorld>/assets
)

# -----------------------------------------------------------------------------
# Automated Tests (CTest)
# -----------------------------------------------------------------------------
if(BUILD_TESTING)
    add_executable(homeworld_tests
        tests/engine_smoke_tests.cpp
        src/game/ValleyScene.cpp
    )
    target_link_libraries(homeworld_tests PRIVATE homeworld_engine)
    if(MSVC)
        target_compile_options(homeworld_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(homeworld_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME HomeWorldEngineSmokeTests COMMAND homeworld_tests)
endif()
